# ScummVM for Game & Watch (Retro-Go SD)

[English](#english) · [Español](#español)

---

## English

A [ScummVM](https://github.com/scummvm/scummvm) core for the Nintendo Game & Watch running
sylverb's Retro-Go SD firmware, version 2.0.0-rc1 or later (or its `external_cores` branch).
Version 1.4.1 and earlier cannot load cores from `/cores/`.

No games are included, nor will they be: bring your own.

### Current version: v1.0.0

| File | Engine | Version / id |
|---|---|---|
| `/cores/scummvm.bin` | loader | `L4` |
| `/cores/scummvm/agos.svm` | agos | `22A566C6` |
| `/cores/scummvm/cge.svm` | cge | `BB4F9BB0` |
| `/cores/scummvm/cine.svm` | cine | `63CFDC78` |
| `/cores/scummvm/cruise.svm` | cruise | `ABBAA51B` |
| `/cores/scummvm/drascula.svm` | drascula | `0575FACF` |
| `/cores/scummvm/dreamweb.svm` | dreamweb | `68445FD9` |
| `/cores/scummvm/gob.svm` | gob | `2EE47D4A` |
| `/cores/scummvm/kyra.svm` | kyra | `7B208BF1` |
| `/cores/scummvm/lure.svm` | lure | `3B06F170` |
| `/cores/scummvm/neverhood.svm` | neverhood | `EF8DCB09` |
| `/cores/scummvm/queen.svm` | queen | `64E53505` |
| `/cores/scummvm/saga.svm` | saga | `033BBFED` |
| `/cores/scummvm/sci.svm` | sci | `D3E2CEA4` |
| `/cores/scummvm/scumm.svm` | scumm | `21676E9B` |
| `/cores/scummvm/sky.svm` | sky | `A9FBD67C` |
| `/cores/scummvm/sword1.svm` | sword1 | `642F6BAC` |
| `/cores/scummvm/sword2.svm` | sword2 | `49177E57` |
| `/cores/scummvm/teenagent.svm` | teenagent | `DE4427D3` |
| `/cores/scummvm/touche.svm` | touche | `6BC33FFE` |
| `/cores/scummvm/drascula.dat` | ScummVM data | `-` |
| `/cores/scummvm/kyra.dat` | ScummVM data | `-` |
| `/cores/scummvm/lure.dat` | ScummVM data | `-` |
| `/cores/scummvm/neverhood.dat` | ScummVM data | `-` |
| `/cores/scummvm/teenagent.dat` | ScummVM data | `-` |

The PAUSE menu inside a game shows these on its *ScummVM* line, for example
`scumm D4B4D1CA L3`: engine, id of the engine file, loader version. The id changes only when
the file changes, so an update replaces just the files whose id is new. Every release lists
its own in its notes.

### Compatibility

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
  game's folder, then copies it to the flash. **Do not delete `sci.gwpack`**: the copy in the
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

`tools/host/` has the PC memory tools ([tools/host/README.md](tools/host/README.md)).

</details>

---

## Español

Core de [ScummVM](https://github.com/scummvm/scummvm) para la Game & Watch con el firmware
Retro-Go SD de sylverb, versión 2.0.0-rc1 o posterior (o su rama `external_cores`).
La 1.4.1 y anteriores no pueden cargar cores desde `/cores/`.

No incluye juegos ni los incluirá: usa los tuyos.

### Versión actual: v1.0.0

| Fichero | Motor | Versión / id |
|---|---|---|
| `/cores/scummvm.bin` | loader | `L4` |
| `/cores/scummvm/agos.svm` | agos | `22A566C6` |
| `/cores/scummvm/cge.svm` | cge | `BB4F9BB0` |
| `/cores/scummvm/cine.svm` | cine | `63CFDC78` |
| `/cores/scummvm/cruise.svm` | cruise | `ABBAA51B` |
| `/cores/scummvm/drascula.svm` | drascula | `0575FACF` |
| `/cores/scummvm/dreamweb.svm` | dreamweb | `68445FD9` |
| `/cores/scummvm/gob.svm` | gob | `2EE47D4A` |
| `/cores/scummvm/kyra.svm` | kyra | `7B208BF1` |
| `/cores/scummvm/lure.svm` | lure | `3B06F170` |
| `/cores/scummvm/neverhood.svm` | neverhood | `EF8DCB09` |
| `/cores/scummvm/queen.svm` | queen | `64E53505` |
| `/cores/scummvm/saga.svm` | saga | `033BBFED` |
| `/cores/scummvm/sci.svm` | sci | `D3E2CEA4` |
| `/cores/scummvm/scumm.svm` | scumm | `21676E9B` |
| `/cores/scummvm/sky.svm` | sky | `A9FBD67C` |
| `/cores/scummvm/sword1.svm` | sword1 | `642F6BAC` |
| `/cores/scummvm/sword2.svm` | sword2 | `49177E57` |
| `/cores/scummvm/teenagent.svm` | teenagent | `DE4427D3` |
| `/cores/scummvm/touche.svm` | touche | `6BC33FFE` |
| `/cores/scummvm/drascula.dat` | datos de ScummVM | `-` |
| `/cores/scummvm/kyra.dat` | datos de ScummVM | `-` |
| `/cores/scummvm/lure.dat` | datos de ScummVM | `-` |
| `/cores/scummvm/neverhood.dat` | datos de ScummVM | `-` |
| `/cores/scummvm/teenagent.dat` | datos de ScummVM | `-` |

El menú de PAUSE dentro de un juego los muestra en la línea *ScummVM*, por ejemplo
`scumm D4B4D1CA L3`: motor, identificador del fichero de motor y versión del cargador. El
identificador solo cambia cuando cambia el fichero, así que una actualización sustituye solo
los ficheros con identificador nuevo. Cada versión publica los suyos en sus notas.

### Compatibilidad

✅ probado en la consola · 🟡 debería funcionar, aún sin probar en la consola · ❌ no soportado

| Juego | Motor | Estado | Notas |
|---|---|:-:|---|
| Maniac Mansion (PC) | SCUMM | ✅ | |
| Maniac Mansion (NES) | SCUMM | ✅ | |
| Zak McKracken and the Alien Mindbenders | SCUMM | ✅ | |
| Indiana Jones y la Última Cruzada | SCUMM | ✅ | |
| Loom | SCUMM | ✅ | |
| The Secret of Monkey Island (EGA, VGA, hablada) | SCUMM | ✅ | |
| Monkey Island 2: LeChuck's Revenge | SCUMM | ✅ | |
| Indiana Jones and the Fate of Atlantis | SCUMM | ✅ | |
| Day of the Tentacle | SCUMM | ✅ | |
| Sam & Max Hit the Road | SCUMM | ✅ | |
| Full Throttle | SCUMM | ✅ | el primer arranque prepara el juego (unos minutos) |
| Beneath a Steel Sky | Sky | ✅ | el primer arranque prepara el juego (unos minutos) |
| Sołtys | CGE | ✅ | |
| Lure of the Temptress | Lure | ✅ | |
| Broken Sword: La leyenda de los templarios | Sword1 | ✅ | vídeos una vez convertidos; mira las notas |
| Broken Sword II: Las fuerzas del mal | Sword2 | ✅ | vídeos una vez convertidos; mira las notas |
| Gobliiins | Gob | ✅ | no guarda partidas: el juego usa códigos de nivel |
| Ween: The Prophecy | Gob | ✅ | se guarda desde su propio menú, no desde el de Retro-Go |
| Cruise for a Corpse | Cruise | ✅ | su menú guarda una partida; más, con los save states de Retro-Go |
| Operation Stealth | Cine | ✅ | su menú guarda una partida; más, con los save states de Retro-Go |
| Flight of the Amazon Queen | Queen | ✅ | |
| Drascula: The Vampire Strikes Back | Drascula | ✅ | el primer arranque descomprime el juego (unos minutos) |
| DreamWeb | DreamWeb | ✅ | sus terminales piden escribir: GAME abre el teclado |
| Teenagent | Teenagent | ✅ | se guarda con los save states de Retro-Go |
| Inherit the Earth: Quest for the Orb | SAGA | ✅ | también la traducción de fans al español |
| Simon the Sorcerer | AGOS | ✅ | |
| Simon the Sorcerer II | AGOS | ✅ | |
| The Legend of Kyrandia | Kyra | ✅ | |
| King's Quest V | SCI | ✅ | el primer arranque prepara el juego (unos minutos); ver las notas |
| King's Quest VI (CD) | SCI | ✅ | igual; también la traducción de fans al español |
| Space Quest IV (CD) | SCI | ✅ | igual; también la traducción de fans al español |
| Leisure Suit Larry 5 | SCI | ✅ | igual |
| Freddy Pharkas: Frontier Pharmacist (CD) | SCI | ✅ | igual |
| Touché: The Adventures of the Fifth Musketeer (CD) | Touché | ✅ | a media resolución; su música de CD en MP3; ver las notas |
| The Neverhood | Neverhood | ✅ | a media resolución; sus vídeos se convierten una vez en un PC; ver las notas |
| The Dig | SCUMM | ❌ | no cabe en la flash |
| The Curse of Monkey Island | SCUMM | ❌ | no cabe en la memoria |
| Versiones de Macintosh | — | ❌ | |
| Versiones de FM-Towns | — | ❌ | |

Abre una sección:

<details>
<summary><b>Instalación</b></summary>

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
4. La primera vez que se abre un juego sus ficheros se copian a la flash externa (barras de
   progreso); después arranca directamente. Los ficheros de más de 24 MB (las voces de las
   versiones habladas) se leen de la SD.

   Los juegos que una versión anterior de este core ya copió a la flash se copian una vez
   más (sus ficheros de datos ahora se guardan descifrados, ver "Cómo está hecho").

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
5. **Pistas de audio de CD** (`track1.mp3`, `track2.flac`…: la música, y en algunos juegos
   las voces): funcionan FLAC, MP3 y Ogg Vorbis. **Lo mejor es FLAC con tabla de búsqueda.**
   Para empezar una pista por la mitad, un MP3 hay que leerlo desde el principio hasta ese
   punto, y en una pista larga el juego se para varios segundos (Loom CD: antes de cada
   frase). Un FLAC con tabla de búsqueda salta directo. Ocupa varias veces más, lo que a la
   SD le da igual. Desde un MP3, con ffmpeg y la herramienta `flac` (ffmpeg solo no escribe
   la tabla de búsqueda): `ffmpeg -i track1.mp3 track1.wav` y luego
   `flac --best -S 1s track1.wav`. Suena igual que el MP3.

</details>

<details>
<summary><b>Notas de cada juego</b></summary>

"La carpeta del juego" es, aquí abajo, la carpeta que has creado para ese juego dentro de
`/scummvm/` en la tarjeta SD (mira *Instalación*, paso 2), por ejemplo `/scummvm/neverhood/`.

**Full Throttle**

Copia el juego entero tal cual (`FT.LA0`, `FT.LA1`, `MONSTER.SOU` y las carpetas `DATA` y
`VIDEO`) en su carpeta. `FT.LA1` (152 MB) no cabe en la flash: la primera vez, el core copia
lo que contiene salvo los sonidos en `FT.LA1.gwpack`, a su lado (28 MB, deja ese espacio
libre en la SD), y eso lo pone en la flash; lo muestra una barra de progreso y tarda unos
minutos (si la barra parece parada, sigue trabajando). Los sonidos, las voces y los vídeos
se leen de la SD según se reproducen. Si los
ficheros del juego cambian, el paquete se vuelve a hacer; se puede borrar cuando se quiera.

The Dig no cabe: solo los gráficos de sus personajes ocupan 57 MB. Al abrirlo (y The Curse of
Monkey Island) el core avisa de que no está en esta versión en vez de arrancarlo.

**Beneath a Steel Sky**

Copia `sky.dsk`, `sky.dnr` y `sky.cpt` en la carpeta del juego (`sky.cpt` viene con ScummVM,
no con el juego). La primera vez, el core descomprime todo menos las voces en
`sky.dsk.gwpack`, a su lado (38 MB, deja ese espacio libre en la SD), y lo pone en la flash;
lo muestra una barra de progreso y tarda unos minutos. Las voces se leen de la SD. TIME abre
el panel de control del propio juego (guardar, cargar, volumen, velocidad del texto).

**Sołtys**

Copia `vol.cat` y `vol.dat` en la carpeta del juego (es freeware: scummvm.org/games).
`vol.dat` se guarda descifrado en la flash y los sprites se dibujan desde ahí.

**Lure of the Temptress**

Copia `DISK1.VGA` a `DISK4.VGA` en la carpeta del juego. El `lure.dat` de ScummVM (viene con
ScummVM, no con el juego) va en el zip de la versión, en `/cores/scummvm`, y se copia a la
carpeta del juego en el primer arranque. Todo va a la flash.

**Broken Sword: La leyenda de los templarios** (PC CD)

Instalarlo, paso a paso:

1. Copia las carpetas `clusters`, `music`, `speech` y `smackshi` del CD en la carpeta del
   juego. ScummVM reconoce el juego por `smackshi/intro.smk`.
2. En su fichero `.scummvm`, añade una línea `language=` con tu idioma (`language=es`,
   `language=fr`…), o los subtítulos salen en inglés.
3. *Opcional, para los vídeos.* Un vídeo Smacker no se puede reproducir en la consola
   (necesita más de 1,5 MB para descodificarlo), así que se convierten en un PC, una vez.
   Sin esto, los vídeos simplemente se saltan.
   - Instala Python 3, **numpy** (`python -m pip install numpy`) y **ffmpeg** (Windows:
     `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
     ffmpeg`). Después abre una ventana de terminal nueva, o todavía no los encuentra.
   - En la carpeta de los `.smk`, ejecuta `python3 smk2gwv.py VIDEO.SMK` (el script es
     `tools/smk2gwv.py` de este repositorio; en Windows `python smk2gwv.py VIDEO.SMK`). Crea
     `VIDEO.gwv`, el mismo vídeo al tamaño de la pantalla con su sonido. Para convertirlos
     todos de una vez en PowerShell: `Get-ChildItem *.smk | ForEach-Object { python smk2gwv.py $_.Name }`.
   - Copia los `.gwv` en `smackshi` de la tarjeta, junto a los `.smk`. Los diecinueve ocupan
     unos 72 MB.

Conviene saber:

- El juego ocupa 150 MB y no cabe entero en la flash: en ella van la parte común y las
  **zonas** (París 1, París 2, Irlanda, Siria…) por las que has pasado últimamente, tantas
  como quepan. El primer arranque copia unos 28 MB: tarda un rato.
- Al viajar a una zona que no está en la flash, el juego **se guarda solo y vuelve al menú**
  con un aviso (en el idioma del menú de Retro-Go). Vuelve a entrar: se copia esa zona (con
  barra de progreso) y sigues justo donde estabas. Ese arranque siempre sigue desde ahí,
  elijas continuar o partida nueva; después, los menús funcionan como siempre.
- La barra de progreso solo sale cuando hay que copiar algo: cargar una partida de una zona
  que ya está en la flash arranca enseguida. Cargar una de una zona que se quitó para hacer
  sitio a otra la vuelve a copiar, una vez.
- Para empezar de nuevo: *Partida nueva* en Retro-Go abre el panel del juego cuando hay
  partidas guardadas — *Start* empieza desde el principio, *Restore* carga una partida,
  *Quit* vuelve al menú. *Restart* en el panel del juego hace lo mismo.
- El juego se dibuja a la mitad de tamaño, como lo muestra la pantalla, así que no se pierde nada.

**Broken Sword II: Las fuerzas del mal** (PC CD)

Instalarlo, paso a paso:

1. El juego viene en dos CD. Copia las carpetas `clusters` de **los dos** en una sola carpeta
   `clusters` dentro de la carpeta del juego (los archivos que comparten son iguales;
   `music1.clu`/`speech1.clu` vienen del primer CD y `music2.clu`/`speech2.clu` del segundo),
   y la carpeta `sword2` de cualquiera de ellos. ScummVM reconoce el juego por
   `clusters/resource.tab`.
2. *Opcional, para los vídeos.* Como en el primer juego, los vídeos Smacker se convierten en
   un PC, una vez (mira el paso 3 de Broken Sword, más arriba, para lo que hay que instalar
   y cómo ejecutar `smk2gwv.py`). Los vídeos están en las carpetas `smacks` de los dos CD:
   pon los `.gwv` en una carpeta `smacks` dentro de la carpeta del juego. Los diecisiete
   ocupan unos 106 MB. Sin ellos, los vídeos simplemente se saltan.

Conviene saber:

- Funciona como el primer juego: en la flash van la parte común y la **zona** en la que
  estás (París, Marsella, Quaramonte, el Caribe, la jungla, la pirámide…), y al viajar a
  otra el juego **se guarda solo y vuelve al menú** con un aviso; vuelve a entrar y se
  copia esa zona, una vez, y sigues donde estabas.
- Las barras del arranque dicen qué se está copiando y que solo pasa una vez
  (`1/3: París (solo 1 vez)`). El primer arranque copia unos 43 MB; la zona más grande, el
  interior de la pirámide, 53 MB con la parte común.
- **B** es el botón izquierdo del ratón (andar, usar, hablar) y **A** el derecho (mirar).
- Los nombres de las cosas bajo el puntero salen desde el principio. Las opciones del panel
  del juego no se conservan de un arranque al siguiente.
- Al guardar desde el panel del juego con el nombre vacío, se guarda con la fecha y la
  hora; GAME abre el teclado en pantalla para escribir uno.
- El juego se dibuja a la mitad de tamaño, como lo muestra la pantalla, y sus textos como
  en el primer juego.

**Loom** (CD con voces)

Copia los archivos del CD con su pista de audio como `track1.flac` (o `track1.mp3`) en la
misma carpeta: las voces y la música son esa única pista.

Usa `track1.flac` con tabla de búsqueda, no el MP3: cada frase es un salto dentro de esa
pista de casi una hora, y con un MP3 el juego se para varios segundos antes de cada una (ver
"Instalación", pistas de audio de CD).

**Gobliiins y Ween: The Prophecy**

Estos dos no tienen save states de Retro-Go. Gobliiins se guarda con sus códigos de nivel;
Ween se guarda y se carga desde su propio menú, donde están también los jokers.

**Cruise for a Corpse**

Los dos botones a la vez abren el menú del juego. *Save* guarda ahí **una sola** partida,
sin preguntar nada, y *Load* la recupera; para tener varias, usa los save states de
Retro-Go. El juego pide su protección anticopia (la rueda), que ScummVM no se salta.

**Operation Stealth**

Igual que Cruise for a Corpse: los dos botones a la vez abren el menú del juego, donde
*Save game* guarda **una sola** partida y *Restore game* la recupera. *Backup Drive* no hace
nada aquí.

**Flight of the Amazon Queen**

Copia `queen.1c` (la versión CD, gratuita: scummvm.org/games) o `queen.1` en la carpeta del
juego. TIME abre el diario del juego: toca una línea y luego *Guardar* (se llama "Save N",
porque no hay teclado) o *Recuperar*.

**Drascula: The Vampire Strikes Back**

Copia los ficheros del juego (`Packet.001`, los demás `packet` y las pistas de música del CD)
en su carpeta; el juego es gratuito (scummvm.org/games). El `drascula.dat` de ScummVM va en el
zip de la versión y se copia a la carpeta del juego en el primer arranque. El primer arranque
también descomprime los `packet` en una carpeta `gwx` junto a ellos (63 MB, así que deja ese
espacio libre en la tarjeta); lo indica una barra de progreso y tarda varios minutos. Si la
carpeta tiene varios idiomas (la edición internacional), arranca en el idioma de la consola;
`language=en` (o `fr`, `de`, `it`) en el fichero `.scummvm` elige otro. TIME abre la pantalla
de guardar del juego: toca una línea (una vacía se llama "Partida N") y luego *Save* o *Load*.

**DreamWeb**

Copia los ficheros del juego tal cual (`DREAMW*.*`, la carpeta de voces y la pista de música)
en su carpeta. El iconito de arriba a la derecha abre las opciones del juego: el del
disquete guarda y carga (una línea vacía se llama "PARTIDA N"). Los ordenadores del juego
piden escribir órdenes (`LIST`, `READ`…): GAME abre el teclado en pantalla.

**Teenagent**

Copia los ficheros `.RES` del juego en su carpeta (el juego es gratuito: scummvm.org/games).
El `teenagent.dat` de ScummVM va en el zip de la versión y se copia a la carpeta del juego en
el primer arranque. El juego no tiene menú de guardar propio: guarda con los save states de
Retro-Go (no mientras hay una escena o una conversación).

**Inherit the Earth: Quest for the Orb**

Copia los ficheros `.RSC` del juego (y `P2_A.iaf` / `P2_A.voc` si lo hay) en su carpeta. TIME
abre las opciones del juego: una partida nueva se llama con la fecha y la hora, que se puede dejar
o cambiar con el teclado de GAME. Las animaciones, voces y sprites se leen de la tarjeta según se
usan (el juego pide más memoria de la que tiene la consola). Con la traducción de fans al español,
el core muestra bien sus tildes y pone también en español los textos propios de ScummVM (subtítulos
de la intro, verbos, opciones, puzle); las demás versiones no cambian.

**Touché: The Adventures of the Fifth Musketeer**: el juego es de 640x400 y se guarda a media
resolución, 320x200, la de la pantalla: no se pierde nada de lo que se ve, con la cuarta parte
de memoria. Los diálogos y el menú se dibujan con letras una vez y media más grandes, para que
se lean a ese tamaño.

- **Su música de CD tiene que estar en MP3**, `track02.mp3`…: el descodificador de Ogg Vorbis
  necesita 95 KB que las salas más grandes no dejan. Convierte las pistas `.ogg` con, por
  ejemplo, `ffmpeg -i track02.ogg track02.mp3`. Sin las pistas, el juego toca su propia música
  MIDI.
- Copia los ficheros del CD tal cual: `TOUCHE.DAT` puede estar en la carpeta del juego o, como
  en el CD, en su carpeta `DATABASE`; los ficheros `OBJ` y `V…` van en la carpeta del juego.

**The Neverhood** (CD de Windows)

El juego es de 640x480 y se juega a media resolución, 320x240, la de la pantalla. Casi todo
son vídeos (cada paso de un sitio a otro es uno), y la consola no puede descodificarlos tal
como vienen, así que se convierten **una vez, en un PC**. Paso a paso:

1. **En tu PC**, pon los ficheros `.BLB` del CD en una carpeta: `A.BLB`, `C.BLB`, `HD.BLB`,
   `I.BLB`, `M.BLB`, `S.BLB` y `T.BLB`. El resto del CD no hace falta.
2. Instala Python 3, **numpy** (`python -m pip install numpy`) y **ffmpeg** (Windows:
   `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
   ffmpeg`). Después abre una ventana de terminal nueva, o todavía no los encuentra.
3. Convierte los vídeos con `tools/nhfilms.py` de este repositorio, pasándole esa carpeta:
   `python3 nhfilms.py "/ruta/a/esa/carpeta"` (en Windows `python nhfilms.py "C:\...\carpeta"`).
   Tarda unos minutos y escribe **`neverhood.gwf`** (unos 600 MB) en la misma carpeta.
4. **En la tarjeta SD**, crea la carpeta del juego (por ejemplo `/scummvm/neverhood/`) y
   copia en ella los siete `.BLB` y `neverhood.gwf`.
5. Crea `/roms/scummvm/The Neverhood.scummvm`, un fichero de texto que solo contenga
   `neverhood` (el nombre de la carpeta), como con cualquier otro juego.
6. Arráncalo. El primer arranque descomprime los gráficos y sonidos del juego en
   **`neverhood.gwp`** (unos 130 MB, así que deja ese espacio libre) en la carpeta del juego,
   con una barra de progreso. Tarda un rato, y solo pasa una vez. El `neverhood.dat` de
   ScummVM (en el zip de la versión, en `/cores/scummvm/`) se copia solo a la carpeta del juego.

Sin `neverhood.gwf`, el juego se para en el primer vídeo y lo dice.

Conviene saber:

- Se puede guardar desde el menú del propio juego y con los save states de Retro-Go. No hay
  teclado para poner nombre a una partida nueva: pulsa *Save* sin tocar ninguna línea y se
  llama "Save 1", "Save 2"…; toca antes una línea para guardar encima de ella.
- Al abrir el menú del juego la sala se libera y se vuelve a montar al salir: Klaymen aparece
  entonces en la entrada de la sala, como al cargar una partida.
- No borres `neverhood.gwp` (si lo borras se vuelve a crear, y tarda un rato).
- Los textos de las paredes (el Hall of Records) se leen con dificultad a media resolución.

**Juegos de Sierra (SCI)**: King's Quest V y VI, Space Quest IV, Leisure Suit Larry 5, Freddy
Pharkas…

- Copia los ficheros del juego tal cual (`RESOURCE.MAP`, `RESOURCE.000`…, y en las versiones CD
  `RESOURCE.AUD` / `RESOURCE.SFX`). Para una traducción de fans, copia sus ficheros en la misma
  carpeta, sustituyendo los del juego.
- **Solo los ficheros de esa versión.** Ficheros de parche que sobren de otra versión o
  traducción (`.v56`, `.p56`, `.scr`, `.msg`…) se cargan por encima de los del juego y lo
  rompen: pantalla de colores y "Access violation" al entrar en alguna sala.
- El primer arranque muestra "Preparando juego (solo 1 vez)": escribe `sci.gwpack` en la
  carpeta del juego y luego lo copia a la flash. **No borres `sci.gwpack`**: la copia de la
  flash se comprueba contra él cada vez (y se rehace si algo la ha pisado). Si lo borras se
  vuelve a crear, pero tarda un rato.
- Los ficheros del juego se leen de la tarjeta; las voces y la música de las versiones CD se
  leen según suenan.
- King's Quest VI se juega en su modo de baja resolución.
- Se puede guardar desde el menú del propio juego y con los save states de Retro-Go.

</details>

<details>
<summary><b>Decirle a ScummVM qué juego es</b></summary>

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
motores, no solo los de LucasArts, pero por ahora este core ejecuta los juegos de la
tabla: SCUMM (The Dig y The Curse of Monkey Island no), Beneath a Steel Sky, Sołtys, Lure of the Temptress y Broken Sword (I y II).

No arreglan una copia incompleta ni las versiones que este core deja fuera a propósito:
Macintosh (sus buffers están recortados para ahorrar memoria) y FM-Towns.

</details>

<details>
<summary><b>Partidas guardadas</b></summary>

- **Menú de Retro-Go (PAUSE/SET):** *Save & Continue*, *Save & Quit* y *Reload*, con los 4
  huecos del firmware y su vista previa, como en los demás cores. Al apagar también se
  guarda, y *Resume* en la lista de juegos sigue desde ahí. Estas partidas van donde el
  firmware guarda las de todos los cores.
  - Las vistas previas se ven en la lista de juegos de Retro-Go. En la lista de *Reload*
    dentro de un juego, los huecos muestran su fecha y hora sobre el juego tal como está, y
    pasar de uno a otro es inmediato.
  - Para ver ahí también la vista previa de cada hueco: PAUSE/SET → Opciones → **Vistas
    previas** → *Sí*. Tarda alrededor de un segundo por hueco, con la pantalla parada
    mientras tanto, y la imagen sale con los colores de la sala en la que estás. La elección
    se guarda para todos los juegos.
- **Menú propio del juego (TIME):** lo que abre F5 en un PC: salvar, cargar, jugar, salir.
  El nombre se escribe con el teclado en pantalla (GAME); si se deja vacío, se usa la fecha y
  la hora. Estas partidas son los ficheros normales de ScummVM, en `/saves/scummvm/`.
- Las partidas no llevan miniatura (costaría 128 KB de memoria).

</details>

<details>
<summary><b>Controles</b></summary>

| Botón | Acción |
|---|---|
| Cruceta | mover el puntero (acelera al mantener); empieza en el centro de la pantalla |
| B | clic izquierdo |
| A | clic derecho |
| GAME | teclado en pantalla |
| TIME | F5: menú propio del juego (salvar, cargar, salir) |
| START (Zelda) | Esc: saltar escena |
| SELECT (Zelda) | `.`: saltar la frase actual (The Neverhood: Espacio, salta un vídeo o parte de una escena) |
| PAUSE/SET | menú de Retro-Go (guardar, cargar, opciones) |

**Teclado en pantalla** (GAME): dos filas encima de la imagen y dos debajo, así nunca tapa
el juego. La cruceta mueve, A escribe, B o GAME lo cierran; `Shf` pone la siguiente letra en
mayúscula (dos veces: bloqueada). Tiene Esc, Enter, Espacio, Retroceso, F1–F10, números y
letras; en una Mario, Esc (saltar escena), `.` (saltar frase) y Enter ("pulsa ENTER para
continuar") se escriben desde aquí.

**Subtítulos**: en las versiones habladas están activados. Para cambiarlo: PAUSE/SET →
Opciones → Subtítulos (voz y texto / solo texto / solo voz), o `Txt` en el teclado (Ctrl+T).
La elección se guarda para todos los juegos.

</details>

<details>
<summary><b>Cuando un juego no arranca</b></summary>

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

</details>

<details>
<summary><b>Cómo está hecho</b></summary>

- `scummvm.bin` es un cargador de 5 KB (`src/stub.c`). ScummVM va en una imagen por motor,
  `/cores/scummvm/<motor>.svm`: un ScummVM entero con ese motor solo, así un juego no lleva
  el código de los demás en la flash ni sus tablas en la memoria, y un cambio en un motor
  cambia un solo fichero. El cargador elige la imagen por los ficheros del juego, la copia a
  la flash y la arranca.
- En cada imagen, lo esencial (acceso a la SD, el heap) va en la RAM; el resto de ScummVM
  (de 1,6 a 3 MB de código) se ejecuta directamente desde la flash externa (XIP), reubicado
  a la dirección donde quedó (`tools/xip_pack.py`, `src/stub.c`).
- Los ficheros del juego se leen desde la flash externa, sin copiarlos a RAM. Los de datos
  de los juegos SCUMM v4-v6 (cifrados con XOR 0x69 en el disco) se guardan descifrados, así
  el motor usa las habitaciones, disfraces y scripts donde están en vez de cargarlos en el
  heap — lo que permite que quepan Sam & Max y los demás juegos VGA grandes.
- Las voces y la música de CD comprimidas se decodifican con decodificadores pequeños de un
  solo fichero en vez de las librerías que usa ScummVM (`src/gw_codecs.h`): Ogg Vorbis con
  stb_vorbis (`.sog`, `trackN.ogg`), MP3 con minimp3 (`.so3`, `trackN.mp3`) y FLAC con
  dr_flac (`.sof`, `trackN.flac`). Las voces sin comprimir (`.sou`) funcionan como en ScummVM.
- El heap usa toda la RAM libre que deja el firmware (~900 KB en varias zonas, `src/heap.c`);
  los buffers de pantalla del motor SCUMM tienen una zona propia para que los cambios de
  habitación no la fragmenten.
- `patches/` contiene cambios a ScummVM que se aplican al compilar (`GW_SCUMM_SLIM`): buffers
  más pequeños, sin diálogos de la GUI (van al registro), partidas sin miniatura y escritas al
  momento para el menú de Retro-Go, recursos liberados cuando falta memoria y las huellas de
  algunas copias españolas que ScummVM no conocía.

</details>

<details>
<summary><b>Compilar</b></summary>

```
git submodule update --init
make              # out/scummvm.bin (el cargador) y out/scummvm/<motor>.svm
                  # (arm-none-eabi-gcc en el PATH o GCC_PATH=...)
make dist         # out/scummvm-retro-go-sd.zip (se descomprime en la raíz de la SD) y out/versions.md
make mono         # out/mono/scummvm.bin: todos los motores en un solo .bin, como antes de la 0.1.0
make host         # versión de PC para pruebas: build/host/scummvm_host <carpeta del juego>
make host-gwheap  # lo mismo con el heap de la consola, para encontrar faltas de memoria
```

`tools/host/` tiene las herramientas de medición de memoria en el PC
([tools/host/README.md](tools/host/README.md)).

</details>
