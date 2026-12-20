// SPDX-License-Identifier: MIT
// Copyright (c) 2026 julenvitoria
/*
 * sd_rdahead -- optional read-ahead buffer on top of sd_onecmd.
 *
 * For a core that reads a file a few bytes at a time (resource loaders often
 * do): every fread() crosses into the firmware, even when newlib's 1 KB buffer
 * already holds the bytes. sd_rdahead_read() serves small reads from a buffer
 * of the caller's, and refills it with ONE sd_fread() from where the read
 * starts. Reads at least as large as the buffer go straight to sd_fread().
 *
 * In ScummVM, making King's Quest V's resource pack on the console: 8.5
 * million reads of a few bytes became 20,685, and the time spent reading went
 * from 15.2 s to 8.9 s with a 1 KB buffer (2 and 4 KB were no faster).
 *
 * Optional: sd_onecmd.c works without it. To leave it out, do not build
 * sd_rdahead.c.
 *
 * Usage:
 *     static unsigned char ahead[1024];
 *     sd_rdahead_t ra;
 *     sd_rdahead_init(&ra, f, ahead, sizeof ahead);
 *     n = sd_rdahead_read(&ra, pos, dst, len);   // like fseek(f, pos) + fread
 *     sd_rdahead_drop(&ra);   // after writing to f or using f directly
 *
 * The FILE is the caller's: open and close it as usual. While a reader uses
 * it, read the file only through sd_rdahead_read(), or call sd_rdahead_drop()
 * before going back to it. License: MIT, as sd_onecmd.h.
 */
#ifndef SD_RDAHEAD_H
#define SD_RDAHEAD_H

#include <stdio.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    FILE *f;
    unsigned char *buf;
    size_t size;
    long at;        /* the buffer holds len bytes of the file from offset at */
    size_t len;
    long pos;       /* where the FILE is now; -1 not known */
} sd_rdahead_t;

void sd_rdahead_init(sd_rdahead_t *ra, FILE *f, void *buf, size_t size);

/* Reads n bytes from offset pos into dst; returns how many (less at the end
   of the file or on an error). */
size_t sd_rdahead_read(sd_rdahead_t *ra, long pos, void *dst, size_t n);

/* Forgets the buffer and where the FILE is. */
void sd_rdahead_drop(sd_rdahead_t *ra);

#ifdef __cplusplus
}
#endif

#endif /* SD_RDAHEAD_H */
