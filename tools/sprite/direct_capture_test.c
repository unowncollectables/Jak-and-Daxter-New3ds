/* Host test for JAK_DIRECT in source-64966/source/gs_ps2.c: a sprite sent
 * by VIF DIRECT in the debug bucket (67) and one in bucket 60 each become
 * a draw of the frame that says which bucket it came from, with TEX1's
 * filter; the two are not merged though their GS state is the same. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "gs_ps2.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }

static uint8_t ee[1 << 20];
static gs_frame out;
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }
static uint32_t at, words[4096], nw;
static void w(uint32_t v) { words[nw++] = v; }
static void transfer(void)
{
	while (nw & 3u) w(0);
	put(at, (nw / 4u) | (1u << 28)); put(at + 4, 0); put(at + 8, 0); put(at + 12, 0);
	memcpy(ee + at + 16, words, nw * 4u);
	at += 16 + nw * 4u;
	nw = 0;
}
static void ad(uint64_t data, uint32_t reg) { w((uint32_t)data); w((uint32_t)(data >> 32)); w(reg); w(0); }
/* one textured, filtered sprite (FST), by A+D */
static void sprite_packet(uint32_t x0, uint32_t y0, uint8_t red)
{
	const uint32_t nloop = 9;
	w(0); w(0); w(0); w(0x50000000u | (nloop + 1u)); /* VIF NOP NOP NOP DIRECT */
	w(nloop | (1u << 15)); w(1u << 28);          /* GIF tag: EOP, PACKED, NREG 1 */
	w(0xEu); w(0);                               /* REGS: A+D */
	ad(0, 0x18);                                 /* XYOFFSET_1: 0 */
	ad(512u | (2ull << 14) | (8ull << 26) | (8ull << 30) | (1ull << 34), 0x06); /* TEX0_1: 256x256, TCC */
	ad(1u << 5, 0x14);                           /* TEX1_1: MMAG linear */
	ad(6u | (1u << 4) | (1u << 8), 0x00);        /* PRIM: sprite, TME, FST */
	ad(red | (0x80ull << 24), 0x01);             /* RGBAQ */
	ad(0, 0x03);                                 /* UV */
	ad((uint64_t)(x0 * 16u) | ((uint64_t)(y0 * 16u) << 16), 0x05); /* XYZ2 */
	ad((16u * 16u) | ((uint64_t)(16u * 16u) << 16), 0x03);
	ad((uint64_t)((x0 + 16u) * 16u) | ((uint64_t)((y0 + 16u) * 16u) << 16), 0x05);
}

int main(void)
{
	(void)gs_vram();
	const uint32_t group = 0x30000;
	for (uint32_t k = 0; k < 70; k++)
	{
		put(group + 16 * k, (2u << 28)); put(group + 16 * k + 4, group + 16 * (k + 1));
		put(group + 16 * k + 8, 0); put(group + 16 * k + 12, 0);
	}
	put(group + 16 * 60, (5u << 28)); put(group + 16 * 60 + 4, 0x50000);
	put(group + 16 * 67, (5u << 28)); put(group + 16 * 67 + 4, 0x40000);
	put(group + 16 * 70, 7u << 28); put(group + 16 * 70 + 4, 0);
	gs_set_bucket_group(group);
	at = 0x50000; sprite_packet(10, 20, 0x11); transfer(); put(at, (6u << 28));
	at = 0x40000; sprite_packet(100, 50, 0x22); transfer(); put(at, (6u << 28));
	gs_frame_submit(ee, sizeof(ee), group, &out);

	int b60 = -1, b67 = -1;
	for (uint32_t i = 0; i < out.draws; i++)
	{
		if (!out.draws_buf[i].count) continue;
		if (out.draws_buf[i].bucket == 60) b60 = (int)i;
		if (out.draws_buf[i].bucket == 67) b67 = (int)i;
	}
	CHECK(b60 >= 0 && b67 >= 0 && b60 != b67);
	if (b67 >= 0)
	{
		const gs_draw* d = &out.draws_buf[b67];
		CHECK(d->count == 6 && d->tme && d->linear == 1);
		CHECK(((d->tex0 >> 34) & 1u) == 1u);
		const gs_vert* v = &out.verts_buf[d->first];
		CHECK(v[0].x == 100.f && v[0].y == 50.f && v[0].r == 0x22);
		CHECK(v[4].x == 116.f && v[4].y == 66.f);
	}
	if (b60 >= 0) CHECK(out.verts_buf[out.draws_buf[b60].first].r == 0x11);
	printf(fails ? "direct capture: %d FAIL\n" : "direct capture: ALL PASS\n", fails);
	return fails != 0;
}
