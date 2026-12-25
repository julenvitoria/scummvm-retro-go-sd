# ScummVM for Game & Watch (Retro-Go SD)

**English** | [Español](README.es.md)

A [ScummVM](https://github.com/scummvm/scummvm) core for the Nintendo Game & Watch running
sylverb's Retro-Go SD firmware, version 2.0.0-rc1 or later (or its `external_cores` branch).
Version 1.4.1 and earlier cannot load cores from `/cores/`.

No games are included, nor will they be: bring your own.

## Current version: v1.0.6

| File | Engine | Version / id |
|---|---|---|
| `/cores/scummvm.bin` | loader | `L4` |
| `/cores/scummvm/agos.svm` | agos | `AED26947` |
| `/cores/scummvm/cge.svm` | cge | `E7F1A8EC` |
| `/cores/scummvm/cine.svm` | cine | `9EAB2CE7` |
| `/cores/scummvm/cruise.svm` | cruise | `A13A5D37` |
| `/cores/scummvm/drascula.svm` | drascula | `2A8B201F` |
| `/cores/scummvm/dreamweb.svm` | dreamweb | `22E9A614` |
| `/cores/scummvm/gob.svm` | gob | `E9EA2903` |
| `/cores/scummvm/kyra.svm` | kyra | `FA17413F` |
| `/cores/scummvm/lure.svm` | lure | `1B2303DC` |
| `/cores/scummvm/neverhood.svm` | neverhood | `7868001E` |
| `/cores/scummvm/queen.svm` | queen | `87C93D0E` |
| `/cores/scummvm/saga.svm` | saga | `4F6C31E1` |
| `/cores/scummvm/sci.svm` | sci | `EC608883` |
| `/cores/scummvm/scumm.svm` | scumm | `1A194137` |
| `/cores/scummvm/sky.svm` | sky | `ED8F2986` |
| `/cores/scummvm/sword1.svm` | sword1 | `624C8EC4` |
| `/cores/scummvm/sword2.svm` | sword2 | `5D5C5C15` |
| `/cores/scummvm/teenagent.svm` | teenagent | `AECB47FD` |
| `/cores/scummvm/touche.svm` | touche | `B461B965` |
| `/cores/scummvm/drascula.dat` | ScummVM data | `-` |
| `/cores/scummvm/kyra.dat` | ScummVM data | `-` |
| `/cores/scummvm/lure.dat` | ScummVM data | `-` |
| `/cores/scummvm/neverhood.dat` | ScummVM data | `-` |
| `/cores/scummvm/teenagent.dat` | ScummVM data | `-` |

The PAUSE menu inside a game shows these on its *ScummVM* line, for example
`scumm D4B4D1CA L3`: engine, id of the engine file, loader version. The id changes only when
the file changes, so an update replaces just the files whose id is new. Every release lists
its own in its notes.

## Compatibility

✅ tested on the console · 🟡 should work, not tested on the console yet · ❌ not supported

| Game | Engine | Status | Notes |
|---|---|:-:|---|
| Maniac Mansion (PC) | SCUMM | ✅ | |
| Maniac Mansion (NES) | SCUMM | ✅ | |
| Zak McKracken and the Alien Mindbenders | SCUMM | ✅ | |
| Indiana Jones and the Last Crusade | SCUMM | ✅ | |
| Loom | SCUMM | ✅ | |
| The Secret of Monkey Island (EGA, VGA, talkie) | SCUMM | ✅ | |
| Monkey Island 2: LeChuck's Revenge | SCUMM | ✅ | |
| Yonkey Island ([charnego.krusher.net](https://charnego.krusher.net)) | SCUMM | ✅ | Spanish fan parody of Monkey Island (CD); add `game=monkey` to its `.scummvm` |
| Indiana Jones and the Fate of Atlantis | SCUMM | ✅ | |
| Day of the Tentacle | SCUMM | ✅ | |
| Sam & Max Hit the Road | SCUMM | ✅ | |
| Full Throttle | SCUMM | ✅ | first launch prepares the game (a few minutes) |
| Beneath a Steel Sky | Sky | ✅ | first launch prepares the game (a few minutes) |
| Sołtys | CGE | ✅ | |
| Lure of the Temptress | Lure | ✅ | |
| Broken Sword: The Shadow of the Templars | Sword1 | ✅ | cutscenes once converted; see the notes |
| Broken Sword II: The Smoking Mirror | Sword2 | ✅ | cutscenes once converted; see the notes |
| Gobliiins | Gob | ✅ | no saving: the game uses level codes |
| Ween: The Prophecy | Gob | ✅ | saves from its own menu, not from Retro-Go's |
| Cruise for a Corpse | Cruise | ✅ | its menu keeps one game; more with Retro-Go's save states |
| Operation Stealth | Cine | ✅ | its menu keeps one game; more with Retro-Go's save states |
| Flight of the Amazon Queen | Queen | ✅ | |
| Drascula: The Vampire Strikes Back | Drascula | ✅ | first launch unpacks the game (a few minutes) |
| DreamWeb | DreamWeb | ✅ | its computer terminals need typing: GAME opens the keyboard |
| Teenagent | Teenagent | ✅ | saves with Retro-Go's save states |
| Inherit the Earth: Quest for the Orb | SAGA | ✅ | also the Spanish fan translation |
| Simon the Sorcerer | AGOS | ✅ | |
| Simon the Sorcerer II | AGOS | ✅ | |
| The Legend of Kyrandia | Kyra | ✅ | |
| King's Quest V | SCI | ✅ | first launch prepares the game (a few minutes); see the notes |
| King's Quest VI (CD) | SCI | ✅ | the same; also the Spanish fan translation |
| Space Quest IV (CD) | SCI | ✅ | the same; also the Spanish fan translation |
| Leisure Suit Larry 5 | SCI | ✅ | the same |
| Freddy Pharkas: Frontier Pharmacist (CD) | SCI | ✅ | the same |
| Touché: The Adventures of the Fifth Musketeer (CD) | Touché | ✅ | half resolution; its CD music as MP3; see the notes |
| The Neverhood | Neverhood | ✅ | half resolution; its films converted once on a PC; see the notes |
| The Dig | SCUMM | ❌ | too big for the flash |
| The Curse of Monkey Island | SCUMM | ❌ | too big for the memory |
| Macintosh versions | — | ❌ | |
| FM-Towns versions | — | ❌ | |

Open a section:

<details>
<summary><b>Installation</b></summary>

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
4. The first time a game is opened its files are copied to the external flash (progress
   bars); after that it starts right away. Files over 24 MB (the speech of talkie versions)
   are read from the SD card instead.

   Games copied to the flash by an older version of this core are copied once more (their
   data files are now stored decrypted, see "How it is made").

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
5. **CD audio tracks** (`track1.mp3`, `track2.flac`…: the music, and in some games the
   speech): FLAC, MP3 and Ogg Vorbis all work. **FLAC with a seek table is the best choice.**
   To start a track part-way through, an MP3 has to be read from its beginning up to that
   point, which on a long track stops the game for seconds (Loom CD: before every line of
   speech). A FLAC with a seek table jumps straight there. It is a few times larger, which
   the SD card does not mind. From an MP3, with ffmpeg and the `flac` tool (ffmpeg alone
   writes no seek table): `ffmpeg -i track1.mp3 track1.wav` then
   `flac --best -S 1s track1.wav`. It sounds the same as the MP3.

</details>

<details>
<summary><b>Notes for each game</b></summary>

"The game's folder" below is the folder you made for that game inside `/scummvm/` on the SD
card (see *Installation*, step 2), for example `/scummvm/neverhood/`.

**Full Throttle**

Copy the whole game as it is (`FT.LA0`, `FT.LA1`, `MONSTER.SOU` and the `DATA` and `VIDEO`
folders) into its folder. `FT.LA1` (152 MB) does not fit in the flash: the first time, the
core copies what it holds besides the sounds into `FT.LA1.gwpack` next to it (28 MB, so leave
that much free on the card) and puts that in the flash; a progress bar shows it, and it takes
a few minutes (if the bar seems stuck, it is still working). The sounds, voices and videos
are read from the SD card as they play. If the
game's files change, the pack is made again; it can be deleted at any time.

The Dig does not fit: its characters' graphics alone are 57 MB. It and The Curse of Monkey
Island are told "not in this version of the core" instead of being started.

**Beneath a Steel Sky**

Copy `sky.dsk`, `sky.dnr` and `sky.cpt` into the game's folder (`sky.cpt` comes with ScummVM,
not with the game). The first time, the core unpacks everything but the speech into
`sky.dsk.gwpack` next to them (38 MB, so leave that much free on the card) and puts it in
the flash; a progress bar shows it, and it takes a few minutes. The speech is read from the
SD card. TIME opens the game's own control panel (save, load, volume, text speed).

**Sołtys**

Copy `vol.cat` and `vol.dat` into the game's folder (the game is freeware: scummvm.org/games).
`vol.dat` is kept decrypted in the flash, and the sprites are drawn from there.

**Lure of the Temptress**

Copy `DISK1.VGA` to `DISK4.VGA` into the game's folder. ScummVM's `lure.dat` (it comes with
ScummVM, not with the game) is in the release zip, in `/cores/scummvm`, and is copied into the
game's folder on the first launch. Everything goes to the flash.

**Broken Sword: The Shadow of the Templars** (PC CD)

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
     `tools/smk2gwv.py` in this repository; on Windows `python smk2gwv.py FILM.SMK`). It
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

**Broken Sword II: The Smoking Mirror** (PC CD)

Installing it, step by step:

1. The game comes on two CDs. Copy the `clusters` folders of **both** into one `clusters`
   folder in the game's folder (the files they share are the same; `music1.clu`/`speech1.clu`
   come from the first CD and `music2.clu`/`speech2.clu` from the second), and the `sword2`
   folder of either. ScummVM recognises the game by `clusters/resource.tab`.
2. *Optional, for the cutscenes.* As with the first game, the Smacker films are converted on
   a PC, once (see step 3 of Broken Sword above for what to install and how to run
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

**Loom** (CD talkie)

Copy the CD's files with its audio track as `track1.flac` (or `track1.mp3`) in the same
folder: the speech and the music are that one track.

Use `track1.flac` with a seek table, not the MP3: every line of speech is a jump into that
hour-long track, and with an MP3 the game stops for several seconds before each one (see
"Installation", CD audio tracks).

**Gobliiins and Ween: The Prophecy**

These two have no Retro-Go save states. Gobliiins is saved with its level codes; Ween is
saved and loaded from its own menu, where the jokers are too.

**Cruise for a Corpse**

Both buttons at once open the game's menu. *Save* there keeps **one** game, with no
questions, and *Load* brings it back; for more than one, use Retro-Go's save states. The
game asks for its copy protection (the wheel), which ScummVM does not skip.

**Operation Stealth**

The same as Cruise for a Corpse: both buttons at once open the game's menu, where *Save game*
keeps **one** game and *Restore game* brings it back. *Backup Drive* does nothing here.

**Flight of the Amazon Queen**

Copy `queen.1c` (the CD version, freeware: scummvm.org/games) or `queen.1` into the game's
folder. TIME opens the game's journal: touch a line, then *Save* (it is named "Save N", as
there is no keyboard) or *Restore*.

**Drascula: The Vampire Strikes Back**

Copy the game's files (`Packet.001`, the other `packet` files and the CD music tracks) into
its folder; the game is freeware (scummvm.org/games). ScummVM's `drascula.dat` is in the
release zip and is copied into the game's folder on the first launch. The first launch also
unpacks the `packet` archives into a `gwx` folder next to them (63 MB, so leave that much free
on the card); a progress bar shows it, and it takes several minutes. A folder holding several
languages (the international release) starts in the console's language; `language=en` (or
`fr`, `de`, `it`) in the `.scummvm` file chooses another. TIME opens the game's save screen:
touch a line (an empty one is named "Partida N"), then *Save* or *Load*.

**DreamWeb**

Copy the game's files as they are (`DREAMW*.*`, the speech folder and the music track) into
its folder. The small icon at the top right opens the game's options: the disk icon there
saves and loads (an empty slot is named "PARTIDA N"). The computer terminals in the game ask
for typed commands (`LIST`, `READ`…): GAME opens the on-screen keyboard.

**Teenagent**

Copy the game's `.RES` files into its folder (the game is freeware: scummvm.org/games).
ScummVM's `teenagent.dat` is in the release zip and is copied into the game's folder on the
first launch. The game has no save menu of its own: save with Retro-Go's save states (not
while a scene or a conversation is playing).

**Inherit the Earth: Quest for the Orb**

Copy the game's `.RSC` files (and `P2_A.iaf` / `P2_A.voc` if there is one) into its folder.
TIME opens the game's options: a new save is named with the date and time, which can be kept
or changed with the GAME keyboard. Animations, voices and sprites are read from the card as
they are used (the game wants more memory than the console has). With the Spanish fan
translation, the core shows its accents right and puts ScummVM's own texts (intro captions,
verbs, options, puzzle) in Spanish too; other versions are not affected.

**Touché: The Adventures of the Fifth Musketeer**: the game is 640x400 and is kept at half
size, 320x200, the panel's own -- nothing it shows is lost, at a quarter of the memory. The
talk and the menu are drawn in letters half as big again, to be read at that size.

- Copy the CD's files as they are: `TOUCHE.DAT` may be in the game folder or, as on the CD,
  in its `DATABASE` folder; the `OBJ` and `V…` files go in the game folder.
- **Its CD music must be MP3**, `track02.mp3`…: the Ogg Vorbis decoder needs 95 KB that the
  biggest rooms do not leave. Convert `.ogg` tracks with e.g. `ffmpeg -i track02.ogg track02.mp3`.
  Without the tracks the game plays its own MIDI music.

**The Neverhood** (Windows CD)

The game is 640x480 and is played at half size, 320x240, the panel's own. Most of it is
films (every walk from one place to another is one), and the console cannot decode them as
they come, so they are converted **once, on a PC**. Step by step:

1. **On your PC**, put the CD's `.BLB` files in a folder: `A.BLB`, `C.BLB`, `HD.BLB`,
   `I.BLB`, `M.BLB`, `S.BLB` and `T.BLB`. Nothing else from the CD is needed.
2. Install Python 3, **numpy** (`python -m pip install numpy`) and **ffmpeg** (Windows:
   `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
   ffmpeg`). Open a new terminal window afterwards, or they are not found yet.
3. Convert the films with `tools/nhfilms.py` from this repository, giving it that folder:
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

**Sierra games (SCI)**: King's Quest V and VI, Space Quest IV, Leisure Suit Larry 5, Freddy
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

</details>

<details>
<summary><b>Telling ScummVM which game it is</b></summary>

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
the engine in front (`scumm:ft` → `game=ft`). The list covers every engine, not only
LucasArts', but this core runs the games above for now: SCUMM (not The Dig nor The Curse of Monkey
Island), Beneath a Steel Sky, Sołtys, Lure of the Temptress and Broken Sword (I and II).

They do not fix an incomplete copy, nor the versions this core leaves out on purpose:
Macintosh (its buffers are cut to save memory) and FM-Towns.

</details>

<details>
<summary><b>Saved games</b></summary>

- **Retro-Go menu (PAUSE/SET):** *Save & Continue*, *Save & Quit* and *Reload*, with the
  firmware's 4 slots and their previews, as in the other cores. Powering off saves too, and
  *Resume* in the game list carries on from there. These saves live where the firmware keeps
  every core's.
  - The previews are seen in Retro-Go's list of games. In the *Reload* list inside a game the
    slots show their date and time over the game as it is, and moving between them is
    immediate.
  - To see each slot's preview there too: PAUSE/SET → Options → **Save previews** → *Yes*. It
    takes about a second per slot, with the screen still meanwhile, and the picture is shown
    in the colours of the room being played. The choice is kept for every game.
- **The game's own menu (TIME):** what F5 opens on a PC — save, load, play, quit. Type the
  save's name with the on-screen keyboard (GAME); left empty, it becomes the date and time. These saves are ScummVM's usual files, in `/saves/scummvm/`.
- Saves carry no thumbnail (it would take 128 KB of memory).

</details>

<details>
<summary><b>Controls</b></summary>

| Button | Action |
|---|---|
| D-pad | move the pointer (speeds up while held); it starts in the middle of the screen |
| B | left click |
| A | right click |
| GAME | on-screen keyboard |
| TIME | F5: the game's own menu (save, load, quit) |
| START (Zelda) | Esc: skip cutscene |
| SELECT (Zelda) | `.`: skip the current line of dialogue (The Neverhood: Space, skips a film or part of a cut-scene) |
| PAUSE/SET | Retro-Go menu (save, load, options) |

**On-screen keyboard** (GAME): two rows above the picture and two below it, so the game
is never covered. D-pad moves, A types, B or GAME closes it; `Shf` makes the next letter a
capital (press it twice to lock). It has Esc, Enter, Space, Backspace, F1–F10, numbers and
letters — on a Mario unit, Esc (skip cutscene), `.` (skip line) and Enter ("press ENTER to
continue") are typed from here.

**Subtitles** in talkie versions are on. To change it: PAUSE/SET → Options → Subtitles
(voice + text / text only / voice only), or `Txt` on the keyboard (Ctrl+T). The choice is
kept for every game.

</details>

<details>
<summary><b>When a game does not start</b></summary>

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

</details>

<details>
<summary><b>How it is made</b></summary>

- `scummvm.bin` is a 5 KB loader (`src/stub.c`). ScummVM itself comes in one image per
  engine, `/cores/scummvm/<engine>.svm`: a whole ScummVM with that engine alone, so a game
  carries no other engine's code in the flash nor its tables in memory, and a change to one
  engine changes one file. The loader picks the image from the game's files, copies it to
  the flash and starts it.
- In an image, the essentials (SD card access, the heap) live in RAM; the rest of ScummVM
  (1.6 to 3 MB of code) runs straight from the external flash (XIP), relocated to wherever
  it landed (`tools/xip_pack.py`, `src/stub.c`).
- Game files are read from the external flash without being copied to RAM. The data files
  of SCUMM v4-v6 games (encrypted with XOR 0x69 on disk) are stored decrypted, so the
  engine uses the rooms, costumes and scripts where they lie instead of loading them into
  the heap — what lets Sam & Max and the other big VGA games fit.
- Speech and CD music in compressed form are decoded by small single-file decoders instead
  of the libraries ScummVM uses (`src/gw_codecs.h`): Ogg Vorbis with stb_vorbis (`.sog`,
  `trackN.ogg`), MP3 with minimp3 (`.so3`, `trackN.mp3`) and FLAC with dr_flac (`.sof`,
  `trackN.flac`). Uncompressed speech (`.sou`) works as in ScummVM.
- The heap takes all the RAM the firmware leaves free (~900 KB in several regions,
  `src/heap.c`); the SCUMM engine's screen buffers have a region of their own so that room
  changes do not fragment it.
- `patches/` holds changes to ScummVM applied at build time (`GW_SCUMM_SLIM`): smaller
  buffers, no GUI dialogs (they go to the log), saves without thumbnails and written at
  once for the Retro-Go menu, resources freed when memory runs low, and the fingerprints of
  a few Spanish copies ScummVM did not know.

</details>

<details>
<summary><b>Building</b></summary>

```
git submodule update --init
make              # out/scummvm.bin (the loader) and out/scummvm/<engine>.svm
                  # (arm-none-eabi-gcc on the PATH, or GCC_PATH=...)
make dist         # out/scummvm-retro-go-sd.zip (unpack at the root of the SD) and out/versions.md
make mono         # out/mono/scummvm.bin: every engine in a single .bin, as before 0.1.0
make host         # PC test build: build/host/scummvm_host <game folder>
make host-gwheap  # the same with the console's heap, to find out-of-memory spots
```

Releases are built with the Arm GNU Toolchain 15.2.Rel1 (`arm-gnu-toolchain-15.2.rel1`, the one the
CI downloads): the build is reproducible, so with it the files come out byte for byte the same,
with the same engine ids.

`tools/host/` has the PC memory tools ([tools/host/README.md](tools/host/README.md)).

</details>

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
