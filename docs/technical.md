# Technical details

[← ScummVM for Game & Watch](../README.md) · **English** | [Español](technical.es.md)

**Contents:** [How it is made](#how-it-is-made) · [Building](#building) · [Working notes](#working-notes)

## How it is made

- `scummvm.bin` is a 9 KB loader (`src/stub.c`). ScummVM itself comes in one image per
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

## Building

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

`tools/host/` has the PC memory tools ([tools/host/README.md](../tools/host/README.md)).

## Working notes

Written while making the core, in Spanish: the [feasibility study](estudio-viabilidad.md), the
[ideas for later](pendiente.md), [reading the card in one command](sd-un-comando.md), and the
memory of [CGE](cge-memory.md), [Lure](lure-memory.md), [The Neverhood](neverhood-memory.md),
[SCUMM v7](scumm7-memory.md) and [Beneath a Steel Sky](sky-memory.md). The SD reading code, ready
for other cores: [`contrib/sd_onecmd`](../contrib/sd_onecmd/README.md).
