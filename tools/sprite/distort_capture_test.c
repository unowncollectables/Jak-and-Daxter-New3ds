/* Host test for the distortion sprite capture (JAK_SPRITE_DISTORT) in
 * source-64966/source/gs_ps2.c: the sprite bucket (66) loads a made-up
 * shape table at VU1 352, a count at 511 and two sprites at 512, then
 * MSCALF at 0; a second MSCALF elsewhere and one in another bucket are
 * not taken as distortion sprites. */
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
#define STCYCL(cl, wl) w(0x01000000u | ((wl) << 8) | (cl))
#define MSCALF(a) w(0x15000000u | (a))
#define UNPACK(cmd, num, addr) w(((uint32_t)(cmd) << 24) | ((uint32_t)(num) << 16) | (addr))

int main(void)
{
	(void)gs_vram();
	const uint32_t group = 0x30000;
	for (uint32_t k = 0; k < 70; k++)
	{
		put(group + 16 * k, (2u << 28)); put(group + 16 * k + 4, group + 16 * (k + 1));
		put(group + 16 * k + 8, 0); put(group + 16 * k + 12, 0);
	}
	put(group + 16 * 66, (5u << 28)); put(group + 16 * 66 + 4, 0x40000);
	put(group + 16 * 60, (5u << 28)); put(group + 16 * 60 + 4, 0x50000);
	put(group + 16 * 70, 7u << 28); put(group + 16 * 70 + 4, 0);
	gs_set_bucket_group(group);
	/* bucket 60: the same program address, not the sprite bucket */
	at = 0x50000;
	STCYCL(4, 4);
	UNPACK(0x6C, 1, 0x1ff); w(1); w(0); w(0); w(0);
	MSCALF(0);
	transfer();
	put(at, (6u << 28));
	/* bucket 66 */
	at = 0x40000;
	STCYCL(4, 4);
	UNPACK(0x6C, 139, 0x160);
	for (uint32_t q = 0; q < 128; q++) { w(fbits((float)q)); w(fbits(q + 0.25f)); w(fbits(q + 0.5f)); w(0); }
	for (uint32_t q = 0; q < 9; q++) { w(352 + 10 * q); w(0); w(0); w(0); }
	w(0); w(0); w(0); w(0);                 /* GIF tag */
	w(10); w(20); w(30); w(64);             /* colour */
	transfer();
	UNPACK(0x6C, 1, 0x1ff); w(2); w(0); w(0); w(0);
	UNPACK(0x6C, 6, 0x200);
	for (uint32_t i = 0; i < 2; i++)
	{
		w(fbits(2048.f + i)); w(fbits(2048.f - i)); w(fbits(1000.f * (i + 1))); w(fbits(255.f));
		w(fbits(0.5f)); w(fbits(0.25f)); w(fbits(1.f)); w(3 + 2 * i);
		w(fbits(8.f)); w(fbits(4.f)); w(fbits(6.f)); w(0);
	}
	MSCALF(0);
	transfer();
	put(at, (6u << 28));
	gs_frame_submit(ee, sizeof(ee), group, &out);

	CHECK(gs_distort_count == 2);
	CHECK(gs_distort_bad == 0 && gs_distort_dropped == 0);
	CHECK(gs_distort_entry[5][0] == 5.f && gs_distort_entry[127][2] == 127.5f);
	CHECK(gs_distort_ientry[0] == 352 && gs_distort_ientry[8] == 432);
	CHECK(gs_distort_color[0] == 10 && gs_distort_color[3] == 64);
	CHECK(gs_distorts[1].xyz[0] == 2049.f && gs_distorts[1].xyz[1] == 2047.f && gs_distorts[1].xyz[2] == 2000.f);
	CHECK(gs_distorts[0].st[0] == 0.5f && gs_distorts[0].st[1] == 0.25f);
	CHECK(gs_distorts[0].flag == 3 && gs_distorts[1].flag == 5);
	CHECK(gs_distorts[1].r[0] == 8.f && gs_distorts[1].r[1] == 4.f && gs_distorts[1].r[2] == 6.f);
	printf(fails ? "distort capture: %d FAIL\n" : "distort capture: ALL PASS\n", fails);
	return fails != 0;
}
