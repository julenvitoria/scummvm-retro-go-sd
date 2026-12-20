// SPDX-License-Identifier: MIT
// Copyright (c) 2026 julenvitoria
/*
 * Checks sd_onecmd and sd_rdahead against newlib-nano's own stdio, with real
 * files, on a Cortex-M7 in QEMU (mps2-an500) with semihosting: the same C
 * library as the firmware. Every write and read is compared byte for byte with
 * the data it should give, and the calls that reach the file system (_read,
 * _write: one per card command on the console) are counted. See run.sh.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "sd_onecmd.h"
#include "sd_rdahead.h"

/* --- counting what reaches the file system (one card command each on the console) */
static unsigned rd_calls, wr_calls, rd_max, wr_max;
int __real__read(int, void *, size_t);
int __real__write(int, const void *, size_t);
int __wrap__read(int fd, void *b, size_t n)
{
    if (fd > 2) { rd_calls++; if (n > rd_max) rd_max = n; }
    return __real__read(fd, b, n);
}
int __wrap__write(int fd, const void *b, size_t n)
{
    if (fd > 2) { wr_calls++; if (n > wr_max) wr_max = n; }
    return __real__write(fd, b, n);
}
static void count0(void) { rd_calls = wr_calls = rd_max = wr_max = 0; }

/* --- startup: vectors, .bss, semihosting */
extern char __bss_start__[], __bss_end__[], __stack[];
extern void initialise_monitor_handles(void);
int main(void);
void reset(void)
{
    memset(__bss_start__, 0, (size_t)(__bss_end__ - __bss_start__));
    *(volatile uint32_t *)0xE000ED88u |= 0xFu << 20;      /* FPU on */
    __asm volatile ("dsb; isb");
    initialise_monitor_handles();
    exit(main());
}
__attribute__((section(".vectors"), used))
static void *const vectors[2] = { __stack, (void *)reset };

/* --- the test */
#define TOTAL (300u * 1024u)
static unsigned char want[TOTAL], got[TOTAL], ahead[1024];
static int fails;

static void fill(unsigned char *p, size_t n, uint32_t seed)
{
    for (size_t i = 0; i < n; i++) {
        seed = seed * 1103515245u + 12345u;
        p[i] = (unsigned char)(seed >> 16);
    }
}

static void check(const char *what, const unsigned char *a, const unsigned char *b, size_t n)
{
    if (memcmp(a, b, n)) {
        size_t i = 0;
        while (a[i] == b[i]) i++;
        printf("FAIL %s: differs at byte %u\n", what, (unsigned)i);
        fails++;
    } else
        printf("ok   %s (%u bytes)\n", what, (unsigned)n);
}

/* sizes that cross 1 KB and 4 KB, small ones in between, a large one first */
static const size_t sizes[] = { 70000, 1, 7, 1023, 1024, 1025, 3, 4095, 4096, 4097, 8192,
                                12345, 2, 65536, 100, 40000, 1500, 9 };
#define NSIZES (sizeof sizes / sizeof sizes[0])

static size_t write_file(const char *path, int onecmd)
{
    FILE *f = fopen(path, "wb");
    size_t at = 0, i = 0;
    if (!f) { printf("FAIL cannot create %s\n", path); fails++; return 0; }
    while (at < TOTAL) {
        size_t n = sizes[i++ % NSIZES];
        if (n > TOTAL - at) n = TOTAL - at;
        size_t w = onecmd ? sd_fwrite(want + at, n, f) : fwrite(want + at, 1, n, f);
        if (w != n) { printf("FAIL write %u of %u at %u\n", (unsigned)w, (unsigned)n, (unsigned)at); fails++; }
        at += n;
    }
    fclose(f);
    return at;
}

static void read_file(const char *path, int onecmd, size_t first)
{
    FILE *f = fopen(path, "rb");
    size_t at = 0, i = 0;
    memset(got, 0, TOTAL);
    if (!f) { printf("FAIL cannot open %s\n", path); fails++; return; }
    if (first) {                                   /* a small read first: the FILE holds the rest of 1 KB */
        at = fread(got, 1, first, f);
    }
    while (at < TOTAL) {
        size_t n = sizes[i++ % NSIZES];
        size_t r = onecmd ? sd_fread(got + at, n, f) : fread(got + at, 1, n, f);
        at += r;
        if (r < n) break;
    }
    char extra;
    if (fread(&extra, 1, 1, f) != 0) { printf("FAIL read past the end\n"); fails++; }
    fclose(f);
    if (at != TOTAL) { printf("FAIL read %u bytes, not %u\n", (unsigned)at, TOTAL); fails++; }
}

int main(void)
{
    char what[96];
    fill(want, TOTAL, 2026);
    printf("newlib %s\n", _NEWLIB_VERSION);

    /* writes: stdio, then sd_fwrite; both read back with plain fread */
    for (int onecmd = 0; onecmd < 2; onecmd++) {
        const char *path = onecmd ? "build/contrib/t_onecmd.bin" : "build/contrib/t_stdio.bin";
        count0();
        write_file(path, onecmd);
        printf("     %s: %u writes to the file system, largest %u bytes\n",
               onecmd ? "sd_fwrite" : "fwrite   ", wr_calls, wr_max);
        read_file(path, 0, 0);
        snprintf(what, sizeof what, "%s: file written as it should be", onecmd ? "sd_fwrite" : "fwrite");
        check(what, want, got, TOTAL);
    }

    /* reads: plain fread, then sd_fread, from a fresh stream and after a small read */
    for (size_t first = 0; first <= 10; first += 10)
        for (int onecmd = 0; onecmd < 2; onecmd++) {
            count0();
            read_file("build/contrib/t_onecmd.bin", onecmd, first);
            printf("     %s (first read %u bytes): %u reads from the file system, largest %u bytes\n",
                   onecmd ? "sd_fread" : "fread   ", (unsigned)first, rd_calls, rd_max);
            snprintf(what, sizeof what, "%s, first read %u bytes", onecmd ? "sd_fread" : "fread", (unsigned)first);
            check(what, want, got, TOTAL);
        }

    /* overwrite in the middle of an existing file (r+b, after fseek), then append */
    {
        FILE *f = fopen("build/contrib/t_onecmd.bin", "r+b");
        static unsigned char part[50000];
        fill(part, sizeof part, 7);
        fseek(f, 12345, SEEK_SET);
        size_t w = sd_fwrite(part, sizeof part, f);
        memcpy(want + 12345, part, sizeof part);
        long tell = ftell(f);
        fclose(f);
        if (w != sizeof part || tell != 12345 + (long)sizeof part) { printf("FAIL r+b write %u, ftell %ld\n", (unsigned)w, tell); fails++; }
        read_file("build/contrib/t_onecmd.bin", 1, 0);
        check("sd_fwrite in the middle (r+b, fseek), read back with sd_fread", want, got, TOTAL);
    }

    /* read-ahead: small reads all over the file, some large, compared with the data */
    {
        FILE *f = fopen("build/contrib/t_onecmd.bin", "rb");
        sd_rdahead_t ra;
        uint32_t seed = 99;
        unsigned bad = 0, reads = 0;
        sd_rdahead_init(&ra, f, ahead, sizeof ahead);
        count0();
        for (long pos = 0; pos < (long)TOTAL; ) {         /* forwards, a few bytes at a time */
            seed = seed * 1103515245u + 12345u;
            size_t n = 1 + (seed >> 16) % 40;
            if (n > TOTAL - (size_t)pos) n = TOTAL - (size_t)pos;
            size_t r = sd_rdahead_read(&ra, pos, got + pos, n);
            reads++;
            if (r != n) bad++;
            pos += (long)n;
        }
        unsigned seq_fs = rd_calls;
        check("sd_rdahead, reads of 1-40 bytes from start to end", want, got, TOTAL);
        printf("     %u reads became %u reads from the file system\n", reads, seq_fs);
        for (int k = 0; k < 3000; k++) {                  /* anywhere, small and large */
            seed = seed * 1103515245u + 12345u;
            long pos = (long)((seed >> 8) % TOTAL);
            seed = seed * 1103515245u + 12345u;
            size_t n = (seed >> 20) % 3 ? 1 + (seed >> 16) % 64 : 1 + (seed >> 12) % 9000;
            if (n > TOTAL - (size_t)pos) n = TOTAL - (size_t)pos;
            memset(got, 0, n);
            if (sd_rdahead_read(&ra, pos, got, n) != n || memcmp(got, want + pos, n)) bad++;
        }
        unsigned char c;
        if (sd_rdahead_read(&ra, TOTAL, &c, 1) != 0) bad++;   /* at the end: nothing */
        fclose(f);
        if (bad) { printf("FAIL sd_rdahead: %u wrong reads\n", bad); fails++; }
        else printf("ok   sd_rdahead, 3000 reads anywhere and one past the end\n");
    }

    printf(fails ? "RESULT: FAIL (%d)\n" : "RESULT: PASS\n", fails);
    return fails != 0;
}
