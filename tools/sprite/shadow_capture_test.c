/* Host test for the JAK_SHADOW capture in source-64966/source/gs_ps2.c: in
 * the shadow bucket (47), UNPACK V4_32 and V4_8 (unsigned, as the shadow
 * DMA sends its indices) land in the VU1 model, each MSCAL calls the hook
 * with that memory and the program address, and the bucket's last RGBAQ
 * is kept. An MSCAL in another bucket does not call the hook. Each merc
 * request is kept with the bucket it is in, so the characters' ones can be
 * drawn after the shadows. */
#include <stdio.h>
#include <string.h>
#include "gs_ps2.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }

static uint8_t ee[1 << 20];
static gs_frame out;
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }

#define GROUP 0x30000u
static uint32_t at;
static uint32_t calls, progs[8];
static uint32_t seen[4][4], seen8[3][4];
static void hook(void* vu_mem, uint32_t prog)
{
	const uint32_t (*m)[4] = (const uint32_t (*)[4])vu_mem;
	if (calls < 8) progs[calls] = prog;
	if (calls == 0) memcpy(seen, m, sizeof seen);
	if (calls == 1) memcpy(seen8, m + 100, sizeof seen8);
	calls++;
}
static void bucket_tags(void)
{
	for (uint32_t i = 0; i < 70u; i++)
	{
		put(GROUP + 16u * i, 2u << 28);
		put(GROUP + 16u * i + 4, i + 1u < 70u ? GROUP + 16u * (i + 1u) : 0x2F000u);
		put(GROUP + 16u * i + 8, 0); put(GROUP + 16u * i + 12, 0);
	}
	put(0x2F000u, 7u << 28);
}
static void cnt(uint32_t qwc, uint32_t vif0, uint32_t vif1)
{
	put(at, qwc | (1u << 28)); put(at + 4, 0); put(at + 8, vif0); put(at + 12, vif1);
	at += 16;
}
static void bucket(uint32_t b, void (*body)(void))
{
	put(GROUP + 16u * b + 4, at);
	body();
	put(at, 2u << 28); put(at + 4, GROUP + 16u * (b + 1u)); put(at + 8, 0); put(at + 12, 0);
	at += 16;
}
static void shadow_body(void)
{
	/* constants: STCYCL 4,4 then UNPACK V4_32 of 4 qw to VU 0 */
	cnt(4, 0x01000404u, (0x6Cu << 24) | (4u << 16) | 0u);
	for (uint32_t i = 0; i < 16; i++) { put(at, 1000u + i); at += 4; }
	/* MSCALF 10 */
	cnt(0, 0x15000000u | 10u, 0);
	/* UNPACK V4_8 unsigned, 4 qw to VU 100, then a quadword whose last word is MSCALF 2 */
	cnt(2, 0, (0x6Eu << 24) | (4u << 16) | (1u << 14) | 100u);
	const uint8_t bytes[16] = {1, 2, 3, 4, 200, 201, 202, 203, 7, 8, 9, 255, 0, 0, 0, 0};
	memcpy(ee + at, bytes, 16); at += 16;
	put(at, 0); put(at + 4, 0); put(at + 8, 0); put(at + 12, 0x15000000u | 2u); at += 16;
	/* the colour shadow-dma-end sets, by A+D */
	cnt(2, 0, (0x50u << 24) | 2u);
	put(at, 1u | (1u << 15)); put(at + 4, 1u << 28); put(at + 8, 0xE); put(at + 12, 0); at += 16;
	put(at, 0x80202428u); put(at + 4, 0x3F800000u); put(at + 8, 0x01); put(at + 12, 0); at += 16;
}
static void merc_request(void)
{
	/* pc-merc-draw-request: a pc-port VIF tag and its 26 quadwords */
	cnt(26, 0, 8u << 24);
	at += 26u * 16u;
}
static void other_body(void) { cnt(0, 0x15000000u | 3u, 0); merc_request(); }
static void pris_body(void) { merc_request(); merc_request(); }

int main(void)
{
	(void)gs_vram();
	gs_set_shadow_hook(hook);
	gs_set_bucket_group(GROUP);
	bucket_tags();
	at = 0x40000;
	bucket(20, other_body);
	bucket(47, shadow_body);
	bucket(49, pris_body);
	gs_frame_submit(ee, sizeof(ee), GROUP, &out);
	CHECK(calls == 2);
	CHECK(gs_shadow_mscals == 2);
	CHECK(progs[0] == 10 && progs[1] == 2);
	CHECK(seen[0][0] == 1000 && seen[3][3] == 1015);
	CHECK(seen8[0][0] == 1 && seen8[0][3] == 4 && seen8[1][0] == 200 && seen8[2][3] == 255);
	CHECK(gs_shadow_rgba == 0x80202428u);
	CHECK(gs_merc_req_count == 3 && gs_merc_reqs[0].bucket == 20);
	CHECK(gs_merc_reqs[1].bucket == 49 && gs_merc_reqs[2].bucket == 49 && gs_merc_reqs[2].qwc == 26);
	printf("shadow capture: %s\n", fails ? "FAIL" : "ALL PASS");
	return fails ? 1 : 0;
}
