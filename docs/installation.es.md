# Instalación

[← ScummVM para Game & Watch](../README.es.md) · [English](installation.md) | **Español**

**Índice:** [Paso a paso](#paso-a-paso) ·
[La primera vez que se abre un juego](#la-primera-vez-que-se-abre-un-juego) ·
[La marca en la lista de juegos](#la-marca-en-la-lista-de-juegos) ·
[Pistas de audio de CD](#pistas-de-audio-de-cd)

## Paso a paso

1. Descomprime la versión en la raíz de la SD. Lleva el cargador, `/cores/scummvm.bin`, y
   un fichero por motor de juegos en `/cores/scummvm/` (`scumm.svm`, `sky.svm`, `cge.svm`,
   `lure.svm`, `sword1.svm`, `gob.svm`…), con `engines.txt`, la tabla que dice qué motor lleva
   cada juego: el cargador mira los ficheros del juego y arranca el motor que le toca. Todos tienen que ser de la misma versión. Al actualizar no hace falta borrar
   nada: los ficheros nuevos sustituyen a los viejos.
2. Copia los ficheros de cada juego, tal cual (`000.lfl`, `901.lfl`, `disk01.lec`…), en una
   carpeta propia dentro de `/scummvm/` — fuera de `/roms`, para que no salga en el menú.
3. Pon en `/roms/scummvm/` un fichero de texto `.scummvm` por juego. Su nombre es lo que
   muestra el menú; dentro, escribe el nombre de la carpeta del juego:

   ```
   /roms/scummvm/The Secret of Monkey Island.scummvm    (contiene: monkey)
   /scummvm/monkey/000.lfl
   /scummvm/monkey/901.lfl
   ...
   ```

   Si el fichero está vacío se usa la carpeta `/scummvm/<nombre del fichero>`. También vale
   una ruta completa (`/juegos/monkey`). Comprueba que el fichero no termine en `.txt`
   (activa ver las extensiones en Windows).

## La primera vez que se abre un juego

La primera vez que se abre un juego sus ficheros se copian a la flash externa (barras de
progreso); después arranca directamente. Los ficheros de más de 24 MB (las voces de las
versiones habladas) se leen de la SD.

Los juegos que una versión anterior de este core ya copió a la flash se copian una vez
más (sus ficheros de datos ahora se guardan descifrados, ver [Cómo está hecho](technical.es.md#cómo-está-hecho)).

## La marca en la lista de juegos

Un juego que está en la flash sale marcado en la lista de juegos de Retro-Go, como en
los demás sistemas (firmware 2.0.0-rc1 o posterior; con uno anterior los juegos van
igual y no se ve ninguna marca). La marca es el fichero `.scummvm` del juego, que el core copia
también a la flash (la lista solo busca el fichero que muestra). Se pone al arrancar el
juego: uno copiado antes de esta versión recibe su marca la primera vez que se abre.
Editar el fichero `.scummvm` puede quitar la marca hasta que el juego se vuelva a abrir
(la lista lo busca por nombre, fecha y tamaño del fichero; un cambio que no cambia el
tamaño, de `language=es` a `language=en`, puede conservarla). La marca ocupa un bloque
de borrado de la flash: 4 KB en la mayoría de los chips. En los
chips con bloques de 256 KB (Spansion) no se escribe, así que ahí los juegos no salen
marcados. Es una pista, no una garantía: tras una copia cancelada con B, o cuando
otros juegos han echado de la flash parte de este, un juego marcado puede arrancar con
una copia.

## Pistas de audio de CD

**Pistas de audio de CD** (`track1.mp3`, `track2.flac`…: la música, y en algunos juegos
las voces): funcionan FLAC, MP3 y Ogg Vorbis. **Lo mejor es FLAC con tabla de búsqueda.**
Para empezar una pista por la mitad, un MP3 hay que leerlo desde el principio hasta ese
punto, y en una pista larga el juego se para varios segundos (Loom CD: antes de cada
frase). Un FLAC con tabla de búsqueda salta directo. Ocupa varias veces más, lo que a la
SD le da igual. Desde un MP3, con ffmpeg y la herramienta `flac` (ffmpeg solo no escribe
la tabla de búsqueda): `ffmpeg -i track1.mp3 track1.wav` y luego
`flac --best -S 1s track1.wav`. Suena igual que el MP3.
