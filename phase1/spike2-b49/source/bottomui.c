/* Build 45 — bottom UI (BGR8 soft draw). Spec: programme-support/bottom-ui-spec.md */
#include "bottomui.h"
#include <stdio.h>
#include <string.h>

#define COL_BG0   0x042829u
#define COL_BG1   0x065442u
#define COL_ACC   0xFF8A2Au
#define COL_ACC2  0xFFD23Eu
#define COL_INK   0xEEF8F4u
#define COL_DIM   0x96B9ACu
#define COL_STRIP 0x000000u
#define COL_TRACK 0x0A6A55u

enum { W = 320, H = 240 };

static int g_build;
static BottomUiState g_st = BUI_BOOT;
static char g_kicker[24], g_head[48], g_sub[64], g_status[48];
static float g_frac = -1.0f;
static char g_c0l[12], g_c0v[20], g_c1l[12], g_c1v[20], g_c2l[12], g_c2v[20];
static char g_items[BUI_MAX_ITEMS][40];
static int g_nitems, g_sel;
static bool g_dirty = true;

/* Compact 5x7 column-major glyphs for ' '..'Z' (lowercase folded). */
static const uint8_t FONT[59][5] = {
	{0x00,0x00,0x00,0x00,0x00}, /*   */
	{0x00,0x00,0x5F,0x00,0x00}, /* ! */
	{0x00,0x07,0x00,0x07,0x00}, /* " */
	{0x14,0x7F,0x14,0x7F,0x14}, /* # */
	{0x24,0x2A,0x7F,0x2A,0x12}, /* $ */
	{0x23,0x13,0x08,0x64,0x62}, /* % */
	{0x36,0x49,0x55,0x22,0x50}, /* & */
	{0x00,0x05,0x03,0x00,0x00}, /* ' */
	{0x00,0x1C,0x22,0x41,0x00}, /* ( */
	{0x00,0x41,0x22,0x1C,0x00}, /* ) */
	{0x08,0x2A,0x1C,0x2A,0x08}, /* * */
	{0x08,0x08,0x3E,0x08,0x08}, /* + */
	{0x00,0x50,0x30,0x00,0x00}, /* , */
	{0x08,0x08,0x08,0x08,0x08}, /* - */
	{0x00,0x60,0x60,0x00,0x00}, /* . */
	{0x20,0x10,0x08,0x04,0x02}, /* / */
	{0x3E,0x51,0x49,0x45,0x3E}, /* 0 */
	{0x00,0x42,0x7F,0x40,0x00}, /* 1 */
	{0x42,0x61,0x51,0x49,0x46}, /* 2 */
	{0x21,0x41,0x45,0x4B,0x31}, /* 3 */
	{0x18,0x14,0x12,0x7F,0x10}, /* 4 */
	{0x27,0x45,0x45,0x45,0x39}, /* 5 */
	{0x3C,0x4A,0x49,0x49,0x30}, /* 6 */
	{0x01,0x71,0x09,0x05,0x03}, /* 7 */
	{0x36,0x49,0x49,0x49,0x36}, /* 8 */
	{0x06,0x49,0x49,0x29,0x1E}, /* 9 */
	{0x00,0x36,0x36,0x00,0x00}, /* : */
	{0x00,0x56,0x36,0x00,0x00}, /* ; */
	{0x00,0x08,0x14,0x22,0x41}, /* < */
	{0x14,0x14,0x14,0x14,0x14}, /* = */
	{0x41,0x22,0x14,0x08,0x00}, /* > */
	{0x02,0x01,0x51,0x09,0x06}, /* ? */
	{0x32,0x49,0x79,0x41,0x3E}, /* @ */
	{0x7E,0x11,0x11,0x11,0x7E}, /* A */
	{0x7F,0x49,0x49,0x49,0x36}, /* B */
	{0x3E,0x41,0x41,0x41,0x22}, /* C */
	{0x7F,0x41,0x41,0x22,0x1C}, /* D */
	{0x7F,0x49,0x49,0x49,0x41}, /* E */
	{0x7F,0x09,0x09,0x01,0x01}, /* F */
	{0x3E,0x41,0x41,0x51,0x32}, /* G */
	{0x7F,0x08,0x08,0x08,0x7F}, /* H */
	{0x00,0x41,0x7F,0x41,0x00}, /* I */
	{0x20,0x40,0x41,0x3F,0x01}, /* J */
	{0x7F,0x08,0x14,0x22,0x41}, /* K */
	{0x7F,0x40,0x40,0x40,0x40}, /* L */
	{0x7F,0x02,0x04,0x02,0x7F}, /* M */
	{0x7F,0x04,0x08,0x10,0x7F}, /* N */
	{0x3E,0x41,0x41,0x41,0x3E}, /* O */
	{0x7F,0x09,0x09,0x09,0x06}, /* P */
	{0x3E,0x41,0x51,0x21,0x5E}, /* Q */
	{0x7F,0x09,0x19,0x29,0x46}, /* R */
	{0x46,0x49,0x49,0x49,0x31}, /* S */
	{0x01,0x01,0x7F,0x01,0x01}, /* T */
	{0x3F,0x40,0x40,0x40,0x3F}, /* U */
	{0x1F,0x20,0x40,0x20,0x1F}, /* V */
	{0x7F,0x20,0x18,0x20,0x7F}, /* W */
	{0x63,0x14,0x08,0x14,0x63}, /* X */
	{0x03,0x04,0x78,0x04,0x03}, /* Y */
	{0x61,0x51,0x49,0x45,0x43}, /* Z */
};

static uint32_t lerpRgb(uint32_t a, uint32_t b, int y, int h)
{
	int t = (y * 256) / (h > 1 ? h - 1 : 1);
	int ar = (int)((a >> 16) & 255), ag = (int)((a >> 8) & 255), ab = (int)(a & 255);
	int br = (int)((b >> 16) & 255), bg = (int)((b >> 8) & 255), bb = (int)(b & 255);
	int r = ar + ((br - ar) * t) / 256;
	int g = ag + ((bg - ag) * t) / 256;
	int bl = ab + ((bb - ab) * t) / 256;
	return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)bl;
}

static void putPx(u8* fb, int sx, int sy, uint32_t rgb)
{
	if ((unsigned)sx >= W || (unsigned)sy >= H || !fb)
		return;
	u8* p = fb + ((size_t)sx * H + (H - 1 - sy)) * 3;
	p[0] = (u8)(rgb & 255);
	p[1] = (u8)((rgb >> 8) & 255);
	p[2] = (u8)((rgb >> 16) & 255);
}

static void fillRect(u8* fb, int x0, int y0, int x1, int y1, uint32_t rgb)
{
	if (x0 < 0) x0 = 0;
	if (y0 < 0) y0 = 0;
	if (x1 > W) x1 = W;
	if (y1 > H) y1 = H;
	for (int y = y0; y < y1; y++)
		for (int x = x0; x < x1; x++)
			putPx(fb, x, y, rgb);
}

static void drawGlyph(u8* fb, int x, int y, char ch, uint32_t rgb)
{
	if (ch >= 'a' && ch <= 'z')
		ch = (char)(ch - 'a' + 'A');
	int idx = (unsigned char)ch - 32;
	if (idx < 0 || idx >= 59)
		idx = 0;
	const uint8_t* g = FONT[idx];
	for (int col = 0; col < 5; col++)
	{
		uint8_t bits = g[col];
		for (int row = 0; row < 7; row++)
			if (bits & (1u << row))
				putPx(fb, x + col, y + row, rgb);
	}
}

static void drawText(u8* fb, int x, int y, const char* s, uint32_t rgb)
{
	if (!s) return;
	for (; *s; s++)
	{
		drawGlyph(fb, x, y, *s, rgb);
		x += 6;
		if (x > W - 6)
			break;
	}
}

void bottomUiInit(int build_num)
{
	g_build = build_num;
	g_st = BUI_BOOT;
	snprintf(g_kicker, sizeof(g_kicker), "STARTING");
	snprintf(g_head, sizeof(g_head), "Jak and Daxter");
	snprintf(g_sub, sizeof(g_sub), "New 3DS");
	snprintf(g_status, sizeof(g_status), "Starting...");
	g_frac = -1.0f;
	g_nitems = 0;
	g_dirty = true;
}

void bottomUiSetState(BottomUiState st)
{
	if (g_st != st) { g_st = st; g_dirty = true; }
}

void bottomUiSetHeadline(const char* kicker, const char* headline, const char* subline)
{
	if (kicker) { snprintf(g_kicker, sizeof(g_kicker), "%s", kicker); g_dirty = true; }
	if (headline) { snprintf(g_head, sizeof(g_head), "%s", headline); g_dirty = true; }
	if (subline) { snprintf(g_sub, sizeof(g_sub), "%s", subline); g_dirty = true; }
}

void bottomUiSetStatus(const char* status)
{
	if (!status) return;
	if (strncmp(g_status, status, sizeof(g_status)) != 0)
	{
		snprintf(g_status, sizeof(g_status), "%s", status);
		g_dirty = true;
	}
}

void bottomUiSetLoad(float frac01, const char* c0_label, const char* c0_val,
	const char* c1_label, const char* c1_val,
	const char* c2_label, const char* c2_val)
{
	g_st = BUI_LOADING;
	g_frac = frac01;
	if (c0_label) snprintf(g_c0l, sizeof(g_c0l), "%s", c0_label);
	if (c0_val) snprintf(g_c0v, sizeof(g_c0v), "%s", c0_val);
	if (c1_label) snprintf(g_c1l, sizeof(g_c1l), "%s", c1_label);
	if (c1_val) snprintf(g_c1v, sizeof(g_c1v), "%s", c1_val);
	if (c2_label) snprintf(g_c2l, sizeof(g_c2l), "%s", c2_label);
	if (c2_val) snprintf(g_c2v, sizeof(g_c2v), "%s", c2_val);
	g_dirty = true;
}

void bottomUiSetSelect(const char* const* items, int n, int sel)
{
	g_st = BUI_SELECT;
	if (n > BUI_MAX_ITEMS) n = BUI_MAX_ITEMS;
	g_nitems = n;
	g_sel = sel;
	for (int i = 0; i < n; i++)
		snprintf(g_items[i], sizeof(g_items[i]), "%s", items[i] ? items[i] : "");
	g_dirty = true;
}

void bottomUiPresent(void)
{
	if (!g_dirty)
		return;
	u16 w = 0, h = 0;
	u8* fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &w, &h);
	if (!fb)
		return;

	for (int y = 0; y < 216; y++)
	{
		uint32_t c = lerpRgb(COL_BG0, COL_BG1, y, 216);
		for (int x = 0; x < W; x++)
			putPx(fb, x, y, c);
	}
	fillRect(fb, 0, 216, W, H, COL_STRIP);

	if (g_st != BUI_INGAME)
	{
		drawText(fb, 16, 12, "JAK AND DAXTER", COL_ACC2);
		{
			char tag[16];
			snprintf(tag, sizeof(tag), "B%d", g_build);
			drawText(fb, 280, 14, tag, COL_DIM);
		}
		fillRect(fb, 16, 40, 304, 42, COL_ACC);
		drawText(fb, 16, 52, g_kicker, COL_DIM);
		drawText(fb, 16, 68, g_head, COL_INK);
		drawText(fb, 16, 88, g_sub, COL_DIM);

		if (g_st == BUI_LOADING)
		{
			fillRect(fb, 16, 128, 272, 138, COL_TRACK);
			float f = g_frac;
			if (f < 0.0f) f = 0.0f;
			if (f > 1.0f) f = 1.0f;
			int fw = (int)(256.0f * f);
			if (fw > 0)
				fillRect(fb, 16, 128, 16 + fw, 138, COL_ACC);
			if (g_frac >= 0.0f)
			{
				char pct[8];
				snprintf(pct, sizeof(pct), "%d%%", (int)(f * 100.0f + 0.5f));
				drawText(fb, 280, 129, pct, COL_INK);
			}
			drawText(fb, 16, 152, g_c0l, COL_DIM);
			drawText(fb, 16, 164, g_c0v, COL_INK);
			drawText(fb, 116, 152, g_c1l, COL_DIM);
			drawText(fb, 116, 164, g_c1v, COL_INK);
			drawText(fb, 216, 152, g_c2l, COL_DIM);
			drawText(fb, 216, 164, g_c2v, COL_INK);
		}
		else if (g_st == BUI_SELECT)
		{
			for (int i = 0; i < g_nitems; i++)
			{
				int yy = 108 + i * 12;
				if (yy > 200) break;
				uint32_t col = (i == g_sel) ? COL_ACC2 : COL_INK;
				char line[44];
				snprintf(line, sizeof(line), "%s %s", (i == g_sel) ? ">" : " ", g_items[i]);
				drawText(fb, 16, yy, line, col);
			}
		}
		else if (g_st == BUI_PAUSED)
		{
			drawText(fb, 16, 120, "START to resume", COL_DIM);
		}
	}

	fillRect(fb, 8, 224, 14, 230, COL_ACC);
	drawText(fb, 20, 222, g_status, COL_INK);
	fillRect(fb, 248, 219, 304, 221, COL_DIM);
	fillRect(fb, 248, 235, 304, 237, COL_DIM);
	fillRect(fb, 248, 219, 250, 237, COL_DIM);
	fillRect(fb, 302, 219, 304, 237, COL_DIM);
	drawText(fb, 258, 223, "KEYS", COL_DIM);

	/* Build 49: paint the other bottom buffer too, then swap back.
	   Two swaps, no gfxFlushBuffers. B45's single swap + flush is
	   what rainbowed walk textures. */
	gfxScreenSwapBuffers(GFX_BOTTOM, false);
	fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &w, &h);
	if (fb)
	{
			for (int y = 0; y < 216; y++)
			{
				uint32_t c = lerpRgb(COL_BG0, COL_BG1, y, 216);
				for (int x = 0; x < W; x++)
					putPx(fb, x, y, c);
			}
			fillRect(fb, 0, 216, W, H, COL_STRIP);
			if (g_st != BUI_INGAME)
			{
				drawText(fb, 16, 12, "JAK AND DAXTER", COL_ACC2);
				{
					char tag[16];
					snprintf(tag, sizeof(tag), "B%d", g_build);
					drawText(fb, 280, 14, tag, COL_DIM);
				}
				fillRect(fb, 16, 40, 304, 42, COL_ACC);
				drawText(fb, 16, 52, g_kicker, COL_DIM);
				drawText(fb, 16, 68, g_head, COL_INK);
				drawText(fb, 16, 88, g_sub, COL_DIM);
				if (g_st == BUI_SELECT)
				{
					for (int i = 0; i < g_nitems; i++)
					{
						int yy = 108 + i * 12;
						if (yy > 200) break;
						uint32_t col = (i == g_sel) ? COL_ACC2 : COL_INK;
						char line[44];
						snprintf(line, sizeof(line), "%s %s", (i == g_sel) ? ">" : " ", g_items[i]);
						drawText(fb, 16, yy, line, col);
					}
				}
				else if (g_st == BUI_LOADING)
				{
					fillRect(fb, 16, 128, 272, 138, COL_TRACK);
					float f = g_frac;
					if (f < 0.0f) f = 0.0f;
					if (f > 1.0f) f = 1.0f;
					int fw = (int)(256.0f * f);
					if (fw > 0)
						fillRect(fb, 16, 128, 16 + fw, 138, COL_ACC);
				}
			}
		fillRect(fb, 8, 224, 14, 230, COL_ACC);
		drawText(fb, 20, 222, g_status, COL_INK);
		gfxScreenSwapBuffers(GFX_BOTTOM, false);
	}
	g_dirty = false;
}
