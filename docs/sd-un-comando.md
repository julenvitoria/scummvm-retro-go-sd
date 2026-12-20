# Un comando de tarjeta por lectura (rama `sd-un-comando`)

## Qué y por qué

El stdio del firmware (newlib-nano) da a cada `FILE` un búfer de 1 KB, y un
`fread()` grande pasa por él a trozos de 1 KB: un comando de tarjeta por KB. La
copia de un juego a la flash externa lee a trozos de 16 KB (`plat_blob()`), y
los juegos SCI y los ficheros que no caben en la flash leen de la tarjeta en
cada cambio de sala. En DosAT el mismo arreglo dejó la escritura de 4 KB en
3,5 ms en vez de 11,3 ms (consola, 2026-12-18).

`src/sd_onecmd.c` es ese arreglo, sacado de `sd_fread`/`sd_fwrite` de DosAT
(`src/main.c`, "ONE CARD COMMAND PER TRANSFER"; `docs/12_memory_tiers.md` §9g),
y es el mismo fichero que en la rama `sd-un-comando` del File Manager:

- **Lectura:** si la transferencia es al menos tan grande como el búfer del
  `FILE`, primero se copia lo que el `FILE` ya tenía leído; luego su búfer pasa a
  ser la memoria de destino y `fread()` lo llena con UN `f_read` de ese tamaño.
  El búfer original vuelve siempre (`fclose()` lo libera), con `_r = 0`.
- **Escritura:** igual, con `fflush()`, solo en el montaje SPI1 y nunca desde la
  flash externa. En ScummVM casi no se usa (partidas guardadas).
- Lo pequeño, los flujos sin búfer y los que van en el otro sentido siguen por
  stdio.
- El driver SPI de la tarjeta copia cada bloque por su propio búfer de DMA
  (`user_diskio_spi.c`), así que el destino puede estar en cualquier memoria.

## Qué cambia

| Fichero | Cambio |
|---|---|
| `src/sd_onecmd.c`, `.h` | el módulo; `sd_onecmd` (interruptor en marcha, por defecto `SD_ONECMD`=1), `sd_rd_stats`/`sd_wr_stats` (llamadas, enteras, bytes, ciclos/256, tamaños) |
| `src/platform_core.c` | `plat_fread()` y `plat_fwrite()` pasan por `sd_fread`/`sd_fwrite`: todas las lecturas de la tarjeta del núcleo |
| `Makefile` | `sd_onecmd.o` en el cargador y en cada imagen de motor |
| `src/gw_system.cpp` | `GWCardFile::readAt()`: el búfer de lectura (`sd_rdbuf`) de cada fichero del juego abierto |
| `src/platform_host.c` | en el PC: `SVM_RDBUF` (el búfer) y `SVM_RDSTATS` (cuenta las lecturas y modela los comandos) |
| `tools/test/gwemu_sd_onecmd.py` | la prueba de gwemu (`--skip`, `--until`, `--pull`, `--set`, `--image`/`--elf`) |
| `tools/test/sd_stats.py` | las medidas en la consola: leer y poner a cero los contadores, cambiar `sd_onecmd` y `sd_rdbuf` en marcha |

Cada imagen de motor lleva su propia copia de `sd_onecmd` y de los contadores:
la sonda debe usar los símbolos del ELF del motor que está corriendo
(`build/arm/eng/<motor>/scummvm.elf`).

## Probado en gwemu (nivel 2; sin tiempos)

`tools/test/gwemu_sd_onecmd.py` monta una tarjeta con el cargador, la imagen
de UN motor y un juego, lo arranca y lee los contadores del motor. gwemu no da
tiempos: lo que vale son las llamadas y sus tamaños.

Lo que salió (2026-12-18, con juegos de la copia de la tarjeta, solo lectura):

- **La copia de un juego a la flash NO pasa por `plat_fread`.** La hace el
  firmware: `cache_rel()` llama a
  `odroid_overlay_cache_file_in_flash_relocate_cancellable()`, que lee la
  tarjeta con su propio código. Lure: 5 ficheros copiados y solo 5 llamadas a
  `plat_fread`, todas de menos de 1 KB. El truco no acelera esa copia; para
  eso habría que cambiar el firmware.
- **Las lecturas de un juego SCI son diminutas.** King's Quest V, unos 5 min en
  gwemu: 51.970 llamadas, todas de menos de 1 KB (0,2 MB en total, unos 4 B de
  media). El truco solo actúa a partir del tamaño del búfer (1 KB), así que
  aquí no hace nada. Esas lecturas ya las sirve el búfer de 1 KB del `FILE`:
  un comando de tarjeta por cada KB recorrido. Lo que podría ayudar es un
  búfer mayor (por ejemplo `setvbuf` de 8-16 KB en los ficheros del juego),
  pero en lecturas desordenadas también puede empeorar: hay que medirlo en la
  consola.
- Donde el truco sí actúa: la copia de los paquetes (`plat_blob()` y
  `cache_pack()`, trozos de 16 KB) y los ficheros grandes que se quedan en la
  tarjeta (`GWCardFile::readAt()`, `GWPackedStream`). En gwemu no se llegó a
  ellos: los dos juegos se quedan sin memoria antes (abajo).
- El código del módulo es el mismo que en el File Manager, donde gwemu sí
  comprobó byte a byte lecturas y escrituras enteras (copia de 2 MB, CRC32 y
  zip).

**Aquellos dos juegos se quedaban sin memoria** (Lure: heap de 872 KB, "out of
memory"; King's Quest V: "Resource too big"), pero era la compilación sin el
parche (abajo).

**Repetido con el parche aplicado (2026-12-18, clon limpio en `857c1ce`, 19
motores; 60 s de gwemu por prueba, con `SD_ONECMD` 1 y 0):**

| Juego | `sd_onecmd` | Qué pasa en 60 s | `sd_rd_stats` |
|---|---|---|---|
| Lure | 1 | arranca el motor (heap 871 KB), sin quedarse sin memoria | 5 llamadas, todas < 1 KB |
| Lure | 0 | igual | 5 llamadas, todas < 1 KB |
| King's Quest V | 1 | arranca y empieza a copiar `sci.gwpack` (13,5 MB) a la flash | 10.445 llamadas: 10.364 < 1 KB, **81 enteras** de 1–64 KB; 1,4 MB |
| King's Quest V | 0 | igual | 10.408 llamadas: 10.364 < 1 KB, 44 de 1–64 KB (por stdio); 0,8 MB |
| Day of the Tentacle | 1 | arranca el motor; en 60 s no pasa de la carga inicial | 2 llamadas, < 1 KB |

- Ya no se quedan sin memoria: Lure, King's Quest V y Day of the Tentacle
  arrancan el motor.
- La copia del `.gwpack` a la flash **sí** pasa por `plat_fread()`, en trozos
  de 16 KB, y con el truco cada trozo va en UN comando (las 81 "enteras"). La
  copia de los ficheros sueltos es la del firmware (arriba). En 60 s
  ninguna de las dos copias termina, así que `--flash-check` solo ve la parte
  copiada.
- Que con el truco se lean más bytes en los mismos 60 s no es una medida:
  gwemu no simula los tiempos de la tarjeta. Solo indica que hay menos trabajo
  por trozo. El tiempo de verdad hay que medirlo en la consola.
- Lure se arranca con sus ficheros ya marcados como copiados en la flash de
  gwemu ("5 in external flash"), así que `--flash-check` no tiene nada que
  comprobar ("FAIL: no file was copied"). No es un fallo del juego.
- El guion creaba la tarjeta del tamaño justo (571 MB con Day of the
  Tentacle) y gwemu solo acepta potencias de 2: ahora redondea hacia arriba.
- Pendiente en gwemu:
  - crear un paquete: los juegos de prueba ya traen su `.gwpack`, y habría que
    arrancar uno sin él;
  - llegar a las voces de Day of the Tentacle;
  - en los dos casos hacen falta más de 60 s.

## Búfer de lectura para los ficheros del juego (`sd_rdbuf`)

Hacer el `sci.gwpack` de King's Quest V lee los `RESOURCE.00x` de la tarjeta a
trozos de unos pocos bytes: **8,48 millones de llamadas a `plat_fread`** para
8,2 MB. El búfer de 1 KB del `FILE` ya junta los comandos de tarjeta (10.409),
pero cada llamada sigue cruzando al firmware. `sd_onecmd` no lo cambia: solo
actúa en lecturas de 1 KB o más.

`sd_rdbuf` (en `src/sd_onecmd.h`; por defecto 1 KB desde las medidas de la consola, 0 = apagado) da a cada fichero
abierto de `GWCardFile` (`src/gw_system.cpp`, como mucho 3 a la vez; 4 con
Broken Sword II) un búfer de esa cantidad de bytes: una lectura más pequeña que
él se sirve de él o lo llena con UNA lectura desde donde se pide. Se cambia en
marcha con la sonda (`tools/test/sd_stats.py set sd_rdbuf=2048`), o al compilar
(`DIAG=-DSD_RDBUF=2048`; `DIAG=-DSD_RDBUF=0` lo apaga). Si no hay memoria para él, se lee como antes.

**En el PC** (`make host-gwheap`, con el heap de la consola; `GW_NOMAP=resource`
para que los ficheros se lean "de la tarjeta" y no de memoria; `SVM_RDBUF=<bytes>`;
`SVM_RDSTATS=1` cuenta las llamadas y modela los comandos de tarjeta: un `FILE`
con su ventana de 1 KB, y una lectura de 1 KB o más es un comando con
`sd_onecmd` o uno por KB por stdio). King's Quest V sin su paquete, hasta que lo
hace (2026-12-19):

| `sd_rdbuf` | llamadas | bytes leídos | comandos con `sd_onecmd` | comandos por stdio | paquete |
|---|---|---|---|---|---|
| 0 (ahora) | 8.478.869 | 8,2 MB | 10.409 | 10.409 | idéntico |
| 512 | 18.715 | 9,2 MB | 10.433 | 10.433 | idéntico |
| 1 KB | 10.409 | 10,1 MB | 10.409 | 10.409 | idéntico |
| 2 KB | 6.223 | 12,0 MB | 6.223 | 12.381 | idéntico |
| 4 KB | 4.152 | 16,0 MB | 4.152 | 16.413 | idéntico |
| 8 KB | 3.130 | 24,0 MB | 3.130 | 24.585 | idéntico |
| 16 KB | 2.689 | 41,0 MB | 2.689 | 42.049 | idéntico |

"Idéntico": el `sci.gwpack` que sale es byte a byte el de la copia de la
tarjeta del dueño (13.866.616 B).

- Con 1 KB las llamadas bajan de 8,5 millones a 10.409 con los mismos comandos
  de tarjeta: es lo que ya hacía el `FILE`, pero sin cruzar al firmware en cada
  byte.
- A partir de 2 KB los comandos bajan, pero solo si cada lectura va en UN
  comando (`sd_onecmd`): por stdio suben, porque se lee de más. Los bytes leídos
  suben mucho con el tamaño (los recursos están desordenados): 8 KB o más no
  compensa.
- Memoria: como mucho 3 búferes (12 KB con 4 KB). El heap de King's Quest V en
  gwemu es de 842 KB.

**En gwemu** (King's Quest V sin su paquete, 10 min como mucho; gwemu no da
tiempos, solo cuánto avanza):

| motor | `sd_rdbuf` | avance en 10 min | `sd_rd_stats` |
|---|---|---|---|
| `SD_ONECMD=2` | 0 | 70 % | 7.596.869 llamadas, todas < 1 KB; 7,3 MB |
| `SD_ONECMD=2` | 16 KB | 30 % | 889 llamadas, todas enteras de 16 KB; 13,9 MB |
| `SD_ONECMD=2` | 2 KB | 80 % | 5.789 llamadas, 5.689 enteras de 2 KB; 11,2 MB |

Con 15 minutos de margen (2026-12-19, búfer de 2 KB en los dos):

| motor | qué pasa | `sd_rd_stats` | paquete |
|---|---|---|---|
| `SD_ONECMD=0` | hecho en 551 s | 6.168 llamadas, 0 enteras; 12,1 MB | **idéntico** al de la tarjeta |
| `SD_ONECMD=2` | hecho en 621 s la primera vez (sin sacarlo: el guion leía la tarjeta antes de que gwemu la copiara, ya corregido); luego, con el PC cargado, 15 min no bastaron (97 %) | 6.125 de 6.181 enteras; 12,0 MB | sin comparar en gwemu |

Con el cambio, el paquete sí está comparado en la consola (abajo): idéntico. En
gwemu pesan los bytes que pasan por la tarjeta simulada, no las llamadas: no
dice nada del tiempo en la consola.

Con el búfer de 1 KB por defecto, 60 s de gwemu (2026-12-19): Monkey Island y
Lure arrancan su motor (7 y 5 lecturas pequeñas) y King's Quest V empieza a
copiar su `sci.gwpack` a la flash (208 de 230 lecturas enteras). Sin errores en
ninguno.

## Un problema aparte, de antes de este cambio (resuelto)

Un clon nuevo no enlazaba los motores `scumm`, `gob`, `cge` y `sword1` (faltaban
`Scumm::MortimerEngine`, `InsaneRebel1/2`, `Gob::SaveLoad_v6/v7`...) y Lure y King's Quest V
se quedaban sin memoria. No era el commit del submódulo (`24e1cad` es el de siempre): era
`patches/scummvm-slim.patch` sin aplicar. El Makefile lo aplicaba una vez y dejaba la marca
`build/.svm_patched`; si el submódulo se reiniciaba después, la marca seguía y se compilaba
ScummVM sin el parche, que es el que quita Rebel Assault y Mortimer y aplica los recortes de
memoria `GW_*_SLIM`. Reproducido con el submódulo reiniciado: los mismos errores de enlace.
Ahora el Makefile comprueba el parche en cada `make` (y que `scummvm/` esté en el commit que
fija el repo). Los fallos de memoria de Lure y King's Quest V en gwemu hay que repetirlos con
una compilación con el parche.

## Las escrituras van en piezas de 4 KB

Una lectura grande sigue siendo UN comando; una escritura grande va en piezas
de 4 KB (`SD_WR_PIECE`): 4 KB es el tamaño probado en DosAT (5.600 escrituras
releídas intactas). Las piezas mayores están sin probar: una prueba de partida
guardada de DosAT escrita en piezas de 32 KB falló (2026-12-18), pero esa prueba
tenía otro fallo aparte, así que no demuestra nada. Es el mismo módulo que el
del File Manager.

## Medido en la consola

2026-12-19, 11:20–11:36, la consola del dueño con su tarjeta. Solo se cambió
`/cores/scummvm/sci.svm` (por el de esta rama, `SD_ONECMD`=1 y `sd_rdbuf`=0; el
cargador era el mismo) y la `/CONFIG` (arrancar King's Quest V, brillo 8 y volumen 4). Al
terminar se devolvieron los dos ficheros tal como estaban, releídos iguales.
Guion: borrar `/scummvm/kq5/sci.gwpack` por la sonda, reiniciar, esperar al
motor (sus contadores a cero y creciendo), poner los interruptores con
`sd_stats.set_var` y leer los contadores cada 2 s hasta que dejan de leer. Los
tiempos de lectura y de escritura son los de los contadores (ciclos de CPU a
280 MHz dentro de `plat_fread`/`plat_fwrite`). El total es el reloj del PC, con ±2 s.

**Hacer el `sci.gwpack` de King's Quest V** (13,2 MB escritos; 1.219 recursos):

| `sd_onecmd` | `sd_rdbuf` | total | leer | escribir | llamadas de lectura |
|---|---|---|---|---|---|
| 1 | 0 (rama sin búfer) | 72 s | 15,2 s | 26,5 s | 8.478.929 |
| 0 | 0 (como `main`) | 90 s | 14,3 s* | 48,6 s | 8.478.929 |
| 1 | 1 KB | **56 s** | **8,9 s** | 27,8 s | 20.685 |
| 1 | 2 KB | 58 s | 9,3 s | 28,0 s | 43.941 |
| 0 | 2 KB | 70 s | 9,5 s | 40,8 s | 6.362 |
| 1 | 4 KB | 54 s | 9,1 s | 26,2 s | 46.894 |

(*) En esa pasada los interruptores llegaron tarde: el motor ya había hecho
119.675 lecturas. En las demás, entre 146 y 42.851 de 8,5 millones; el grueso de
cada pasada va con los interruptores puestos.

- **Escribir en un comando** (`sd_onecmd`): 48,6 s → 26,5 s (o 40,8 → 28,0 s con
  búfer). Es lo que más ahorra: unos 13–22 s por paquete.
- **El búfer de lectura**: 15,2 s → 8,9 s leyendo (de 8,5 millones de llamadas
  a 20.685). Entre 1, 2 y 4 KB no hay diferencia que se vea (8,9–9,3 s): 1 KB
  basta y lee menos de más (10 MB frente a 16 MB con 4 KB).
- Juntos: **90 s → 56 s** para hacer el paquete. El resto (unos 20 s) es la CPU:
  descomprimir y parchear los recursos.
- El paquete que dejó la consola (la última pasada, 1:4096) es **idéntico** byte
  a byte al que había (13.866.616 B).

**Copiar el `sci.gwpack` a la flash** (`plat_blob`, trozos de 16 KB; 2026-12-19,
12:45–12:56). Para que se copie en cada arranque, una compilación de diagnóstico
`DIAG=-DSVM_FORCE_PACK_COPY` (hace como si la flash no lo tuviera), una vez con
`-DSD_ONECMD=0 -DSD_RDBUF=0` (como `main`) y otra con lo de esta rama. Medido con
`tools/test/sd_console.py ... x` (los interruptores como los trae la compilación):

| | copia entera | leer la tarjeta | lectura |
|---|---|---|---|
| como `main` | 73,9 s | 7,4 s | 1,79 MB/s |
| esta rama (dos veces) | 71,7 s y 70,8 s | 4,2 s | 3,12 MB/s |

La lectura va casi al doble de rápido, pero la copia casi no cambia: lo que pesa
es escribir la flash (unos 66 s de los 72). Efecto aparte: volver a escribir
13,5 MB en la flash hizo que el firmware soltara el paquete de Freddy Pharkas, que
se copió de nuevo al abrirlo (la caché de la flash, uso normal).

**Freddy Pharkas, 90 s de la introducción** desde el arranque (su paquete ya en
la flash; lo que se lee de la tarjeta son los sonidos, `RESOURCE.SFX`):

| | llamadas | leer la tarjeta |
|---|---|---|
| como `main` (0:0) | 7.472 | 2,37 s |
| esta rama (1:1024) | 1.831 | 1,63 s |

**Day of the Tentacle, 120 s de la introducción** (las voces, `monster.so3`, de la
tarjeta):

| | llamadas | MB | leer la tarjeta |
|---|---|---|---|
| como `main` (0:0) | 18.982 | 2,63 | 2,23 s |
| esta rama (1:1024) | 831 | 2,72 | 1,61 s |

(Una primera pasada con 1:1024 no cuenta: antes la consola copió a la flash el
motor nuevo y la introducción no llegó al mismo sitio.)

**Volumen 0 frente a volumen 4** (Monkey Island, 20 s de la introducción con
música, 30 s después de arrancar; `build/` de la sesión, muestreando por la sonda el
reloj de fotogramas del núcleo y el anillo de audio). El núcleo pide
`pcm_audio_set(volumen, 1)` siempre, también con el volumen a 0 (`play=0` solo al
salir y con el menú de pausa abierto), y el mezclador rellena según el hueco del
anillo, sin mirar el volumen:

| volumen | fotogramas/s | anillo lleno (media / mínimo, de 4.096) |
|---|---|---|
| 4 | 59,4 | 3.905 / 3.474 |
| 0 | 59,6 | 3.902 / 3.474 |

Igual: con el volumen a 0 el firmware sigue vaciando el anillo y el juego no se
frena (lo que sí pasaba en otros núcleos que pedían `play=0`).

## Recomendación

Pasarlo a `main`, con el búfer de 1 KB puesto por defecto (`SD_RDBUF`=1024):

- Hacer el paquete de un juego SCI pasa de 90 s a 56 s en la consola, y el
  paquete sale idéntico (consola, PC y gwemu).
- La memoria: como mucho 3 búferes de 1 KB (4 con Broken Sword II), y si no hay
  memoria se lee como antes.
- Lo pequeño sigue por stdio, las escrituras van en piezas de 4 KB (lo probado
  en DosAT), y los dos interruptores se pueden apagar con la sonda.

- Lo que se lee de la tarjeta al jugar también va más rápido: en Freddy Pharkas y
  en las voces de Day of the Tentacle, alrededor de un 30 % menos de tiempo leyendo.
- La copia a la flash apenas cambia (72 s frente a 74 s): manda la escritura de
  la flash.
- Con el volumen a 0 ScummVM no se frena.

**Partida con botones en la consola** (2026-12-19, 13:50–14:05; motores de esta
rama, búfer de 1 KB; botones por la entrada remota y capturas de la pantalla por la
sonda):

- Monkey Island: arranca, la introducción y el cambio de escena al muelle, Guybrush
  anda, se guarda en una ranura libre y se carga esa partida (vuelve a donde estaba).
  La partida de prueba se borró después; las del dueño no se tocaron.
- Freddy Pharkas: el logo, el título, cargar una partida del dueño (solo leerla) y
  andar por la escena. No se encontró a tiempo una salida a otra sala.
- Day of the Tentacle: la introducción con voces y subtítulos, el vestíbulo con
  sus verbos y su inventario, y Bernard anda y responde a los verbos.

Ningún fallo, cuelgue ni imagen rota. En gwemu arrancan también Monkey Island, Lure y
King's Quest V.
