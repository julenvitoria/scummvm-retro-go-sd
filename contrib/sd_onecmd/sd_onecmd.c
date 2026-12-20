// SPDX-License-Identifier: MIT
// Copyright (c) 2026 julenvitoria
/*
 * sd_onecmd -- one SD card command per large fread()/fwrite(). See sd_onecmd.h
 * for what it does, how to use it, the two warnings and the license.
 *
 * How it works (newlib-nano's FILE):
 *  - READ: what the FILE already holds (_r bytes at _p) is copied out first;
 *    then the FILE's buffer is pointed at the rest of the caller's memory,
 *    fread() refills it with ONE f_read of that size, and the original buffer
 *    (_bf._base, _p, _bf._size) goes back with _r = 0. fclose() frees
 *    _bf._base, so the original pointer is ALWAYS restored.
 *  - WRITE: what the FILE holds is flushed first; then each 4 KB piece of the
 *    caller's block is handed over as a FULL buffer and fflush() writes it.
 *    Nothing is copied and nothing is stored through `buf`.
 *  - A FILE has no buffer until its first read or write, so on a stream just
 *    opened one byte goes through stdio first to make it.
 */
#include <stdint.h>
#include <string.h>
#include "sd_onecmd.h"

/* Size of each card command when writing (see warning 2 in sd_onecmd.h). */
#ifndef SD_WR_PIECE
#define SD_WR_PIECE 4096u
#endif

/*
 * fflush(). Code built into the firmware calls it directly. A core built with
 * the Retro-Go SD core SDK reaches libc through the firmware ABI, and fflush()
 * is not one of the calls the SDK bridges by name, so it goes through
 * gw_firmware_abi(). That is chosen when the build defines SD_ONECMD_SDK_CORE,
 * or GNW_CORE_ENTRY_TARGET (which every SDK core's Makefile defines).
 */
#if defined(SD_ONECMD_SDK_CORE) || defined(GNW_CORE_ENTRY_TARGET)
#include "retro-go/gw_firmware_abi.h"
#define sd_fflush(f) (gw_firmware_abi()->fflush(f))
#else
#define sd_fflush(f) fflush(f)
#endif

/*
 * Whole writes only when the card is on SPI1, and never from memory-mapped
 * external flash. Needed on the real console:
 *  - The card can be wired two ways. On the usual one it is on SPI1. On the
 *    other (the card on the external flash's pins) the firmware writes sector
 *    by sector whatever it is given, so a whole write gains nothing there, and
 *    it has never been tested on that wiring: writes stay on stdio, which is
 *    known to work on both.
 *  - On that second wiring the external flash leaves the bus while the card
 *    is written, so the data must not be read from it (0x90000000 up). stdio
 *    copies it into the FILE's buffer in RAM first, so stdio is safe; a whole
 *    write is not.
 * RCC APB2ENR, bit SPI1EN, says SPI1 is in use (the same test DosAT makes). An
 * emulator that does not model RCC can define SD_ONECMD_SPI1() as 1.
 */
#ifndef SD_ONECMD_SPI1
#define SD_ONECMD_SPI1() ((*(volatile uint32_t *)0x58024550u & (1u << 12)) != 0)
#endif
#define SD_XIP_FLASH 0x90000000u

size_t sd_fread(void *buf, size_t n, FILE *f)
{
    unsigned char *q = (unsigned char *)buf;
    size_t had = 0, m = n, done;

    if (!f->_bf._base && n > 1024u && !(f->_flags & (__SNBF | __SWR))) {
        if (fread(q, 1, 1, f) != 1)             /* makes the buffer; EOF or an error */
            return 0;
        had = 1;
        q++;
        m--;
    }
    unsigned char *base = f->_bf._base;
    int size = f->_bf._size;
    if (m < (size_t)size || !base || (f->_flags & (__SNBF | __SWR))
            || f->_r < 0 || (size_t)f->_r >= m)
        return had + fread(q, 1, m, f);         /* small, or stdio already has it */

    done = 0;
    if (f->_r) {                                /* what the FILE already holds */
        done = (size_t)f->_r;
        memcpy(q, f->_p, done);
        f->_r = 0;
    }
    f->_bf._base = f->_p = q + done;
    f->_bf._size = (int)(m - done);
    done += fread(q + done, 1, m - done, f);    /* ONE f_read */
    f->_bf._base = f->_p = base;                /* always: fclose() frees it */
    f->_bf._size = size;
    f->_r = 0;
    return had + done;
}

size_t sd_fwrite(const void *buf, size_t n, FILE *f)
{
    const unsigned char *q = (const unsigned char *)buf;
    size_t had = 0, m = n, done;
    int rc;

    if (n <= 1024u || (uintptr_t)buf >= SD_XIP_FLASH || !SD_ONECMD_SPI1()
            || (f->_flags & (__SNBF | __SLBF | __SRD)) || !(f->_flags & __SWR))
        return fwrite(buf, 1, n, f);
    if (!f->_bf._base) {
        if (fwrite(q, 1, 1, f) != 1)            /* makes the buffer */
            return 0;
        had = 1;
        q++;
        m--;
    }
    unsigned char *base = f->_bf._base;
    int size = f->_bf._size;
    if (!base || m <= (size_t)size)
        return had + fwrite(q, 1, m, f);
    if (f->_p != base && sd_fflush(f) != 0)
        return had;                             /* what it held did not go out */

    f->_flags &= ~__SEOF;
    done = 0;
    rc = 0;
    while (rc == 0 && m - done >= (size_t)size + 1) {
        size_t k = m - done > SD_WR_PIECE ? SD_WR_PIECE : m - done;
        f->_bf._base = (unsigned char *)(uintptr_t)(q + done);
        f->_bf._size = (int)k;
        f->_p = f->_bf._base + k;               /* a full buffer of k bytes */
        f->_r = f->_w = 0;
        rc = sd_fflush(f);                      /* ONE f_write */
        f->_bf._base = f->_p = base;            /* always: fclose() frees it */
        f->_bf._size = f->_w = size;
        if (rc == 0)
            done += k;
    }
    if (rc == 0 && done < m)                    /* a tail of one buffer or less */
        done += fwrite(q + done, 1, m - done, f);
    return had + done;
}
