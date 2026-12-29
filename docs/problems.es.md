# Cuando un juego no arranca

[← ScummVM para Game & Watch](../README.es.md) · [English](problems.md) | **Español**

Si un juego vuelve al menú de Retro-Go, el motivo sale en pantalla y queda escrito en
`/saves/scummvm/scummvm.log`.

- *Carpeta del juego vacía o no encontrada*: la carpeta que dice el fichero `.scummvm` no
  está en `/scummvm/`, o no tiene nada dentro.
- *Ningún juego conocido en esta carpeta*: ninguno de sus ficheros es de los que el core
  usa para reconocer un juego.
- *El motor de este juego no está en esta versión del core*: el juego se reconoce, pero no
  hay fichero de motor para él en `/cores/scummvm/` (el aviso dice cuál).
- *Esta versión del juego no está soportada*: el motor está, pero no conoce esa edición del
  juego.
- *Faltan ficheros del core o son de otra versión*: `/cores/scummvm.bin` y los ficheros de
  `/cores/scummvm/` no son de la misma versión. Cópialos todos otra vez.
- El cargador elige el motor por los ficheros del juego, con la tabla
  `/cores/scummvm/engines.txt`. Para elegirlo a mano, añade una línea `engine=sky` (o
  `scumm`, `cge`, `lure`, `sword1`, `gob`) al fichero `.scummvm` del juego.
- Qué ficheros hay en la tarjeta: el menú de PAUSE dentro de un juego tiene una línea
  *ScummVM* como `scumm D4B4D1CA L3` — el motor, el identificador de ese fichero de motor y
  la versión del cargador. Las primeras líneas del log dicen lo mismo. Cada versión publica
  sus identificadores.
