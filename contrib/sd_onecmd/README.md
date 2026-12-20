# sd_onecmd: one SD card command per large read or write

A drop-in for Game & Watch cores on the Retro-Go SD firmware. **These files are
MIT licensed** ([LICENSE](LICENSE)), whatever the license of the rest of this
repository: copy them into any core as they are.

## The problem

The firmware's C library (newlib-nano) gives every `FILE` a 1 KB buffer, and a
large `fread()` or `fwrite()` goes through it in 1 KB pieces: one card command
per KB. Reading 64 KB is 64 commands.

## What it does

- `sd_fread(buf, n, f)`: a read of 1 KB or more goes to the card as **one**
  command (one `f_read`, one CMD18).
- `sd_fwrite(buf, n, f)`: a write of more than 1 KB goes out in pieces of
  **4 KB**, one command each.
- Anything smaller goes to stdio as before. The `FILE` stays usable as usual
  (`fseek`, `ftell`, small reads, `fclose`).
- Optional, in `sd_rdahead.c`/`.h`: a read-ahead buffer for code that reads a
  file a few bytes at a time. Leave those two files out if you don't need it.

On the console: a 4 KB write took 3.5 ms instead of 11.3 ms (DosAT). In ScummVM,
making King's Quest V's resource pack went from 90 s to 56 s, and reading the
card ran at 3.12 MB/s instead of 1.79 MB/s.

## How to use it

1. Add `sd_onecmd.c` (and, if you want it, `sd_rdahead.c`) to the core's build.
2. Where the core moves large blocks, call `sd_fread(buf, n, f)` instead of
   `fread(buf, 1, n, f)` and `sd_fwrite(buf, n, f)` instead of
   `fwrite(buf, 1, n, f)`. They return the same as those calls: the bytes moved.
3. A core built with the Retro-Go SD core SDK (a separate binary) reaches
   `fflush()` through the firmware ABI. That is chosen on its own when the build
   defines `GNW_CORE_ENTRY_TARGET`, as every SDK core's Makefile does, or
   `SD_ONECMD_SDK_CORE`. Code built into the firmware uses `fflush()` as is.

## Two warnings

- **It depends on the inside of newlib-nano's `FILE`** (`_bf`, `_p`, `_r`,
  `_w`, `_flags`). It is written for the newlib-nano of arm-none-eabi-gcc 15.2,
  the one the firmware is built with. Another C library, or a newlib whose
  `FILE` changes, needs it checked again (the test below does that).
- **Writes go in pieces of 4 KB** because that is the size proven on the
  console: 5,600 4 KB writes read back intact. Larger pieces are untested: one
  savestate test written in 32 KB writes failed, but that test had a separate
  bug, so it proves nothing either way. Raise `SD_WR_PIECE` only after testing
  on the console.

Whole writes are made only when the card is on SPI1, the usual wiring, and
never from memory-mapped external flash. On the other wiring (the card on the
external flash's pins) writes stay on stdio, which is known to work there. The
comment in `sd_onecmd.c` explains why.

## Checked

- `test/run.sh` builds `test/onecmd_test.c` with arm-none-eabi-gcc 15.2
  (newlib-nano, semihosting) and runs it on QEMU's Cortex-M7 (`mps2-an500`).
  It writes and reads 300 KB in sizes around 1 KB and 4 KB, from a fresh stream
  and after a small read, overwrites the middle of a file, and makes 18,000
  read-ahead reads. Everything is compared byte for byte. Writes to the file
  system dropped from 300 to 91 and reads from 301 to 30.
- On the console (2026-12-20): ScummVM's SCI engine built with these files
  instead of its own made King's Quest V's resource pack again on the card,
  13.9 MB written and the game's resources read, and the pack came out byte
  for byte the same as the one there.
- In gwemu, on the real firmware: the same engine with a short self-test at
  start-up wrote 32 KB in sizes around 1 KB and 4 KB, overwrote 6,000 bytes in
  the middle and read it all back twice, byte for byte.

From DosAT's `sd_fread`/`sd_fwrite` (julenvitoria/dosat-retro-go-sd). ScummVM
itself uses the full version, with counters and switches for measuring:
[`src/sd_onecmd.c`](../../src/sd_onecmd.c).
