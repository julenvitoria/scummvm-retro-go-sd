/*
 * platform.h on the Game & Watch (Retro-Go SD firmware, external core ABI v2).
 *
 * Resident (RAM image): it runs before the XIP image is mapped (error screens) and while the
 * firmware writes the external flash (caching the game's files). Firmware functions are called
 * by their normal names; the build renames them to the bridge's core_* trampolines.
 */
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <setjmp.h>
#include "odroid_system.h"
#include "odroid_overlay.h"
#include "odroid_input.h"
#include "gw_lcd.h"
#include "gw_audio.h"
#include "odroid_audio.h"
#include "gw_malloc.h"
#include "rom_manager.h"
#include "rg_storage.h"
#include "common.h"
#include "appid.h"
#include "ff.h"
#include "gw_core_bridge.h"
#include "sd_onecmd.h"
#include "platform.h"
#include "pack.h"
#include "osk.h"
#include "gw_core_i18n.h"

extern uint8_t __RAM_EMU_END__[];
extern int svm_boot_error;
extern char svm_core_path[];
void heap_add(void *mem, size_t bytes);
void heap_add_to(void *mem, size_t bytes, int kind);   /* 0 big, 1 small (heap.c) */
uint32_t heap_total(void);
int gw_scummvm_main(int argc, const char *const argv[]);
bool rg_storage_mkdir(const char *dir);

#define FIRMWARE_RESERVE (16 * 1024)    /* RAM_EMU left at the top for the firmware's ram_malloc() */
#define STACK_SIZE (36 * 1024)          /* ScummVM's stack, in DTCM (the firmware's 24 KB is too small; the deepest seen is 26 KB) */
#define STACK_PAINT 0x5354434Bu
#define SCREEN_HEAP (160 * 1024)        /* SCUMM screen buffers: 2 x 64 KB main + verb, text, banner */
#define SAVE_DIR "/saves/scummvm"
#define LCD_W 320
#define LCD_H 240

static char g_game[256];
static uint32_t g_clut[256];           /* the game's palette */
/* What the LCD gets: the firmware stamps its menu/HUD colours (white, greys...) over CLUT slots
   [LCD_OVERLAY_CLUT_BASE, +LCD_OVERLAY_CLUT_MAX) while the PAUSE menu or the volume/brightness
   bars are up, so a game pixel there flashed into a menu colour. Frames never use those slots:
   their colours move to spare slots (exact duplicates elsewhere in the palette), or failing
   that to the nearest colour, through g_lut. */
static uint32_t g_hw[256];
static uint8_t g_lut[256];
/* The firmware's overlay window. Its header says LCD_OVERLAY_CLUT_MAX (7), but firmware with the
   battery-bar colours stamps 9 (64..72) while the menu is up: Atlantis had 7,000 pixels in 71
   and 72, green and orange specks under the PAUSE menu. Kept clear: whichever is larger. */
#define OV_SLOTS (LCD_OVERLAY_CLUT_MAX > 9 ? LCD_OVERLAY_CLUT_MAX : 9)
/* The battery bars of the HUD (top strip of the PAUSE menu and of the progress bars) are two
   fixed RGB565 colours, 0x07C0 and 0xD940, that the firmware looks up by nearest colour: in its
   overlay slots, then in the CLUT the core loaded. In no palette, the green fell on the theme's
   green and the icon came out empty. The two slots past the firmware's 7 (71, 72) are kept
   clear of the game anyway, so they hold exactly those colours (r5*255/31, g6*255/63,
   b5*255/31): found at distance 0. A firmware that stamps 9 slots puts the same there. */
#define BAT_GREEN 0x00fa00u                     /* 0x07C0 */
#define BAT_RED   0xde2800u                     /* 0xD940 */
#define BAT_SLOT  (LCD_OVERLAY_CLUT_BASE + 7)   /* and BAT_SLOT + 1 */
/* The Options submenu of the PAUSE menu darkens the screen once more, the strip with the
   battery icon included. With 256 colours loaded the firmware darkens a colour by looking for
   the nearest to it at 60 % (LCD_DARKEN_PERCENT 40) -- and the nearest to the bars' green
   darkened was the theme's green under them: the icon came out empty there. So the palette
   also holds exactly the two colours darkened, as the firmware works them out (c * 60 / 100
   a channel) -- found at distance 0, and the bars stay, a darker green -- but only while the
   PAUSE menu is up (g_menu_pal: the palette is built again as it opens and as it closes),
   in the slots of the two colours of the game that are nearest to another: the game is
   played with all its colours, and behind the menu, darkened, two of them are their
   nearest. */
static bool g_menu_pal;
#define BAT_DARK(c) (((((c) >> 16 & 255) * (100 - LCD_DARKEN_PERCENT) / 100) << 16) | \
                     ((((c) >> 8 & 255) * (100 - LCD_DARKEN_PERCENT) / 100) << 8) | \
                     (((c) & 255) * (100 - LCD_DARKEN_PERCENT) / 100))
/* The CLUT while no game palette is up -- from the start until the game sets its first, and
   while a progress bar is: 16 colours, black but for the battery bars' two. With 32 or fewer
   the firmware keeps its own colours in its overlay slots for good, so whatever it draws
   meanwhile (its "Storing in flash memory..." bar as the game's files go into the flash, our
   own bars) has the theme's colours and full battery bars. */
static const uint32_t g_small_clut[16] = { 0, BAT_GREEN, BAT_RED };
static bool g_pal_seen;                         /* the game has set a palette: g_hw is it */
#define OV0 LCD_OVERLAY_CLUT_BASE
#define OV1 (LCD_OVERLAY_CLUT_BASE + OV_SLOTS)
static inline int in_ov(int i) { return i >= OV0 && i < OV1; }
static void stack_report(void);
static inline void pump(void);
static const uint8_t *g_last;           /* last frame shown, for the PAUSE menu's repaint */
static int g_last_pitch, g_last_w, g_last_h;

/* ---------------------------------------------------------------- screen */

/* the palette's darkest colour, for the bands around a picture smaller than the screen (index 0
   is not black in every game: grey in the NES Maniac Mansion) */
static uint8_t g_border;

static void draw_frame(uint8_t *fb, const uint8_t *pix, int pitch, int w, int h)
{
	const uint8_t B = g_border;
	if (w <= LCD_W && h <= LCD_H) {
		int x0 = (LCD_W - w) / 2, y0 = (LCD_H - h) / 2;
		if (y0) { memset(fb, B, y0 * LCD_W); memset(fb + (y0 + h) * LCD_W, B, (LCD_H - y0 - h) * LCD_W); }
		const uint8_t *L = g_lut;
		for (int y = 0; y < h; y++) {
			uint8_t *d = fb + (y0 + y) * LCD_W;
			if (x0) { memset(d, B, x0); memset(d + x0 + w, B, LCD_W - x0 - w); }
			const uint8_t *src = pix + y * pitch;
			d += x0;
			int x = 0;
			for (; x + 4 <= w; x += 4) {
				uint32_t v = *(const uint32_t *)(src + x);   /* 4 at a time, through the LUT */
				*(uint32_t *)(d + x) = L[v & 255] | (uint32_t)L[(v >> 8) & 255] << 8 |
				                       (uint32_t)L[(v >> 16) & 255] << 16 | (uint32_t)L[v >> 24] << 24;
			}
			for (; x < w; x++) d[x] = L[src[x]];
		}
	} else {                               /* 640x400/480 games: every other pixel */
		int sw = w / 2, sh = h / 2;
		int x0 = (LCD_W - sw) / 2, y0 = (LCD_H - sh) / 2;
		memset(fb, B, LCD_W * LCD_H);
		for (int y = 0; y < sh && y0 + y < LCD_H; y++)
			for (int x = 0; x < sw && x0 + x < LCD_W; x++) fb[(y0 + y) * LCD_W + x0 + x] = g_lut[pix[2 * y * pitch + 2 * x]];
	}
}

static void repaint(void)
{
	uint8_t *fb = (uint8_t *)lcd_get_active_buffer();
	if (g_last) draw_frame(fb, g_last, g_last_pitch, g_last_w, g_last_h);
	else memset(fb, 0, LCD_W * LCD_H);
	osk_draw(fb, g_hw);
}

void plat_redraw(void) { if (g_last) plat_present(g_last, g_last_pitch, g_last_w, g_last_h); }
void plat_forget_frame(void) { g_last = NULL; }

static uint32_t dist(uint32_t a, uint32_t b)
{
	int dr = (int)((a >> 16) & 255) - (int)((b >> 16) & 255), dg = (int)((a >> 8) & 255) - (int)((b >> 8) & 255),
	    db = (int)(a & 255) - (int)(b & 255);
	return (uint32_t)(dr * dr * 3 + dg * dg * 4 + db * db * 2);
}

static void build_hw_clut(void)
{
	uint8_t spare_of[256] = { 0 };          /* 1: slot given to an overlay colour; 2: a twin, kept */
	uint8_t need[OV_SLOTS];
	int nneed = 0;
	for (int i = 0; i < 256; i++) { g_hw[i] = g_clut[i]; g_lut[i] = (uint8_t)i; }
	int s = 255;
	for (int w = OV0; w < OV1; w++) {
		/* the same colour elsewhere: nothing to move */
		int same = -1;
		for (int j = 0; j < 256 && same < 0; j++)
			if (!in_ov(j) && spare_of[j] != 1 && g_clut[j] == g_clut[w]) same = j;
		if (same >= 0) { g_lut[w] = (uint8_t)same; spare_of[same] = 2; continue; }
		/* a spare: a slot whose colour another (kept) slot has too; its pixels go to that one */
		int spare = -1, twin = -1;
		for (; s >= 0 && spare < 0; s--) {
			if (in_ov(s) || spare_of[s]) continue;
			for (int j = 0; j < s; j++)
				if (!in_ov(j) && spare_of[j] != 1 && g_clut[j] == g_clut[s]) { spare = s; twin = j; break; }
		}
		if (spare >= 0) {
			spare_of[spare] = 1;
			spare_of[twin] = 2;
			g_lut[spare] = (uint8_t)twin;
			g_hw[spare] = g_clut[w];
			g_lut[w] = (uint8_t)spare;
		} else {
			need[nneed++] = (uint8_t)w;      /* none left: below */
		}
	}
	if (nneed) {
		/* No exact duplicate to spare (a full 256-colour palette: Atlantis, while Indy's
		   colours are being shaded): the two closest colours of the whole palette share a
		   slot and the freed one takes the overlay slot's colour -- unless that colour's own
		   nearest is closer still. It used to go straight to its nearest, which can be far:
		   specks on the wall. */
		static uint8_t nn[256];
		static uint32_t nd[256];
		for (int i = 0; i < 256; i++) nd[i] = ~0u;
		for (int i = 0; i < 256; i++) {
			if (in_ov(i) || spare_of[i] == 1) continue;
			for (int j = i + 1; j < 256; j++) {
				if (in_ov(j) || spare_of[j] == 1) continue;
				uint32_t d = dist(g_clut[i], g_clut[j]);
				if (d < nd[i]) { nd[i] = d; nn[i] = (uint8_t)j; }
				if (d < nd[j]) { nd[j] = d; nn[j] = (uint8_t)i; }
			}
		}
		for (int k = 0; k < nneed; k++) {
			int w = need[k], near = -1, victim = -1;
			uint32_t dnear = ~0u, dvictim = ~0u;
			for (int j = 0; j < 256; j++) {
				if (in_ov(j) || spare_of[j] == 1) continue;
				uint32_t d = dist(g_clut[j], g_clut[w]);
				if (d < dnear) { dnear = d; near = j; }
				/* a slot to free: nothing else maps to it, and its neighbour is still there */
				if (spare_of[j] == 0 && nd[j] < dvictim && spare_of[nn[j]] != 1) { dvictim = nd[j]; victim = j; }
			}
			if (victim >= 0 && dvictim < dnear) {
				spare_of[victim] = 1;
				spare_of[nn[victim]] = 2;
				g_lut[victim] = nn[victim];
				g_hw[victim] = g_clut[w];
				g_lut[w] = (uint8_t)victim;
			} else if (near >= 0) {
				g_lut[w] = (uint8_t)near;
				spare_of[near] = 2;
			}
		}
	}
	if (LCD_OVERLAY_CLUT_MAX <= 7) {
		g_hw[BAT_SLOT] = BAT_GREEN; g_hw[BAT_SLOT + 1] = BAT_RED;
		static const uint32_t dark[2] = { BAT_DARK(BAT_GREEN), BAT_DARK(BAT_RED) };
		for (int k = 0; k < 2 && g_menu_pal; k++) {
			/* (a slot nothing else was sent to, with the nearest colour that stays) */
			int victim = -1, to = -1;
			uint32_t dv = ~0u;
			for (int i = 0; i < 256 && dv; i++) {
				if (in_ov(i) || spare_of[i] == 1) continue;
				for (int j = i + 1; j < 256; j++) {
					if (in_ov(j) || spare_of[j] == 1) continue;
					uint32_t d = dist(g_clut[i], g_clut[j]);
					if (d >= dv) continue;
					if (!spare_of[j]) { dv = d; victim = j; to = i; }          /* (never slot 0: the border's) */
					else if (!spare_of[i] && i) { dv = d; victim = i; to = j; }
					if (!dv) break;
				}
			}
			if (victim < 0) break;
			spare_of[victim] = 1;
			spare_of[to] = 2;
			g_lut[victim] = (uint8_t)to;
			g_hw[victim] = dark[k];
		}
	}
	uint32_t best = ~0u;
	for (int i = 0; i < 256; i++) {
		if (in_ov(i)) continue;
		uint32_t c = g_hw[i], l = ((c >> 16) & 255) * 3 + ((c >> 8) & 255) * 4 + (c & 255) * 2;
		if (l < best) { best = l; g_border = (uint8_t)i; }
	}
}

#ifdef SVM_DIAG_CLUT
/* Diagnostic build (make DIAG=-DSVM_DIAG_CLUT): what the palette and the frames do, to
   SAVE_DIR/clut.log, and the frame with its tables to SAVE_DIR/clut.bin when PAUSE is pressed */
static char g_diag[12 * 1024];
static uint32_t g_diag_len, g_diag_events;
static void diag_add(const char *fmt, ...)
{
	if (g_diag_len > sizeof g_diag - 200) return;
	va_list ap;
	va_start(ap, fmt);
	g_diag_len += (uint32_t)vsnprintf(g_diag + g_diag_len, sizeof g_diag - g_diag_len, fmt, ap);
	va_end(ap);
}
static void diag_save(void)
{
	FILE *f = fopen(SAVE_DIR "/clut.log", "w");
	if (f) { fwrite(g_diag, 1, g_diag_len, f); fclose(f); }
	if (g_last) {
		f = fopen(SAVE_DIR "/clut.bin", "wb");
		if (f) {
			uint32_t hdr[4] = { 0x54554C43, (uint32_t)g_last_w, (uint32_t)g_last_h, (uint32_t)g_last_pitch };
			fwrite(hdr, 1, sizeof hdr, f);
			fwrite(g_clut, 1, sizeof g_clut, f);
			fwrite(g_hw, 1, sizeof g_hw, f);
			fwrite(g_lut, 1, sizeof g_lut, f);
			for (int y = 0; y < g_last_h; y++) fwrite(g_last + y * g_last_pitch, 1, (size_t)g_last_w, f);
			fwrite(lcd_get_active_buffer(), 1, LCD_W * LCD_H, f);
			fwrite(lcd_get_inactive_buffer(), 1, LCD_W * LCD_H, f);
			fclose(f);
		}
	}
}
#endif

static bool g_pal_dirty;
static bool g_bar_on;                   /* a progress bar is up: see bar_begin() */
static bool g_prep_on;                  /* the "Preparing the game" bar: see prepare_bar() */
#ifdef SVM_DIAG_CLUT
static int g_diag_start, g_diag_count;
#endif

void plat_set_palette(const uint8_t *rgb, int start, int count)
{
	for (int i = 0; i < count && start + i < 256; i++)
		g_clut[start + i] = ((uint32_t)rgb[3 * i] << 16) | ((uint32_t)rgb[3 * i + 1] << 8) | rgb[3 * i + 2];
	g_pal_dirty = true;
#ifdef SVM_DIAG_CLUT
	g_diag_start = start; g_diag_count = count;
#endif
}

/* The palette reaches the panel here: the next time the game asks for the time, waits, reads
   the buttons or shows a frame -- microseconds later for a game that sets it whole. But Gob
   fades by setting the 256 colours one at a time, 256 calls for every step of the fade, and
   making the table 256 times (the search for slots to spare is quadratic) took longer than
   the watchdog allows: Ween was reset on its first fade. */
static void pal_flush(void)
{
	if (!g_pal_dirty || g_bar_on) return;   /* (while the copy bar is up: when it goes) */
	g_pal_dirty = false;
	g_pal_seen = true;
	build_hw_clut();
	/* The firmware keeps the table until the next lcd_swap()'s vertical blank and writes it
	   there, with the frame that swap brings -- the frame drawn for it, through the new
	   g_lut. But a swap may still be on its way: the game sets its palette a few ms after
	   showing a frame, before that frame's blank, and the new table went up with THAT frame,
	   drawn through the old g_lut. Whatever the map had moved showed another slot's colour
	   until the next frame: Atlantis' cycling lights flashed specks all over the wall, ten
	   times a second. So: let that frame get there first. */
	lcd_sleep_while_swap_pending();
	lcd_set_clut(g_hw, 256);
#ifdef SVM_DIAG_CLUT
	if (g_diag_events < 400) {
		g_diag_events++;
		diag_add("P %lu %d+%d:", (unsigned long)HAL_GetTick(), g_diag_start, g_diag_count);
		for (int i = 0; i < 256; i++)
			if (g_lut[i] != i) diag_add(" %d>%d", i, g_lut[i]);
		for (int i = 0; i < 256; i++)
			if (g_hw[i] != g_clut[i]) diag_add(" [%d]=%06lx(was %06lx)", i, (unsigned long)g_hw[i], (unsigned long)g_clut[i]);
		diag_add("\n");
	}
#endif
}


static void log_save_if_new(void);

/* The firmware's per-frame bookkeeping. common_emu_frame_loop() is what powers the console off
   when the battery runs out (bq24072_enforce_low_battery: the stock low-battery icon, then deep
   sleep -- otherwise the pack drains until the console cuts out) and what counts the FPS/CPU the
   PAUSE/SET menu shows. Its frame pacing is not used: ScummVM keeps its own time, and with
   frame_time_10us at 0 (set at start) it never asks to skip or pause a frame, so it never
   waits either. Called once a shown frame, and at least twice a second from the input poll
   when nothing is drawn (a menu, a long load), so the battery is still watched then. */
static void bar_end(bool redraw);
static uint32_t g_frame_tick;
static void frame_tick(void)
{
	g_frame_tick = HAL_GetTick();
	common_emu_frame_loop();
}

/* A Retro-Go save state's preview. The firmware writes it from the frame rg_screenshot() hands
   it: in this screen mode, the frame's 76800 indices and the first 32 colours of the palette --
   made for consoles of a few colours; a game of 256 showed as noise in the list of saves. The
   list also takes a preview of 153600 bytes as a plain RGB565 picture, so once the firmware
   has written its own (after rg_save(), before the game goes on or is left) it is written
   again like that: shot_fix(), with the frame as the panel has it (fb: the hardware's
   indices, g_hw their colours). */
static char g_shot_path[160];
/* ...but only for the launcher's list. The list of saves opened from the game's pause menu
   ("reload") shows a slot's preview too, as its backdrop, and there -- this screen mode -- the
   firmware turns an RGB565 picture into the game's colours a point at a time, the nearest of
   256 for each of 76800: a second at every step through the list, and in the colours of the
   room being played. What it does at once is a file of the frame's own size, 76800 bytes,
   read straight to the screen; and a file it does not know, it leaves the screen as it is.
   So, while the game runs:
     - the RGB565 pictures are kept under another name ("…raw" -> "…rgb"): previews_hide()
       at the start, and what a save in the game makes is written there (shot_fix);
     - when the pause menu opens, the frame on the screen is written as the preview of the
       slot the list starts on (the newest save, as the firmware picks it), and the other
       used slots get a one-byte file: the list has the game behind it, and moves at once
       (previews_pause) -- with no file at all the firmware does not bring its two frames
       together, and the pause menu stayed behind the list, flickering;
     - on every way out they get their names back, for the launcher: previews_show(). A game
       that stops without one (a reset) gets them back at its next clean exit. */
#define SHOT_RGB ((uint32_t)GW_LCD_WIDTH * GW_LCD_HEIGHT * 2)
/* ...unless the previews are asked for in that list too, slow as they are there: an option of
   the pause menu (previews_cb), kept from one start to the next as a file in the saves' folder.
   Then nothing is hidden: the firmware finds the RGB565 pictures, as the launcher does. */
#define PREVIEWS_ON SAVE_DIR "/previews.on"
static bool g_previews_slow;
static bool slot_paths(int slot, char *sav, char *raw, char *rgb, size_t cap)
{
	char *p = odroid_system_get_path(ODROID_PATH_SAVE_STATE + slot, NULL);
	if (!p) return false;
	snprintf(sav, cap, "%s", p);
	free(p);
	p = odroid_system_get_path(ODROID_PATH_SCREENSHOT + slot, NULL);
	if (!p) return false;
	snprintf(raw, cap, "%s", p);
	free(p);
	size_t n = strlen(raw);
	if (n < 5 || strcasecmp(raw + n - 4, ".raw")) return false;
	strcpy(rgb, raw);
	strcpy(rgb + n - 4, ".rgb");
	return true;
}
static void previews_hide(void)
{
	char sav[160], raw[160], rgb[160];
	if (g_previews_slow) return;
	for (int i = 0; i < 4; i++) {
		if (!slot_paths(i, sav, raw, rgb, sizeof raw)) continue;
		rg_stat_t a = rg_storage_stat(raw);
		if (!a.exists || a.size != SHOT_RGB) continue;
		remove(rgb);                          /* (one left by a game that was reset: this is the newer) */
		rg_storage_rename(raw, rgb);
	}
}
static void previews_show(void)
{
	char sav[160], raw[160], rgb[160];
	for (int i = 0; i < 4; i++) {
		if (!slot_paths(i, sav, raw, rgb, sizeof raw)) continue;
		if (rg_storage_stat(rgb).exists) {
			remove(raw);
			rg_storage_rename(rgb, raw);
		} else {
			rg_stat_t a = rg_storage_stat(raw);     /* (a frame or a one-byte file of previews_pause: no preview) */
			if (a.exists && (a.size == 1 || a.size == SHOT_RGB / 2)) remove(raw);
		}
	}
}
static void previews_show(void);
static void previews_pause(bool frame)      /* frame: the screen has the game on it, to be written */
{
	char sav[160], raw[160], rgb[160], first[160];
	if (g_previews_slow) { previews_show(); return; }
	time_t newest = 0;
	bool any = false;
	first[0] = 0;
	for (int i = 0; i < 4; i++) {
		if (!slot_paths(i, sav, raw, rgb, sizeof raw)) continue;
		rg_stat_t st = rg_storage_stat(sav);
		if (!st.exists) continue;
		if (!any || st.mtime > newest) { any = true; newest = st.mtime; strcpy(first, raw); }
		rg_stat_t a = rg_storage_stat(raw);
		if (a.exists && a.size == SHOT_RGB) {       /* (made by a build that left it there) */
			remove(rgb);
			rg_storage_rename(raw, rgb);
			a.exists = false;
		}
		if (!a.exists || a.size == SHOT_RGB / 2) {  /* (none, or the frame of an earlier pause) */
			FILE *f = fopen(raw, "wb");
			if (f) { fputc(0, f); fclose(f); }
		}
	}
	if (!first[0] || !frame) return;
	FILE *f = fopen(first, "wb");
	if (!f) return;
	uint8_t *fb = (uint8_t *)lcd_get_active_buffer();
	if (g_last) draw_frame(fb, g_last, g_last_pitch, g_last_w, g_last_h);   /* (whole, and the latest) */
	for (uint32_t off = 0; off < SHOT_RGB / 2; off += 9600) {
		if (fwrite(fb + off, 1, 9600, f) != 9600) break;
		wdog_refresh();
	}
	fclose(f);
}

static void shot_fix(const uint8_t *fb)
{
	if (!g_shot_path[0]) return;
	FILE *f = fopen(g_shot_path, "wb");
	g_shot_path[0] = 0;
	if (!f) return;
	static uint16_t row[GW_LCD_WIDTH];
	for (int y = 0; y < GW_LCD_HEIGHT; y++) {
		for (int x = 0; x < GW_LCD_WIDTH; x++) {
			uint32_t c = g_hw[fb[y * GW_LCD_WIDTH + x]];
			row[x] = (uint16_t)(((c >> 8) & 0xF800) | ((c >> 5) & 0x07E0) | ((c >> 3) & 0x001F));
		}
		if (fwrite(row, 1, sizeof row, f) != sizeof row) break;
		if ((y & 31) == 0) wdog_refresh();
	}
	fclose(f);
}

void plat_present(const uint8_t *pixels, int pitch, int w, int h)
{
	bar_end(false);                         /* (an engine that stopped before 100%: drawing again) */
	log_save_if_new();
	wdog_refresh();
	pal_flush();
	lcd_sleep_while_swap_pending();
	g_last = pixels; g_last_pitch = pitch; g_last_w = w; g_last_h = h;
	static uint32_t frames;
	if ((++frames & 255) == 0) stack_report();
	draw_frame((uint8_t *)lcd_get_active_buffer(), pixels, pitch, w, h);
	shot_fix((const uint8_t *)lcd_get_active_buffer());
	osk_draw((uint8_t *)lcd_get_active_buffer(), g_hw);
	frame_tick();
	common_ingame_overlay();
	lcd_swap();
#ifdef SVM_DIAG_CLUT
	if (g_diag_events && g_diag_events < 400) diag_add("F %lu\n", (unsigned long)HAL_GetTick());
#endif
	pump();
}

/* ---------------------------------------------------------------- stack */

/* ScummVM nests deeply and keeps large objects on the stack (a config domain alone is ~700
   bytes): the firmware's 24 KB stack overflows into its MPU red zone (Memfault) before the
   game even starts. It runs on its own, larger stack instead; painted, to report how deep it
   went. */
static uint32_t *g_stack;
static uint32_t g_stack_peak_reported;

__attribute__((naked, noinline)) static int run_on_stack(int argc, const char *const *argv,
                                                        int (*fn)(int, const char *const *), void *top)
{
	__asm volatile(
		"push {r4, lr}\n"
		"mov r4, sp\n"
		"mov sp, r3\n"
		"blx r2\n"
		"mov sp, r4\n"
		"pop {r4, pc}\n");
}

static void stack_report(void)
{
	if (!g_stack) return;
	uint32_t n = STACK_SIZE / 4, i = 0;
	while (i < n && g_stack[i] == STACK_PAINT) i++;
	uint32_t used = (n - i) * 4;
	if (used > g_stack_peak_reported + 1024) {
		g_stack_peak_reported = used;
		printf("ScummVM: stack peak %lu of %u KB\n", (unsigned long)(used / 1024), STACK_SIZE / 1024);
	}
}

/* ---------------------------------------------------------------- sound */

/* The firmware's PCM ring (pcm_attach): its SAI interrupt takes samples from the tail, the
   mixer (gw_system.cpp, through the pump) adds them at the head. ~0.19 s at 22050 Hz. */
#define AUDIO_RATE 22050
#define RING_SAMPLES 4096                         /* power of two */
static int16_t g_ring[RING_SAMPLES];
static volatile uint16_t g_head, g_tail;
static void (*g_pump)(void);
static bool g_audio_on;

void plat_set_pump(void (*fn)(void)) { g_pump = fn; }
uint32_t plat_audio_rate(void) { return AUDIO_RATE; }
/* the ring, full ahead of the speaker (0.19 s), the two halves of the firmware's buffer and
   the panel: 0.26 s measured, sound against picture, in a recording of the console */
/* what has been handed over and not been heard yet, in samples: what the ring holds, and the
   firmware's two halves after it (and the panel, a frame behind) -- GwFilmSound */
int gw_audio_pending_samples(void) { return (int)((uint16_t)(g_head - g_tail) & (RING_SAMPLES - 1)) + 2 * (AUDIO_RATE / 60); }
uint32_t gw_audio_latency_ms(void) { return 230; }
int plat_audio_free(void) { return RING_SAMPLES - 1 - ((uint16_t)(g_head - g_tail) & (RING_SAMPLES - 1)); }
void plat_audio_write(const int16_t *s, int n)
{
	uint16_t h = g_head;
	for (int i = 0; i < n; i++) { g_ring[h] = s[i]; h = (h + 1) & (RING_SAMPLES - 1); }
	__asm volatile("dmb" ::: "memory");
	g_head = h;
}

static void audio_start(void)
{
	odroid_audio_init(AUDIO_RATE);
	audio_start_playing(AUDIO_RATE / 60);
	pcm_attach(g_ring, RING_SAMPLES, &g_head, &g_tail);
	pcm_audio_enable(1);
	pcm_audio_set(common_emu_sound_get_volume(), 1);
	g_audio_on = true;
}

static void audio_stop(void)
{
	if (!g_audio_on) return;
	pcm_audio_set(0, 0);
	pcm_audio_enable(0);
	audio_clear_buffers();          /* (the firmware plays its two halves on and on: the last 33 ms, as a buzz) */
	g_audio_on = false;
}

static inline void pump(void) { if (g_pump) g_pump(); }

/* ---------------------------------------------------------------- input */

/* The PAUSE/SET menu's Subtitles option, in games with speech: what Ctrl+T (the keyboard's Txt)
   cycles through. The engine's side is in patches/scummvm-slim.patch (saveload.cpp). */
/* (weak: an engine image without SCUMM has neither -- Makefile, ENGINES) */
int gw_scumm_voice_mode(void) __attribute__((weak)); /* 0 voice, 1 voice and text, 2 text; -1 none */
void gw_scumm_set_voice_mode(int mode) __attribute__((weak));
static int scumm_voice_mode(void) { return gw_scumm_voice_mode ? gw_scumm_voice_mode() : -1; }

static const gw_i18n_entry_t i18n_subtitles[] = { { "en", "Subtitles" }, { "es", "Subtítulos" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_voice[] = { { "en", "Voice only" }, { "es", "Solo voz" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_both[] = { { "en", "Voice + text" }, { "es", "Voz y texto" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_text[] = { { "en", "Text only" }, { "es", "Solo texto" }, GW_I18N_END };
static char g_voice_value[32];

static void voice_value(char *out, int mode)
{
	const gw_i18n_entry_t *t = mode == 0 ? i18n_voice : mode == 2 ? i18n_text : i18n_both;
	snprintf(out, 16, "%s", gw_i18n(t));
}

/* the menu draws a copy of the value it was given at open (odroid_overlay_dialog): the new one
   goes into option->value, the copy */
static bool subtitles_cb(odroid_dialog_choice_t *option, odroid_dialog_event_t event, uint32_t repeat)
{
	(void)repeat;
	int mode = scumm_voice_mode();
	if (mode < 0) return false;
	/* in menu order: voice and text, text only, voice only */
	if (event == ODROID_DIALOG_NEXT || event == ODROID_DIALOG_ENTER) mode = (mode + 1) % 3;
	else if (event == ODROID_DIALOG_PREV) mode = (mode + 2) % 3;
	else { voice_value(option->value, mode); return false; }
	if (gw_scumm_set_voice_mode) gw_scumm_set_voice_mode(mode);
	voice_value(option->value, mode);
	return false;
}

/* The previews of the saves in the pause menu's list too: see previews_hide. The value says
   what it costs, there being no way to say it while the firmware's list is up. */
static const gw_i18n_entry_t i18n_previews[] = { { "en", "Save previews" }, { "es", "Vistas previas" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_previews_off[] = { { "en", "No" }, { "es", "No" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_previews_on[] = { { "en", "Yes, 1 s/slot" }, { "es", "Sí, 1 s/slot" }, GW_I18N_END };
static char g_previews_value[32];
static void previews_value(char *out) { snprintf(out, 16, "%s", gw_i18n(g_previews_slow ? i18n_previews_on : i18n_previews_off)); }
static bool previews_cb(odroid_dialog_choice_t *option, odroid_dialog_event_t event, uint32_t repeat)
{
	(void)repeat;
	if (event == ODROID_DIALOG_NEXT || event == ODROID_DIALOG_PREV || event == ODROID_DIALOG_ENTER) {
		g_previews_slow = !g_previews_slow;
		if (g_previews_slow) {
			FILE *f = fopen(PREVIEWS_ON, "wb");
			if (f) { fputc(1, f); fclose(f); }
		} else remove(PREVIEWS_ON);
		previews_pause(false);                   /* (as the list of saves is to find them, now; the
		                                            game behind it from the next time the menu opens) */
	}
	previews_value(option->value);
	return false;
}

/* "scumm 1A2B3C4D L2": the engine image's name and id (its file's CRC-32, tools/xip_pack.py)
   and the loader's version; "mono" for the single .bin */
static char g_version[40];
static const char *svm_version(void)
{
	if (!g_version[0]) {
#ifdef SVM_ENGINE_IMAGE
		extern uint32_t svm_image_id, svm_loader_version;
		extern char svm_core_path[];
		const char *b = strrchr(svm_core_path, '/');
		char name[16];
		snprintf(name, sizeof name, "%s", b ? b + 1 : svm_core_path);
		char *dot = strrchr(name, '.');
		if (dot) *dot = 0;
		snprintf(g_version, sizeof g_version, "%s %08lX L%lu", name, (unsigned long)svm_image_id, (unsigned long)svm_loader_version);
#else
		snprintf(g_version, sizeof g_version, "mono");
#endif
	}
	return g_version;
}

static char g_game_path[160];                 /* the .scummvm file that was picked */
void gw_card_files_drop(void);                /* src/gw_system.cpp */
void gw_card_files_close(void);               /* the same, without a free(): see rg_shutdown */

/* The firmware's menu does not look at whether the game was saved: "Save & Quit" leaves either
   way, and the progress is lost without a word. So when a slot could not be written, rg_save()
   says so and comes straight back here, out of the menu, instead of returning to it. By then
   the menu has closed its dialogs; what it would still do on its way out is done below. No C++
   frame is crossed: the engine's save has already returned. */
static jmp_buf g_menu_back;
static bool g_menu_back_set, g_menu_macro;
static bool __attribute__((noinline)) input_loop(odroid_gamepad_state_t *js, odroid_dialog_choice_t *options)
{
	g_menu_macro = js->values[ODROID_INPUT_VOLUME];      /* PAUSE held: what saves is PAUSE + A, not the menu */
	if (setjmp(g_menu_back)) {
		g_menu_back_set = false;
		if (g_menu_macro) {
			/* The firmware did not get to note that PAUSE was part of PAUSE + A, and would
			   open its menu when it is let go. It is shown the same buttons again: it knows
			   that A has been dealt with (no second save), and notes it. */
			if (common_emu_state.overlay == INGAME_OVERLAY_SAVE)     /* (its "saved" icon) */
				common_emu_state.overlay = INGAME_OVERLAY_NONE;
			odroid_gamepad_state_t held;
			memset(&held, 0, sizeof held);
			held.values[ODROID_INPUT_VOLUME] = held.values[ODROID_INPUT_A] = 1;
			common_emu_input_loop(&held, options, &repaint);
		}
		odroid_audio_mute(false);
		common_emu_state.pause_after_frames = 0;
		common_emu_state.startup_frames = 0;
		common_emu_state.clear_frames = 0;
		common_emu_state.skip_frames = 0;
		common_emu_state.pause_frames = 0;
		lcd_sleep_while_swap_pending();
		lcd_clear_buffers();
		return true;
	}
	g_menu_back_set = true;
	common_emu_input_loop(js, options, &repaint);
	g_menu_back_set = false;
	return false;
}

uint32_t plat_buttons(void)
{
	pal_flush();
	static odroid_dialog_choice_t options[] = {
		{ 400, "", g_voice_value, 1, subtitles_cb },
		{ 402, "", g_previews_value, 1, previews_cb },
		{ 401, "ScummVM", g_version, 0, NULL },        /* which engine image this is (svm_version) */
		ODROID_DIALOG_CHOICE_LAST,
	};
	static int talkie = -2;                            /* -2: not asked yet */
	if (talkie == -2 || talkie == -1) {
		int mode = scumm_voice_mode();                /* -1 until the engine is up, and without speech */
		if (mode >= 0) { talkie = 1; options[0].label = gw_i18n(i18n_subtitles); voice_value(g_voice_value, mode); }
		else talkie = -1;
	}
	options[1].label = gw_i18n(i18n_previews);
	previews_value(g_previews_value);
	odroid_dialog_choice_t *menu_options = talkie == 1 ? options : options + 1;
	odroid_gamepad_state_t js;
	wdog_refresh();
	odroid_input_read_gamepad(&js);
	pump();
	if (HAL_GetTick() - g_frame_tick > 500) frame_tick();   /* nothing drawn lately: still watch the battery */
	bool menu = js.values[ODROID_INPUT_VOLUME];
#ifdef SVM_DIAG_CLUT
	if (menu) diag_save();
#endif
	if (menu) pcm_audio_set(0, 0);                       /* silence while the menu is open */
	static uint32_t menu_pal_at;
	if (menu && !g_menu_pal && g_pal_seen && !g_bar_on) {   /* (the menu's palette: see g_menu_pal) */
		menu_pal_at = HAL_GetTick();
		g_menu_pal = true;
		build_hw_clut();
		plat_redraw();                                   /* (the frame through the new map first: no specks) */
		lcd_sleep_while_swap_pending();
		lcd_set_clut(g_hw, 256);
	}
	if (menu) previews_pause(true);
	/* The firmware may put the console to sleep inside common_emu_input_loop (the power button,
	   released, or pressed together with PAUSE/SET) and wake it in there. For the sleep it closes
	   every open file and unmounts the card (sdcard_deinit: file_table_close_all), so the FILEs
	   ScummVM still holds are dead -- and their descriptor numbers are given out again to the
	   next files opened, so a dead one would then read ANOTHER file (Broken Sword after the
	   power button: no speech, a buzz for music). It also starts the SAI's DMA anew, which
	   drops this core's hold on the sound (pcm_owns). There is no telling from here that it
	   slept, but it takes over half a second, as the PAUSE/SET menu does: after any long stay
	   in there the files on the card are closed, to be opened again where they were when
	   next read (GWCardFile), and the sound is taken up again. */
	uint32_t t0 = HAL_GetTick();
	bool not_saved = input_loop(&js, menu_options);      /* PAUSE/SET menu, power, volume... */
	if (not_saved) memset(&js, 0, sizeof js);            /* (the buttons were for the menu) */
	bool away = not_saved || HAL_GetTick() - t0 > 250;
	/* (the game's own again, once the menu has been and gone. The firmware does not open it in
	   the call that sees the button go down -- the palette put back right after that call was
	   the game's by the time the menu came up, and the icon empty as before -- so: after a
	   long stay in there, or when the button has been up for a while and no menu came) */
	if (g_menu_pal && (away || (!menu && HAL_GetTick() - menu_pal_at > 1500))) {
		g_menu_pal = false;
		build_hw_clut();
		if (!away && !g_bar_on) { lcd_sleep_while_swap_pending(); lcd_set_clut(g_hw, 256); }
	}
	if ((menu || away) && !g_bar_on)                            /* the menu used part of the CLUT */
		lcd_set_clut(g_pal_seen ? g_hw : g_small_clut, g_pal_seen ? 256 : 16);
	if (away) {
		gw_card_files_drop();
		if (g_audio_on) pcm_audio_enable(1);
	}
	if (g_audio_on) pcm_audio_set(common_emu_sound_get_volume(), 1);   /* the menu may change it */
	uint32_t b = 0;
	if (js.values[ODROID_INPUT_UP]) b |= PLAT_UP;
	if (js.values[ODROID_INPUT_DOWN]) b |= PLAT_DOWN;
	if (js.values[ODROID_INPUT_LEFT]) b |= PLAT_LEFT;
	if (js.values[ODROID_INPUT_RIGHT]) b |= PLAT_RIGHT;
	if (js.values[ODROID_INPUT_A]) b |= PLAT_A;
	if (js.values[ODROID_INPUT_B]) b |= PLAT_B;
	/* the firmware's names: GAME is START, TIME is SELECT; a Zelda unit's own START and
	   SELECT buttons are X and Y */
	if (js.values[ODROID_INPUT_START]) b |= PLAT_GAME;
	if (js.values[ODROID_INPUT_SELECT]) b |= PLAT_TIME;
	if (js.values[ODROID_INPUT_X]) b |= PLAT_START;
	if (js.values[ODROID_INPUT_Y]) b |= PLAT_SELECT;
	return b;
}

/* ---------------------------------------------------------------- time */

uint32_t plat_millis(void) { wdog_refresh(); pal_flush(); return HAL_GetTick(); }
/* for long computations inside ScummVM (patches/scummvm-slim.patch: DBOPL's Chip::Setup) */
void gw_wdog_kick(void) { wdog_refresh(); }

void plat_delay(uint32_t ms)
{
	uint32_t t0 = HAL_GetTick();
	pal_flush();
	while (HAL_GetTick() - t0 < ms) {
		wdog_refresh();
		pump();
		cpumon_sleep();
	}
}

void plat_date(int *year, int *mon, int *mday, int *hour, int *min, int *sec, int *wday)
{
	time_t now = time(NULL);
	struct tm *t = localtime(&now);
	*year = t->tm_year; *mon = t->tm_mon; *mday = t->tm_mday;
	*hour = t->tm_hour; *min = t->tm_min; *sec = t->tm_sec; *wday = t->tm_wday;
}

/* ---------------------------------------------------------------- files */

const char *plat_game_path(void) { return g_game; }
const char *plat_save_path(void) { return SAVE_DIR; }
/* ScummVM's log, also kept in RAM: plat_quit() writes it to the SD card (scummvm.log in the
   save folder), so a game that drops back to the launcher says why */
#define LOG_SIZE 4096
static char g_log[LOG_SIZE];
static uint32_t g_log_len;                       /* total written; the ring keeps the last 4 KB */

#ifdef SVM_DIAG_TRACE
/* Diagnostic build (make DIAG=-DSVM_DIAG_TRACE): for a game that hangs until the watchdog
   resets the console. ScummVM runs with its debug output on (svm_main) and every line of the
   log is on the card as soon as it is written, so scummvm.log ends where the game stopped. */
static void log_save(void);
static bool g_trace;
#endif

void plat_log(const char *msg)
{
	printf("%s", msg);
	for (const char *p = msg; *p; p++) g_log[g_log_len++ % LOG_SIZE] = *p;
#ifdef SVM_DIAG_TRACE
#if SVM_DIAG_TRACE + 0 != 2
	/* (saving the log takes longer than the watchdog allows by itself) */
	static uint32_t saved;
	if (g_trace) wdog_refresh();
	if (g_trace && strchr(msg, '\n') && HAL_GetTick() - saved >= 300) { log_save(); saved = HAL_GetTick(); }
#endif
	/* DIAG=-DSVM_DIAG_TRACE=2: the trace on the screen of the reset only (the firmware shows
	   the last lines printed): nothing here refreshes the watchdog or touches the card, for a
	   hang that the trace above makes go away */
#endif
}

static void logf_(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void logf_(const char *fmt, ...)
{
	char buf[320];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof buf, fmt, ap);
	va_end(ap);
	plat_log(buf);
}

static uint32_t g_log_saved, g_log_saved_at;

static void log_save(void)
{
	FILE *f = fopen(SAVE_DIR "/scummvm.log", "w");
	if (!f) return;
	uint32_t n = g_log_len < LOG_SIZE ? g_log_len : LOG_SIZE, start = g_log_len - n;
	for (uint32_t i = 0; i < n; i++) fputc(g_log[(start + i) % LOG_SIZE], f);
	fclose(f);
	g_log_saved = g_log_len;
}

/* src/heap.c, when an allocation fails: an engine that does not check for NULL goes on to
   write to address 0, which is RAM on the console (ITCM), and hangs until the watchdog bites;
   the log has to be on the card before that */
void plat_log_flush(void) { log_save(); }

/* while the game runs (plat_present): new lines reach the card within a few seconds, so the
   log is there too when the console is switched off instead of leaving the game */
static void log_save_if_new(void)
{
	uint32_t now = HAL_GetTick();
	if (g_log_len == g_log_saved || now - g_log_saved_at < 3000) return;
	g_log_saved_at = now;
	log_save();
}

plat_stat_t plat_stat(const char *path)
{
#ifdef SVM_DIAG_TRACE
	if (g_trace) logf_("stat %s\n", path);
#endif
	/* (every file call refreshes the watchdog: looking a name up in a folder with many files
	   takes tens of ms on the card, and Ween looks its 15 save slots up, several times each,
	   inside one instruction of its script -- it was reset opening its save menu) */
	wdog_refresh();
	rg_stat_t s = rg_storage_stat(path);
	plat_stat_t r = { s.exists, s.is_dir, (uint32_t)s.size };
	return r;
}

bool plat_list_dir(const char *path, void (*cb)(const char *, bool, uint32_t, void *), void *arg)
{
#ifdef SVM_DIAG_TRACE
	if (g_trace) logf_("list %s\n", path);
#endif
	DIR d;
	FILINFO fi;
	if (f_opendir(&d, path) != FR_OK) return false;
	while (f_readdir(&d, &fi) == FR_OK && fi.fname[0]) {
		wdog_refresh();
		cb(fi.fname, (fi.fattrib & AM_DIR) != 0, (uint32_t)fi.fsize, arg);
	}
	f_closedir(&d);
	return true;
}

bool plat_mkdir(const char *path) { wdog_refresh(); return rg_storage_mkdir(path); }
/* The files being written (a pack, a game's unpacked files), so a preparation cancelled with B
   can close and delete the one it was making: a file left open would leave its clusters lost on
   the card, and a half-made one is not kept either (each maker writes its header or its "done"
   mark last, so one would be made again anyway -- deleting it just gives the room back). */
#define MAX_WR 4
static struct { FILE *f; char path[256]; } g_wr[MAX_WR];
static void wr_track(FILE *f, const char *path)
{
	for (int i = 0; i < MAX_WR; i++)
		if (!g_wr[i].f && strlen(path) < sizeof g_wr[i].path) { g_wr[i].f = f; strcpy(g_wr[i].path, path); return; }
}
static void wr_untrack(FILE *f)
{
	for (int i = 0; i < MAX_WR; i++)
		if (g_wr[i].f == f) g_wr[i].f = NULL;
}
static void wr_drop_all(void)
{
	for (int i = 0; i < MAX_WR; i++)
		if (g_wr[i].f) {
			fclose(g_wr[i].f);
			g_wr[i].f = NULL;
			int r = remove(g_wr[i].path);
			logf_("ScummVM: %s, half made: %s\n", g_wr[i].path, r == 0 ? "deleted" : "could not delete it");
		}
}

void *plat_fopen(const char *path, const char *mode)
{
	wdog_refresh();
#ifdef SVM_DIAG_TRACE
	if (g_trace) logf_("open %s %s\n", mode, path);
#endif
	FILE *f = fopen(path, mode);
	if (!f && mode[0] == 'r') logf_("ScummVM: cannot open %s\n", path);
	if (f && mode[0] == 'w') wr_track(f, path);
	return f;
}
/* Every card read and write of the core: one card command per transfer of 1 KB or more
   (src/sd_onecmd.c; `sd_onecmd` = 0 puts them back on stdio for an A/B). */
uint32_t plat_fread(void *buf, uint32_t n, void *f) { wdog_refresh(); return (uint32_t)sd_fread(buf, n, (FILE *)f); }
uint32_t plat_fwrite(const void *buf, uint32_t n, void *f)
{
	wdog_refresh();
	if (g_prep_on) odroid_overlay_progress_poll_cancel();   /* (B latched between the bar's steps) */
	return (uint32_t)sd_fwrite(buf, n, (FILE *)f);
}
/* A seek far into a big file walks its cluster chain link by link (FatFs, no fast seek): to
   300 MB into Freddy Pharkas's 600 MB RESOURCE.AUD that outlasted the watchdog. So it goes in
   steps, forward from where the file is (FatFs then walks on from there), fed between them. */
#define SEEK_STEP (4u << 20)
bool plat_fseek(void *f, int32_t off, int whence)
{
	wdog_refresh();
	if (whence == SEEK_SET && off > (int32_t)SEEK_STEP) {
		long cur = ftell((FILE *)f);
		if (cur < 0 || cur > off) cur = 0;          /* (backwards: from the start in any case) */
		while (off - cur > (long)SEEK_STEP) {
			cur += SEEK_STEP;
			if (fseek((FILE *)f, cur, SEEK_SET)) return false;
			wdog_refresh();
		}
	}
	return fseek((FILE *)f, off, whence) == 0;
}
int32_t plat_ftell(void *f) { return (int32_t)ftell((FILE *)f); }
void plat_fclose(void *f) { wdog_refresh(); wr_untrack((FILE *)f); fclose((FILE *)f); wdog_refresh(); }
uint32_t plat_frdbuf_size(void) { uint32_t n = sd_rdbuf; return n >= 512u && n <= (256u << 10) ? n : 0; }

/* The game's files, cached in external flash before ScummVM starts (the firmware unmaps the
   flash while it writes it, and most of ScummVM runs from there). */
#define MAX_MAPPED 160                    /* Indiana Jones 3 VGA: ~95 files, one per room */
#define MAX_CACHED_FILE (24u << 20)
static struct { char name[28]; const uint8_t *data; uint32_t size; uint8_t key, fixed; } g_map[MAX_MAPPED];
static int g_mapped, g_files;
static bool g_sci;                       /* an SCI game: none of its files cached (cache_game) */

/* Called by the firmware with each 16 KB of a file on its way into flash (OSPI is unmapped
   then: this must stay resident, and it is -- platform_core.o is in the RAM image). SCUMM
   v4-v6 data files go in decrypted, so their resources can be used where they lie. */
uint8_t *odroid_overlay_cache_file_in_flash_relocate(const char *file_path, uint32_t *file_size_p, bool byte_swap,
                                                     void (*relocate_cb)(uint8_t *, uint32_t, uint32_t, uint8_t *, uint32_t));
uint8_t *odroid_overlay_cache_file_in_flash_relocate_cancellable(const char *file_path, uint32_t *file_size_p,
                                                                 bool byte_swap,
                                                                 void (*relocate_cb)(uint8_t *, uint32_t, uint32_t, uint8_t *, uint32_t));
static uint8_t g_decrypting, g_fixed_key;           /* g_fixed_key: svm_fixed_key() of the file going in */
static void decrypt_chunk(uint8_t *buf, uint32_t len, uint32_t offset, uint8_t *addr, uint32_t size)
{
	(void)addr; (void)size;
	if (offset == 0) g_decrypting = g_fixed_key ? g_fixed_key : svm_xor69_data(buf, len) ? 0x69 : 0;
	if (!g_decrypting) return;
	uint32_t *w = (uint32_t *)buf, i = 0, k = g_decrypting * 0x01010101u;   /* the buffer is the firmware's, word-aligned */
	for (; i < len / 4; i++) w[i] ^= k;
	for (i *= 4; i < len; i++) buf[i] ^= g_decrypting;
}

/* Data files too big for the flash (Full Throttle's FT.LA1, Beneath a Steel Sky's sky.dsk):
   their resource packs (src/pack.c), made on the card the first time and put in the flash in
   pieces (svm_pack_split), each where there is room for it */
/* the firmware's blob store (Core/Inc/gw_flash_alloc.h, through the bridge) */
typedef struct {
	uint32_t key_crc, flash_address, prog_addr, erase_addr, erase_left, total, done, erase_size_total;
	bool active;
} flash_stream_t;
const uint8_t *lookup_data_in_flash(const char *key, uint32_t *size_out);
bool store_data_begin(flash_stream_t *st, const char *key, uint32_t total_size);
bool store_data_append(flash_stream_t *st, const uint8_t *buf, uint32_t len);
const uint8_t *store_data_finish(flash_stream_t *st);
void store_data_abort(flash_stream_t *st);

#define MAX_PACKS 6                      /* (Broken Sword II: the players' cluster and its zones) */
static struct {
	char name[28];
	const pack_head_t *head;
	int pieces;
	uint32_t start[SVM_PACK_MAX_PIECES];
	const uint8_t *at[SVM_PACK_MAX_PIECES];
} g_pack[MAX_PACKS];
static int g_packs;

/* The progress bars ("Preparing the game", "Copying the game to the flash"), with the
   firmware's own colours. The bar, the top
   strip, the clock and the battery icon are drawn in CLUT slots 64..72, which the firmware fills
   with its colours (theme, white, greys, battery) only while a CLUT of 32 colours or fewer is
   loaded -- with the game's 256 they hold the game's colours, and the battery bars came out blue.
   The PAUSE menu brackets itself with lcd_overlay_clut_begin()/end(), which the ABI does not
   give a core. So while the bar is up the LCD gets a CLUT of 16 colours, black but for the battery bars' two (the frame
   buffers cleared to index 0 first, so nothing of the game shows through it), and the game's
   256 go back when the work ends, however it ends (bar_end: plat_blob's exit, after cache_pack's
   pack and pieces, a preparation's 100% -- and the next frame shown, for an engine that gives up
   before 100%). A palette the game sets meanwhile is kept (g_clut) and goes up then. The colours
   in slots 64..72 are the launcher's theme, whichever it is (Mario, Zelda, the user's): the
   firmware sets them from it (gui_apply_colors_to_overlay_clut). */
static void bar_begin(void)
{
	if (g_bar_on) return;
	lcd_sleep_while_swap_pending();
	lcd_clear_buffers();
	lcd_set_clut(g_small_clut, 16);
	g_bar_on = true;
}
static void bar_end(bool redraw)
{
	g_prep_on = false;
	if (!g_bar_on) return;
	g_bar_on = false;
	lcd_sleep_while_swap_pending();
	lcd_clear_buffers();                    /* (the bar, drawn in slots the game uses) */
	if (g_pal_dirty) pal_flush();           /* a palette set while the bar was up */
	else lcd_set_clut(g_pal_seen ? g_hw : g_small_clut, g_pal_seen ? 256 : 16);
	if (redraw) plat_redraw();              /* the game's last frame, if it had shown one */
}
/* (at most ~32 characters: the bar's box cuts the rest off) */
static const gw_i18n_entry_t i18n_preparing[] = {
	{ "en", "Preparing the game (first time)" }, { "es", "Preparando juego (solo 1 vez)" },
	{ "fr", "Préparation du jeu (1re fois)" }, { "de", "Spiel vorbereiten (nur 1. Mal)" },
	{ "it", "Preparazione gioco (1a volta)" }, { "pt", "A preparar jogo (só 1 vez)" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_copying[] = {
	{ "en", "Copying the game to the flash..." }, { "es", "Copiando el juego a la flash..." },
	{ "fr", "Copie du jeu dans la flash..." }, { "de", "Spiel wird in Flash kopiert..." },
	{ "it", "Copia del gioco nella flash..." }, { "pt", "A copiar o jogo para a flash..." }, GW_I18N_END };
/* The copy to the flash can be cancelled with B, like the launcher's own ROM caching: the
   firmware's cancellable bar ("B: Cancel" under it) and its B latch, polled at every 16 KB so
   a short tap is not missed. The latch is reset by a bar drawn at 0%, so the first bar of a
   copy is always drawn, at 0. Cancelled: the piece is dropped (store_data_abort) and the core
   goes back to the menu (copy_cancelled) -- the game cannot start half copied (SCI needs its
   pack in the flash), and the next launch offers the copy again. Returns false once B is down. */
static bool g_copy_cancel;
static int g_copy_pct;                  /* the copy bar's last value (mark_game draws it again) */
static bool copy_bar(int pct)
{
	g_copy_pct = pct;
	bool first = !g_bar_on;
	bar_begin();
	if (first) lcd_sleep_while_swap_pending();
	if (!first && lcd_is_swap_pending()) return !odroid_overlay_progress_poll_cancel();
	bool go = odroid_overlay_draw_progress_bar_cancellable(gw_i18n(i18n_copying), (uint8_t)(first ? 0 : pct));
	lcd_swap();
	return go;
}
static bool copy_go(void) { return !odroid_overlay_progress_poll_cancel(); }

/* The launcher's "in flash" mark. Retro-Go marks a game in its list when the file it lists is
   in the flash cache (gui_rom_flash_cache_probe: flash_file_is_cached(path), i.e. path + date +
   size). For ScummVM that file is the .scummvm text file, which is never copied: the game's data
   go in under their own names and keys, which the menu knows nothing of. So the core puts the
   .scummvm file in the flash too, as it is, with the firmware's own call for a whole file.

   When: just BEFORE the first piece of the game is copied (mark_before_copy), or, for a game
   whose pieces are in the flash already, when the first of them is found there (flash_seen).
   The cache is a ring that overwrites its oldest data, so a mark written before the game's
   first piece is overwritten before any of the game is. (It used to be written after the
   first piece: on the console, a 37 MB game copied later took that first piece and left the
   mark, and the game was listed as in the flash and started with a copy.) A game that never
   gets as far as a copy is not marked, and a mark lost on its own -- the .scummvm file edited:
   its date and size are part of the key -- comes back the next time the game is started.
   It cannot be made exact: the firmware has no call to drop an entry, so a game marked after
   its data (copied by an older core, or its mark lost), a copy cancelled or out of room, or
   the index (256 entries, replaced in turn when full) letting go of the data but not of the
   mark, leave a game marked that starts with a copy.

   What it costs: one erase block of the flash and one entry of the index. A block is 4 KB on
   most chips and 256 KB on the Spansion ones, and the ABI does not say which is fitted. But
   everything in the cache starts on a block boundary, so one address that is not a multiple of
   256 KB proves the blocks are smaller: the mark waits for that, and on a chip with 256 KB
   blocks it is never written. The first address looked at is the engine image's own, which
   is in the flash before any game is (flash_know); on a 4 KB chip it lands on such a multiple
   once in 64, and the mark then waits for a piece of the game that does not.

   The firmware draws its "Storing in flash memory" bar for any file it writes, and this is not
   a step to show: the screen is black while it does (a CLUT of 256 blacks -- the bar is drawn in
   CLUT slots, which hold the firmware's colours only under a CLUT of 32 or fewer), and what was
   there goes back: the copy bar at its value, or the game's frame. */
static uint32_t g_flash_bits;
static bool g_mark_tried;
static void mark_game(void)
{
	if (g_mark_tried || !ACTIVE_FILE || !ACTIVE_FILE->path[0]) return;
	if (!(g_flash_bits & 0x3ffff)) return;  /* (all on 256 KB boundaries so far) */
	g_mark_tried = true;
	static const uint32_t black[256];
	bool bar = g_bar_on;
	lcd_sleep_while_swap_pending();
	lcd_clear_buffers();
	lcd_set_clut(black, 256);
	uint32_t n = 0;
	uint8_t *m = odroid_overlay_cache_file_in_flash_relocate(ACTIVE_FILE->path, &n, false, NULL);
	logf_("ScummVM: %s %s (the menu's mark)\n", ACTIVE_FILE->path, m ? "is in the flash" : "could not be put in the flash");
	lcd_sleep_while_swap_pending();
	lcd_clear_buffers();
	if (bar) {
		lcd_set_clut(g_small_clut, 16);
		if (!g_prep_on && !copy_bar(g_copy_pct)) g_copy_cancel = true;
	} else {
		if (g_pal_dirty) pal_flush();
		else lcd_set_clut(g_pal_seen ? g_hw : g_small_clut, g_pal_seen ? 256 : 16);
		plat_redraw();
	}
}
/* Where this engine image is in the flash: the first evidence of the chip's block size, there
   before any piece of a game. The image was put in the flash by the loader under this path, so
   this is a cache hit: nothing is written and no bar is drawn. */
extern char svm_core_path[];
static void flash_know(void)
{
	static bool done;
	if (done || !svm_core_path[0]) return;
	done = true;
	uint32_t n = 0;
	g_flash_bits |= (uint32_t)(uintptr_t)odroid_overlay_cache_file_in_flash_relocate(svm_core_path, &n, false, NULL);
}
/* a piece of the game is about to be copied to the flash */
static void mark_before_copy(void)
{
	flash_know();
	mark_game();
}
/* A precaution: should the data cache still hold something of the flash from before a copy, it
   would be read instead of what has just been written. Never seen in this core. The whole
   cache is 16 KB: written back and emptied.
   (By set and way, as CMSIS' SCB_CleanInvalidateDCache.) */
static void __attribute__((noinline)) dcache_empty(void)
{
	*(volatile uint32_t *)0xE000ED84 = 0;                      /* CSSELR: the L1 data cache */
	__asm volatile("dsb");
	uint32_t id = *(volatile uint32_t *)0xE000ED80;            /* CCSIDR: its sets and ways */
	for (int32_t set = (id >> 13) & 0x7fff; set >= 0; set--)
		for (int32_t way = (id >> 3) & 0x3ff; way >= 0; way--)
			*(volatile uint32_t *)0xE000EF74 = (uint32_t)set << 5 | (uint32_t)way << 30;   /* DCCISW */
	__asm volatile("dsb\n isb");
}
/* p: where a piece of the game is in the flash (NULL: it is not) */
static const uint8_t *flash_seen(const uint8_t *p)
{
	if (p) {
		dcache_empty();
		g_flash_bits |= (uint32_t)(uintptr_t)p;
		mark_game();
	}
	return p;
}
void plat_quit(void);
static void copy_cancelled(void)
{
	logf_("ScummVM: copy to the flash cancelled (B): back to the menu\n");
	plat_quit();
}
/* The bar is drawn in the overlay's CLUT slots, which hold the GAME's colours once it has set
   its palette: Drascula unpacking its archives with a black palette showed nothing but black
   for minutes. The firmware's overlay colours are stamped in while the bar is up. */
/* A CLUT the overlay is visible with whatever palette the game had set: the theme's colours in
   the overlay slots, white and greys after them, and a colour cube everywhere else (for what
   the overlay picks by nearest colour). Drascula, black palette: the bar did not show, nor the
   text of an error message ("a dark screen with green"). The game's own goes back with g_hw. */
static void ui_clut(void)
{
	uint32_t ov[LCD_OVERLAY_CLUT_MAX] = { 0x101810, 0x40c040, 0xe0e0e0, 0x208020, 0xffffff, 0x808080, 0x404040 };
	/* the launcher's theme, as Retro-Go's own bars have it (gui.c, gui_apply_colors_to_overlay_clut:
	   background, main, selected, disabled) */
	void **cc = gw_firmware_abi()->curr_colors_ptr;
	const uint16_t *theme = cc ? (const uint16_t *)*cc : NULL;
	for (int i = 0; theme && i < 4; i++) {
		uint32_t c = theme[i], r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
		ov[i] = ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
	}
	static uint32_t clut[256];
	for (int i = 0; i < 252; i++)
		clut[i] = (uint32_t)(i / 42 * 51) << 16 | (uint32_t)(i / 6 % 7 * 42) << 8 | (uint32_t)(i % 6 * 51);
	for (int i = 252; i < 256; i++) clut[i] = 0xffffff;
	for (int i = 0; i < LCD_OVERLAY_CLUT_MAX; i++) clut[LCD_OVERLAY_CLUT_BASE + i] = ov[i];
	lcd_sleep_while_swap_pending();
	lcd_set_clut(clut, 256);
}

/* "Preparing the game (first time)" -- a .gwpack, sci.gwpack, neverhood.gwp, Drascula's gwx/ --
   can be cancelled with B as the copy to the flash is: the same cancellable bar (drawn at 0 first,
   which resets its B latch), B also latched at every write (plat_fwrite). Cancelled: the file being
   made is closed and deleted (wr_drop_all) and the core goes back to the menu; the next launch
   makes it again from the start (a half-made one is never taken: each is checked by its header or
   a mark written last). */
/* Broken Sword II prepares several files in a row at its first start (the common part, the
   characters, the zone): each bar says which and how many there are ("2/3:
   protagonistas (solo 1 vez)"), where three bars with the same words looked like the same one starting over */
static char g_prep_label[40];
static bool g_bs, g_bs2;                 /* (a Broken Sword, the second: far below) */
static int g_prep_k, g_prep_n;
static const gw_i18n_entry_t i18n_prep_word[] = {
	{ "en", "(first time)" }, { "es", "(solo 1 vez)" }, { "fr", "(1re fois)" }, { "de", "(nur 1. Mal)" },
	{ "it", "(1a volta)" }, { "pt", "(so 1 vez)" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_prep_general[] = { { "en", "general" }, { "es", "general" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_prep_players[] = {
	{ "en", "characters" }, { "es", "protagonistas" }, { "fr", "personnages" }, { "de", "Figuren" },
	{ "it", "personaggi" }, { "pt", "personagens" }, GW_I18N_END };
static void prep_label(const char *name)
{
	static const struct { const char *file, *en, *es; } zone[] = {
		{ "paris", "Paris", "Paris" }, { "docks", "Marseille", "Marsella" }, { "warehous", "warehouse", "almacen" },
		{ "quaramon", "Quaramonte", "Quaramonte" }, { "carib1", "Caribbean 1", "Caribe 1" },
		{ "carib2", "Caribbean 2", "Caribe 2" }, { "carib3", "Caribbean 3", "Caribe 3" }, { "jungle", "jungle", "selva" },
		{ "pyramid1", "pyramid 1", "piramide 1" }, { "pyramid2", "pyramid 2", "piramide 2" } };
	const char *b = strrchr(name, '/');
	b = b ? b + 1 : name;
	size_t n = strlen(b) > 4 ? strlen(b) - 4 : strlen(b);
	const char *what = NULL;
	if (n == 7 && !strncasecmp(b, "general", 7)) what = gw_i18n(i18n_prep_general);
	else if (n == 7 && !strncasecmp(b, "players", 7)) what = gw_i18n(i18n_prep_players);
	else {
		const char *lang = gw_firmware_abi()->i18n_lang_code();
		for (unsigned i = 0; i < sizeof zone / sizeof zone[0]; i++)
			if (strlen(zone[i].file) == n && !strncasecmp(b, zone[i].file, n))
				what = lang && !strncmp(lang, "es", 2) ? zone[i].es : zone[i].en;
	}
	g_prep_k++;
	if (g_prep_n < g_prep_k) g_prep_n = g_prep_k;
	if (what) snprintf(g_prep_label, sizeof g_prep_label, "%d/%d: %s %s", g_prep_k, g_prep_n, what, gw_i18n(i18n_prep_word));
	else g_prep_label[0] = 0;
}

static void prepare_cancelled(void)
{
	logf_("ScummVM: preparing the game cancelled (B): back to the menu (made again next time)\n");
	wr_drop_all();
	plat_quit();
}
static void prepare_bar(int pct)
{
	bool first = !g_prep_on || !g_bar_on;
	bar_begin();
	g_prep_on = true;
	if (first) lcd_sleep_while_swap_pending();
	bool go;
	if (!first && lcd_is_swap_pending()) go = !odroid_overlay_progress_poll_cancel();
	else {
		go = odroid_overlay_draw_progress_bar_cancellable(g_prep_label[0] ? g_prep_label : gw_i18n(i18n_preparing), (uint8_t)(first ? 0 : pct));
		lcd_swap();
	}
	if (!go) prepare_cancelled();
	if (pct >= 100) bar_end(true);
}
static void pack_progress(int pct) { prepare_bar(pct); }
const char *plat_ui_lang(void) { return gw_firmware_abi()->i18n_lang_code(); }
void plat_progress(int pct) { prepare_bar(pct); }

/* what this start has in the flash of the game (KB): the files whole, the packs' pieces */
static uint32_t g_flash_kb;

/* piece k of the pack in the flash, by key (the firmware's blob store): put there from the
   card when it is not there yet. The key carries what the pack was made from, so a new pack
   (the game's files changed) does not find the old pieces. */
static const uint8_t *pack_piece(void *f, void *fsrc, const char *name, const pack_head_t *h, uint32_t start, uint32_t len,
                                 int k, uint32_t *done, uint32_t total)
{
	char key[96];
	/* (and where the piece starts and its size: pieces of another size -- the 8 MB ones of
	   before -- were found under the same key, with another length, and so kept as files in
	   use by the firmware while their 3 MB ones were written next to them: no room) */
	snprintf(key, sizeof key, "svm-pack|%s|%lx|%lx|%lx|%d|%lx|%lx", name, (unsigned long)h->src_size,
	         (unsigned long)h->src_sum, (unsigned long)h->total, k, (unsigned long)start, (unsigned long)len);
	uint32_t got = 0;
	const uint8_t *p = lookup_data_in_flash(key, &got);
	if (p && got == len) { *done += len; return flash_seen(p); }
	static flash_stream_t st;                 /* (the firmware's: the caller owns it) */
	uint8_t *buf = (uint8_t *)malloc(16384);
	if (!buf) return NULL;
	mark_before_copy();
	if (!store_data_begin(&st, key, len)) { free(buf); return NULL; }
	uint8_t last = 0xff;
	for (uint32_t left = len; left;) {
		uint32_t n = left < 16384 ? left : 16384;
		if (!svm_pack_read(f, fsrc, h, start + (len - left), buf, n) || !store_data_append(&st, buf, n)) { store_data_abort(&st); free(buf); return NULL; }
		left -= n;
		*done += n;
		uint8_t pct = (uint8_t)((uint64_t)*done * 100 / total);
		bool go = pct != last ? copy_bar(pct) : copy_go();
		last = pct;
		if (!go) { store_data_abort(&st); free(buf); g_copy_cancel = true; return NULL; }
	}
	free(buf);
	return flash_seen(store_data_finish(&st));
}

static void cache_pack(const char *name, uint32_t size)
{
	char src[320], dst[330];
	snprintf(src, sizeof src, "%s/%s", g_game, name);
	if (g_packs >= MAX_PACKS || strlen(name) >= sizeof g_pack[0].name || !svm_pack_candidate(src, size)) return;
	snprintf(dst, sizeof dst, "%s.gwpack", src);
	pack_head_t h;
	plat_stat_t st = plat_stat(dst);
	int valid = 0;
	if (st.exists && !st.is_dir) {
		void *f = plat_fopen(dst, "rb");
		if (f) {
			valid = plat_fread(&h, sizeof h, f) == sizeof h && svm_pack_valid(&h, st.size, src, size);
			plat_fclose(f);
		}
	}
	if (!valid) {
		logf_("ScummVM: making %s.gwpack (%s)\n", name, g_bs && !g_bs2 ? "the table of its resources" : "the resources but the sounds, for the flash");
		if (g_bs2) prep_label(name);
		pack_progress(0);
		int built = svm_pack_build(src, size, dst, pack_progress);
		g_prep_label[0] = 0;
		if (!built) {
			bar_end(true);
			logf_("ScummVM: could not make %s.gwpack: its resources are read from the SD card\n", name);
			return;
		}
		void *f = plat_fopen(dst, "rb");
		valid = f && plat_fread(&h, sizeof h, f) == sizeof h;
		if (f) plat_fclose(f);
		if (!valid) return;
	}
	typeof(g_pack[0]) *P = &g_pack[g_packs];
	void *f = plat_fopen(dst, "rb");
	if (!f) return;
	void *fsrc = h.reserved == PACK_SWORD1 ? plat_fopen(src, "rb") : NULL;   /* (its blocks: the cluster's own) */
	if (h.reserved == PACK_SWORD1 && !fsrc) { plat_fclose(f); return; }
	P->pieces = svm_pack_split(f, &h, P->start, SVM_PACK_MAX_PIECES);
	uint32_t done = 0;
	int k = 0;
	for (; k < P->pieces; k++) {
		uint32_t end = k + 1 < P->pieces ? P->start[k + 1] : h.total;
		P->at[k] = pack_piece(f, fsrc, name, &h, P->start[k], end - P->start[k], k, &done, h.total);
		if (!P->at[k]) break;
	}
	plat_fclose(f);
	if (fsrc) plat_fclose(fsrc);
	if (g_copy_cancel) copy_cancelled();
	bar_end(true);
	if (!P->pieces || k < P->pieces) {
		logf_("ScummVM: no room in external flash for %s.gwpack (piece %d of %d)\n", name, k + 1, P->pieces);
		return;
	}
	strcpy(P->name, name);
	P->head = (const pack_head_t *)P->at[0];
	g_packs++;
	g_flash_kb += P->head->total >> 10;
	logf_("ScummVM: %s: %lu resources (%lu KB) in external flash, in %d pieces\n", name,
	      (unsigned long)h.count, (unsigned long)(h.total / 1024), P->pieces);
}

const uint8_t *plat_blob(const char *key, const char *path, uint32_t *size, int force)
{
	uint32_t got = 0;
	const uint8_t *p = lookup_data_in_flash(key, &got);
#ifdef SVM_FORCE_PACK_COPY
	p = NULL;     /* diagnostic build: every pack is copied again, to time the copy (docs/sd-un-comando.md) */
#endif
	plat_stat_t st = { 0 };
	if (path) st = plat_stat(path);
	if (p && !force && (!st.exists || got == st.size)) { *size = got; return flash_seen(p); }
	if (!st.exists || st.is_dir || !st.size) return NULL;
	void *f = plat_fopen(path, "rb");
	uint8_t *buf = f ? (uint8_t *)malloc(16384) : NULL;
	static flash_stream_t fs;                 /* (the firmware's: the caller owns it) */
	logf_("ScummVM: copying %s to the flash (%lu KB)\n", path, (unsigned long)(st.size / 1024));
	log_save();
	mark_before_copy();
	if (!buf || !store_data_begin(&fs, key, st.size)) {
		free(buf);
		if (f) plat_fclose(f);
		logf_("ScummVM: no room in external flash for %s (%lu KB)\n", path, (unsigned long)(st.size / 1024));
		return NULL;
	}
	uint8_t last = 0xff;
	uint32_t done = 0;
	for (uint32_t left = st.size; left;) {
		uint32_t n = left < 16384 ? left : 16384;
		if (plat_fread(buf, n, f) != n || !store_data_append(&fs, buf, n)) {
			store_data_abort(&fs);
			p = NULL;
			goto out;
		}
		left -= n;
		done += n;
		uint8_t pct = (uint8_t)((uint64_t)done * 100 / st.size);
		bool go;
		if (pct != last) {
			go = copy_bar(pct);
			if (pct / 10 != last / 10 || last == 0xff) {      /* (to the screen of a reset too) */
				logf_("ScummVM: copied %u%%\n", pct);
				if (pct % 25 < 10) log_save();
			}
			last = pct;
		} else go = copy_go();
		if (!go) {
			store_data_abort(&fs);
			p = NULL;
			g_copy_cancel = true;
			goto out;
		}
	}
	logf_("ScummVM: copy written, closing it\n");
	log_save();
	p = store_data_finish(&fs);
	logf_("ScummVM: copy closed: %s\n", p ? "ok" : "FAILED");
	log_save();
out:
	free(buf);
	plat_fclose(f);
	if (g_copy_cancel) copy_cancelled();
	bar_end(true);
	if (p) *size = st.size;
	logf_("ScummVM: %s %s external flash\n", path, p ? "copied into" : "could not be copied into");
	return flash_seen(p);
}

const void *plat_map_pack(const char *path)
{
	size_t gl = strlen(g_game);
	if (strncasecmp(path, g_game, gl) || path[gl] != '/') return NULL;
	for (int i = 0; i < g_packs; i++)
		if (!strcasecmp(g_pack[i].name, path + gl + 1)) return g_pack[i].head;
	return NULL;
}

const void *plat_pack_ptr(const pack_head_t *h, uint32_t off)
{
	for (int i = 0; i < g_packs; i++)
		if (g_pack[i].head == h) {
			int k = g_pack[i].pieces - 1;
			while (k > 0 && off < g_pack[i].start[k]) k--;
			return g_pack[i].at[k] + (off - g_pack[i].start[k]);
		}
	return (const uint8_t *)h + off;
}

/* name: relative to the game folder ("FT.LA1", "DATA/ICONS.NUT") */
/* The engine data files ScummVM ships (dists/engine-data) come in the release zip, in
   /cores/scummvm: one is copied into the game's folder when the game there needs it and has
   none (or one of another size), so it goes to the flash with the game's files, as before. */
static void provide_dat(const char *marker, const char *dat)
{
	char m[340], d[340], s[340];
	snprintf(m, sizeof m, "%s/%s", g_game, marker);
	if (!plat_stat(m).exists) return;
	snprintf(s, sizeof s, "/cores/scummvm/%s", dat);
	plat_stat_t src = plat_stat(s);
	if (!src.exists) return;
	snprintf(d, sizeof d, "%s/%s", g_game, dat);
	plat_stat_t dst = plat_stat(d);
	if (dst.exists && dst.size == src.size) return;
	void *in = plat_fopen(s, "rb"), *out = in ? plat_fopen(d, "wb") : NULL;
	uint32_t done = 0;
	static uint8_t buf[4096];
	for (uint32_t n; out && (n = plat_fread(buf, sizeof buf, in)) > 0; done += n)
		if (plat_fwrite(buf, n, out) != n) break;
	if (out) plat_fclose(out);
	if (in) plat_fclose(in);
	logf_("ScummVM: %s copied into the game's folder (%lu of %lu bytes)\n", dat,
	          (unsigned long)done, (unsigned long)src.size);
}

static bool g_drascula;
static bool g_bs, g_bs2;                 /* (a Broken Sword, the second: below) */
static void cache_rel(const char *name, uint32_t size)
{
	size_t n = strlen(name);
	if (g_mapped >= MAX_MAPPED || size == 0 || n >= sizeof g_map[0].name) return;
	if (n > 8 && !strcasecmp(name + n - 8, ".scummvm")) return;
	if (n > 7 && !strcasecmp(name + n - 7, ".gwpack")) return;
	if (name[0] == '.') return;              /* macOS's ._files and .DS_Store */
	/* not game data: manuals, icons, the DOS program (no need to fill the flash with them) */
	static const char *const skip[] = { ".pdf", ".ico", ".exe", ".com", ".txt", ".doc", ".bat", ".jpg", ".png", ".nfo" };
	for (unsigned i = 0; i < sizeof skip / sizeof skip[0]; i++)
		if (n > 4 && !strcasecmp(name + n - 4, skip[i])) return;
	/* Drascula: its archives are unpacked onto the card on the first start (gwx/, read from
	   there) and the CD music is 280 MB of FLAC tracks -- none of it for the flash */
	if (g_drascula && (!strncasecmp(name, "packet.", 7) || !strncasecmp(name, "track", 5))) return;
	g_files++;
	if (g_sci) return;                       /* (cache_game) */
	/* bigger than this stays on the SD card (a talkie's speech file is ~200 MB, the flash 64) */
	/* Broken Sword II's clusters (up to 40 MB, and the game cannot do without the one of the
	   part being played) go in as packs, in pieces: Paris, 28 MB in one, found no room in a row
	   in a flash that already held the common part (pack.c) */
	/* (Broken Sword's too, since: a 24 MB zone in one piece needs 24 MB free in a row, and
	   where it does not fit it leaves that room unused; its pack on the card is only a table) */
	if (g_bs && size > SVM_SWORD2_PACKED && n > 4 && !strcasecmp(name + n - 4, ".clu")) {
		cache_pack(name, size);
		return;
	}
	if (size > MAX_CACHED_FILE) {
		logf_("ScummVM: %s (%lu KB) is read from the SD card\n", name, (unsigned long)(size / 1024));
		cache_pack(name, size);
		return;
	}
	char path[320];
	snprintf(path, sizeof path, "%s/%s", g_game, name);
	/* An encrypted SCUMM data file goes in under "folder//name": the same file to FatFs, but a
	   new key to the firmware's flash cache (path + date + size). A copy cached raw by an
	   older core is then not found, and this one is decrypted on its way in -- copying the
	   file to the card again does not help, since a copy keeps the file's date. */
	uint8_t head[8];
	void *f = plat_fopen(path, "rb");
	if (f) {
		if (plat_fread(head, sizeof head, f) == sizeof head && svm_xor69_data(head, sizeof head))
			snprintf(path, sizeof path, "%s//%s", g_game, name);
		plat_fclose(f);
	}
	/* ...and so does a file kept XORed by name (Soltys' vol.dat), with three slashes */
	g_fixed_key = svm_fixed_key(name);
	if (g_fixed_key) snprintf(path, sizeof path, "%s///%s", g_game, name);
	uint32_t got = 0;
	/* (the firmware's bar, "Storing in flash memory...", with "B: Cancel": B goes back to the menu) */
	mark_before_copy();                      /* (this call copies the file, if it is not there) */
	uint8_t *p = odroid_overlay_cache_file_in_flash_relocate_cancellable(path, &got, false, decrypt_chunk);
	uint8_t fixed = g_fixed_key;
	g_fixed_key = 0;
	if (!p && odroid_overlay_progress_poll_cancel()) copy_cancelled();
	if (!p) return;                          /* no room: read from the SD card */
	g_map[g_mapped].fixed = fixed;
	strcpy(g_map[g_mapped].name, name);
	g_map[g_mapped].data = p;
	g_map[g_mapped].size = got;
	g_mapped++;
	g_flash_kb += got >> 10;
	flash_seen(p);
}

/* Subfolders (SCUMM v7: DATA/ with the fonts and the bike scenes' tables, VIDEO/ with the
   cutscenes): their .NUT files only (fonts and sprites, which the engine then draws from the
   flash instead of decoding them into memory), after the folder's own. Everything else there
   is read from the card. Not "every small file": Full Throttle has 140 of them, and the
   firmware's flash cache keeps track of a limited number of files per game -- past it, it
   erased files still in use (seen on the console: garbage resources, videos not found). */
#define MAX_SUBDIRS 4
#define MAX_SUBDIR_FILE (256u << 10)
static char g_subdirs[MAX_SUBDIRS][16], g_cur_subdir[16];
static int g_nsubdirs;

static void cache_one(const char *name, bool is_dir, uint32_t size, void *arg)
{
	(void)arg;
	if (is_dir) {
		if (g_nsubdirs < MAX_SUBDIRS && strlen(name) < sizeof g_subdirs[0] && name[0] != '.')
			strcpy(g_subdirs[g_nsubdirs++], name);
		return;
	}
	cache_rel(name, size);
}

static void cache_sub(const char *name, bool is_dir, uint32_t size, void *arg)
{
	(void)arg;
	char rel[sizeof g_map[0].name];
	size_t n = strlen(name);
	if (is_dir || size > MAX_SUBDIR_FILE || n < 5 || strcasecmp(name + n - 4, ".nut") || name[0] == '.') return;
	if ((size_t)snprintf(rel, sizeof rel, "%s/%s", g_cur_subdir, name) >= sizeof rel) return;
	cache_rel(rel, size);
}

/* ---- Broken Sword: its clusters (150 MB) do not all fit in the flash ----
   The ones every part of the game uses go in, then the "zones" (one cluster per part of the
   world) as many as fit, the most recently needed first (SAVE_DIR/sword1_zones.txt). The game
   reaching a room whose zone is not in the flash saves itself between the two rooms and comes
   back here (gw_sword1_zone): the next start puts that zone in and goes on from that save. */
/* Broken Sword II (260 MB of clusters) likewise: the room's cluster is its zone
   (Screen::initBackground -> gw_sword2_zone), files sword2_zones.txt and sword2_zone.sav. */
static const char *const bs1_fixed[] = { "swordres.rif", "scripts.clu", "compacts.clu", "text.clu", "general.clu", "maps.clu" };
static const char *const bs1_zones[] = { "paris1", "paris2", "paris3", "paris4", "ireland", "syria", "spain", "scotland", "train" };
static const char *const bs2_fixed[] = { "resource.tab", "resource.inf", "cluster.tab", "scripts.clu", "text.clu", "font.clu", "general.clu", "players.clu" };
static const char *const bs2_zones[] = { "paris", "docks", "quaramon", "warehous", "carib1", "carib2", "carib3", "jungle", "pyramid1", "pyramid2" };
#define BS_MAX_ZONES 10
static const char *const *bs_fixed = bs1_fixed, *const *bs_zones = bs1_zones;
static unsigned bs_nfixed = sizeof bs1_fixed / sizeof bs1_fixed[0], bs_nzones = sizeof bs1_zones / sizeof bs1_zones[0];
static const char *g_bs_zones_file = SAVE_DIR "/sword1_zones.txt", *g_bs_zone_save = SAVE_DIR "/sword1_zone.sav";
#define BS_ZONES_FILE g_bs_zones_file
#define BS_ZONE_SAVE g_bs_zone_save
static char g_bs_dir[12];                 /* the clusters' folder under the game's ("clusters/" or "") */
static char g_bs_noroom[12];              /* the zone that found no room in the flash at this start */
static bool g_bs;

static bool bs_detect(void)
{
	char p[340];
	snprintf(p, sizeof p, "%s/clusters/swordres.rif", g_game);
	if (plat_stat(p).exists) { strcpy(g_bs_dir, "clusters/"); svm_pack_piece = 3u << 20; return g_bs = true; }
	snprintf(p, sizeof p, "%s/swordres.rif", g_game);
	if (plat_stat(p).exists) { g_bs_dir[0] = 0; svm_pack_piece = 3u << 20; return g_bs = true; }
	/* Broken Sword II */
	snprintf(p, sizeof p, "%s/clusters/resource.tab", g_game);
	if (plat_stat(p).exists) strcpy(g_bs_dir, "clusters/");
	else {
		snprintf(p, sizeof p, "%s/resource.tab", g_game);
		if (!plat_stat(p).exists) return false;
		g_bs_dir[0] = 0;
	}
	g_bs2 = true;
	bs_fixed = bs2_fixed; bs_nfixed = sizeof bs2_fixed / sizeof bs2_fixed[0];
	bs_zones = bs2_zones; bs_nzones = sizeof bs2_zones / sizeof bs2_zones[0];
	g_bs_zones_file = SAVE_DIR "/sword2_zones.txt";
	g_bs_zone_save = SAVE_DIR "/sword2_zone.sav";
	svm_pack_piece = 3u << 20;
	return g_bs = true;
}

/* the external flash's size. The OCTOSPI's DEVSIZE is no help (256 MB on a 64 MB console: the
   firmware sets it larger than the chip, and its own probe is not exported), but a chip read
   past its end wraps around: the smallest n at which this core's code (in the flash) shows
   up again n bytes further on is the size (64 MB when it does not show up). */
int scummvm_main(int argc, const char *const argv[]);
static uint32_t flash_bytes(void)
{
	uint32_t devsize = (*(volatile uint32_t *)0x52005008 >> 16) & 31;   /* OCTOSPI1->DCR1 */
	uint32_t window = devsize >= 23 && devsize <= 28 ? 2u << devsize : 64u << 20;
	const uint8_t *p = (const uint8_t *)((uintptr_t)scummvm_main & ~(uintptr_t)1);
	if ((uintptr_t)p < 0x90000000u || (uintptr_t)p >= 0x90000000u + window) return 64u << 20;
	for (uint32_t n = 16u << 20; n < window; n <<= 1) {
		if ((uintptr_t)p + n + 4096 > 0x90000000u + window) break;
		if (!memcmp(p, p + n, 4096)) return n;
	}
	return 64u << 20;                         /* no wrap seen: the usual size, to be safe */
}

/* the zones in the order they go in: the file's (most recent first), then the rest;
   *listed: how many came from the file (Paris 1 when there is none: the game's start) */
static int bs_zone_order(char order[][12], int *listed)
{
	int n = 0;
	char buf[160] = "";
	void *f = plat_fopen(BS_ZONES_FILE, "rb");
	if (f) { buf[plat_fread(buf, sizeof buf - 1, f)] = 0; plat_fclose(f); }
	for (char *t = strtok(buf, " \r\n,"); t && n < (int)bs_nzones; t = strtok(NULL, " \r\n,"))
		for (unsigned i = 0; i < bs_nzones; i++)
			if (!strcasecmp(t, bs_zones[i])) {
				int dup = 0;
				for (int j = 0; j < n; j++) dup |= !strcmp(order[j], bs_zones[i]);
				if (!dup) strcpy(order[n++], bs_zones[i]);
			}
	*listed = n ? n : 1;
	for (unsigned i = 0; i < bs_nzones; i++) {
		int dup = 0;
		for (int j = 0; j < n; j++) dup |= !strcmp(order[j], bs_zones[i]);
		if (!dup) strcpy(order[n++], bs_zones[i]);
	}
	return n;
}

static bool bs_zone_save_pending(void);
static void bs_fixed_noroom(const char *file, const char *zone);
static void cache_sword1(void)
{
	/* what the flash keeps for the game: all of it but the firmware's own reserve and this
	   core (3.8 MB) -- more than really fits would copy a zone on every start in vain. 54 MB
	   of a 64 MB one: the common part and Paris 1 and 2 (52.3 MB) went in. */
	uint32_t budget = flash_bytes() - (10u << 20), used = 0;
	char rel[28], path[340];
	char order[BS_MAX_ZONES][12];
	int listed, n = bs_zone_order(order, &listed);
	(void)n;
	if (g_bs2) {
		/* how many packs this start has to make (for the bars: prep_label) */
		g_prep_k = g_prep_n = 0;
		for (int i = -1; i < (int)bs_nfixed; i++) {
			if (i < 0) snprintf(rel, sizeof rel, "%s%s.clu", g_bs_dir, order[0]);
			else snprintf(rel, sizeof rel, "%s%s", g_bs_dir, bs_fixed[i]);
			snprintf(path, sizeof path, "%s/%s", g_game, rel);
			plat_stat_t st = plat_stat(path);
			size_t l = strlen(rel);
			if (!st.exists || st.size <= SVM_SWORD2_PACKED || l < 4 || strcasecmp(rel + l - 4, ".clu")) continue;
			snprintf(path, sizeof path, "%s/%s.gwpack", g_game, rel);
			if (!plat_stat(path).exists) g_prep_n++;
		}
	}
	/* The zone needed last goes in before anything else, then the common part, then the
	   other zones the game has needed, most recent first -- never one it has not: those
	   only took the room of the ones it had (Paris 2, 23 MB, found no room clear of the
	   common part and Paris 1, and Paris 4 and Spain went in in its place). */
	{
		snprintf(rel, sizeof rel, "%s%s.clu", g_bs_dir, order[0]);
		snprintf(path, sizeof path, "%s/%s", g_game, rel);
		plat_stat_t st = plat_stat(path);
		if (st.exists) {
			int had = g_mapped + g_packs;
			cache_rel(rel, st.size);
			if (g_mapped + g_packs != had) used += st.size;
			logf_("ScummVM: Broken Sword: %s first: %s\n", order[0], g_mapped + g_packs != had ? "in the flash" : "NO ROOM");
			if (g_mapped + g_packs == had) snprintf(g_bs_noroom, sizeof g_bs_noroom, "%s", order[0]);
		}
	}
	for (unsigned i = 0; i < bs_nfixed; i++) {
		snprintf(rel, sizeof rel, "%s%s", g_bs_dir, bs_fixed[i]);
		snprintf(path, sizeof path, "%s/%s", g_game, rel);
		plat_stat_t st = plat_stat(path);
		if (!st.exists) continue;
		used += st.size;
		int had = g_mapped + g_packs;
		cache_rel(rel, st.size);
		/* (Broken Sword II cannot do without its common clusters in the flash: its players'
		   pictures, 185 KB each, read into memory instead, stopped it for lack of memory) */
		size_t l = strlen(rel);
		if (g_bs2 && st.size > SVM_SWORD2_PACKED && l > 4 && !strcasecmp(rel + l - 4, ".clu") && g_mapped + g_packs == had) {
			bs_fixed_noroom(bs_fixed[i], order[0]);
		}
	}
	for (int i = 1; i < listed; i++) {
		snprintf(rel, sizeof rel, "%s%s.clu", g_bs_dir, order[i]);
		snprintf(path, sizeof path, "%s/%s", g_game, rel);
		plat_stat_t st = plat_stat(path);
		if (!st.exists || used + st.size > budget) continue;
		int had = g_mapped + g_packs;
		cache_rel(rel, st.size);
		if (g_mapped + g_packs != had) used += st.size;
		else logf_("ScummVM: Broken Sword: no room in the flash for %s\n", order[i]);  /* a smaller one may fit */
	}
	/* (what is in the flash, not the clusters' sizes on the card: Broken Sword II's long sounds
	   stay on the card, and the sizes' sum read as more than the budget with everything in) */
	logf_("ScummVM: Broken Sword: %lu KB of the game in the flash (the flash: %lu MB)\n",
	      (unsigned long)g_flash_kb, (unsigned long)(flash_bytes() >> 20));
}

/* patches/scummvm-slim.patch (SwordEngine::gwZoneCheck): the game saved itself (slot 98,
   BS_ZONE_SAVE) on its way into a room of 'cluster', which is not in the flash */
static const gw_i18n_entry_t i18n_bs_zone1[] = {
	{ "en", "Broken Sword: a new part of the game." }, { "es", "Broken Sword: una zona nueva del juego." },
	{ "fr", "Broken Sword : une nouvelle partie du jeu." }, { "de", "Baphomets Fluch: ein neuer Spielabschnitt." },
	{ "it", "Broken Sword: una nuova parte del gioco." }, { "pt", "Broken Sword: uma nova parte do jogo." }, GW_I18N_END };
static const gw_i18n_entry_t i18n_bs_zone2[] = {
	{ "en", "Start the game again: it goes into" }, { "es", "Vuelve a entrar en el juego: se copia" },
	{ "fr", "Relancez le jeu : elle est copiee" }, { "de", "Spiel neu starten: er wird in den" },
	{ "it", "Riavvia il gioco: viene copiata" }, { "pt", "Volta a entrar no jogo: e copiada" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_bs_zone3[] = {
	{ "en", "the flash and you go on from here," }, { "es", "a la flash y sigues desde aqui," },
	{ "fr", "dans la flash, la partie continue ici," }, { "de", "Flash kopiert, es geht hier weiter," },
	{ "it", "nella flash e si continua da qui," }, { "pt", "para a flash e continuas daqui," }, GW_I18N_END };
/* whatever is picked in Retro-Go (resume or new game) the next start goes on from the zone save */
static const gw_i18n_entry_t i18n_bs_zone4[] = {
	{ "en", "whatever you pick when you start it." }, { "es", "elijas lo que elijas al entrar." },
	{ "fr", "quel que soit votre choix au lancement." }, { "de", "egal, was du beim Start waehlst." },
	{ "it", "qualunque cosa tu scelga all'avvio." }, { "pt", "escolhas o que escolheres ao entrar." }, GW_I18N_END };

/* the zone asked for is the one that found no room in the flash at this very start: asking
   for it again would only show the notice above for ever (it did: Paris, 28 MB in one piece) */
static const gw_i18n_entry_t i18n_bs_full1[] = {
	{ "en", "Broken Sword: no room in the flash" }, { "es", "Broken Sword: no hay sitio en la flash" },
	{ "fr", "Broken Sword : plus de place en flash" }, { "de", "Baphomets Fluch: kein Platz im Flash" },
	{ "it", "Broken Sword: non c'e posto nella flash" }, { "pt", "Broken Sword: nao ha espaco na flash" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_bs_full2[] = {
	{ "en", "for this part of the game." }, { "es", "para esta zona del juego." },
	{ "fr", "pour cette partie du jeu." }, { "de", "fuer diesen Spielabschnitt." },
	{ "it", "per questa parte del gioco." }, { "pt", "para esta parte do jogo." }, GW_I18N_END };
static const gw_i18n_entry_t i18n_bs_full3[] = {
	{ "en", "Your game is saved. See scummvm.log" }, { "es", "La partida esta guardada. Mira" },
	{ "fr", "La partie est sauvee. Voir scummvm.log" }, { "de", "Spielstand gesichert. Siehe scummvm.log" },
	{ "it", "La partita e salvata. Vedi scummvm.log" }, { "pt", "O jogo esta guardado. Ve scummvm.log" }, GW_I18N_END };
static const gw_i18n_entry_t i18n_bs_full4[] = {
	{ "en", "(64 MB flash needed)." }, { "es", "scummvm.log (hace falta flash de 64 MB)." },
	{ "fr", "(flash de 64 Mo requise)." }, { "de", "(64-MB-Flash noetig)." },
	{ "it", "(serve una flash da 64 MB)." }, { "pt", "(e precisa flash de 64 MB)." }, GW_I18N_END };

static void message4(const char *a, const char *b, const char *c, const char *d);
static void bs_fixed_noroom(const char *file, const char *zone)
{
	logf_("ScummVM: Broken Sword II: no room in the flash for %s with %s: the game cannot go on\n", file, zone);
	log_save();
	message4(gw_i18n(i18n_bs_full1), gw_i18n(i18n_bs_full2), gw_i18n(i18n_bs_full3), gw_i18n(i18n_bs_full4));
	previews_show();
	odroid_system_switch_app(0);
	for (;;) {}
}

void gw_sword1_zone(const char *cluster)
{
	if (g_bs_noroom[0] && !strcasecmp(g_bs_noroom, cluster)) {
		logf_("ScummVM: Broken Sword: %s is asked for again and found no room in the flash at this start\n", cluster);
		audio_stop();
		log_save();
		message4(gw_i18n(i18n_bs_full1), gw_i18n(i18n_bs_full2), gw_i18n(i18n_bs_full3), gw_i18n(i18n_bs_full4));
		previews_show();
	odroid_system_switch_app(0);
		for (;;) {}
	}
	char buf[160];
	snprintf(buf, sizeof buf, "%s\n", cluster);    /* first, then the others as they were */
	void *f = plat_fopen(BS_ZONES_FILE, "rb");
	char old[160] = "";
	if (f) { old[plat_fread(old, sizeof old - 1, f)] = 0; plat_fclose(f); }
	for (char *t = strtok(old, " \r\n,"); t; t = strtok(NULL, " \r\n,"))
		if (strcasecmp(t, cluster) && strlen(buf) + strlen(t) + 2 < sizeof buf) { strcat(buf, t); strcat(buf, "\n"); }
	if ((f = plat_fopen(BS_ZONES_FILE, "wb"))) { plat_fwrite(buf, strlen(buf), f); plat_fclose(f); }
	logf_("ScummVM: Broken Sword: %s is not in the flash; saved, for the next start\n", cluster);
	audio_stop();
	log_save();
	message4(gw_i18n(i18n_bs_zone1), gw_i18n(i18n_bs_zone2), gw_i18n(i18n_bs_zone3), gw_i18n(i18n_bs_zone4));
	previews_show();
	odroid_system_switch_app(0);
	for (;;) {}
}

void gw_sword2_zone(const char *cluster) { gw_sword1_zone(cluster); }

static bool bs_zone_save_pending(void)
{
	plat_stat_t st = plat_stat(BS_ZONE_SAVE);
	return st.exists && st.size > 0;
}

static void cache_game(void)
{
	if (bs_detect()) { cache_sword1(); return; }
	provide_dat("disk1.vga", "lure.dat");
	provide_dat("packet.001", "drascula.dat");
	provide_dat("lan_000.res", "teenagent.dat");
	provide_dat("gemcut.pak", "kyra.dat");
	provide_dat("hd.blb", "neverhood.dat");
	{
		char p[340];
		snprintf(p, sizeof p, "%s/packet.001", g_game);
		g_drascula = plat_stat(p).exists;
	}
	{
		/* SCI: not every file of the folder (cache_rel). The engine makes its resources into
		   one file (sci.gwpack) and puts that in the flash itself (plat_blob); King's Quest
		   V's 155 files and the pack were past the firmware's count, which then erased files
		   still in use -- the pack's among them: a garbage room and a view read past its end. */
		char p[340];
		snprintf(p, sizeof p, "%s/resource.map", g_game);
		bool sci = plat_stat(p).exists;
		snprintf(p, sizeof p, "%s/resmap.000", g_game);
		sci = sci || plat_stat(p).exists;
		if (sci) {
			logf_("ScummVM: SCI game: its files are read from the card, its resources from sci.gwpack\n");
			g_sci = true;	/* (counted, not cached: cache_rel) */
			plat_list_dir(g_game, cache_one, NULL);
			return;
		}
	}
	plat_list_dir(g_game, cache_one, NULL);
	for (int i = 0; i < g_nsubdirs; i++) {
		char path[320];
		strcpy(g_cur_subdir, g_subdirs[i]);
		snprintf(path, sizeof path, "%s/%s", g_game, g_subdirs[i]);
		plat_list_dir(path, cache_sub, NULL);
	}
}

/* Which copies are decrypted: decided from what is in flash, since a file cached by an older
   core (or before this one decrypted) is a cache hit and still holds the original bytes. */
static void find_keys(void)
{
	int xor_index = 0, stale = 0;
	for (int i = 0; i < g_mapped; i++) xor_index |= svm_xor69_index(g_map[i].data, g_map[i].size);
	for (int i = 0; i < g_mapped; i++) {
		if (g_map[i].fixed) { g_map[i].key = g_map[i].fixed; continue; }
		g_map[i].key = svm_plain_data(g_map[i].data, g_map[i].size, xor_index) ? 0x69 : 0;
		if (svm_xor69_data(g_map[i].data, g_map[i].size)) {
			stale++;
			logf_("ScummVM: %s is in flash as on the card (cached before); it is used as on the card\n", g_map[i].name);
		}
	}
	(void)stale;
}

const uint8_t *plat_map_file(const char *path, uint32_t *size, uint8_t *key)
{
	size_t gl = strlen(g_game);
	if (strncasecmp(path, g_game, gl) || path[gl] != '/') return NULL;
	for (int i = 0; i < g_mapped; i++)
		if (!strcasecmp(g_map[i].name, path + gl + 1)) {
			*size = g_map[i].size;
			if (key) *key = g_map[i].key;
			return g_map[i].data;
		}
	return NULL;                             /* read from the SD card (logged once, by cache_one) */
}

/* the last line of the log, for a message on screen */
static void last_log_line(char *last, size_t size)
{
	uint32_t n = g_log_len < LOG_SIZE ? g_log_len : LOG_SIZE, i = 0, j = g_log_len;
	while (i < n && (g_log[(j - 1) % LOG_SIZE] == '\n' || g_log[(j - 1) % LOG_SIZE] == ' ')) { j--; i++; }
	uint32_t e = j;
	while (i < n && g_log[(j - 1) % LOG_SIZE] != '\n') { j--; i++; }
	uint32_t k = 0;
	for (uint32_t p = j; p < e && k < size - 1; p++) last[k++] = g_log[p % LOG_SIZE];
	last[k] = 0;
}

/* ---------------------------------------------------------------- which game */

/* The launcher lists /roms/scummvm/<Name>.scummvm; the game's files live elsewhere:
 *   - the .scummvm file holds a folder: an absolute path, or a name under /scummvm
 *     ("monkey" -> /scummvm/monkey),
 *   - empty: /scummvm/<Name>, or else the folder the .scummvm file itself is in (the layout of
 *     the first version: /roms/scummvm/monkey/Monkey Island.scummvm). */
#define GAMES_DIR "/scummvm"

/* the optional lines of the .scummvm file */
static char g_opt_game[48], g_opt_platform[40], g_opt_language[40];
static char g_opt_extra[96];             /* extrapath=: a folder of extra files (CD music tracks) */
static char g_arg_extra[320];

static bool is_dir(const char *p) { rg_stat_t s = rg_storage_stat(p); return s.exists && s.is_dir; }

static void find_game(const char *picked)
{
	char text[200] = "";
	FILE *f = fopen(picked, "rb");
	if (f) {
		size_t n = fread(text, 1, sizeof text - 1, f), k = 0;
		fclose(f);
		/* saved as UTF-16 (Windows Notepad's "Unicode"): keep the ASCII bytes */
		bool utf16 = n >= 2 && (((uint8_t)text[0] == 0xFF && (uint8_t)text[1] == 0xFE) ||
		                        ((uint8_t)text[0] == 0xFE && (uint8_t)text[1] == 0xFF));
		for (size_t i = utf16 ? 2 : 0; i < n; i++)
			if (text[i]) text[k++] = text[i];
		text[k] = 0;
	}
	/* line by line: "key=value" lines are options (game=, platform=, language=), the first
	   other line is the folder; trimmed of spaces, quotes, a UTF-8 BOM and a trailing slash */
	char *t = "", *line = text;
	if ((uint8_t)line[0] == 0xEF && (uint8_t)line[1] == 0xBB && (uint8_t)line[2] == 0xBF) line += 3;
	bool have_folder = false;
	while (*line) {
		char *next = line + strcspn(line, "\r\n");
		char *after = next + strspn(next, "\r\n");
		*next = 0;
		while (*line == ' ' || *line == '\t' || *line == '"') line++;
		char *e = next;
		while (e > line && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '"' || e[-1] == '/')) e--;
		*e = 0;
		char *eq = strchr(line, '=');
		if (eq) {
			*eq = 0;
			char *k = line, *v = eq + 1;
			char *ke = eq;
			while (ke > k && (ke[-1] == ' ' || ke[-1] == '\t')) *--ke = 0;
			while (*v == ' ' || *v == '\t') v++;
			if (!strcasecmp(k, "game")) snprintf(g_opt_game, sizeof g_opt_game, "%s", v);
			else if (!strcasecmp(k, "platform")) snprintf(g_opt_platform, sizeof g_opt_platform, "--platform=%s", v);
			else if (!strcasecmp(k, "language")) snprintf(g_opt_language, sizeof g_opt_language, "--language=%s", v);
			else if (!strcasecmp(k, "extrapath")) snprintf(g_opt_extra, sizeof g_opt_extra, "%s", v);
			else logf_("ScummVM: unknown option \"%s\" in %s\n", k, picked);
		} else if (!have_folder && *line) {
			t = line;
			have_folder = true;
		}
		line = after;
	}
	if (g_opt_game[0] || g_opt_platform[0] || g_opt_language[0])
		logf_("ScummVM: options game=%s %s %s\n", g_opt_game, g_opt_platform, g_opt_language);

	logf_("ScummVM: picked %s, it says \"%s\"\n", picked, t);
	snprintf(g_game_path, sizeof g_game_path, "%s", picked);
	if (*t) {
		if (*t == '/') snprintf(g_game, sizeof g_game, "%s", t);
		else snprintf(g_game, sizeof g_game, GAMES_DIR "/%s", t);
		if (is_dir(g_game)) return;
		logf_("ScummVM: no folder %s\n", g_game);
	}
	const char *base = strrchr(picked, '/');
	base = base ? base + 1 : picked;
	snprintf(g_game, sizeof g_game, GAMES_DIR "/%s", base);
	char *dot = strrchr(g_game, '.');
	if (dot && dot > g_game + sizeof GAMES_DIR) *dot = 0;
	if (is_dir(g_game)) return;
	logf_("ScummVM: no folder %s\n", g_game);
	snprintf(g_game, sizeof g_game, "%s", picked);           /* the first layout */
	char *slash = strrchr(g_game, '/');
	if (slash) *slash = 0;
}

/* ---------------------------------------------------------------- savestates */

/* the Retro-Go PAUSE/SET menu's Save/Load and the power-off save (gw_system.cpp) */
int gw_rg_save(const char *path);     /* 1: saved, 0: the game does not allow it now, -1: could not be written */
int gw_rg_load(const char *path);
int gw_rg_load_at_start(void);

/* The firmware keeps ONE file for the state it saves when the power button puts the console
   to sleep (/saves/off.sav), whatever the game, and after a crash it starts the last game with
   that file -- which may be another game's (Operation Stealth was handed Soltys' and stopped
   on it). Whose it is goes in a file beside ScummVM's saves, and another game's is not loaded. */
#define OFF_ID SAVE_DIR "/off.id"
static bool is_off_state(const char *path)
{
	size_t n = strlen(path);
	return n >= 8 && !strcasecmp(path + n - 8, "/off.sav");
}
static void not_saved_message(bool refused);
static bool rg_save(const char *path)
{
	if (!path) return false;
	int saved = gw_rg_save(path);
	if (saved <= 0) {
		if (!is_off_state(path) && g_menu_back_set) {    /* (powering off: nobody is there to read it) */
			not_saved_message(saved == 0);
			longjmp(g_menu_back, 1);
		}
		return false;
	}
	if (is_off_state(path)) {
		FILE *f = fopen(OFF_ID, "wb");
		if (f) { fwrite(g_game_path, 1, strlen(g_game_path), f); fclose(f); }
	} else {
		/* (its preview, "<name>-<slot>.raw" next to "<name>-<slot>.sav": shot_fix) */
		size_t n = strlen(path);
		if (n > 4 && n < sizeof g_shot_path && !strcasecmp(path + n - 4, ".sav")) {
			strcpy(g_shot_path, path);
			strcpy(g_shot_path + n - 4, g_previews_slow ? ".raw" : ".rgb");   /* (under its other name while the game runs) */
		}
	}
	return true;
}
static bool rg_load(const char *path)
{
	if (!path) return false;
	if (is_off_state(path)) {
		char id[sizeof g_game_path] = "";
		FILE *f = fopen(OFF_ID, "rb");
		if (f) { size_t n = fread(id, 1, sizeof id - 1, f); id[n] = 0; fclose(f); }
		if (strcmp(id, g_game_path)) {
			logf_("ScummVM: the power-off state is another game's (%s), not loaded\n", id);
			return false;
		}
	}
	return gw_rg_load(path);
}

/* the slot's preview: the game's frame without the menu on top */
static void *rg_screenshot(void)
{
	lcd_wait_for_vblank();
	uint8_t *fb = (uint8_t *)lcd_get_active_buffer();
	if (g_last) draw_frame(fb, g_last, g_last_pitch, g_last_w, g_last_h);
	return fb;
}

/* ---------------------------------------------------------------- lifetime */

static void message3(const char *a, const char *b, const char *c);
static void last_log_line(char *out, size_t size);

/* newlib's _exit (boot.c): exit(), abort() and an uncaught exception such as std::bad_alloc
   end up here instead of in plat_quit() */
void svm_fatal_exit(int code) __attribute__((noreturn));
void plat_fatal(void) { svm_fatal_exit(-1); }      /* error() in ScummVM: its message is the last log line */

void svm_fatal_exit(int code) __attribute__((noreturn));
/* a failed assert() in ScummVM: newlib's would only print to stderr and abort (exit 1) */
void __assert_func(const char *file, int line, const char *func, const char *expr)
{
	const char *base = strrchr(file, '/');
	logf_("assert: %s (%s:%d %s)\n", expr, base ? base + 1 : file, line, func ? func : "");
	svm_fatal_exit(1);
}

/* abort(): what an allocation with new comes to when the heap is out (the heap logged it) */
void abort(void)
{
	logf_("ScummVM: abort\n");
	svm_fatal_exit(1);
}

void svm_fatal_exit(int code)
{
	static int busy;
	if (!busy++) {
		if (code != -1) logf_("ScummVM: stopped (exit %d)\n", code);
		audio_stop();
		if (g_game[0]) log_save();
		char last[64];
		last_log_line(last, sizeof last);
		message3("ScummVM stopped:", last, "(see /saves/scummvm/scummvm.log)");
	}
	previews_show();
	odroid_system_switch_app(0);
	for (;;) {}
}

static bool g_quitting;                  /* plat_quit: the firmware's way out is not "through PAUSE/SET" */
void plat_quit(void)
{
	g_quitting = true;
	audio_stop();
	if (g_game[0]) log_save();
	previews_show();
	odroid_system_switch_app(0);
}

/* "Quit to menu" in the PAUSE/SET menu does not come back here: the firmware calls
   odroid_system_switch_app(0) itself, from inside common_emu_input_loop. That path hung now
   and then (issue #1: The Neverhood, a white screen or colour bars until the console was
   reset), while the game's own Quit -- plat_quit above -- never did. The firmware calls this
   on the way out (odroid_system_shutdown, before it writes its settings and unmounts the
   card), so it now leaves the same way: the sound let go, every file on the card closed, the
   log written with a last line saying how it got there.
   NO malloc() OR free() IN HERE: before calling this, odroid_system_switch_app() has put the
   LCD back in RGB565 (lcd_setup_framebuffers), which zeroes the whole 300 KB of the LCD pool --
   and half of that is one of our heap's pools (lcd_get_bonus_pool). Freeing the read-ahead
   buffer of a file still open (a voice being played: Monkey Island 1 talkie, "Quit to menu"
   in the middle of a line) walked into the zeroed blocks: a hard fault in tlsf_free. */
static void rg_shutdown(void)
{
	audio_stop();
	gw_card_files_close();
	if (g_shot_path[0] && g_last) {          /* (saved and left: the preview, before going) */
		uint8_t *fb = (uint8_t *)lcd_get_active_buffer();
		draw_frame(fb, g_last, g_last_pitch, g_last_w, g_last_h);
		shot_fix(fb);
	}
	previews_show();
	if (g_game[0] && !g_quitting) {
		plat_log("ScummVM: leaving through the firmware (PAUSE/SET quit, or standby)\n");
		log_save();
	}
}

static void message4(const char *a, const char *b, const char *c, const char *d)
{
	static char line[4][64];
	static odroid_dialog_choice_t opts[5];
	const char *t[4] = { a, b, c, d };
	int n = 0;
	for (int i = 0; i < 4; i++) {                /* strncpy: may run before the XIP image is mapped */
		if (!t[i]) continue;
		strncpy(line[n], t[i], sizeof line[0] - 1);
		line[n][sizeof line[0] - 1] = 0;
		odroid_dialog_choice_t o = { n, line[n], "", 1, NULL };
		opts[n] = o;                             /* whole: a shorter message ended the list here */
		n++;
	}
	odroid_dialog_choice_t last = ODROID_DIALOG_CHOICE_LAST;
	opts[n] = last;
	ui_clut();
	odroid_overlay_dialog("ScummVM", opts, 0, &repaint, 0);
}
static void message3(const char *a, const char *b, const char *c) { message4(a, b, c, NULL); }
static void message(const char *text) { message3(text, NULL, NULL); }

static void not_saved_message(bool refused)
{
#ifdef GW_GOB_SCREEN                               /* (Gobliiins and Ween: never from Retro-Go's menu) */
	static const gw_i18n_entry_t no1[] = {
		{ "en", "This game is not saved here." }, { "es", "Este juego no se guarda aqui." },
		{ "fr", "Ce jeu ne se sauvegarde pas ici." }, { "de", "Dieses Spiel speichert hier nicht." },
		{ "it", "Questo gioco non si salva qui." }, { "pt", "Este jogo nao se guarda aqui." }, GW_I18N_END };
	static const gw_i18n_entry_t no2[] = {
		{ "en", "Use its own menu or" }, { "es", "Usa su propio menu o" },
		{ "fr", "Utilisez son propre menu" }, { "de", "Nutze sein eigenes Menue" },
		{ "it", "Usa il suo menu o" }, { "pt", "Usa o menu do jogo ou" }, GW_I18N_END };
	static const gw_i18n_entry_t no3[] = {
		{ "en", "its level codes." }, { "es", "sus codigos de nivel." },
		{ "fr", "ou ses codes de niveau." }, { "de", "oder seine Levelcodes." },
		{ "it", "i codici dei livelli." }, { "pt", "os codigos de nivel." }, GW_I18N_END };
#else
	static const gw_i18n_entry_t no1[] = {
		{ "en", "The game cannot be saved now." }, { "es", "Ahora no se puede guardar." },
		{ "fr", "Sauvegarde impossible maintenant." }, { "de", "Speichern ist jetzt nicht moeglich." },
		{ "it", "Ora non si puo salvare." }, { "pt", "Agora nao e possivel guardar." }, GW_I18N_END };
	static const gw_i18n_entry_t no2[] = {
		{ "en", "Wait for the line or the scene" }, { "es", "Espera a que acabe la frase" },
		{ "fr", "Attendez la fin de la phrase" }, { "de", "Warte, bis der Satz oder die" },
		{ "it", "Aspetta la fine della frase" }, { "pt", "Espera que acabe a frase" }, GW_I18N_END };
	static const gw_i18n_entry_t no3[] = {
		{ "en", "to end, and try again." }, { "es", "o la escena y vuelve a probar." },
		{ "fr", "ou de la scene et reessayez." }, { "de", "Szene endet, und versuche es erneut." },
		{ "it", "o della scena e riprova." }, { "pt", "ou a cena e tenta de novo." }, GW_I18N_END };
#endif
	static const gw_i18n_entry_t failed1[] = {
		{ "en", "The game could not be saved." }, { "es", "No se ha podido guardar." },
		{ "fr", "La sauvegarde a echoue." }, { "de", "Speichern fehlgeschlagen." },
		{ "it", "Salvataggio non riuscito." }, { "pt", "Nao foi possivel guardar." }, GW_I18N_END };
	static const gw_i18n_entry_t failed2[] = {
		{ "en", "Is the SD card full?" }, { "es", "Mira si la tarjeta SD esta llena." },
		{ "fr", "La carte SD est-elle pleine ?" }, { "de", "Ist die SD-Karte voll?" },
		{ "it", "La scheda SD e piena?" }, { "pt", "O cartao SD esta cheio?" }, GW_I18N_END };
	static const gw_i18n_entry_t back[] = {
		{ "en", "Back to the game" }, { "es", "Volver al juego" }, { "fr", "Retour au jeu" },
		{ "de", "Zurueck zum Spiel" }, { "it", "Torna al gioco" }, { "pt", "Voltar ao jogo" }, GW_I18N_END };
	const gw_i18n_entry_t *t[3] = { refused ? no1 : failed1, refused ? no2 : failed2, refused ? no3 : NULL };
	odroid_dialog_choice_t opts[6], sep = ODROID_DIALOG_CHOICE_SEPARATOR, last = ODROID_DIALOG_CHOICE_LAST;
	int n = 0;
	for (int i = 0; i < 3; i++)
		if (t[i]) opts[n++] = (odroid_dialog_choice_t){ -1, gw_i18n(t[i]), "", 0, NULL };
	opts[n++] = sep;
	int button = n;
	opts[n++] = (odroid_dialog_choice_t){ 1, gw_i18n(back), "", 1, NULL };
	opts[n] = last;
	/* over the game's picture, with the game's palette, as the menu it comes from (ui_clut()'s
	   gave the picture behind it false colours) */
	if (g_pal_seen) { lcd_sleep_while_swap_pending(); lcd_set_clut(g_hw, 256); }
	else ui_clut();
	odroid_overlay_dialog("ScummVM", opts, button, &repaint, 0);
}

int svm_main(void)
{
	dcache_empty();                            /* (the engine's image may have just been copied) */
	odroid_system_init(APPID_CORE, 22050);
	odroid_system_emu_init(&rg_load, &rg_save, &rg_screenshot, &rg_shutdown, NULL, NULL, NULL);
	g_previews_slow = plat_stat(PREVIEWS_ON).exists;
	previews_hide();
	common_emu_state.frame_time_10us = 0;      /* see frame_tick: count frames, never pace them */
	lcd_setup_framebuffers(LCD_MODE_LUT8);
	lcd_clear_buffers();
	lcd_set_clut(g_small_clut, 16);            /* (until the game sets a palette: see g_small_clut) */

	if (svm_boot_error) {
		static const char *why[] = { "", "Core .bin not found in /cores", "Not enough RAM to start",
		                             "Cannot read the core .bin", "Not enough room in external flash" };
		message(why[svm_boot_error < 5 ? svm_boot_error : 0]);
		plat_quit();
	}

	/* the heap (heap.c): RAM_EMU from the end of our image to the firmware's reserve, the LCD
	   bonus pool of LUT8 mode, and DTCM's core pool (a margin stays for the stack's red zone) */
	uint8_t *heap = (uint8_t *)(((uintptr_t)&__CORE_BSS_END__ + 7) & ~7u);
	uint8_t *end = __RAM_EMU_END__ - FIRMWARE_RESERVE;
	ram_start = (uint32_t)(uintptr_t)end;
	/* the SCUMM engine's screen buffers get a heap of their own (heap.c, heap_screen_hint) */
	heap_add_to(heap, SCREEN_HEAP, 2);
	heap += SCREEN_HEAP;
	heap_add(heap, end - heap);
#ifdef SVM_ENGINE_IMAGE
	{
		/* the loader's memory (stub.c): nothing of it runs any more */
		extern uint8_t *svm_stub_start, *svm_stub_end;
		if (svm_stub_end > svm_stub_start + 4096) heap_add_to(svm_stub_start, svm_stub_end - svm_stub_start, 1);
	}
#endif
	uint8_t *bonus = NULL;
	size_t bonus_size = 0;
	lcd_get_bonus_pool(&bonus, &bonus_size);
	if (bonus) heap_add_to(bonus, bonus_size, 1);
	g_stack = dtc_malloc(STACK_SIZE);
	if (!g_stack) g_stack = malloc(STACK_SIZE);       /* DTCM full: from the heap (AXI SRAM) */
	/* ITCM: 64 KB of zero-wait RAM the firmware leaves entirely free (this core's code is not
	   there); its first bytes are skipped, a heap block at address 0 would read as NULL */
	heap_add_to((void *)0x100, 0x10000 - 0x100, 1);
	/* AHB SRAM: the firmware's own heap; most of what is free, its menus keep 48 KB */
	size_t ahb = ahb_get_free_size();
	if (ahb > 64 * 1024) {
		void *p = ahb_malloc(ahb - 48 * 1024);
		if (p) heap_add_to(p, ahb - 48 * 1024, 1);
	}
	logf_("ScummVM: AHB free %u KB\n", (unsigned)(ahb / 1024));
	size_t dtcm = dtc_get_free_size();
	if (dtcm > 16 * 1024) {
		void *p = dtc_malloc(dtcm - 8 * 1024);
		if (p) heap_add_to(p, dtcm - 8 * 1024, 1);
	}
	void svm_run_constructors(void);
	svm_run_constructors();
	extern uint32_t svm_xip_delta;
	printf("ScummVM: heap %lu KB, XIP delta 0x%08lx\n", (unsigned long)(heap_total() / 1024), (unsigned long)svm_xip_delta);
	printf("ScummVM: version %s\n", svm_version());

	find_game(ACTIVE_FILE ? ACTIVE_FILE->path : "");
	rg_storage_mkdir(SAVE_DIR);
	logf_("ScummVM: game folder %s\n", g_game);
	cache_game();
	find_keys();
	logf_("ScummVM: %d files, %d in external flash\n", g_files, g_mapped);
	if (!g_files) {
		message3("Game files not found in", g_game, "(see README / scummvm.log)");
		plat_quit();
	}

	audio_start();
	/* with game=: "scummvm -p <folder> [--platform=] [--language=] <game id>" (the game ScummVM
	   would add by hand); without it: --auto-detect, the first game found in the folder */
	const char *argv[14];
	int argc = 0;
	argv[argc++] = "scummvm";
	argv[argc++] = "-p";
	argv[argc++] = g_game;
	if (g_opt_platform[0]) argv[argc++] = g_opt_platform;
	if (g_opt_language[0]) argv[argc++] = g_opt_language;
	if (g_opt_extra[0]) {                    /* under the game's folder, unless absolute */
		if (g_opt_extra[0] == '/') snprintf(g_arg_extra, sizeof g_arg_extra, "--extrapath=%s", g_opt_extra);
		else snprintf(g_arg_extra, sizeof g_arg_extra, "--extrapath=%s/%s", g_game, g_opt_extra);
		if (is_dir(g_arg_extra + 12)) {
			argv[argc++] = g_arg_extra;
			logf_("ScummVM: %s\n", g_arg_extra);
		} else
			logf_("ScummVM: extrapath: no folder %s, left out\n", g_arg_extra + 12);
	}
	extern uint8_t svm_load_state;
	extern int8_t svm_save_slot;
	if (g_bs && bs_zone_save_pending()) {
		/* Broken Sword saved itself on its way into a zone that is in the flash now
		   (gw_sword1_zone): that save, newer than any other, whatever was chosen */
		argv[argc++] = "-x"; argv[argc++] = "98";
	} else {
		if (svm_load_state) odroid_system_emu_load_state(svm_save_slot);   /* -> rg_load() */
		/* "resume" in the launcher: the firmware's load callback ran already (svm_main's caller
		   asked for it), ScummVM loads that file as its slot 99 as soon as the game starts */
		if (gw_rg_load_at_start()) { argv[argc++] = "-x"; argv[argc++] = "99"; }
	}
#ifdef SVM_DIAG_TRACE
	argv[argc++] = "--debuglevel=4";
	argv[argc++] = "--debugflags=funcopcodes,drawopcodes,fileio,saveload,gameflow,sound,video";   /* Gob's */
	g_trace = true;
	logf_("ScummVM: diagnostic build, the log is saved line by line\n");
#endif
	argv[argc++] = g_opt_game[0] ? g_opt_game : "--auto-detect";
	argv[argc] = NULL;
	for (uint32_t i = 0; i < STACK_SIZE / 4; i++) g_stack[i] = STACK_PAINT;
	int res = run_on_stack(argc, argv, gw_scummvm_main, (uint8_t *)g_stack + STACK_SIZE);
	char tail[64];
	last_log_line(tail, sizeof tail);
	if (res || strstr(tail, "Error running game")) {
		/* ScummVM gave up (no game detected...): say so instead of just leaving */
		char last[64];
		last_log_line(last, sizeof last);
		/* an engine and files of its games, but no game it knows (--auto-detect) */
		static const gw_i18n_entry_t unsupported[] = {
			{ "en", "This version of the game is not supported:" }, { "es", "Esta version del juego no esta soportada:" },
			{ "fr", "Cette version du jeu n'est pas geree :" }, { "de", "Diese Spielversion wird nicht unterstuetzt:" },
			{ "it", "Versione del gioco non supportata:" }, { "pt", "Esta versao do jogo nao e suportada:" }, GW_I18N_END };
		if (strstr(last, "Game data not found")) message3(gw_i18n(unsupported), g_game, NULL);
		else message3("ScummVM could not start the game:", last, g_game);
	}
	plat_quit();
	return 0;
}
