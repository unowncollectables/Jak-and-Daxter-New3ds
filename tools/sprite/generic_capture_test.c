/* Host test for the generic capture (JAK_GENERIC) in
 * source-64966/source/gs_ps2.c: a generic bucket with generic-init-buf's
 * constants, one ordinary fragment, one fragment whose positions come in
 * the next transfer (after its colours and coordinates), and one that never
 * gets its MSCAL. Checks every kept fragment, adgif and vertex. */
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
static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

/* One cnt transfer: the VIF words are collected, then written padded to a
 * quadword after a cnt tag whose two VIF words are NOPs. */
static uint32_t at, words[2048], nw;
static void w(uint32_t v) { words[nw++] = v; }
static void transfer(void)
{
	while (nw & 3u) w(0);
	put(at, (nw / 4u) | (1u << 28)); put(at + 4, 0); put(at + 8, 0); put(at + 12, 0);
	memcpy(ee + at + 16, words, nw * 4u);
	at += 16 + nw * 4u;
	nw = 0;
}
#define STCYCL(cl, wl) w(0x01000000u | ((wl) << 8) | (cl))
#define MSCAL(a) w(0x14000000u | (a))
#define UNPACK(cmd, num, addr) w(((uint32_t)(cmd) << 24) | ((uint32_t)(num) << 16) | (addr))

static void header(uint32_t tag, uint32_t first, uint32_t count)
{
	UNPACK(0x6C, 12, 0); /* V4_32: 7 header qw + 1 adgif */
	for (uint32_t i = 0; i < 28; i++) w(tag + i);
	/* adgif: TEX0 qw carries the first vertex * 3, TEX1 qw the count */
	w(0x11); w(0x22); w(0x06); w(first * 3u);
	w(0x33); w(0x44); w(0x14); w(count);
	w(0); w(0); w(0x34); w(0);
	w(0x55); w(0); w(0x08); w(0);
	w(0x66); w(0); w(0x42); w(0);
}
static void positions(float base, uint32_t n)
{
	UNPACK(0x68, n, 0); /* V3_32 */
	for (uint32_t i = 0; i < n; i++) { w(fbits(base + i)); w(fbits(base + 10.f * i)); w(fbits(-base - i)); }
}
static void colours(uint32_t base, uint32_t n)
{
	UNPACK(0x6E, n, 0x4000); /* V4_8, unsigned */
	for (uint32_t i = 0; i < n; i++) w(base + i);
}
static void coords(int16_t base, uint32_t n)
{
	UNPACK(0x65, n, 0); /* V2_16 */
	for (uint32_t i = 0; i < n; i++) w((uint16_t)(base + 2 * (int16_t)i) | ((uint32_t)(uint16_t)(base - (int16_t)i) << 16));
}

int main(void)
{
	(void)gs_vram();
	const uint32_t group = 0x30000;
	/* bucket tags 0..69: each a next tag to the following one */
	for (uint32_t k = 0; k < 70; k++)
	{
		put(group + 16 * k, (2u << 28)); put(group + 16 * k + 4, group + 16 * (k + 1));
		put(group + 16 * k + 8, 0); put(group + 16 * k + 12, 0);
	}
	/* bucket 50 (generic-pris0) calls our data and returns */
	put(group + 16 * 50, (5u << 28)); put(group + 16 * 50 + 4, 0x40000);
	put(group + 16 * 70, 7u << 28); put(group + 16 * 70 + 4, 0);
	gs_set_bucket_group(group);
	at = 0x40000;
	/* generic-init-buf: ZBUF_1 with ZMSK, then the 10 qw of constants */
	w(0); w(0); w(0); w(0x50000002u); /* DIRECT 2 qw, data on the next quadword */
	w(1u | (1u << 15)); w(1u << 28); w(0xE); w(0);
	w(0); w(1u); w(0x4E); w(0);
	STCYCL(4, 4);
	UNPACK(0x6C, 10, 0);
	w(fbits(1.5f)); w(fbits(10.f)); w(fbits(200.f)); w(0);
	for (int i = 0; i < 8; i++) w(0);
	w(fbits(2048.f)); w(fbits(2048.f)); w(fbits(8388608.f)); w(fbits(1234.f));
	for (int i = 0; i < 24; i++) w(0);
	transfer();
	/* fragment A, then fragment B's header, colours and coordinates */
	STCYCL(4, 4);
	header(0x1000, 0, 3);
	STCYCL(3, 1);
	positions(1.f, 3);
	colours(0x01020300u, 3);
	coords(100, 3);
	STCYCL(4, 4);
	MSCAL(0);
	STCYCL(4, 4);
	header(0x2000, 1, 3);
	STCYCL(3, 1);
	colours(0x0A0B0C00u, 4);
	coords(-50, 4);
	transfer();
	/* B's positions, then its MSCAL */
	positions(100.f, 4);
	MSCAL(0);
	/* C: a header and colours, never finished */
	STCYCL(4, 4);
	header(0x3000, 0, 2);
	transfer();
	put(at, (6u << 28)); put(at + 4, 0); put(at + 8, 0); put(at + 12, 0); /* ret */
	gs_frame_submit(ee, sizeof(ee), group, &out);

	if (getenv("GEN_DEBUG")) printf("buckets %u frags %u adgifs %u verts %u bad %u dropped %u incomplete %u tags %u\n", gs_gen_bucket_count, gs_gen_frag_count, gs_gen_adgif_count, gs_gen_vert_count, gs_gen_bad, gs_gen_dropped, gs_gen_incomplete, out.dma_tags);
	CHECK(gs_gen_bucket_count == 1);
	const gs_gen_bucket* b = &gs_gen_buckets[0];
	CHECK(b->valid && b->bucket == 50 && b->zmsk == 1);
	CHECK(b->pfog0 == 1.5f && b->fog_min == 10.f && b->fog_max == 200.f && b->hvdf[3] == 1234.f);
	CHECK(gs_gen_frag_count == 2 && gs_gen_adgif_count == 2 && gs_gen_vert_count == 7);
	CHECK(gs_gen_bad == 0 && gs_gen_dropped == 0 && gs_gen_incomplete == 1);
	const gs_gen_frag* a = &gs_gen_frags[0];
	const gs_gen_frag* c = &gs_gen_frags[1];
	CHECK(a->header[0][0] == 0x1000 && a->header[6][3] == 0x1000 + 27 && a->bucket == 50 && a->gbucket == 0);
	CHECK(a->vtx_first == 0 && a->vtx_count == 3 && a->adgif_first == 0 && a->adgif_count == 1);
	CHECK(gs_gen_adgifs[0].q[0][3] == 0 && gs_gen_adgifs[0].q[1][3] == 3 && gs_gen_adgifs[0].q[4][0] == 0x66);
	CHECK(gs_gen_verts[2].xyz[0] == 3.f && gs_gen_verts[2].xyz[1] == 21.f && gs_gen_verts[2].xyz[2] == -3.f);
	CHECK(gs_gen_verts[1].rgba[0] == 0x01 && gs_gen_verts[1].rgba[1] == 0x03 && gs_gen_verts[1].rgba[3] == 0x01);
	CHECK(gs_gen_verts[2].s == 104 && gs_gen_verts[2].t == 98);
	CHECK(c->header[0][0] == 0x2000 && c->vtx_first == 3 && c->vtx_count == 4 && c->adgif_first == 1);
	CHECK(gs_gen_adgifs[1].q[0][3] == 3 && gs_gen_adgifs[1].q[1][3] == 3);
	CHECK(gs_gen_verts[3 + 3].xyz[0] == 103.f && gs_gen_verts[3].xyz[2] == -100.f);
	CHECK(gs_gen_verts[3 + 3].rgba[0] == 0x03 && gs_gen_verts[3 + 3].rgba[3] == 0x0A);
	CHECK(gs_gen_verts[3 + 3].s == -44 && gs_gen_verts[3 + 3].t == -53);
	printf(fails ? "generic capture: %d FAIL\n" : "generic capture: ALL PASS\n", fails);
	return fails != 0;
}
