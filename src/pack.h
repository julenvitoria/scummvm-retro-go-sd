/* Resource packs of SCUMM v7 data files too big for the flash: src/pack.c */
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	uint32_t magic, version;
	uint32_t src_size, src_sum;   /* the data file it was made from */
	uint32_t count, data_off;     /* entries; where the blocks start */
	uint32_t total;               /* the pack's size */
	uint32_t reserved;            /* PACK_SCUMM7 (0 in the packs made before there were kinds) or PACK_SKY */
} pack_head_t;

typedef struct {
	uint32_t src;                 /* where the block (its 8-byte header) is in the data file */
	uint32_t size;                /* the block's size, header included */
	uint32_t pack;                /* where it is in the pack */
} pack_entry_t;

#define PACK_SCUMM7 1                 /* a SCUMM v7 data file's blocks but its sounds */
#define PACK_SKY    2                 /* Beneath a Steel Sky's sky.dsk: its files but the speech, unpacked */
#define PACK_SWORD2 3                 /* a Broken Sword II cluster's resources but its bigger sounds */
#define PACK_SWORD1 4                 /* a Broken Sword cluster as it is: the pack on the card is only the
                                         table of its resources, its blocks are the cluster's own bytes
                                         (svm_pack_read) -- so that it goes into the flash in pieces */
#define SVM_SWORD2_WAV_IN_PACK (16u << 10)   /* a sound effect bigger than this stays on the card */
#define SVM_SWORD2_PACKED (4u << 20)          /* a cluster bigger than this gets a pack (the others go in whole) */
int svm_pack_candidate(const char *path, uint32_t size);   /* 0, or the kind of pack this file gets */
int svm_pack_valid(const pack_head_t *h, uint32_t pack_size, const char *src, uint32_t src_size);
int svm_pack_build(const char *src, uint32_t src_size, const char *dst, void (*progress)(int pct));
/* the entry holding bytes [pos, pos + n) of the data file, or NULL */
/* PACK_SKY: file number nr */
const pack_entry_t *svm_pack_file(const pack_head_t *h, uint32_t nr);
const pack_entry_t *svm_pack_find(const pack_head_t *h, uint32_t pos, uint32_t n);

/* A pack goes into the flash in pieces of at most SVM_PACK_PIECE bytes, each where the flash
   has room for it: 38 MB in one piece needed 38 MB free in a row, which a flash with the core
   copied to its middle does not have. A piece starts at an entry, so an entry is never split.
   starts[0] = 0 (the header and the table are in the first piece); returns the number of
   pieces (0: the table could not be read, or more than cap pieces). f: the pack, open. */
#define SVM_PACK_PIECE (8u << 20)
#define SVM_PACK_MAX_PIECES 16
/* (the size in use: SVM_PACK_PIECE, but Broken Sword II's 3 MB -- a piece that does not fit
   before the end of the flash, or before a file in use, goes after it and leaves that room
   unused, up to a piece's size each time; with 8 MB pieces the last zone (36.7 MB) and the
   common part (16.3 MB) did not fit a 64 MB flash, 3 MB short) */
extern uint32_t svm_pack_piece;
int svm_pack_split(void *f, const pack_head_t *h, uint32_t *starts, int cap);
/* n bytes of the pack from offset off: from its file f, or -- PACK_SWORD1 -- its table from f
   and the rest from the cluster, src (open; NULL for the other kinds). 1: read */
int svm_pack_read(void *f, void *src, const pack_head_t *h, uint32_t off, void *buf, uint32_t n);
/* where offset off of the pack is in memory (plat_map_pack()'s pack: platform_*.c) */
const void *plat_pack_ptr(const pack_head_t *h, uint32_t off);

#ifdef __cplusplus
}
#endif

/* A file kept in the flash XORed with a fixed byte whatever its contents, by name: Soltys'
   vol.dat (CGE, every byte ^ 0xA5), so that its sprites are drawn from the flash. 0: none. */
static inline uint8_t svm_fixed_key(const char *name)
{
	const char *b = name;
	for (const char *q = name; *q; q++) if (*q == '/' || *q == '\\') b = q + 1;
	static const char want[] = "vol.dat";
	for (int i = 0; ; i++) {
		char c = b[i];
		if (c >= 'A' && c <= 'Z') c += 32;
		if (c != want[i]) return 0;
		if (!c) return 0xA5;
	}
}
