# Telling ScummVM which game it is

[← ScummVM for Game & Watch](../README.md) · **English** | [Español](which-game.es.md)

ScummVM recognises a game by a fingerprint of its files, and knows thousands of versions.
With an unusual copy (a rare release, a fan-made talkie…) it has to guess, and may guess
wrong. You can tell it, with optional lines in the `.scummvm` file, below the folder name:

```
monkey_talkie
game=monkey
platform=pc
language=es
```

| Line | Meaning |
|---|---|
| `game=` | which game it is, by ScummVM's short name (table below). Usually all that is needed. |
| `platform=` | the computer the version was made for: `pc`, `amiga`, `atari`, `fmtowns`, `segacd`… |
| `language=` | `en`, `es`, `fr`, `de`, `it`… |
| `extrapath=` | a subfolder (of the game's folder, or an absolute path) with more of the game's files, such as CD music tracks: `extrapath=cd_music_flac` for the Monkey Island Ultimate Talkie. |

With `game=`, only that game is considered, the way you would add it by hand in ScummVM's
own launcher; `platform=` and `language=` rule out the versions that do not match. Without
these lines nothing changes: ScummVM picks what it finds in the folder.

| Game | `game=` |
|---|---|
| Maniac Mansion | `maniac` |
| Zak McKracken and the Alien Mindbenders | `zak` |
| Indiana Jones and the Last Crusade | `indy3` |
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

Every game's short name is in ScummVM's
[compatibility list](https://www.scummvm.org/compatibility/), column "ScummVM ID", without
the engine in front (`scumm:ft` → `game=ft`). The list covers every engine, but
this core runs only the games in [Games](games.md).

They do not fix an incomplete copy, nor the versions this core leaves out on purpose:
Macintosh (its buffers are cut to save memory) and FM-Towns.
