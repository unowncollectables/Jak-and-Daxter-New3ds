/* Host test for the JAK_SPRITE VU1 capture in source-64966/source/gs_ps2.c.
 * It builds the DMA chain that sprite.gc's sprite-draw builds (frame data,
 * BASE/OFFSET double buffering, matrix uploads, 2d/3d chunks as cnt header
 * plus ref vector and adgif packets, MSCAL 3/211/109) and checks that each
 * chunk comes out with the right sprites, buffer half and matrix snapshot.
 * Build and run: tools/sprite/check.sh */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gs_ps2.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }

static uint8_t ee[1 << 20];
static gs_frame frame_out;
static uint32_t at;          /* next free byte in ee for tags */
static int failures;

#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); failures++; } } while (0)

static uint32_t vif(uint32_t cmd, uint32_t num, uint32_t imm) { return imm | (num << 16) | (cmd << 24); }
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }
static uint32_t tag(uint32_t id, uint32_t qwc, uint32_t addr, uint32_t v0, uint32_t v1)
{
	uint32_t t = at;
	put(t, qwc | (id << 28)); put(t + 4, addr); put(t + 8, v0); put(t + 12, v1);
	at += 16;
	return t;
}
/* cnt with payload words generated from a seed */
static void cnt(uint32_t qwc, uint32_t v0, uint32_t v1, uint32_t seed)
{
	tag(1, qwc, 0, v0, v1);
	for (uint32_t i = 0; i < qwc * 4; i++) put(at + 4 * i, seed + i);
	at += qwc * 16;
}
static void cnt_words(uint32_t qwc, uint32_t v0, uint32_t v1, const uint32_t* w)
{
	tag(1, qwc, 0, v0, v1);
	memcpy(ee + at, w, qwc * 16);
	at += qwc * 16;
}
static uint32_t val(uint32_t a) { uint32_t v; memcpy(&v, ee + a, 4); return v; }

enum { STCYCL = 0x01, OFFSET = 0x02, BASE = 0x03, NOP = 0x00, FLUSHE = 0x10,
       MSCAL = 0x14, MSCALF = 0x15, UNPACK_V4_32 = 0x6C };
#define FLG 0x8000u

/* sprite arrays live elsewhere in EE memory; ref packets point at them */
#define VEC_ARRAY 0x80000u
#define ADGIF_ARRAY 0xA0000u

static void chunk(uint32_t first, uint32_t n, uint32_t prog)
{
	uint32_t hdr[4] = { n, 0, 0, 0 };
	cnt_words(1, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 1, FLG), hdr);
	tag(3, 3 * n, VEC_ARRAY + 48 * first, vif(NOP, 0, 0), vif(UNPACK_V4_32, 3 * n, FLG | 1));
	tag(3, 5 * n, ADGIF_ARRAY + 80 * first, vif(NOP, 0, 0), vif(UNPACK_V4_32, 5 * n, FLG | 145));
	tag(1, 0, 0, vif(NOP, 0, 0), vif(MSCAL, 0, prog));
}

static int sprite_matches(const gs_sprite_rec* r, uint32_t idx)
{
	for (unsigned q = 0; q < 3; q++)
		for (unsigned w = 0; w < 4; w++)
			if (r->vec[q][w] != val(VEC_ARRAY + 48 * idx + 16 * q + 4 * w)) return 0;
	for (unsigned q = 0; q < 5; q++)
		for (unsigned w = 0; w < 4; w++)
			if (r->adgif[q][w] != val(ADGIF_ARRAY + 80 * idx + 16 * q + 4 * w)) return 0;
	return 1;
}

int main(void)
{
	for (uint32_t i = 0; i < 400 * 12; i++) put(VEC_ARRAY + 4 * i, 0x10000000u + i);
	for (uint32_t i = 0; i < 400 * 20; i++) put(ADGIF_ARRAY + 4 * i, 0x20000000u + i);

	/* ---- frame 1: the order sprite-draw uses ---- */
	at = 0x1000;
	uint32_t chain = at;
	cnt(41, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 41, 980), 0x30000000u);   /* frame data */
	tag(1, 0, 0, vif(MSCALF, 0, 0), vif(FLUSHE, 0, 0));                        /* init program */
	tag(1, 0, 0, vif(BASE, 0, 0), vif(OFFSET, 0, 400));
	cnt(5, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 5, 900), 0x40000000u);     /* matrix mode 0 */
	chunk(0, 48, 211);                 /* 3d, full chunk */
	chunk(48, 7, 211);                 /* 3d, partial */
	chunk(100, 3, 3);                  /* 2d group 0 */
	tag(1, 0, 0, vif(NOP, 0, 0), vif(FLUSHE, 0, 0));
	cnt(80, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 80, 900), 0x50000000u);   /* matrix mode 1 + hvdf table */
	chunk(200, 2, 109);                /* HUD */
	tag(7, 0, 0, 0, 0);
	gs_frame_submit(ee, sizeof(ee), chain, &frame_out);

	CHECK(gs_sprite_chunk_count == 4);
	CHECK(gs_sprite_count == 48 + 7 + 3 + 2);
	CHECK(gs_sprite_ctx_count == 2);
	CHECK(gs_sprite_dropped == 0 && gs_sprite_bad_header == 0 && gs_sprite_masked_unpacks == 0);
	static const uint32_t progs[4] = { 211, 211, 3, 109 }, counts[4] = { 48, 7, 3, 2 },
	                      firsts[4] = { 0, 48, 100, 200 }, ctxs[4] = { 0, 0, 0, 1 };
	for (unsigned c = 0; c < 4 && c < gs_sprite_chunk_count; c++)
	{
		const gs_sprite_chunk* k = &gs_sprite_chunks[c];
		CHECK(k->program == progs[c] && k->count == counts[c] && k->ctx == ctxs[c]);
		for (uint32_t i = 0; i < k->count; i++)
			if (!sprite_matches(&gs_sprites[k->first + i], firsts[c] + i)) { printf("chunk %u sprite %u\n", c, i); CHECK(0); break; }
	}
	/* ctx 0: matrix mode 0 at 900..904, frame data at 980..1020 */
	CHECK(gs_sprite_ctxs[0].qw[0][0] == 0x40000000u && gs_sprite_ctxs[0].qw[4][3] == 0x40000000u + 19);
	CHECK(gs_sprite_ctxs[0].qw[80][0] == 0x30000000u && gs_sprite_ctxs[0].qw[120][3] == 0x30000000u + 163);
	/* ctx 1: the HUD matrix and its 75-entry table replaced 900..979 */
	CHECK(gs_sprite_ctxs[1].qw[0][0] == 0x50000000u && gs_sprite_ctxs[1].qw[79][3] == 0x50000000u + 319);
	CHECK(gs_sprite_ctxs[1].qw[80][0] == 0x30000000u);

	/* ---- frame 2: no HUD upload; VU1 memory keeps the hvdf table ---- */
	at = 0x20000;
	chain = at;
	tag(1, 0, 0, vif(BASE, 0, 0), vif(OFFSET, 0, 400));
	cnt(5, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 5, 900), 0x60000000u);
	chunk(10, 1, 211);
	/* a mismatched header count is reported, not drawn */
	{ uint32_t bad[4] = { 49, 0, 0, 0 };
	  cnt_words(1, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 1, FLG), bad);
	  tag(1, 0, 0, vif(NOP, 0, 0), vif(MSCAL, 0, 3)); }
	/* STCYCL CL=2 WL=1 skips every other quadword */
	{ uint32_t hdr[4] = { 1, 0, 0, 0 };
	  cnt_words(1, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 1, FLG), hdr);
	  tag(3, 3, VEC_ARRAY + 48 * 20, vif(NOP, 0, 0), vif(UNPACK_V4_32, 3, FLG | 1));
	  uint32_t two[8] = { 0xA0, 0xA1, 0xA2, 0xA3, 0xB0, 0xB1, 0xB2, 0xB3 };
	  cnt_words(2, vif(STCYCL, 0, 0x102), vif(UNPACK_V4_32, 2, FLG | 1), two);
	  tag(3, 5, ADGIF_ARRAY + 80 * 20, vif(STCYCL, 0, 0x404), vif(UNPACK_V4_32, 5, FLG | 145));
	  tag(1, 0, 0, vif(NOP, 0, 0), vif(MSCAL, 0, 3)); }
	tag(7, 0, 0, 0, 0);
	gs_frame_submit(ee, sizeof(ee), chain, &frame_out);
	CHECK(gs_sprite_chunk_count == 2 && gs_sprite_ctx_count == 1 && gs_sprite_bad_header == 1);
	if (gs_sprite_chunk_count == 2)
	{
		CHECK(sprite_matches(&gs_sprites[0], 10));
		CHECK(gs_sprite_ctxs[0].qw[0][0] == 0x60000000u);
		CHECK(gs_sprite_ctxs[0].qw[5][0] == 0x50000000u + 20); /* hvdf entry 1 from frame 1 */
		const gs_sprite_rec* r = &gs_sprites[1];
		CHECK(r->vec[0][0] == 0xA0 && r->vec[2][0] == 0xB0);
		CHECK(r->vec[1][0] == val(VEC_ARRAY + 48 * 20 + 16)); /* skipped, left as uploaded */
	}
	printf(failures ? "vif capture: %d FAIL\n" : "vif capture: ALL PASS\n", failures);
	return failures != 0;
}
