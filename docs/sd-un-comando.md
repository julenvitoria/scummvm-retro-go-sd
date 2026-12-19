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
| `tools/test/gwemu_sd_onecmd.py` | la prueba de gwemu |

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

`sd_rdbuf` (en `src/sd_onecmd.h`, por defecto 0 = apagado) da a cada fichero
abierto de `GWCardFile` (`src/gw_system.cpp`, como mucho 3 a la vez; 4 con
Broken Sword II) un búfer de esa cantidad de bytes: una lectura más pequeña que
él se sirve de él o lo llena con UNA lectura desde donde se pide. Se cambia en
marcha con la sonda (`tools/test/sd_stats.py set sd_rdbuf=2048`), o al compilar
(`DIAG=-DSD_RDBUF=2048`). Si no hay memoria para él, se lee como antes.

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

En ninguno se llega a terminar el paquete, así que en gwemu no está comparado
byte a byte (en el PC sí, arriba). En gwemu pesan los bytes que pasan por la
tarjeta simulada, no las llamadas: no dice nada del tiempo en la consola.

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
de 4 KB (`SD_WR_PIECE`). En DosAT, un guardado escrito en piezas de 32 KB
rompió Doom al cargarlo en la consola (2026-12-18) y el mismo en 4 KB no; 4 KB
es el tamaño probado allí. Es el mismo módulo que el del File Manager.

## Medido en la consola

En ScummVM, nada todavía. Con el parche aplicado los juegos ya arrancan en
gwemu (arriba), así que se puede medir. El mismo módulo sí está
medido en la consola en el File Manager (2026-12-18, fichero de 8 MB): copiar
pasa de 0,24 a 0,72 MB/s, leer de 1,70 a 2,98 MB/s, y los datos salen
idénticos. Pendiente, con un ScummVM que arranque los juegos, cada medida con
`SD_ONECMD` = 1 y 0:

| Carga | stdio (1 KB) | un comando | llamadas / tamaños |
|---|---|---|---|
| copia de un `.gwpack` (`plat_blob`, 16 KB) | | | |
| cambio de sala en un juego SCI (Freddy Pharkas) | | | |
| escena con voces leídas de la tarjeta | | | |

## Recomendación

No pasarlo a `main` por ahora. Es inofensivo (lo pequeño sigue por stdio y el
interruptor lo apaga), pero lo que pedía el encargo no está aquí: la copia a la
flash la hace el firmware y las lecturas SCI son de menos de 1 KB. Antes de
seguir conviene medir en la consola: una copia de un paquete (`sci.gwpack`) con
y sin el truco, y probar un búfer de lectura mayor en los ficheros de un juego
SCI.
