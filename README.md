# ScummVM for Game & Watch (Retro-Go SD)

**English** | [Español](README.es.md)

A [ScummVM](https://github.com/scummvm/scummvm) core for the Nintendo Game & Watch: classic
point-and-click adventures, with saves, voices and subtitles.

**Contents:** [What you need](#what-you-need) · [How to use it](#how-to-use-it) ·
[Controls](#controls) · [Compatibility](#compatibility) · [Guides](#guides) ·
[Current version](#current-version) · [License](#license)

## What you need

- A Game & Watch running sylverb's Retro-Go SD firmware, version 2.0.0-rc1 or later (or its
  `external_cores` branch). Version 1.4.1 and earlier cannot load cores from `/cores/`.
- Your own games. None are included, nor will they be.

## How to use it

1. **The core:** unzip the
   [latest release](https://github.com/julenvitoria/scummvm-retro-go-sd/releases/latest) at the
   root of the SD card. To update, do the same: delete nothing by hand.
2. **The game's files:** copy them, as they are, to a folder of their own inside `/scummvm/`.
3. **Its entry in the menu:** put a text file ending in `.scummvm` in `/roms/scummvm/`. Its name
   is what the menu shows; inside it, write the name of the game's folder:

   ```
   /roms/scummvm/The Secret of Monkey Island.scummvm    (contains: monkey)
   /scummvm/monkey/000.lfl
   /scummvm/monkey/901.lfl
   ...
   ```

The first time a game is opened its files are copied to the external flash, with a progress bar;
after that it starts right away.

**Some games need something more**, such as converting their films on a PC: look for yours in
[Notes for each game](docs/game-notes.md). Every step in detail, and the CD audio tracks:
[Installation](docs/installation.md).

## Controls

| Button | Action |
|---|---|
| D-pad | move the pointer |
| B / A | left click / right click |
| GAME | on-screen keyboard |
| TIME | the game's own menu (save, load, quit) |
| START / SELECT (Zelda) | skip the cutscene / skip the line of dialogue |
| PAUSE/SET | Retro-Go menu (save, load, options) |

On a Mario unit, which has no START or SELECT, those two are typed on the keyboard:
[Controls](docs/controls.md).

## Compatibility

All of these are tested on the console:

- **LucasArts:** Maniac Mansion, Zak McKracken, Indiana Jones and the Last Crusade, Loom, The
  Secret of Monkey Island, Monkey Island 2, Indiana Jones and the Fate of Atlantis, Day of the
  Tentacle, Sam & Max Hit the Road and Full Throttle; also the fan game Yonkey Island.
- **Sierra:** King's Quest V and VI, Space Quest IV, Leisure Suit Larry 5 and Freddy Pharkas.
- **Revolution:** Lure of the Temptress, Beneath a Steel Sky, Broken Sword and Broken Sword II.
- **Others:** Cruise for a Corpse, Drascula, DreamWeb, Flight of the Amazon Queen, Gobliiins,
  Inherit the Earth, The Legend of Kyrandia, The Neverhood, Operation Stealth, Simon the Sorcerer
  I and II, Sołtys, Teenagent, Touché and Ween.

**Not supported:** The Dig, The Curse of Monkey Island, and the Macintosh and FM-Towns versions.

The full table, with the versions tried and what to know about each one: [Games](docs/games.md).

## Guides

| Page | What is in it |
|---|---|
| [Installation](docs/installation.md) | Step by step, the first launch, the mark in the list, CD audio tracks |
| [Games](docs/games.md) | The compatibility table, game by game |
| [Notes for each game](docs/game-notes.md) | Which files to copy, what to convert, how each game saves |
| [Controls](docs/controls.md) | Every button, the on-screen keyboard, the subtitles |
| [Saved games](docs/saves.md) | Retro-Go's saves and the game's own |
| [When a game does not start](docs/problems.md) | What each notice means and what to do |
| [Telling ScummVM which game it is](docs/which-game.md) | For unusual copies: `game=`, `language=`, `platform=` |
| [Versions of the files](docs/versions.md) | The id of each engine file, to know what is on your card |
| [Technical details](docs/technical.md) | How it is made and how to build it |

## Current version

**v1.0.6.** What changed is in its
[release notes](https://github.com/julenvitoria/scummvm-retro-go-sd/releases/tag/v1.0.6), and the
id of each file in [Versions of the files](docs/versions.md).

## License

This project is free software under the **GNU General Public License, version 3 or (at your
option) any later version** ([COPYING](COPYING)), the license of ScummVM, which it is built on.
It comes with no warranty.

Some parts have their own license:

| Part | License |
|---|---|
| `contrib/sd_onecmd/` | MIT ([LICENSE](contrib/sd_onecmd/LICENSE)) |
| `sdk/`: the glue between a core and the firmware, by Sylverb and the Retro-Go SD contributors | MIT ([sdk/LICENSE](sdk/LICENSE)), since [this commit](https://github.com/sylverb/game-and-watch-retro-go-sd/commit/a6abb9e05ae850144e967cc9183a568840664cc1) |
| `sdk/include/Core/`: 23 other headers of the [Retro-Go SD firmware](https://github.com/sylverb/game-and-watch-retro-go-sd) | GPLv2, the firmware's |
| `sdk/include/`: STM32 HAL, CMSIS, FatFs and the rest | their own ([sdk/LICENSE](sdk/LICENSE)) |
| `src/third_party/` | minimp3: CC0; dr_flac and stb_vorbis: public domain or MIT; TLSF: BSD |

The games are not included and belong to their owners.
