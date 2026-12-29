# When a game does not start

[← ScummVM for Game & Watch](../README.md) · **English** | [Español](problems.es.md)

If a game goes back to the Retro-Go menu, the reason is shown on screen and written to
`/saves/scummvm/scummvm.log`.

- *Game folder not found or empty*: the folder named in the `.scummvm` file is not in
  `/scummvm/`, or has nothing in it.
- *No known game in this folder*: none of its files is one the core knows a game by.
- *This game's engine is not in this version of the core*: the game is recognised, but
  there is no engine file for it in `/cores/scummvm/` (the notice names it).
- *This version of the game is not supported*: the engine is there, but it does not know
  this edition of the game.
- *Core files missing or from another release*: `/cores/scummvm.bin` and the files in
  `/cores/scummvm/` are not from the same release. Copy them all again.
- The loader picks the engine from the game's files, with the table
  `/cores/scummvm/engines.txt`. To choose it yourself, add a line `engine=sky` (or `scumm`,
  `cge`, `lure`, `sword1`, `gob`) to the game's `.scummvm` file.
- Which files are on the card: the PAUSE menu inside a game has a *ScummVM* line such as
  `scumm D4B4D1CA L3` — the engine, the id of that engine file and the loader's version.
  The log's first lines say the same. Each release lists its ids.
