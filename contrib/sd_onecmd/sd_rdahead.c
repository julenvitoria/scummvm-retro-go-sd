// SPDX-License-Identifier: MIT
// Copyright (c) 2026 julenvitoria
/*
 * sd_rdahead -- optional read-ahead buffer on top of sd_onecmd. See
 * sd_rdahead.h.
 */
#include <string.h>
#include "sd_onecmd.h"
#include "sd_rdahead.h"

void sd_rdahead_init(sd_rdahead_t *ra, FILE *f, void *buf, size_t size)
{
    ra->f = f;
    ra->buf = (unsigned char *)buf;
    ra->size = size;
    sd_rdahead_drop(ra);
}

void sd_rdahead_drop(sd_rdahead_t *ra)
{
    ra->at = 0;
    ra->len = 0;
    ra->pos = -1;
}

size_t sd_rdahead_read(sd_rdahead_t *ra, long pos, void *dst, size_t n)
{
    unsigned char *d = (unsigned char *)dst;
    size_t done = 0;

    while (done < n) {
        long p = pos + (long)done;
        size_t want = n - done;

        if (p >= ra->at && p < ra->at + (long)ra->len) {    /* in the buffer */
            size_t k = (size_t)(ra->at + (long)ra->len - p);
            if (k > want)
                k = want;
            memcpy(d + done, ra->buf + (p - ra->at), k);
            done += k;
            continue;
        }
        if (ra->pos != p) {
            if (fseek(ra->f, p, SEEK_SET) != 0) {
                ra->pos = -1;
                break;
            }
            ra->pos = p;
        }
        if (want >= ra->size) {                 /* large: straight in, one command */
            size_t k = sd_fread(d + done, want, ra->f);
            ra->pos += (long)k;
            done += k;
            break;
        }
        ra->at = p;                             /* refill: ONE read of the buffer's size */
        ra->len = sd_fread(ra->buf, ra->size, ra->f);
        ra->pos += (long)ra->len;
        if (!ra->len)
            break;
    }
    return done;
}
