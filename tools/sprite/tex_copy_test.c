/* Host test for gs_texture_page_upload's block copy (gs_ps2.c, with
 * JAK_TEX_UPLOAD): built once with the switch and once without, each
 * writes the VRAM after the same uploads to a file, and check.sh compares
 * the two files byte for byte. The uploads are made-up texture pages: one
 * whole, one whose data runs past the end of the EE memory given (the
 * texel-by-texel tail), and one whose destination is near the end of the
 * VRAM. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "gs_ps2.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }

#define EE (4u << 20)
static uint8_t ee[EE];
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }
static uint32_t seed = 12345;
static uint32_t rnd(void) { seed = seed * 1103515245u + 12345u; return seed >> 8; }

/* texture-page at obj: size +20, segment 0 at +24 (data, size, dest) */
static void page(uint32_t obj, uint32_t data, uint32_t words, uint32_t dest_words)
{
	put(obj + 20, words);
	put(obj + 24, data);
	put(obj + 28, words);
	put(obj + 32, dest_words);
}

int main(int argc, char** argv)
{
	if (argc < 2) return 2;
	uint8_t* m = gs_vram();
	for (uint32_t i = 0; i < EE; i++) ee[i] = (uint8_t)rnd();
	uint32_t total = 0;
	/* whole: 64 x 32 x 4 words (4 pages), at VRAM block 0x400 */
	page(0x1000, 0x20000, 64u * 64u * 4u, 0x400u * 64u);
	total += gs_texture_page_upload(ee, EE, 0x1000, -1);
	/* runs past the EE end given: data starts 3000 bytes before it */
	page(0x2000, EE - 0x40000 - 3000u, 64u * 64u * 2u, 0x1000u * 64u);
	total += gs_texture_page_upload(ee, EE - 0x40000, 0x2000, -1);
	/* destination near the end of the VRAM (4 MiB): the last pages */
	page(0x3000, 0x80000, 64u * 64u * 8u, (GS_VRAM_BYTES / 256u - 40u) * 64u);
	total += gs_texture_page_upload(ee, EE, 0x3000, -1);
	FILE* f = fopen(argv[1], "wb");
	if (!f) return 3;
	fwrite(m, 1, GS_VRAM_BYTES, f);
	fwrite(&total, 1, 4, f);
	fclose(f);
	printf("texture page copy: %u bytes written into the VRAM model\n", total);
	return 0;
}
