# ScummVM para Game & Watch (Retro-Go SD)

[English](README.md) | **Español**

Core de [ScummVM](https://github.com/scummvm/scummvm) para la Nintendo Game & Watch: aventuras
gráficas clásicas, con partidas guardadas, voces y subtítulos.

**Índice:** [Qué necesitas](#qué-necesitas) · [Cómo se usa](#cómo-se-usa) ·
[Controles](#controles) · [Compatibilidad](#compatibilidad) · [Guías](#guías) ·
[Versión actual](#versión-actual) · [Licencia](#licencia)

## Qué necesitas

- Una Game & Watch con el firmware Retro-Go SD de sylverb, versión 2.0.0-rc1 o posterior (o su
  rama `external_cores`). La 1.4.1 y anteriores no pueden cargar cores desde `/cores/`.
- Tus propios juegos. No se incluye ninguno ni se incluirá.

## Cómo se usa

1. **El core:** descomprime la
   [última versión](https://github.com/julenvitoria/scummvm-retro-go-sd/releases/latest) en la
   raíz de la SD. Para actualizar, haz lo mismo: no hace falta borrar nada.
2. **Los ficheros del juego:** cópialos, tal cual, en una carpeta propia dentro de `/scummvm/`.
3. **Su entrada en el menú:** pon en `/roms/scummvm/` un fichero de texto terminado en
   `.scummvm`. Su nombre es lo que muestra el menú; dentro, escribe el nombre de la carpeta del
   juego:

   ```
   /roms/scummvm/The Secret of Monkey Island.scummvm    (contiene: monkey)
   /scummvm/monkey/000.lfl
   /scummvm/monkey/901.lfl
   ...
   ```

La primera vez que se abre un juego sus ficheros se copian a la flash externa, con una barra de
progreso; después arranca directamente.

**Algunos juegos necesitan algo más**, como convertir sus vídeos en un PC: busca el tuyo en
[Notas de cada juego](docs/game-notes.es.md). Todos los pasos con detalle, y las pistas de audio
de CD: [Instalación](docs/installation.es.md).

## Controles

| Botón | Acción |
|---|---|
| Cruceta | mover el puntero |
| B / A | clic izquierdo / clic derecho |
| GAME | teclado en pantalla |
| TIME | menú propio del juego (salvar, cargar, salir) |
| START / SELECT (Zelda) | saltar la escena / saltar la frase |
| PAUSE/SET | menú de Retro-Go (guardar, cargar, opciones) |

En una Mario, que no tiene START ni SELECT, esas dos se escriben con el teclado:
[Controles](docs/controls.es.md).

## Compatibilidad

Todos estos están probados en la consola:

- **LucasArts:** Maniac Mansion, Zak McKracken, Indiana Jones y la Última Cruzada, Loom, The
  Secret of Monkey Island, Monkey Island 2, Indiana Jones and the Fate of Atlantis, Day of the
  Tentacle, Sam & Max Hit the Road y Full Throttle; también el juego de fans Yonkey Island.
- **Sierra:** King's Quest V y VI, Space Quest IV, Leisure Suit Larry 5 y Freddy Pharkas.
- **Revolution:** Lure of the Temptress, Beneath a Steel Sky, Broken Sword y Broken Sword II.
- **Otros:** Cruise for a Corpse, Drascula, DreamWeb, Flight of the Amazon Queen, Gobliiins,
  Inherit the Earth, The Legend of Kyrandia, The Neverhood, Operation Stealth, Simon the Sorcerer
  I y II, Sołtys, Teenagent, Touché y Ween.

**No soportados:** The Dig, The Curse of Monkey Island y las versiones de Macintosh y FM-Towns.

La tabla entera, con las versiones probadas y lo que conviene saber de cada uno:
[Juegos](docs/games.es.md).

## Guías

| Página | Qué hay en ella |
|---|---|
| [Instalación](docs/installation.es.md) | Paso a paso, el primer arranque, la marca en la lista, las pistas de audio de CD |
| [Juegos](docs/games.es.md) | La tabla de compatibilidad, juego por juego |
| [Notas de cada juego](docs/game-notes.es.md) | Qué ficheros copiar, qué convertir, cómo guarda cada juego |
| [Controles](docs/controls.es.md) | Todos los botones, el teclado en pantalla, los subtítulos |
| [Partidas guardadas](docs/saves.es.md) | Las de Retro-Go y las del propio juego |
| [Cuando un juego no arranca](docs/problems.es.md) | Qué significa cada aviso y qué hacer |
| [Decirle a ScummVM qué juego es](docs/which-game.es.md) | Para copias poco comunes: `game=`, `language=`, `platform=` |
| [Versiones de los ficheros](docs/versions.es.md) | El identificador de cada motor, para saber qué hay en tu tarjeta |
| [Detalles técnicos](docs/technical.es.md) | Cómo está hecho y cómo se compila |

## Versión actual

**v1.0.6.** Lo que cambia está en sus
[notas](https://github.com/julenvitoria/scummvm-retro-go-sd/releases/tag/v1.0.6), y el
identificador de cada fichero en [Versiones de los ficheros](docs/versions.es.md).

## Licencia

Este proyecto es software libre con la **Licencia Pública General de GNU, versión 3 o (a tu
elección) cualquier versión posterior** ([COPYING](COPYING)), la misma de ScummVM, en el que se
basa. No tiene ninguna garantía.

Algunas partes tienen su propia licencia:

| Parte | Licencia |
|---|---|
| `contrib/sd_onecmd/` | MIT ([LICENSE](contrib/sd_onecmd/LICENSE)) |
| `sdk/`: el código que une un núcleo con el firmware, de Sylverb y los colaboradores de Retro-Go SD | MIT ([sdk/LICENSE](sdk/LICENSE)), desde [este cambio](https://github.com/sylverb/game-and-watch-retro-go-sd/commit/a6abb9e05ae850144e967cc9183a568840664cc1) |
| `sdk/include/Core/`: otras 23 cabeceras del [firmware Retro-Go SD](https://github.com/sylverb/game-and-watch-retro-go-sd) | GPLv2, la del firmware |
| `sdk/include/`: HAL de STM32, CMSIS, FatFs y el resto | la suya ([sdk/LICENSE](sdk/LICENSE)) |
| `src/third_party/` | minimp3: CC0; dr_flac y stb_vorbis: dominio público o MIT; TLSF: BSD |

Los juegos no están incluidos y son de sus dueños.
