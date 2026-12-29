# Notes for each game

[← ScummVM for Game & Watch](../README.md) · **English** | [Español](game-notes.es.md)

**Contents:** [Full Throttle](#full-throttle) ·
[Beneath a Steel Sky](#beneath-a-steel-sky) ·
[Sołtys](#sołtys) ·
[Lure of the Temptress](#lure-of-the-temptress) ·
[Broken Sword: The Shadow of the Templars (PC CD)](#broken-sword-the-shadow-of-the-templars-pc-cd) ·
[Broken Sword II: The Smoking Mirror (PC CD)](#broken-sword-ii-the-smoking-mirror-pc-cd) ·
[Loom (CD talkie)](#loom-cd-talkie) ·
[Gobliiins and Ween: The Prophecy](#gobliiins-and-ween-the-prophecy) ·
[Cruise for a Corpse](#cruise-for-a-corpse) ·
[Operation Stealth](#operation-stealth) ·
[Flight of the Amazon Queen](#flight-of-the-amazon-queen) ·
[Drascula: The Vampire Strikes Back](#drascula-the-vampire-strikes-back) ·
[DreamWeb](#dreamweb) ·
[Teenagent](#teenagent) ·
[Inherit the Earth: Quest for the Orb](#inherit-the-earth-quest-for-the-orb) ·
[Touché: The Adventures of the Fifth Musketeer](#touché-the-adventures-of-the-fifth-musketeer) ·
[The Neverhood (Windows CD)](#the-neverhood-windows-cd) ·
[Sierra games (SCI)](#sierra-games-sci)

"The game's folder" below is the folder you made for that game inside `/scummvm/` on the SD
card (see [Installation](installation.md), step 2), for example `/scummvm/neverhood/`.

## Full Throttle

Copy the whole game as it is (`FT.LA0`, `FT.LA1`, `MONSTER.SOU` and the `DATA` and `VIDEO`
folders) into its folder. `FT.LA1` (152 MB) does not fit in the flash: the first time, the
core copies what it holds besides the sounds into `FT.LA1.gwpack` next to it (28 MB, so leave
that much free on the card) and puts that in the flash; a progress bar shows it, and it takes
a few minutes (if the bar seems stuck, it is still working). The sounds, voices and videos
are read from the SD card as they play. If the
game's files change, the pack is made again; it can be deleted at any time.

The Dig does not fit: its characters' graphics alone are 57 MB. It and The Curse of Monkey
Island are told "not in this version of the core" instead of being started.

## Beneath a Steel Sky

Copy `sky.dsk`, `sky.dnr` and `sky.cpt` into the game's folder (`sky.cpt` comes with ScummVM,
not with the game). The first time, the core unpacks everything but the speech into
`sky.dsk.gwpack` next to them (38 MB, so leave that much free on the card) and puts it in
the flash; a progress bar shows it, and it takes a few minutes. The speech is read from the
SD card. TIME opens the game's own control panel (save, load, volume, text speed).

## Sołtys

Copy `vol.cat` and `vol.dat` into the game's folder (the game is freeware: scummvm.org/games).
`vol.dat` is kept decrypted in the flash, and the sprites are drawn from there.

## Lure of the Temptress

Copy `DISK1.VGA` to `DISK4.VGA` into the game's folder. ScummVM's `lure.dat` (it comes with
ScummVM, not with the game) is in the release zip, in `/cores/scummvm`, and is copied into the
game's folder on the first launch. Everything goes to the flash.

## Broken Sword: The Shadow of the Templars (PC CD)

Installing it, step by step:

1. Copy the CD's `clusters`, `music`, `speech` and `smackshi` folders into the game's folder.
   ScummVM recognises the game by `smackshi/intro.smk`.
2. In its `.scummvm` file, add a line `language=` with your language (`language=es`,
   `language=fr`…), or the subtitles are in English.
3. *Optional, for the cutscenes.* A Smacker film cannot be played on the console (it needs
   over 1.5 MB to decode), so convert them on a PC, once. Without this the cutscenes are
   just skipped.
   - Install Python 3, **numpy** (`python -m pip install numpy`) and **ffmpeg** (Windows:
     `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
     ffmpeg`). Open a new terminal window afterwards, or they are not found yet.
   - In the folder with the `.smk` files, run `python3 smk2gwv.py FILM.SMK` (the script is
     [`tools/smk2gwv.py`](../tools/smk2gwv.py) in this repository; on Windows `python smk2gwv.py FILM.SMK`). It
     makes `FILM.gwv`, the same film at the panel's size with its sound. To convert them all
     at once in PowerShell: `Get-ChildItem *.smk | ForEach-Object { python smk2gwv.py $_.Name }`.
   - Copy the `.gwv` files into `smackshi` on the card, beside the `.smk`. All nineteen take
     about 72 MB.

Good to know:

- The game is 150 MB and does not fit in the flash whole: the flash holds the common part
  and the **zones** (Paris 1, Paris 2, Ireland, Syria…) you have been in lately, as many as
  fit. The first launch copies some 28 MB: it takes a while.
- When you travel to a zone that is not in the flash, the game **saves itself and goes back
  to the menu** with a notice (in the Retro-Go menu's language). Start it again: that zone
  is copied (progress bar) and you go on exactly where you were. That next start always
  goes on from there, whether you pick resume or new game; after it, the menus work as usual.
- The progress bar only shows when something has to be copied: loading a save from a zone
  already in the flash starts straight away. Loading one from a zone that was dropped to
  make room for another copies it again, once.
- To start over: *New game* in Retro-Go opens the game's panel when there are saves —
  *Start* begins the game from the beginning, *Restore* loads a save, *Quit* goes back to
  the menu. *Restart* in the in-game panel does the same.
- The game is drawn at half size, as the screen shows it, so nothing is lost.

## Broken Sword II: The Smoking Mirror (PC CD)

Installing it, step by step:

1. The game comes on two CDs. Copy the `clusters` folders of **both** into one `clusters`
   folder in the game's folder (the files they share are the same; `music1.clu`/`speech1.clu`
   come from the first CD and `music2.clu`/`speech2.clu` from the second), and the `sword2`
   folder of either. ScummVM recognises the game by `clusters/resource.tab`.
2. *Optional, for the cutscenes.* As with the first game, the Smacker films are converted on
   a PC, once (see step 3 of [Broken Sword](#broken-sword-the-shadow-of-the-templars-pc-cd) above for what to install and how to run
   `smk2gwv.py`). The films are in the `smacks` folders of both CDs: put the `.gwv` files in
   a `smacks` folder in the game's folder. All seventeen take about 106 MB. Without them
   the cutscenes are just skipped.

Good to know:

- It works like the first game: the flash holds the common part and the **zone** you are
  in (Paris, Marseilles, Quaramonte, the Caribbean, the jungle, the pyramid…), and when you
  travel to another one the game **saves itself and goes back to the menu** with a notice;
  start it again and that zone is copied, once, and you go on where you were.
- The bars at the start say what is being copied and that it happens only once
  (`1/3: Paris (first time)`). The first launch copies some 43 MB; the largest zone, the
  inside of the pyramid, 53 MB with the common part.
- **B** is the left mouse button (walk, use, talk) and **A** the right one (look).
- The names of the things under the pointer are shown from the start. The choices of the
  game's options panel are not kept from one start to the next.
- Saving from the game's panel with an empty name saves it under the date and time; GAME
  opens the on-screen keyboard to type one.
- The game is drawn at half size, as the screen shows it, and its texts as in the first game.

## Loom (CD talkie)

Copy the CD's files with its audio track as `track1.flac` (or `track1.mp3`) in the same
folder: the speech and the music are that one track.

Use `track1.flac` with a seek table, not the MP3: every line of speech is a jump into that
hour-long track, and with an MP3 the game stops for several seconds before each one (see
[CD audio tracks](installation.md#cd-audio-tracks)).

## Gobliiins and Ween: The Prophecy

These two have no Retro-Go save states. Gobliiins is saved with its level codes; Ween is
saved and loaded from its own menu, where the jokers are too.

## Cruise for a Corpse

Both buttons at once open the game's menu. *Save* there keeps **one** game, with no
questions, and *Load* brings it back; for more than one, use Retro-Go's save states. The
game asks for its copy protection (the wheel), which ScummVM does not skip.

## Operation Stealth

The same as Cruise for a Corpse: both buttons at once open the game's menu, where *Save game*
keeps **one** game and *Restore game* brings it back. *Backup Drive* does nothing here.

## Flight of the Amazon Queen

Copy `queen.1c` (the CD version, freeware: scummvm.org/games) or `queen.1` into the game's
folder. TIME opens the game's journal: touch a line, then *Save* (it is named "Save N", as
there is no keyboard) or *Restore*.

## Drascula: The Vampire Strikes Back

Copy the game's files (`Packet.001`, the other `packet` files and the CD music tracks) into
its folder; the game is freeware (scummvm.org/games). ScummVM's `drascula.dat` is in the
release zip and is copied into the game's folder on the first launch. The first launch also
unpacks the `packet` archives into a `gwx` folder next to them (63 MB, so leave that much free
on the card); a progress bar shows it, and it takes several minutes. A folder holding several
languages (the international release) starts in the console's language; `language=en` (or
`fr`, `de`, `it`) in the `.scummvm` file chooses another. TIME opens the game's save screen:
touch a line (an empty one is named "Partida N"), then *Save* or *Load*.

## DreamWeb

Copy the game's files as they are (`DREAMW*.*`, the speech folder and the music track) into
its folder. The small icon at the top right opens the game's options: the disk icon there
saves and loads (an empty slot is named "PARTIDA N"). The computer terminals in the game ask
for typed commands (`LIST`, `READ`…): GAME opens the on-screen keyboard.

## Teenagent

Copy the game's `.RES` files into its folder (the game is freeware: scummvm.org/games).
ScummVM's `teenagent.dat` is in the release zip and is copied into the game's folder on the
first launch. The game has no save menu of its own: save with Retro-Go's save states (not
while a scene or a conversation is playing).

## Inherit the Earth: Quest for the Orb

Copy the game's `.RSC` files (and `P2_A.iaf` / `P2_A.voc` if there is one) into its folder.
TIME opens the game's options: a new save is named with the date and time, which can be kept
or changed with the GAME keyboard. Animations, voices and sprites are read from the card as
they are used (the game wants more memory than the console has). With the Spanish fan
translation, the core shows its accents right and puts ScummVM's own texts (intro captions,
verbs, options, puzzle) in Spanish too; other versions are not affected.

## Touché: The Adventures of the Fifth Musketeer

The game is 640x400 and is kept at half
size, 320x200, the panel's own -- nothing it shows is lost, at a quarter of the memory. The
talk and the menu are drawn in letters half as big again, to be read at that size.

- Copy the CD's files as they are: `TOUCHE.DAT` may be in the game folder or, as on the CD,
  in its `DATABASE` folder; the `OBJ` and `V…` files go in the game folder.
- **Its CD music must be MP3**, `track02.mp3`…: the Ogg Vorbis decoder needs 95 KB that the
  biggest rooms do not leave. Convert `.ogg` tracks with e.g. `ffmpeg -i track02.ogg track02.mp3`.
  Without the tracks the game plays its own MIDI music.

## The Neverhood (Windows CD)

The game is 640x480 and is played at half size, 320x240, the panel's own. Most of it is
films (every walk from one place to another is one), and the console cannot decode them as
they come, so they are converted **once, on a PC**. Step by step:

1. **On your PC**, put the CD's `.BLB` files in a folder: `A.BLB`, `C.BLB`, `HD.BLB`,
   `I.BLB`, `M.BLB`, `S.BLB` and `T.BLB`. Nothing else from the CD is needed.
2. Install Python 3, **numpy** (`python -m pip install numpy`) and **ffmpeg** (Windows:
   `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
   ffmpeg`). Open a new terminal window afterwards, or they are not found yet.
3. Convert the films with [`tools/nhfilms.py`](../tools/nhfilms.py) from this repository, giving it that folder:
   `python3 nhfilms.py "/path/to/that/folder"` (on Windows `python nhfilms.py "C:\...\folder"`).
   It takes a few minutes and writes **`neverhood.gwf`** (about 600 MB) into the same folder.
4. **On the SD card**, make the game's folder (for example `/scummvm/neverhood/`) and copy
   into it the seven `.BLB` files and `neverhood.gwf`.
5. Make `/roms/scummvm/The Neverhood.scummvm`, a text file containing just `neverhood` (the
   folder's name), as for any other game.
6. Start it. The first launch unpacks the game's pictures and sounds into **`neverhood.gwp`**
   (about 130 MB, so leave that much free) in the game's folder, with a progress bar. It
   takes a while, and happens only once. ScummVM's `neverhood.dat` (in the release zip, in
   `/cores/scummvm/`) is copied into the game's folder on its own.

Without `neverhood.gwf` the game stops at the first film and says so.

Good to know:

- Saves work from the game's own menu and with Retro-Go's save states. There is no keyboard
  to name a new save: touch *Save* without touching a line and it is called "Save 1",
  "Save 2"…; touch a line first to save over it.
- Opening the game's menu lets go of the room, which is made again on the way back: Klaymen
  is then where the room is entered, as after loading a saved game.
- Do not delete `neverhood.gwp` (if deleted it is just made again, which takes a while).
- The texts on walls (the Hall of Records) are hard to read at half size.

## Sierra games (SCI)

King's Quest V and VI, Space Quest IV, Leisure Suit Larry 5, Freddy
Pharkas…

- Copy the game's files as they are (`RESOURCE.MAP`, `RESOURCE.000`…, and on CD versions
  `RESOURCE.AUD` / `RESOURCE.SFX`). For a fan translation, copy its files into the same
  folder, replacing the game's.
- **Only that version's files.** Patch files left over from another version or translation
  (`.v56`, `.p56`, `.scr`, `.msg`…) are loaded over the game's and break it: a garbled screen
  and "Access violation" when entering some room.
- The first launch shows "Preparing the game (only once)": it writes `sci.gwpack` into the
  game's folder (about a minute for King's Quest V), then copies it to the flash. **Do not delete `sci.gwpack`**: the copy in the
  flash is checked against it every time (and made again if something overwrote it). If it is
  deleted it is just made again, which takes a while.
- The game's files are read from the card; voices and music on CD versions are streamed.
- King's Quest VI is played in its low-resolution mode.
- Saves work both from the game's own menu and with Retro-Go's save states.
