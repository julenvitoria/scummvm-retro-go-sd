// SPDX-License-Identifier: MIT
// Copyright (c) 2026 julenvitoria
/*
 * sd_onecmd -- one SD card command per large fread()/fwrite()
 * for Game & Watch cores on the Retro-Go SD firmware (newlib-nano stdio + FatFs).
 *
 * WHAT IT DOES
 *   newlib-nano gives every FILE a 1 KB buffer, and a large fread()/fwrite()
 *   goes through it in 1 KB pieces: one card command per KB. sd_fread() and
 *   sd_fwrite() point the FILE's buffer at the caller's memory for the length
 *   of the call, so newlib hands FatFs the whole transfer at once and FatFs
 *   sends one multi-block command (CMD18 / CMD25) instead of one per KB.
 *     - Reads of 1 KB or more: ONE f_read for the whole transfer.
 *     - Writes of more than 1 KB: in pieces of 4 KB (one command each).
 *     - Anything smaller, and unbuffered streams, go to stdio as they are.
 *
 * HOW TO USE IT
 *   Add sd_onecmd.c to the build and call sd_fread(buf, n, f) and
 *   sd_fwrite(buf, n, f) where the core moves large blocks with
 *   fread(buf, 1, n, f) / fwrite(buf, 1, n, f). They return what fread() and
 *   fwrite() would (bytes transferred) and leave the FILE usable as usual:
 *   fseek(), ftell(), fclose() and later small reads all keep working.
 *   A core built with the Retro-Go SD core SDK (a separate binary) gets
 *   fflush() through the firmware ABI: see SD_ONECMD_SDK_CORE in sd_onecmd.c.
 *
 * TWO WARNINGS
 *   1. It depends on the inside of newlib-nano's FILE (_bf._base, _bf._size,
 *      _p, _r, _w, _flags). It is written for the newlib-nano of
 *      arm-none-eabi-gcc 15.2 that the firmware is built with; another C
 *      library, or a newlib whose FILE changes, needs it checked again.
 *   2. Large writes go out in pieces of 4 KB, not as one command, because
 *      4 KB is the size proven on the console: 5,600 4 KB writes read back
 *      intact (DosAT). Larger pieces are untested: one savestate test written
 *      in 32 KB writes failed, but that test had a separate bug, so it proves
 *      nothing either way. Raise SD_WR_PIECE only after testing on the
 *      console.
 *
 * ORIGIN AND RESULTS
 *   From DosAT's sd_fread/sd_fwrite (julenvitoria/dosat-retro-go-sd), as used
 *   in julenvitoria/scummvm-retro-go-sd (src/sd_onecmd.c, the full version
 *   with counters). On the console: a 4 KB write 11.3 ms -> 3.5 ms (DosAT);
 *   reading the card at 3.12 MB/s instead of 1.79 MB/s (ScummVM, 16 KB reads).
 *
 * LICENSE
 *   MIT (see LICENSE in this folder), whatever the license of the rest of
 *   the repository it comes from: copy it into any core.
 */
#ifndef SD_ONECMD_H
#define SD_ONECMD_H

#include <stdio.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* fread(buf, 1, n, f) with a single card command when n >= the FILE's buffer */
size_t sd_fread(void *buf, size_t n, FILE *f);

/* fwrite(buf, 1, n, f) with one card command per 4 KB when n > the FILE's buffer */
size_t sd_fwrite(const void *buf, size_t n, FILE *f);

#ifdef __cplusplus
}
#endif

#endif /* SD_ONECMD_H */
