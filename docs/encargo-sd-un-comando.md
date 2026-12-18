# Encargo: medir y decidir «SD en un comando» en ScummVM

Para la conversación de Claude Code dedicada a esto. Repo `julenvitoria/scummvm-retro-go-sd`,
rama `sd-un-comando`. Lee primero `docs/sd-un-comando.md`, que explica el cambio, lo que se
probó y lo que falta. Este documento dice cómo compilar, con qué juegos probar, cómo probar
en gwemu y en la consola, y qué queda por hacer.

## Dónde está

- `src/sd_onecmd.c` y `src/sd_onecmd.h`: `plat_fread()` y `plat_fwrite()`
  (`src/platform_core.c`) pasan por `sd_fread()` / `sd_fwrite()`.
  - Una lectura de 1 KB o más va en UN comando de tarjeta, en vez de uno por KB.
  - Las escrituras van en piezas de 4 KB: 32 KB de golpe rompieron datos en la consola
    (lo vio DosAT).
- **Interruptor:** `sd_onecmd` (1 = un comando, 0 = stdio como antes). Se cambia en marcha
  con la sonda, o de serie con `make DIAG=-DSD_ONECMD=0`.
- **Contadores:** `sd_rd_stats` y `sd_wr_stats` (llamadas, cuántas fueron enteras, bytes,
  tiempo dentro en ciclos/256 e histograma de tamaños). Cada imagen de motor lleva los
  suyos: usa los símbolos de `build/arm/eng/<motor>/scummvm.elf` del motor que está
  corriendo.
- El mismo módulo está en `main` del File Manager. Allí está medido en la consola
  (8 MB): copiar pasa de 0,24 a 0,72 MB/s, leer de 1,70 a 2,98 MB/s, con datos idénticos
  byte a byte.

## Lo que ya se sabe (gwemu, 2026-12-18)

- **La copia del juego a la flash la hace el firmware**
  (`odroid_overlay_cache_file_in_flash_relocate_cancellable`), no `plat_fread()`: el truco
  no la acelera. Acelerarla sería cambiar el firmware, y **el firmware no se toca**.
- **King's Quest V** hace ~52.000 lecturas, todas de menos de 1 KB (~4 B de media): ahí el
  truco no actúa.
- **Donde sí puede ayudar:**
  - al hacer los paquetes (`cache_pack()` y `plat_blob()`, trozos de 16 KB: el
    «Preparando el juego» de la primera vez);
  - en los archivos que se quedan en la tarjeta (`GWCardFile::readAt()`,
    `GWPackedStream` en `src/gw_system.cpp`), como las voces de los juegos con habla.

## Antes de nada: compilar desde un clon limpio

Un clon nuevo «no enlazaba» (faltaban `Scumm::MortimerEngine`, `InsaneRebel1/2`,
`Gob::SaveLoad_v6/v7`) y Lure y King's Quest V se quedaban sin memoria. **No era el
commit del submódulo:** el repo fija `24e1cad`, el mismo con el que se hizo todo.

**La causa:** `patches/scummvm-slim.patch` no estaba aplicado.
- El Makefile lo aplicaba una sola vez y dejaba la marca `build/.svm_patched`.
- Si algo reiniciaba el submódulo (`git submodule update`, un checkout con
  `--recurse-submodules`), el parche desaparecía, la marca seguía y se compilaba ScummVM
  sin recortar.
- Ese parche es el que quita Rebel Assault y Mortimer, y el que aplica los recortes
  `GW_*_SLIM` de memoria: de ahí los dos síntomas.
- Reproducido aquí: con el submódulo reiniciado salen exactamente esos errores de enlace.

**Arreglado en esta rama:** el Makefile comprueba el parche en cada `make` y lo aplica si
falta. También para si `scummvm/` no está descargado o no está en el commit que fija el
repo.

Comprobado (2026-12-18): con esta rama, un clon limpio enlaza los 19 motores y el cargador.

Si en algún momento vuelve a pasar: `git -C scummvm checkout -- .` y `make` (el parche se
vuelve a aplicar solo).

## Cómo se compila

- **Compilador:** `arm-none-eabi-gcc` 15.2 (xPack 15.2.1-1.1). En el PATH, o con
  `GCC_PATH=/ruta/al/bin`.
- **Firmware:** el de sylverb, rama `external_cores`, con el ABI 2. El SDK copiado en
  `sdk/` es del commit `1b025902` (2026-11-06); mira `SDK_VERSION`.

```
git clone https://github.com/julenvitoria/scummvm-retro-go-sd
cd scummvm-retro-go-sd && git checkout sd-un-comando
git submodule update --init          # scummvm/ en 24e1cad (descarga superficial)
make -j$(nproc)                      # out/scummvm.bin (cargador) y out/scummvm/<motor>.svm
make dist                            # out/scummvm-retro-go-sd.zip para descomprimir en la SD
make DIAG=-DSD_ONECMD=0              # la misma versión con el truco apagado de serie
make host                            # versión de PC: build/host/scummvm_host <carpeta del juego>
make host-gwheap                     # la de PC con el heap de la consola (sin memoria = fallará ahí)
```

- Un motor solo: `make out/scummvm/scumm.svm` (o `lure.svm`, `sci.svm`…).
- Compilar todo, en dos núcleos, tarda bastante; para probar un juego basta su motor.
- Otras versiones de diagnóstico: `DIAG=-DSVM_DIAG_TRACE` (dónde se cuelga un juego) y
  `DIAG=-DSVM_DIAG_CLUT` (paleta).
- Herramientas de memoria en el PC: `tools/host/README.md`.
- La tabla de compatibilidad del `README.md` dice qué juegos están probados en la consola.

**En la SD:**
- `/cores/scummvm.bin`, `/cores/scummvm/*.svm` y `engines.txt`, todos de la misma compilación.
- Cada juego en `/scummvm/<id>/`.
- Un `/roms/scummvm/<Nombre>.scummvm` por juego, con el id dentro.

## Juegos para probar

Los archivos de los juegos son del dueño: no van nunca a ningún repo, ni enteros ni en trozos.

| Para qué | Juegos (motor) | Qué mirar |
|---|---|---|
| Que nada se ha roto | The Secret of Monkey Island (scumm), Lure of the Temptress (lure), King's Quest V (sci) | Llegan a jugar igual que con `main`. Lure y KQ5 son los que van más justos de memoria. |
| Hacer un paquete (`.gwpack`, trozos de 16 KB) | Full Throttle (scumm; su pack ~28 MB), Beneath a Steel Sky (sky; `sky.dsk.gwpack`), un SCI (`sci.gwpack`) | El «Preparando el juego» de la primera vez: se repite borrando el `.gwpack` del juego. |
| Cambio de sala en SCI | Freddy Pharkas (CD) (sci), o King's Quest V | Lecturas pequeñas: aquí se prueba el búfer mayor (abajo). |
| Voces leídas de la tarjeta | Day of the Tentacle o Sam & Max (talkie) (scumm); Broken Sword (sword1) | El `scummvm.log` dice `... is read from the SD card` para los archivos que se quedan en la tarjeta (más de 24 MB). |

## Pruebas en gwemu (nivel 2, sin tiempos)

Siempre antes que la consola: una herramienta nueva o un cambio nuevo no se estrena en el
hardware.

`tools/test/gwemu_sd_onecmd.py` hace lo siguiente:
1. monta una SD con el `sd_content` del firmware, el cargador, la imagen de UN motor y un
   juego;
2. lo deja preseleccionado en `/CONFIG` y arranca gwemu;
3. saca las líneas de ScummVM del log de retro-go y los contadores del motor;
4. con `--flash-check`, comprueba byte a byte los archivos que se copiaron a la flash.

```
python3 tools/test/gwemu_sd_onecmd.py --fw <build del firmware> --dosat <checkout de DosAT> \
    --game /ruta/a/lure --id lure --engine lure --flash-check
```

- Necesita una compilación del firmware (`qemu_bank1.bin`, `qemu_bank2.bin`, `extflash.bin`,
  `gw_retro_go.elf` y su `sd_content`).
- Necesita también un checkout de DosAT, por sus `scripts/common`.
- Necesita un gwemu actual (TIME en PC5; mira el `CLAUDE.md` de DosAT).
- Los temporales van a `build/gwemu-test/` y se borran al terminar.
- gwemu no simula tiempos: lo que vale son las llamadas, sus tamaños y que los datos lleguen
  intactos.
- Para comparar, se pasa dos veces: con la compilación normal y con `DIAG=-DSD_ONECMD=0`.

## Pruebas en la consola (nivel 3, lo único que da tiempos)

**La sonda es compartida entre conversaciones.**
- Antes de abrirla, `pgrep -a openocd` tiene que salir vacío.
- Si sale algo, **para y pregunta**: `OpenOCDBackend.open()` de gnwmanager mata cualquier
  openocd, también el de otra conversación.

**Preparación:**
1. Copiar `out/` a la SD como arriba.
2. Para arrancar un juego directamente, se puede preseleccionar en `/CONFIG`. **Guarda antes
   la `/CONFIG` del dueño y déjala como estaba al terminar.**

**Medir cada carga con `sd_onecmd` = 1 y = 0 en la misma compilación:**
1. Con la sonda, poner a cero `sd_rd_stats` / `sd_wr_stats`, o llamar a
   `sd_onecmd_stats_reset()`.
2. Hacer la carga.
3. Leer los contadores.
4. Pasar el tiempo a ms: `ms = cyc256 × 256 / (MHz de la CPU × 1000)`, a 280 MHz salvo
   overclock.

El tiempo total de la carga (cronómetro, o `HAL_GetTick` del log) dice qué parte es de la
tarjeta.

**Las tres medidas pendientes:**

| Carga | stdio (1 KB) | un comando | llamadas / tamaños |
|---|---|---|---|
| hacer un `.gwpack` (FT o BASS) | | | |
| cambio de sala en un SCI (Freddy Pharkas) | | | |
| escena con voces leídas de la tarjeta | | | |

**Y una prueba más:** si un búfer de lectura mayor ayuda a las lecturas pequeñas de SCI.
- La idea: `setvbuf` de 8–16 KB en los archivos del juego que se leen de la tarjeta
  (`GWCardFile`, que tiene 3 abiertos como mucho).
- El búfer lo pone el núcleo (memoria suya, no el heap de AHB del firmware), y hay que
  quitarlo antes de `fclose()`.
- En lecturas desordenadas puede empeorar: medir el cambio de sala con y sin.
- Ojo con la memoria: KQ5 va justo.

## Reglas

- Trabajar en la rama `sd-un-comando` (o ramas que salgan de ella). Nada a `main`, ni
  releases, ni nada publicado, sin el sí del dueño (julenvitoria).
- Commits como julenvitoria:
  - `git config user.name julenvitoria`
  - `git config user.email 36037023+julenvitoria@users.noreply.github.com`
  
  **Sin** líneas Co-Authored-By ni de sesión, ni Claude como autor o committer.
- El firmware no se toca.
- Los temporales van dentro del proyecto (`build/`), nunca en `/tmp`, y se borran al
  terminar.
- Ningún archivo de juego en el repo.
- Una sola sonda, y la `/CONFIG` del dueño como estaba (arriba).

## Qué devolver

- **En `docs/sd-un-comando.md`:**
  - la tabla de medidas rellena;
  - el resultado del búfer mayor;
  - si se recomienda pasarlo a `main`, y por qué.
- **Al dueño:** un resumen de pocas líneas con los números principales.
