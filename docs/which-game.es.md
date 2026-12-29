# Decirle a ScummVM qué juego es

[← ScummVM para Game & Watch](../README.es.md) · [English](which-game.md) | **Español**

ScummVM reconoce cada juego por una huella de sus ficheros y conoce miles de versiones. Con
una copia poco común (una edición rara, una versión hablada de aficionados…) tiene que
adivinar, y puede equivocarse. Se lo puedes indicar con líneas opcionales en el `.scummvm`,
debajo del nombre de la carpeta:

```
monkey_talkie
game=monkey
platform=pc
language=es
```

| Línea | Significado |
|---|---|
| `game=` | qué juego es, con el nombre corto de ScummVM (tabla abajo). Casi siempre basta con esta. |
| `platform=` | el ordenador para el que se hizo la versión: `pc`, `amiga`, `atari`, `fmtowns`, `segacd`… |
| `language=` | `es`, `en`, `fr`, `de`, `it`… |
| `extrapath=` | una subcarpeta (de la carpeta del juego, o una ruta absoluta) con más ficheros del juego, como las pistas de música de CD: `extrapath=cd_music_flac` para el Monkey Island Ultimate Talkie. |

Con `game=` solo se tiene en cuenta ese juego, igual que al añadirlo a mano en el lanzador de
ScummVM; `platform=` y `language=` descartan las versiones que no coinciden. Sin estas
líneas no cambia nada: ScummVM elige lo que encuentra en la carpeta.

| Juego | `game=` |
|---|---|
| Maniac Mansion | `maniac` |
| Zak McKracken and the Alien Mindbenders | `zak` |
| Indiana Jones y la Última Cruzada | `indy3` |
| Loom | `loom` |
| The Secret of Monkey Island | `monkey` |
| Monkey Island 2: LeChuck's Revenge | `monkey2` |
| Indiana Jones and the Fate of Atlantis | `atlantis` |
| Day of the Tentacle | `tentacle` |
| Sam & Max Hit the Road | `samnmax` |
| Full Throttle | `ft` |
| Beneath a Steel Sky | `sky` |
| Sołtys | `soltys` |
| Lure of the Temptress | `lure` |
| Broken Sword | `sword1` |
| Broken Sword II | `sword2` |

El nombre corto de cada juego está en la
[lista de compatibilidad](https://www.scummvm.org/compatibility/) de ScummVM, columna
"ScummVM ID", sin el motor delante (`scumm:ft` → `game=ft`). La lista incluye todos los
motores, pero este core solo ejecuta los juegos de [Juegos](games.es.md).

No arreglan una copia incompleta ni las versiones que este core deja fuera a propósito:
Macintosh (sus buffers están recortados para ahorrar memoria) y FM-Towns.
