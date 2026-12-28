/* Host test for the JAK_TEX_UPLOAD path in source-64966/source/gs_ps2.c:
 * the draw hook's pc-port texture packets are applied after the chain, an
 * upload that a later one overwrites completely is skipped, and a page that
 * is still resident is not copied again. */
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

/* texture-page: id +8, size +20, segment[3] at +24 (data, size, dest) */
static void page(uint32_t at, uint32_t id, uint32_t total, uint32_t s0data, uint32_t s0size, uint32_t s0dest,
                 uint32_t s1data, uint32_t s1size, uint32_t s1dest, uint32_t fill)
{
	put(at + 8, id); put(at + 20, total);
	put(at + 24, s0data); put(at + 28, s0size); put(at + 32, s0dest);
	put(at + 36, s1data); put(at + 40, s1size); put(at + 44, s1dest);
	for (uint32_t i = 0; i < s0size; i++) put(s0data + 4 * i, fill + i);
	for (uint32_t i = 0; i < s1size; i++) put(s1data + 4 * i, fill + 0x100000u + i);
}
static uint32_t at;
static void packet(uint32_t pg, int32_t mode)
{
	put(at, 1u | (1u << 28)); put(at + 4, 0); put(at + 8, 8u << 24); put(at + 12, 3);
	put(at + 16, pg); put(at + 20, 0); put(at + 24, (uint32_t)mode); put(at + 28, mode < 0 ? 0xFFFFFFFFu : 0);
	at += 32;
}
static int vram_has(uint32_t v)
{
	const uint8_t* m = gs_vram();
	for (uint32_t a = 0; a + 4 <= GS_VRAM_BYTES; a += 4) { uint32_t x; memcpy(&x, m + a, 4); if (x == v) return 1; }
	return 0;
}
static void frame(void (*build)(void))
{
	at = 0x40000;
	const uint32_t chain = at;
	build();
	put(at, 7u << 28); put(at + 4, 0); put(at + 8, 0); put(at + 12, 0);
	gs_tex_uploads_seen = gs_tex_uploads_copied = gs_tex_uploads_kept = gs_tex_uploads_covered = 0;
	gs_frame_submit(ee, sizeof(ee), chain, &out);
}
#define A 0x1000u
#define B 0x2000u
static void f_ab(void) { packet(A, 0); packet(B, 0); }
static void f_a(void) { packet(A, 0); }
static void f_awhole_b(void) { packet(A, -1); packet(B, 0); }

int main(void)
{
	(void)gs_vram();
	page(A, 11, 8192, 0x10000, 4096, 0, 0x14000, 4096, 4096, 0xA0000000u);
	page(B, 22, 4096, 0x20000, 4096, 0, 0x28000, 0, 0, 0xB0000000u);
	frame(f_ab);
	CHECK(gs_tex_uploads_seen == 2 && gs_tex_uploads_covered == 1 && gs_tex_uploads_copied == 1);
	CHECK(vram_has(0xB0000000u + 77) && !vram_has(0xA0000000u + 77));
	frame(f_ab);
	CHECK(gs_tex_uploads_kept == 2 && gs_tex_uploads_copied == 0); /* the whole list is unchanged */
	frame(f_a);
	CHECK(gs_tex_uploads_copied == 1 && vram_has(0xA0000000u + 77) && !vram_has(0xB0000000u + 77));
	frame(f_a);
	CHECK(gs_tex_uploads_kept == 1 && gs_tex_uploads_copied == 0);
	frame(f_awhole_b);
	CHECK(gs_tex_uploads_covered == 0 && gs_tex_uploads_copied == 2);
	CHECK(vram_has(0xB0000000u + 77) && vram_has(0xA0100000u + 77) && !vram_has(0xA0000000u + 77));
	/* both still resident: nothing copied */
	frame(f_awhole_b);
	CHECK(gs_tex_uploads_kept == 2 && gs_tex_uploads_copied == 0);
	page(A, 12, 8192, 0x10000, 4096, 0, 0x14000, 4096, 4096, 0xD0000000u); /* reloaded: new id */
	frame(f_awhole_b);
	/* A is copied again, and B after it, since A's copy overwrote B's part */
	CHECK(gs_tex_uploads_copied == 2 && vram_has(0xD0100000u + 77) && vram_has(0xB0000000u + 77) &&
	      !vram_has(0xA0100000u + 77));
	printf(fails ? "texture uploads: %d FAIL\n" : "texture uploads: ALL PASS\n", fails);
	return fails != 0;
}
