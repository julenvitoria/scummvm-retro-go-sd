/*
 * Resource packs: what a SCUMM v7 data file too big for the external flash (Full Throttle's
 * FT.LA1: 152 MB, The Dig's DIG.LA1) holds besides its sounds, copied once into a file of its
 * own next to it on the card -- <file>.gwpack, ~28 MB for FT -- which is then cached in the
 * flash like the game's other files.
 *
 * The engine still reads the data file on the card; the stream it reads it through (src/
 * gw_system.cpp) serves every read that falls inside a packed block from the flash instead,
 * and gwDirectResource() hands out the block where it lies, so rooms, costumes (FT's run to
 * 550 KB each), scripts and charsets are used in place, as v4-v6 resources are from a cached
 * data file. The sounds (120 MB in FT) stay on the card: the engine streams them
 * (patches/scummvm-slim.patch, imuse_digi).
 *
 * Layout (little endian):
 *   pack_head_t
 *   pack_entry_t[count]   sorted by 'src': where each block starts in the data file
 *   the blocks, each from its 8-byte header (tag, size) on, at 4-byte aligned offsets
 *
 * A pack is rebuilt when its header does not match the data file (size, a checksum of its
 * first 4 KB -- the room offsets table), or when the file was cut short.
 */
#include "platform.h"
#include "pack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define PACK_MAGIC   0x4b505747u            /* "GWPK" */
#define PACK_VERSION 1u                 /* Beneath a Steel Sky's pack */
#define PACK_VERSION_SCUMM7 2u          /* 2: blocks after a run of junk in an LFLF are packed too */
#define PACK_VERSION_SWORD2 3u
#define PACK_VERSION_SWORD1 4u
#define COPY_CHUNK   (16u << 10)

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

static int read_at(void *f, uint32_t off, void *buf, uint32_t n)
{
	return plat_fseek(f, (int32_t)off, 0) && plat_fread(buf, n, f) == n;
}

/* the blocks an LFLF of a SCUMM v7 data file holds */
static int child_tag(const uint8_t *t)
{
	static const char tags[][5] = { "ROOM", "SCRP", "SOUN", "AKOS", "CHAR", "RMIM", "RMDA", "COST", "OBIM", "OBCD" };
	for (unsigned i = 0; i < sizeof tags / sizeof *tags; i++)
		if (!memcmp(t, tags[i], 4)) return 1;
	return 0;
}

/* the first offset from 'from' on where a block that fits before 'end' starts, or 'end' */
static uint32_t resync(void *f, uint32_t from, uint32_t end)
{
	static uint8_t buf[4096 + 8];
	for (uint32_t at = from; at + 8 <= end; at += 4096) {
		uint32_t n = end - at < sizeof buf ? end - at : sizeof buf;
		if (!read_at(f, at, buf, n)) return end;
		for (uint32_t i = 0; i + 8 <= n && i < 4096; i++) {
			uint32_t s = be32(buf + i + 4);
			if (child_tag(buf + i) && s >= 8 && s <= end - (at + i)) return at + i;
		}
	}
	return end;
}

/* the data file's fingerprint: its size and the bytes of its first 4 KB */
static int fingerprint(void *f, uint32_t size, uint32_t *sum)
{
	static uint8_t buf[4096];
	uint32_t n = size < sizeof buf ? size : sizeof buf, s = 0x9e3779b9u;
	if (!read_at(f, 0, buf, n)) return 0;
	for (uint32_t i = 0; i < n; i++) s = (s ^ buf[i]) * 16777619u;
	*sum = s;
	return 1;
}

/* "sky.dsk" -> "sky.dnr", in the same case */
static int sky_dnr_path(const char *dsk, char *out, size_t cap)
{
	size_t n = strlen(dsk);
	if (n < 7 || n + 1 > cap || strcasecmp(dsk + n - 7, "sky.dsk")) return 0;
	memcpy(out, dsk, n + 1);
	int up = dsk[n - 1] == 'K';
	out[n - 2] = up ? 'N' : 'n';
	out[n - 1] = up ? 'R' : 'r';
	return 1;
}

/* Broken Sword II: a cluster (paris.clu, 28 MB; pyramid2.clu, 40 MB) is its resources one
   after another and, at the offset its first four bytes give, a table of where each one is
   and how long (8 bytes each). The game's zones are whole clusters, which went into the flash
   in one piece each: Paris found no 28 MB free in a row in a flash that already held the
   common part. Its pack is every resource but the sound effects over 16 KB (3.5 MB of
   pyramid2, played from the card as they are needed), and goes in in pieces as the others do.
   The music and speech files are .clu too, of another kind: never packed. */
static uint32_t le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static int clu_name(const char *path)
{
	size_t n = strlen(path);
	const char *b = path + n;
	while (b > path && b[-1] != '/' && b[-1] != '\\') b--;
	return n > 4 && !strcasecmp(path + n - 4, ".clu") && strncasecmp(b, "music", 5) && strncasecmp(b, "speech", 6);
}
static int clu_table(void *f, uint32_t size, uint32_t *off, uint32_t *count)
{
	uint8_t b[8];
	if (!read_at(f, 0, b, 4)) return 0;
	*off = le32(b);
	if (*off < 4 || *off >= size || (size - *off) % 8) return 0;
	*count = (size - *off) / 8;
	if (!read_at(f, *off, b, 8)) return 0;
	return le32(b) < size && le32(b + 4) <= size;
}
/* Broken Sword: swordres.rif, next to the cluster, lists every cluster's resources (where
   and how long); the cluster itself has no table. The entries of the cluster 'path', sorted,
   in *out (malloc); 0: not one of that game's clusters. count_only: just whether it is. */
static void *rif_open(const char *clu)
{
	char p[330];
	size_t n = strlen(clu);
	if (n < 5 || n >= 300 || strcasecmp(clu + n - 4, ".clu")) return NULL;
	const char *b = clu + n;
	while (b > clu && b[-1] != '/' && b[-1] != '\\') b--;
	static const char *const names[] = { "SWORDRES.RIF", "swordres.rif", "Swordres.rif" };
	for (int i = 0; i < 3; i++) {
		snprintf(p, sizeof p, "%.*s%s", (int)(b - clu), clu, names[i]);
		if (!plat_stat(p).exists) continue;      /* (asked first: a failed open goes to the log) */
		void *f = plat_fopen(p, "rb");
		if (f) return f;
	}
	return NULL;
}
static int by_src(const void *a, const void *b);
static int sword1_entries(const char *clu, uint32_t clu_size, pack_entry_t **out, uint32_t *count)
{
	void *f = rif_open(clu);
	if (!f) return 0;
	size_t n = strlen(clu);
	const char *b = clu + n;
	while (b > clu && b[-1] != '/' && b[-1] != '\\') b--;
	size_t bl = n - 4 - (size_t)(b - clu);
	uint8_t w[8], label[32];
	uint32_t *ci = NULL, *gi = NULL, *ri = NULL, cap = 0, cnt = 0;
	pack_entry_t *e = NULL;
	int ok = 0, found = 0;
	if (plat_fread(w, 4, f) != 4) goto done;
	uint32_t nclu = le32(w);
	if (!nclu || nclu > 4096) goto done;
	ci = (uint32_t *)malloc(nclu * 4);
	if (!ci || plat_fread(ci, nclu * 4, f) != nclu * 4) goto done;
	for (uint32_t c = 0; c < nclu && !found; c++) {
		if (!ci[c]) continue;
		if (plat_fread(label, 32, f) != 32 || plat_fread(w, 4, f) != 4) goto done;
		label[31] = 0;
		uint32_t ngrp = le32(w);
		if (ngrp > 65536) goto done;
		int mine = strlen((char *)label) == bl && !strncasecmp((char *)label, b, bl);
		free(gi);
		gi = (uint32_t *)malloc(ngrp * 4 + 4);
		if (!gi || plat_fread(gi, ngrp * 4, f) != ngrp * 4) goto done;
		for (uint32_t g = 0; g < ngrp; g++) {
			if (!gi[g]) continue;
			if (plat_fread(w, 4, f) != 4) goto done;
			uint32_t nres = le32(w);
			if (nres > 65536) goto done;
			free(ri);
			ri = (uint32_t *)malloc(nres * 4 + 4);
			if (!ri || plat_fread(ri, nres * 4, f) != nres * 4) goto done;
			for (uint32_t r = 0; r < nres; r++) {
				if (!ri[r]) continue;
				if (plat_fread(w, 8, f) != 8) goto done;
				uint32_t off = le32(w), len = le32(w + 4);
				if (!mine || !len || off >= clu_size || len > clu_size - off) continue;
				if (cnt == cap) {
					cap = cap ? cap * 2 : 256;
					pack_entry_t *ne = (pack_entry_t *)realloc(e, cap * sizeof *e);
					if (!ne) goto done;
					e = ne;
				}
				e[cnt].src = off;
				e[cnt].size = len;
				e[cnt].pack = 0;
				cnt++;
			}
		}
		if (mine) found = 1;
	}
	if (!found || !cnt) goto done;
	qsort(e, cnt, sizeof *e, by_src);
	/* (one resource listed twice, or one inside another: one entry -- the table is searched
	   for the entry that holds a read whole) */
	uint32_t k = 0;
	for (uint32_t i = 1; i < cnt; i++) {
		if (e[i].src < e[k].src + e[k].size) {
			uint32_t end = e[i].src + e[i].size;
			if (end > e[k].src + e[k].size) e[k].size = end - e[k].src;
		} else e[++k] = e[i];
	}
	cnt = k + 1;
	ok = 1;
done:
	plat_fclose(f);
	free(ci); free(gi); free(ri);
	if (ok && out) { *out = e; *count = cnt; }
	else { free(e); if (ok && count) *count = cnt; }
	return ok;
}
static int sword1_clu(const char *path, uint32_t size)
{
	void *f = rif_open(path);
	if (!f) return 0;
	plat_fclose(f);
	uint32_t n = 0;
	return sword1_entries(path, size, NULL, &n);
}

static int by_src(const void *a, const void *b)
{
	uint32_t x = ((const pack_entry_t *)a)->src, y = ((const pack_entry_t *)b)->src;
	return x < y ? -1 : x > y;
}

int svm_pack_candidate(const char *path, uint32_t size)
{
	if (sword1_clu(path, size)) return PACK_SWORD1;
	if (clu_name(path)) {
		uint32_t off, count;
		void *c = plat_fopen(path, "rb");
		if (!c) return 0;
		int ok = clu_table(c, size, &off, &count);
		plat_fclose(c);
		return ok ? PACK_SWORD2 : 0;
	}
	char dnr[320];
	if (sky_dnr_path(path, dnr, sizeof dnr)) {      /* Beneath a Steel Sky's data file */
		void *d = plat_fopen(dnr, "rb");
		if (!d) return 0;
		plat_fclose(d);
		return PACK_SKY;
	}
	uint8_t h[8];
	void *f = plat_fopen(path, "rb");
	if (!f) return 0;
	int ok = plat_fread(h, 8, f) == 8 && !memcmp(h, "LECF", 4) && be32(h + 4) == size;
	plat_fclose(f);
	return ok ? PACK_SCUMM7 : 0;
}

int svm_pack_valid(const pack_head_t *h, uint32_t pack_size, const char *src, uint32_t src_size)
{
	char dnr[320];
	uint32_t version = sky_dnr_path(src, dnr, sizeof dnr) ? PACK_VERSION : clu_name(src) ? PACK_VERSION_SWORD2 : PACK_VERSION_SCUMM7;
	if (h->magic == PACK_MAGIC && h->version == PACK_VERSION_SWORD1) {
		/* (the file is the table alone; the pack, the table and the cluster after it) */
		if (h->reserved != PACK_SWORD1 || pack_size != h->data_off || h->total != h->data_off + src_size) return 0;
		version = PACK_VERSION_SWORD1;
		pack_size = h->total;
	}
	if (pack_size < sizeof *h || h->magic != PACK_MAGIC || h->version != version ||
	    h->src_size != src_size || h->total != pack_size || !h->count ||
	    h->data_off != sizeof *h + h->count * sizeof(pack_entry_t))
		return 0;
	void *f = plat_fopen(src, "rb");
	if (!f) return 0;
	uint32_t sum = 0;
	int ok = fingerprint(f, src_size, &sum) && sum == h->src_sum;
	plat_fclose(f);
	return ok;
}

static int sky_build(const char *src, uint32_t src_size, const char *dst, void (*progress)(int pct));

int svm_pack_build(const char *src, uint32_t src_size, const char *dst, void (*progress)(int pct))
{
	char dnr[320];
	if (sky_dnr_path(src, dnr, sizeof dnr)) return sky_build(src, src_size, dst, progress);
	pack_head_t h;
	pack_entry_t *e = NULL;
	uint8_t *buf = NULL;
	void *in = NULL, *out = NULL;
	uint32_t count = 0, cap = 0, total = 0;
	int ok = 0;

	memset(&h, 0, sizeof h);
	in = plat_fopen(src, "rb");
	if (!in || !fingerprint(in, src_size, &h.src_sum)) goto done;

	if (sword1_clu(src, src_size)) {
		/* Broken Sword: the table alone -- each resource where it is in the cluster, after it */
		if (!sword1_entries(src, src_size, &e, &count)) goto done;
		h.magic = PACK_MAGIC;
		h.version = PACK_VERSION_SWORD1;
		h.reserved = PACK_SWORD1;
		h.src_size = src_size;
		h.count = count;
		h.data_off = sizeof h + count * sizeof *e;
		h.total = h.data_off + src_size;
		for (uint32_t i = 0; i < count; i++) e[i].pack = h.data_off + e[i].src;
		out = plat_fopen(dst, "wb");
		if (!out || plat_fwrite(&h, sizeof h, out) != sizeof h ||
		    plat_fwrite(e, count * sizeof *e, out) != count * sizeof *e) goto done;
		if (progress) progress(100);
		ok = 1;
		goto done;
	}

	uint8_t hd[8];
	uint32_t o = 8;
	const int clu = clu_name(src);
	if (clu) {
		/* Broken Sword II: the cluster's resources (above), in the order they lie in it */
		uint32_t off, n;
		if (!clu_table(in, src_size, &off, &n)) goto done;
		e = (pack_entry_t *)malloc(n * sizeof *e);
		if (!e) goto done;
		for (uint32_t i = 0; i < n; i++) {
			if (!read_at(in, off + i * 8, hd, 8)) goto done;
			uint32_t pos = le32(hd), len = le32(hd + 4);
			if (!len || pos >= off || len > off - pos) continue;
			uint8_t type;
			if (!read_at(in, pos, &type, 1)) goto done;
			if (type == 11 && len > SVM_SWORD2_WAV_IN_PACK) continue;       /* (WAV_FILE) */
			e[count].src = pos;
			e[count].size = len;
			count++;
			if (progress && !(i & 63)) progress(0);
		}
		qsort(e, count, sizeof *e, by_src);
		o = src_size;
	}
	/* the blocks: every child of every LFLF (one room's resources) but its sounds */
	while (o + 8 <= src_size) {
		if (!read_at(in, o, hd, 8)) goto done;
		uint32_t sz = be32(hd + 4);
		if (sz < 8 || o + sz > src_size) break;
		if (!memcmp(hd, "LFLF", 4)) {
			uint32_t p = o + 8;
			while (p + 8 <= o + sz) {
				if (!read_at(in, p, hd, 8)) goto done;
				uint32_t s = be32(hd + 4);
				if (s < 8 || p + s > o + sz || !child_tag(hd)) {
					/* Full Throttle's room 88 has 34 KB of junk after a script, where the walk
					   lost the three costumes behind it (one of them 229 KB, loaded into the heap
					   instead): look for the next block that fits */
					p = resync(in, p + 1, o + sz);
					continue;
				}
				if (memcmp(hd, "SOUN", 4)) {
					if (count == cap) {
						cap = cap ? cap * 2 : 512;
						pack_entry_t *ne = (pack_entry_t *)realloc(e, cap * sizeof *e);
						if (!ne) goto done;
						e = ne;
					}
					e[count].src = p;
					e[count].size = s;
					count++;
				}
				p += s;
			}
		}
		o += sz;
	}
	if (!count) goto done;

	h.magic = PACK_MAGIC;
	h.version = clu ? PACK_VERSION_SWORD2 : PACK_VERSION_SCUMM7;
	h.reserved = clu ? PACK_SWORD2 : 0;
	h.src_size = src_size;
	h.count = count;
	h.data_off = sizeof h + count * sizeof *e;
	total = h.data_off;
	for (uint32_t i = 0; i < count; i++) {
		e[i].pack = total;
		total += (e[i].size + 3) & ~3u;
	}
	h.total = total;

	buf = (uint8_t *)malloc(COPY_CHUNK);
	out = plat_fopen(dst, "wb");
	if (!buf || !out) goto done;
	/* the header goes in last: a pack cut short (card pulled, battery) is never taken as whole */
	pack_head_t blank;
	memset(&blank, 0, sizeof blank);
	if (plat_fwrite(&blank, sizeof blank, out) != sizeof blank ||
	    plat_fwrite(e, count * sizeof *e, out) != count * sizeof *e) goto done;
	uint32_t done_bytes = 0, step = total / 50 + 1, next = 0;
	for (uint32_t i = 0; i < count; i++) {
		uint32_t left = e[i].size, at = e[i].src;
		if (!plat_fseek(in, (int32_t)at, 0)) goto done;
		while (left) {
			uint32_t n = left < COPY_CHUNK ? left : COPY_CHUNK;
			if (plat_fread(buf, n, in) != n || plat_fwrite(buf, n, out) != n) goto done;
			left -= n;
			done_bytes += n;
		}
		uint32_t pad = ((e[i].size + 3) & ~3u) - e[i].size;
		static const uint8_t zero[4];
		if (pad && plat_fwrite(zero, pad, out) != pad) goto done;
		if (progress && done_bytes >= next) {
			progress((int)((uint64_t)done_bytes * 100 / total));
			next = done_bytes + step;
		}
	}
	if (!plat_fseek(out, 0, 0) || plat_fwrite(&h, sizeof h, out) != sizeof h) goto done;
	ok = 1;
done:
	if (out) plat_fclose(out);
	if (in) plat_fclose(in);
	free(buf);
	free(e);
	return ok;
}

uint32_t svm_pack_piece = SVM_PACK_PIECE;

int svm_pack_read(void *f, void *src, const pack_head_t *h, uint32_t off, void *buf, uint32_t n)
{
	uint8_t *d = (uint8_t *)buf;
	if (h->reserved != PACK_SWORD1 || !src) return read_at(f, off, d, n);
	if (off < h->data_off) {
		uint32_t k = h->data_off - off < n ? h->data_off - off : n;
		if (!read_at(f, off, d, k)) return 0;
		off += k; d += k; n -= k;
	}
	return !n || read_at(src, off - h->data_off, d, n);
}

int svm_pack_split(void *f, const pack_head_t *h, uint32_t *starts, int cap)
{
	pack_entry_t e[64];
	int n = 1;
	uint32_t start = 0;
	starts[0] = 0;
	if (h->data_off > svm_pack_piece || !plat_fseek(f, (int32_t)sizeof *h, 0)) return 0;
	for (uint32_t i = 0; i < h->count;) {
		uint32_t k = h->count - i < 64 ? h->count - i : 64;
		if (plat_fread(e, k * sizeof *e, f) != k * sizeof *e) return 0;
		for (uint32_t j = 0; j < k; j++) {
			uint32_t end = e[j].pack + (h->reserved == PACK_SWORD1 ? e[j].size : (e[j].size + 3) & ~3u);   /* (the cluster's own bytes: not padded) */
			if (e[j].pack < start || end > h->total) return 0;   /* not in order: not a pack of ours */
			if (end - start > svm_pack_piece && e[j].pack > start) {
				if (n == cap) return 0;
				starts[n++] = start = e[j].pack;
			}
		}
		i += k;
	}
	return n;
}

const pack_entry_t *svm_pack_find(const pack_head_t *h, uint32_t pos, uint32_t n)
{
	const pack_entry_t *e = (const pack_entry_t *)(h + 1);
	uint32_t lo = 0, hi = h->count;
	while (lo < hi) {                        /* the last entry starting at or before pos */
		uint32_t mid = (lo + hi) / 2;
		if (e[mid].src <= pos) lo = mid + 1;
		else hi = mid;
	}
	if (!lo) return NULL;
	const pack_entry_t *k = &e[lo - 1];
	return pos + n <= k->src + k->size ? k : NULL;
}

/* ------------------------------------------------------------------ Beneath a Steel Sky
 *
 * sky.dsk (72 MB with speech) holds 5099 files, most of them packed (RNC ProPack, method 1);
 * the engine loads each one whole, unpacked: animations of up to 1 MB, sprite sets of 580 KB.
 * Its pack holds every file but the speech (numbers 50000-58999: small, read from the card),
 * unpacked, exactly as Disk::loadFile() would hand it out: ~37 MB, used where it lies.
 *
 * The entries' 'src' is the file's number, 'size' what loadFile() returns for it.
 */

static uint32_t le16(const uint8_t *p) { return p[0] | p[1] << 8; }

/* RNC method 1, after ScummVM's common/compression/rnc_deco.cpp, but neither the packed file
   (up to 400 KB) nor the unpacked one (up to 1 MB) is ever whole in memory: the input comes
   through an 8 KB buffer and the output goes through a 64 KB window (matches reach back 32 KB) */
#define RNC_IN (8u << 10)
typedef struct {
	uint8_t *ibuf;                /* RNC_IN bytes; 'src' is ibuf + ipos */
	uint32_t ipos, ihave, ifile;  /* ifile: bytes of the packed file still on the card */
	void *inf;
	int32_t left;
	uint16_t bl, bh;
	uint8_t bc;
	uint16_t raw[64], pos[64], len[64];
	uint8_t *win;                 /* 65536 bytes */
	uint32_t out;                 /* bytes unpacked so far */
	void *f;                      /* where they go */
	uint16_t crc;
	int err;
} rnc_t;

static uint16_t g_crc[256];

static void rnc_crc_init(void)
{
	if (g_crc[1]) return;
	for (unsigned i = 0; i < 256; i++) {
		uint16_t t = (uint16_t)i;
		for (int k = 0; k < 8; k++) t = (t & 1) ? (uint16_t)((t >> 1) ^ 0xa001) : (uint16_t)(t >> 1);
		g_crc[i] = t;
	}
}

static void rnc_flush(rnc_t *r, uint32_t n)       /* the last n bytes: one piece of the window */
{
	uint32_t at = (r->out - n) & 0xffff;
	if (n && plat_fwrite(r->win + at, n, r->f) != n) r->err = 1;
}

static inline void rnc_put(rnc_t *r, uint8_t b)
{
	r->win[r->out & 0xffff] = b;
	r->crc = (uint16_t)(g_crc[(r->crc ^ b) & 0xff] ^ (r->crc >> 8));
	if ((++r->out & 0x3fff) == 0) rnc_flush(r, 0x4000);
}

/* at least k bytes (k <= 4096) at the input position, when the file has that many left */
static const uint8_t *rnc_need(rnc_t *r, uint32_t k)
{
	if (r->ihave - r->ipos < k && r->ifile) {
		uint32_t tail = r->ihave - r->ipos;
		memmove(r->ibuf, r->ibuf + r->ipos, tail);
		uint32_t n = RNC_IN - 8 - tail;
		if (n > r->ifile) n = r->ifile;
		if (plat_fread(r->ibuf + tail, n, r->inf) != n) r->err = 1;
		r->ifile -= n;
		r->ipos = 0;
		r->ihave = tail + n;
		memset(r->ibuf + r->ihave, 0, 8);
	}
	return r->ibuf + r->ipos;
}

static uint16_t rnc_bits(rnc_t *r, uint8_t amount)
{
	uint32_t h = r->bh, l = r->bl, rem;
	int c = r->bc;
	uint16_t ret = (uint16_t)(((1u << amount) - 1) & l);
	c -= amount;
	if (c < 0) {
		c += amount;
		rem = (h << (16 - c)) & 0xffff;
		h >>= c;
		l >>= c;
		l |= rem;
		r->ipos += 2;
		r->left -= 2;
		const uint8_t *src = rnc_need(r, 2);
		if (r->left <= 0) h = 0;
		else if (r->left == 1) h = *src;
		else h = le16(src);
		amount = (uint8_t)(amount - c);
		c = 16 - amount;
	}
	rem = (h << (16 - amount)) & 0xffff;
	r->bh = (uint16_t)(h >> amount);
	r->bl = (uint16_t)((l >> amount) | rem);
	r->bc = (uint8_t)c;
	return ret;
}

static void rnc_table(rnc_t *r, uint16_t *t)
{
	uint16_t n = rnc_bits(r, 5);
	if (!n) return;
	if (n > 16) { r->err = 1; return; }
	uint8_t len[16];
	for (unsigned i = 0; i < n; i++) len[i] = (uint8_t)rnc_bits(r, 4);
	uint16_t code = 0;
	for (unsigned bl = 1; bl < 17; bl++)
		for (unsigned i = 0; i < n; i++)
			if (len[i] == bl) {
				*t++ = (uint16_t)((1u << bl) - 1);
				uint16_t b = (uint16_t)(code >> (16 - bl)), a = 0;
				for (unsigned j = 0; j < bl; j++) a |= (uint16_t)(((b >> j) & 1) << (bl - j - 1));
				*t++ = a;
				t[0x1e] = (uint16_t)((len[i] << 8) | i);
				code = (uint16_t)(code + (1u << (16 - bl)));
			}
}

static uint16_t rnc_value(rnc_t *r, const uint16_t *t)
{
	const uint16_t *end = t + 32;
	uint16_t one, two, v = r->bl;
	do {
		if (t >= end) { r->err = 1; return 0; }
		two = (uint16_t)(*t++ & v);
		one = *t++;
	} while (one != two);
	v = t[0x1e];
	rnc_bits(r, (uint8_t)(v >> 8));
	v &= 0xff;
	if (v >= 2) {
		v--;
		one = rnc_bits(r, (uint8_t)v);
		one |= (uint16_t)(1u << v);
		v = one;
	}
	return v;
}

/* The packed data, n bytes from its "RNC\1" on, is next in 'inf'. Writes the unpacked bytes to
   f; returns how many, or 0 */
static uint32_t rnc_unpack(rnc_t *r, void *inf, uint32_t n, void *f)
{
	r->inf = inf;
	r->ifile = n;
	r->ipos = r->ihave = 0;
	r->err = 0;
	const uint8_t *in = rnc_need(r, 18);
	if (n < 18 || r->err || memcmp(in, "RNC\1", 4)) return 0;
	uint32_t unpack_len = be32(in + 4), pack_len = be32(in + 8);
	uint16_t crc_unpacked = (uint16_t)(in[12] << 8 | in[13]);
	unsigned blocks = in[17];
	if (pack_len + 18 > n + 4) return 0;
	r->ipos = 18;
	r->left = (int32_t)n - 18;
	r->bh = 0; r->bc = 0; r->out = 0; r->crc = 0; r->f = f;
	memset(r->raw, 0, sizeof r->raw); memset(r->pos, 0, sizeof r->pos); memset(r->len, 0, sizeof r->len);
	r->bl = (uint16_t)le16(rnc_need(r, 2));
	rnc_bits(r, 2);
	while (blocks-- && !r->err) {
		rnc_table(r, r->raw);
		rnc_table(r, r->pos);
		rnc_table(r, r->len);
		unsigned counts = rnc_bits(r, 16);
		if (!counts) { r->err = 1; break; }
		do {
			uint32_t len = rnc_value(r, r->raw);
			if (len) {
				if (r->left < (int32_t)len || r->out + len > unpack_len) { r->err = 1; break; }
				r->left -= (int32_t)len;
				while (len && !r->err) {
					uint32_t k = len < 4096 ? len : 4096;
					const uint8_t *src = rnc_need(r, k);
					for (uint32_t i = 0; i < k; i++) rnc_put(r, src[i]);
					r->ipos += k;
					len -= k;
				}
				const uint8_t *src = rnc_need(r, 4);
				uint16_t a = r->left <= 0 ? 0 : r->left == 1 ? src[0] : (uint16_t)le16(src);
				uint16_t b = r->left <= 2 ? 0 : r->left == 3 ? src[2] : (uint16_t)le16(src + 2);
				r->bl &= (uint16_t)((1u << r->bc) - 1);
				r->bl |= (uint16_t)(a << r->bc);
				r->bh = (uint16_t)((a >> (16 - r->bc)) | (b << r->bc));
			}
			if (counts > 1) {
				uint32_t off = (uint32_t)rnc_value(r, r->pos) + 1;
				len = (uint32_t)rnc_value(r, r->len) + 2;
				if (off > r->out || off > 0x8000 || r->out + len > unpack_len) { r->err = 1; break; }
				for (uint32_t i = 0; i < len; i++) rnc_put(r, r->win[(r->out - off) & 0xffff]);
			}
		} while (--counts && !r->err);
	}
	rnc_flush(r, r->out & 0x3fff);
	if (r->err || r->out != unpack_len || r->crc != crc_unpacked) return 0;
	return r->out;
}

#define SKY_HEADER 22                 /* DataFileHeader */
static int sky_in_pack(uint32_t nr) { return nr < 50000 || nr >= 59000; }

static int sky_build(const char *src, uint32_t src_size, const char *dst, void (*progress)(int pct))
{
	pack_head_t h;
	pack_entry_t *e = NULL;
	uint32_t *where = NULL;           /* per entry: offset in sky.dsk | flags in the top bits */
	uint8_t *dnr = NULL, *buf = NULL;
	rnc_t *r = NULL;
	void *f = NULL, *out = NULL;
	char dnr_path[320];
	uint32_t count = 0, total = 0;
	int ok = 0;

	rnc_crc_init();
	memset(&h, 0, sizeof h);
	if (!sky_dnr_path(src, dnr_path, sizeof dnr_path)) return 0;
	plat_stat_t ds = plat_stat(dnr_path);
	if (!ds.exists || ds.size < 12 || ds.size > (1u << 20)) return 0;
	dnr = (uint8_t *)malloc(ds.size);
	f = plat_fopen(dnr_path, "rb");
	if (!dnr || !f || plat_fread(dnr, ds.size, f) != ds.size) goto done;
	plat_fclose(f);
	f = NULL;
	uint32_t n = dnr[0] | dnr[1] << 8 | dnr[2] << 16 | (uint32_t)dnr[3] << 24;
	if (!n || 4 + n * 8 > ds.size) goto done;
	/* the one version whose offsets are in 8-byte units (floppy v0.0331) */
	int shift = (n == 1445 && src_size != 8830435) ? 3 : 4;

	f = plat_fopen(src, "rb");
	if (!f || !fingerprint(f, src_size, &h.src_sum)) goto done;
	e = (pack_entry_t *)malloc(n * sizeof *e);
	where = (uint32_t *)malloc(n * 2 * sizeof *where);
	if (!e || !where) goto done;
	/* what each file will be once unpacked: from the header it starts with */
	for (uint32_t i = 0; i < n; i++) {
		const uint8_t *d = dnr + 4 + i * 8;
		uint32_t nr = le16(d);
		if (!sky_in_pack(nr)) continue;
		uint32_t flags = d[5] | d[6] << 8 | (uint32_t)d[7] << 16, size = flags & 0x3fffff;
		uint32_t off = (d[2] | d[3] << 8 | (uint32_t)d[4] << 16);
		if (off & 0x800000) off = (off & 0x7fffff) << shift;
		if (!size || off + size > src_size) continue;
		uint8_t hd[SKY_HEADER + 4];
		uint32_t got = size < sizeof hd ? size : sizeof hd;
		if (!read_at(f, off, hd, got)) goto done;
		uint32_t unpacked = size, mode = 0;   /* 0: as it is; 1: unpacked alone; 2: header + unpacked */
		if (!(flags & 0x800000) && got == sizeof hd && (le16(hd) & 0x80) && !memcmp(hd + SKY_HEADER, "RNC\1", 4)) {
			unpacked = (le16(hd) & ~0xffu) << 8 | le16(hd + 12);
			mode = (flags & 0x400000) ? 1 : 2;
			if (unpacked < SKY_HEADER) continue;
		}
		e[count].src = nr;
		e[count].size = unpacked;
		where[2 * count] = off;
		where[2 * count + 1] = size | mode << 24;
		count++;
		if (progress && (i & 63) == 0) progress((int)(i * 5 / n));
	}
	if (!count) goto done;
	/* sorted by number, for svm_pack_file() (few are out of order: insertion sort) */
	for (uint32_t i = 1; i < count; i++) {
		pack_entry_t t = e[i];
		uint32_t w0 = where[2 * i], w1 = where[2 * i + 1], j = i;
		for (; j && e[j - 1].src > t.src; j--) { e[j] = e[j - 1]; where[2 * j] = where[2 * j - 2]; where[2 * j + 1] = where[2 * j - 1]; }
		e[j] = t; where[2 * j] = w0; where[2 * j + 1] = w1;
	}
	h.magic = PACK_MAGIC;
	h.version = PACK_VERSION;
	h.src_size = src_size;
	h.count = count;
	h.reserved = PACK_SKY;
	h.data_off = sizeof h + count * sizeof *e;
	total = h.data_off;
	for (uint32_t i = 0; i < count; i++) {
		e[i].pack = total;
		total += (e[i].size + 3) & ~3u;
	}
	h.total = total;

	r = (rnc_t *)calloc(1, sizeof *r);
	if (r) { r->win = (uint8_t *)malloc(65536); r->ibuf = (uint8_t *)malloc(RNC_IN); }
	buf = (uint8_t *)malloc(COPY_CHUNK);
	out = plat_fopen(dst, "wb");
	if (!r || !r->win || !r->ibuf || !buf || !out) goto done;
	pack_head_t blank;
	memset(&blank, 0, sizeof blank);
	if (plat_fwrite(&blank, sizeof blank, out) != sizeof blank ||
	    plat_fwrite(e, count * sizeof *e, out) != count * sizeof *e) goto done;
	uint32_t done_bytes = 0, step = total / 95 + 1, next = 0;
	for (uint32_t i = 0; i < count; i++) {
		uint32_t off = where[2 * i], size = where[2 * i + 1] & 0xffffff, mode = where[2 * i + 1] >> 24;
		if (!plat_fseek(f, (int32_t)off, 0)) goto done;
		if (mode) {
			uint32_t want = e[i].size;
			if (plat_fread(buf, SKY_HEADER, f) != SKY_HEADER) goto done;
			if (mode == 2) {
				if (plat_fwrite(buf, SKY_HEADER, out) != SKY_HEADER) goto done;
				want -= SKY_HEADER;
			}
			if (rnc_unpack(r, f, size - SKY_HEADER, out) != want) goto done;
		} else {
			for (uint32_t left = size; left;) {
				uint32_t k = left < COPY_CHUNK ? left : COPY_CHUNK;
				if (plat_fread(buf, k, f) != k || plat_fwrite(buf, k, out) != k) goto done;
				left -= k;
			}
		}
		uint32_t pad = ((e[i].size + 3) & ~3u) - e[i].size;
		static const uint8_t zero[4];
		if (pad && plat_fwrite(zero, pad, out) != pad) goto done;
		done_bytes += e[i].size;
		if (progress && done_bytes >= next) {
			progress(5 + (int)((uint64_t)done_bytes * 95 / total));
			next = done_bytes + step;
		}
	}
	if (!plat_fseek(out, 0, 0) || plat_fwrite(&h, sizeof h, out) != sizeof h) goto done;
	ok = 1;
done:
	if (out) plat_fclose(out);
	if (f) plat_fclose(f);
	if (r) { free(r->win); free(r->ibuf); }
	free(r); free(buf); free(dnr); free(e); free(where);
	return ok;
}

const pack_entry_t *svm_pack_file(const pack_head_t *h, uint32_t nr)
{
	const pack_entry_t *e = (const pack_entry_t *)(h + 1);
	uint32_t lo = 0, hi = h->count;
	while (lo < hi) {
		uint32_t mid = (lo + hi) / 2;
		if (e[mid].src < nr) lo = mid + 1;
		else hi = mid;
	}
	return lo < h->count && e[lo].src == nr ? &e[lo] : NULL;
}
