# Detalles técnicos

[← ScummVM para Game & Watch](../README.es.md) · [English](technical.md) | **Español**

**Índice:** [Cómo está hecho](#cómo-está-hecho) · [Compilar](#compilar) · [Notas de trabajo](#notas-de-trabajo)

## Cómo está hecho

- `scummvm.bin` es un cargador de 9 KB (`src/stub.c`). ScummVM va en una imagen por motor,
  `/cores/scummvm/<motor>.svm`: un ScummVM entero con ese motor solo, así un juego no lleva
  el código de los demás en la flash ni sus tablas en la memoria, y un cambio en un motor
  cambia un solo fichero. El cargador elige la imagen por los ficheros del juego, la copia a
  la flash y la arranca.
- En cada imagen, lo esencial (acceso a la SD, el heap) va en la RAM; el resto de ScummVM
  (de 1,6 a 3 MB de código) se ejecuta directamente desde la flash externa (XIP), reubicado
  a la dirección donde quedó (`tools/xip_pack.py`, `src/stub.c`).
- Los ficheros del juego se leen desde la flash externa, sin copiarlos a RAM. Los de datos
  de los juegos SCUMM v4-v6 (cifrados con XOR 0x69 en el disco) se guardan descifrados, así
  el motor usa las habitaciones, disfraces y scripts donde están en vez de cargarlos en el
  heap — lo que permite que quepan Sam & Max y los demás juegos VGA grandes.
- Las voces y la música de CD comprimidas se decodifican con decodificadores pequeños de un
  solo fichero en vez de las librerías que usa ScummVM (`src/gw_codecs.h`): Ogg Vorbis con
  stb_vorbis (`.sog`, `trackN.ogg`), MP3 con minimp3 (`.so3`, `trackN.mp3`) y FLAC con
  dr_flac (`.sof`, `trackN.flac`). Las voces sin comprimir (`.sou`) funcionan como en ScummVM.
- El heap usa toda la RAM libre que deja el firmware (~900 KB en varias zonas, `src/heap.c`);
  los buffers de pantalla del motor SCUMM tienen una zona propia para que los cambios de
  habitación no la fragmenten.
- `patches/` contiene cambios a ScummVM que se aplican al compilar (`GW_SCUMM_SLIM`): buffers
  más pequeños, sin diálogos de la GUI (van al registro), partidas sin miniatura y escritas al
  momento para el menú de Retro-Go, recursos liberados cuando falta memoria y las huellas de
  algunas copias españolas que ScummVM no conocía.

## Compilar

```
git submodule update --init
make              # out/scummvm.bin (el cargador) y out/scummvm/<motor>.svm
                  # (arm-none-eabi-gcc en el PATH o GCC_PATH=...)
make dist         # out/scummvm-retro-go-sd.zip (se descomprime en la raíz de la SD) y out/versions.md
make mono         # out/mono/scummvm.bin: todos los motores en un solo .bin, como antes de la 0.1.0
make host         # versión de PC para pruebas: build/host/scummvm_host <carpeta del juego>
make host-gwheap  # lo mismo con el heap de la consola, para encontrar faltas de memoria
```

Las versiones se compilan con el Arm GNU Toolchain 15.2.Rel1 (`arm-gnu-toolchain-15.2.rel1`, el que
baja la CI): la compilación es reproducible, así que con él salen los mismos archivos byte a byte, con
los mismos ids de motor.

`tools/host/` tiene las herramientas de medición de memoria en el PC
([tools/host/README.md](../tools/host/README.md)).

## Notas de trabajo

Escritas mientras se hacía el core: el [estudio de viabilidad](estudio-viabilidad.md), las
[ideas para más adelante](pendiente.md), la
[lectura de la tarjeta en un comando](sd-un-comando.md) y la memoria de [CGE](cge-memory.md),
[Lure](lure-memory.md), [The Neverhood](neverhood-memory.md), [SCUMM v7](scumm7-memory.md) y
[Beneath a Steel Sky](sky-memory.md). El código de lectura de la SD, listo para otros cores:
[`contrib/sd_onecmd`](../contrib/sd_onecmd/README.md).
