# Installation

[← ScummVM for Game & Watch](../README.md) · **English** | [Español](installation.es.md)

**Contents:** [Step by step](#step-by-step) ·
[The first time a game is opened](#the-first-time-a-game-is-opened) ·
[The mark in the game list](#the-mark-in-the-game-list) ·
[CD audio tracks](#cd-audio-tracks)

## Step by step

1. Unzip the release at the root of the SD card. It holds the loader, `/cores/scummvm.bin`,
   and one file per game engine in `/cores/scummvm/` (`scumm.svm`, `sky.svm`, `cge.svm`,
   `lure.svm`, `sword1.svm`, `gob.svm`…), with `engines.txt`, the table that says which game is
   for which engine: the loader looks at the game's files and starts the engine it needs. All of them must come from the same release. Delete nothing by hand when updating:
   the new files replace the old ones.
2. Copy each game's files, as they are (`000.lfl`, `901.lfl`, `disk01.lec`…), to a folder of
   its own inside `/scummvm/` — outside `/roms`, so that it does not show in the menu.
3. Put one `.scummvm` text file per game in `/roms/scummvm/`. Its name is what the menu
   shows; inside it, write the name of the game's folder:

   ```
   /roms/scummvm/The Secret of Monkey Island.scummvm    (contains: monkey)
   /scummvm/monkey/000.lfl
   /scummvm/monkey/901.lfl
   ...
   ```

   If the file is empty, the folder `/scummvm/<file name>` is used. A full path also works
   (`/games/monkey`). Make sure the file does not end in `.txt` (show file extensions on
   Windows).

## The first time a game is opened

The first time a game is opened its files are copied to the external flash (progress
bars); after that it starts right away. Files over 24 MB (the speech of talkie versions)
are read from the SD card instead.

Games copied to the flash by an older version of this core are copied once more (their
data files are now stored decrypted, see [How it is made](technical.md#how-it-is-made)).

## The mark in the game list

A game that is in the flash is marked in Retro-Go's game list, as with the other systems
(firmware 2.0.0-rc1 or later; an older one runs the games the same and shows no marks).
The mark is the game's `.scummvm` file, which the core also copies to the flash (the list
only looks for the file it shows). It is put there when the game is started: a game
copied before this version gets its mark the first time it is opened. Editing the
`.scummvm` file can drop the mark until the game is opened again (the list finds it by
the file's name, date and size; an edit that keeps the size, `language=es` to
`language=en`, may keep it). The mark takes one erase
block of the flash: 4 KB on most chips. On chips with 256 KB blocks (Spansion) it is not
written, so games are not marked there. It is a hint, not a guarantee: after a copy
cancelled with B, or once other games have pushed part of this one out of the flash, a
marked game may still start with a copy.

## CD audio tracks

**CD audio tracks** (`track1.mp3`, `track2.flac`…: the music, and in some games the
speech): FLAC, MP3 and Ogg Vorbis all work. **FLAC with a seek table is the best choice.**
To start a track part-way through, an MP3 has to be read from its beginning up to that
point, which on a long track stops the game for seconds (Loom CD: before every line of
speech). A FLAC with a seek table jumps straight there. It is a few times larger, which
the SD card does not mind. From an MP3, with ffmpeg and the `flac` tool (ffmpeg alone
writes no seek table): `ffmpeg -i track1.mp3 track1.wav` then
`flac --best -S 1s track1.wav`. It sounds the same as the MP3.
