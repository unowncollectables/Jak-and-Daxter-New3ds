/* The GS memory model under a made-up frame: texture pages that share VRAM
 * and take turns in it, sky blends between them, palette and direct
 * textures read before, between and after. Writes everything it reads back
 * to a file, for check.sh to compare the builds of gs_ps2.c (as it was,
 * JAK_FAST_CHAIN, JAK_LAZY_UPLOAD) byte for byte. No game data: the pages
 * hold pseudo-random texels.
 *
 *   vram_test out.bin [frames] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gs_ps2.h"
#include "texview_gs.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }
void __attribute__((noinline)) roi_begin(void) { __asm__ volatile(""); }
void __attribute__((noinline)) roi_end(void) { __asm__ volatile(""); }

static uint8_t ee[8u << 20] __attribute__((aligned(16)));
static gs_frame out;
static uint32_t seed = 12345;
static uint32_t rnd(uint32_t n) { seed = seed * 1664525u + 1013904223u; return (seed >> 8) % n; }
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }
static void put64(uint32_t a, uint64_t v) { put(a, (uint32_t)v); put(a + 4, (uint32_t)(v >> 32)); }
#define GROUP 0x30000u
static uint32_t at, open_tag;
static void bucket_tags(void)
{
	for (uint32_t i = 0; i < 70u; i++)
	{
		put(GROUP + 16u * i, 2u << 28);
		put(GROUP + 16u * i + 4, i + 1u < 70u ? GROUP + 16u * (i + 1u) : 0x2F000u);
		put64(GROUP + 16u * i + 8, 0);
	}
	put(0x2F000u, 7u << 28); put(0x2F004u, 0); put64(0x2F008u, 0);
}
static void bucket_begin(uint32_t b) { put(GROUP + 16u * b + 4, at); }
static void bucket_end(uint32_t b)
{
	put(at, 2u << 28); put(at + 4, GROUP + 16u * (b + 1u)); put64(at + 8, 0);
	at += 16;
}
static void direct_begin(void) { open_tag = at; at += 16; }
static void direct_end(void)
{
	const uint32_t qwc = (at - open_tag - 16u) / 16u;
	put(open_tag, qwc | (1u << 28)); put(open_tag + 4, 0);
	put(open_tag + 8, 0); put(open_tag + 12, (0x50u << 24) | qwc);
}
static void ad(uint32_t n) { put(at, n | (1u << 15)); put(at + 4, 1u << 28); put(at + 8, 0xE); put(at + 12, 0); at += 16; }
static void ad_reg(uint32_t reg, uint64_t v) { put64(at, v); put(at + 8, reg); put(at + 12, 0); at += 16; }
static void upload_packet(uint32_t pg, int32_t mode)
{
	put(at, 1u | (1u << 28)); put(at + 4, 0); put(at + 8, 8u << 24); put(at + 12, 3);
	put(at + 16, pg); put(at + 20, 0); put(at + 24, (uint32_t)mode); put(at + 28, 0);
	at += 32;
}

/* ---- texture pages: three segments, a few hundred textures noted ---- */
#define PAGES 9
#define PAGE_AT(i) (0x100000u + (i) * 0x1000u)
static void make_page(uint32_t i, uint32_t data, uint32_t dest_words, uint32_t s0, uint32_t s1, uint32_t s2, uint32_t texs)
{
	const uint32_t pg = PAGE_AT(i), n = s0 + s1 + s2;
	put(pg + 8, 100u + i); put(pg + 12, texs); put(pg + 20, n);
	put(pg + 24, data); put(pg + 28, s0); put(pg + 32, dest_words);
	put(pg + 36, data + 4u * s0); put(pg + 40, s1); put(pg + 44, dest_words + s0);
	put(pg + 48, data + 4u * (s0 + s1)); put(pg + 52, s2); put(pg + 56, dest_words + s0 + s1);
	for (uint32_t k = 0; k < n; k++) put(data + 4u * k, rnd(1u << 24) ^ (rnd(256u) << 24));
	for (uint32_t k = 0; k < texs; k++)
	{
		const uint32_t t = pg + 0x600u + 32u * k;
		static const uint8_t ps[4] = {0x00, 0x02, 0x13, 0x14};
		const uint16_t v[6] = {32, 32, 0, 0, 0, (uint16_t)((dest_words + rnd(n)) >> 6)};
		put(pg + 124 + 4u * k, t);
		memcpy(ee + t, v, 12);
		ee[t + 6] = ps[rnd(4)];
		const uint16_t cd = (uint16_t)((dest_words + rnd(n)) >> 6);
		memcpy(ee + t + 24, &cd, 2);
		ee[t + 26] = 2;
	}
}
static uint64_t mk_tex0(uint32_t tbp, uint32_t tbw, uint32_t psm, uint32_t lw, uint32_t lh, uint32_t cbp, uint32_t cpsm, uint32_t csa)
{
	return (uint64_t)tbp | ((uint64_t)tbw << 14) | ((uint64_t)psm << 20) | ((uint64_t)lw << 26) | ((uint64_t)lh << 30) |
	       (1ull << 34) | ((uint64_t)cbp << 37) | ((uint64_t)cpsm << 51) | ((uint64_t)csa << 56);
}
#define SKYFBP 0x1C0u
/* make-sky-textures' sprite (and, now and then, one of another shape) */
static void sky_sprite(uint32_t src, uint32_t psm, uint32_t clut, uint32_t lw, uint32_t y0, uint32_t blend, uint32_t col, int odd)
{
	const uint32_t n = 1u << lw, alpha = odd == 1 ? 90u : 128u;
	const uint32_t half = odd == 2 ? 8u : 0u, un = odd == 3 ? n / 2u : n;
	ad(3);
	ad_reg(0x06, mk_tex0(src, psm == 0x13 ? 2 : 1, psm, lw, lw, clut, 0, 0));
	ad_reg(0x08, odd == 4 ? 0u : 1u | (1u << 2));
	ad_reg(0x42, 2u << 2 | 2u << 4 | 1u << 6 | ((odd == 5 ? 0x60ull : 0x80ull) << 32));
	ad(6);
	ad_reg(0x00, 6u | (1u << 4) | (blend << 6) | (1u << 8));
	ad_reg(0x01, ((uint64_t)alpha << 24) | ((uint64_t)col * 0x010101u) | (odd == 6 ? 0x20u : 0u));
	ad_reg(0x03, half | (half << 16));
	ad_reg(0x04, (uint64_t)half | ((uint64_t)(y0 * 16u) << 16));
	ad_reg(0x03, (uint64_t)(un * 16u) | ((uint64_t)(un * 16u) << 16));
	ad_reg(0x04, (uint64_t)(n * 16u) | ((uint64_t)((y0 + n) * 16u) << 16));
}

static FILE* f;
static uint32_t px[256 * 256];
#if defined(JAK_LAZY_UPLOAD) && JAK_LAZY_UPLOAD
/* a texture's stamp must not stay the same when its texels do not */
#define SEEN 4096
static struct { uint64_t t; uint32_t stamp, sum; } seen[SEEN];
static uint32_t seen_n, stamp_bad, stamp_hits;
#endif
static uint32_t sum(const uint32_t* p, uint32_t n) { uint32_t h = 0x811C9DC5u; while (n--) h = (h ^ *p++) * 0x01000193u; return h; }
static void read_tex(uint64_t t)
{
	uint32_t w = 0, h = 0;
	const int ok = gs_decode_tex0(t, px, &w, &h);
	const uint32_t rec[4] = {(uint32_t)ok, w, h, ok ? sum(px, w * h) : 0u};
	if (f) fwrite(rec, 1, sizeof rec, f);
#if defined(JAK_LAZY_UPLOAD) && JAK_LAZY_UPLOAD
	if (!ok) return;
	const uint32_t st = gs_tex0_stamp(t);
	for (uint32_t i = 0; i < seen_n; i++)
		if (seen[i].t == t && seen[i].stamp == st) { stamp_hits++; if (seen[i].sum != rec[3]) stamp_bad++; return; }
	if (seen_n < SEEN) { seen[seen_n].t = t; seen[seen_n].stamp = st; seen[seen_n++].sum = rec[3]; }
#endif
}

int main(int argc, char** argv)
{
	f = argc > 1 && strcmp(argv[1], "-") ? fopen(argv[1], "wb") : NULL;
	const int frames = argc > 2 ? atoi(argv[2]) : 12;
	(void)gs_vram();
	gs_set_display_fbp(0);
	gs_set_bucket_group(GROUP);
	bucket_tags();
	/* level pages into a shared stretch, a common one, one that does not
	 * start on an 8 KiB page */
	uint32_t data = 0x200000u;
	static const uint32_t dest[PAGES] = {0x40000, 0x40000, 0x42000, 0x60000, 0x60000, 0x64000, 0x40000, 0x7A440, 0x60000};
	static const uint32_t size[PAGES][3] = {{0x8000, 0x4000, 0x4000}, {0x4000, 0x4000, 0x8000}, {0x6000, 0, 0x2000},
		{0x10000, 0, 0}, {0xC000, 0x2000, 0x1000}, {0x3000, 0x1000, 0}, {0x1FC0, 0x40, 0x3000}, {0x2000, 0, 0}, {0x8000, 0x2000, 0x2000}};
	for (uint32_t i = 0; i < PAGES; i++)
	{
		make_page(i, data, dest[i], size[i][0], size[i][1], size[i][2], 24u + rnd(20));
		data += 4u * (size[i][0] + size[i][1] + size[i][2]);
	}
	gs_texture_page_upload(ee, sizeof ee, PAGE_AT(8), -1); /* at boot */
	gs_texture_relocate(0x3F00, dest[3] >> 6, 0x24);
	gs_note_texture(dest[3] >> 6, 2, 0x14, 0, (dest[3] >> 6) + 0x80u, 128, 128);
	uint32_t script = 0;
	for (int fr = 0; fr < frames; fr++)
	{
		if (fr == 2) roi_begin();
		/* the same frame twice or more, as the game's are */
		if (fr % 3 == 0) script = rnd(1u << 20);
		seed = script * 7919u + 17u;
		at = 0x40000;
		bucket_tags();
		static const uint8_t bk[2] = {32, 39};
		bucket_begin(5);
		for (uint32_t k = 0; k < 3u; k++) upload_packet(PAGE_AT(rnd(PAGES)), (int32_t)rnd(3) - 2);
		bucket_end(5);
		for (uint32_t lv = 0; lv < 2u; lv++)
		{
			bucket_begin(bk[lv]);
			const uint32_t pg = rnd(PAGES);
			upload_packet(PAGE_AT(pg), -1);
			direct_begin();
			ad(5);
			ad_reg(0x40, (uint64_t)63u << 16 | (uint64_t)95u << 48);
			ad_reg(0x18, 0);
			ad_reg(0x4C, (uint64_t)(SKYFBP + 4u * lv) | (1ull << 16) | (rnd(4) ? 0 : 1ull << 24) | (rnd(5) ? 0 : 0xFF000000ull << 32));
			ad_reg(0x47, 1u << 16);
			ad_reg(0x14, rnd(4) ? 1u << 5 : 0u);
			for (uint32_t k = 0; k < 3u; k++)
				sky_sprite((dest[pg] >> 6) + rnd(8) * 32u, rnd(3) ? 0x13 : 0, (dest[pg] >> 6) + 0x40u, 5, 0, k > 0, 10u + rnd(119), rnd(3) ? 0 : (int)rnd(8));
			sky_sprite((dest[pg] >> 6) + 64u, 0x13, (dest[pg] >> 6) + 0x20u, 6, 32, 0, 128, 0);
			ad(1);
			ad_reg(0x4C, 0ull | (8ull << 16));
			direct_end();
			upload_packet(PAGE_AT(rnd(PAGES)), rnd(2) ? 0 : -1);
			bucket_end(bk[lv]);
		}
		bucket_begin(60);
		for (uint32_t k = 0; k < 2u; k++) upload_packet(PAGE_AT(rnd(PAGES)), rnd(4) ? -1 : 2);
		bucket_end(60);
		gs_frame_submit(ee, sizeof ee, GROUP, &out);
		if (at > 0x100000u) return 3;
		/* what the frame's own drawing reads after the chain */
		read_tex(mk_tex0(SKYFBP * 32u, 1, 0, 5, 5, 0, 0, 0));
		read_tex(mk_tex0(SKYFBP * 32u + 32u, 1, 0, 6, 6, 0, 0, 0));
		read_tex(mk_tex0(SKYFBP * 32u + 128u, 1, 0, 6, 7, 0, 0, 0));
		read_tex(mk_tex0(0x3F00, 2, 0x24, 7, 7, 0, 0, 0));
		static const uint8_t ps[6] = {0x00, 0x01, 0x02, 0x0A, 0x13, 0x14};
		for (uint32_t k = 0; k < 10u; k++)
			read_tex(mk_tex0(0x1000u + rnd(0x1000), rnd(3) + 1u, ps[rnd(6)], rnd(8), rnd(8), 0x1000u + rnd(0x1000), rnd(2) ? 0 : 2, rnd(4)));
		if (f)
		{
			const uint32_t n[3] = {gs_sky_ops_run, gs_sky_pixels, gs_sky_ops_unsupported};
			fwrite(n, 1, sizeof n, f);
		}
	}
	roi_end();
	/* and all of it, in the end */
	for (uint32_t p = 0; p < GS_VRAM_BYTES / 8192u; p++)
		read_tex(mk_tex0(p * 32u, 1, 0, 6, 5, 0, 0, 0));
	if (f) fclose(f);
#if defined(JAK_LAZY_UPLOAD) && JAK_LAZY_UPLOAD
	printf("pages copied %u lost %u; uploads placed %u kept %u covered %u; stamps held %u wrong %u\n", (unsigned)gs_tex_pages_filled,
	       (unsigned)gs_tex_pages_lost, (unsigned)gs_tex_uploads_copied, (unsigned)gs_tex_uploads_kept, (unsigned)gs_tex_uploads_covered,
	       (unsigned)stamp_hits, (unsigned)stamp_bad);
#if defined(JAK_VRAM_KEEP) && JAK_VRAM_KEEP
	extern uint32_t gs_kept_sky, gs_made_sky;
	printf("sky blends made %u kept %u\n", (unsigned)gs_made_sky, (unsigned)gs_kept_sky);
	if (!gs_kept_sky) return 1;
#endif
	if (stamp_bad || gs_tex_pages_lost) return 1;
#else
	printf("uploads copied %u kept %u covered %u\n", (unsigned)gs_tex_uploads_copied, (unsigned)gs_tex_uploads_kept,
	       (unsigned)gs_tex_uploads_covered);
#endif
	return 0;
}
