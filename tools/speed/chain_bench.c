/* Runs the ocean chain of ocean_chain.h through the port's gs_ps2.c and
 * the ocean VU1 programs (as native-ocean.inc's hook does) for a few
 * frames, and writes everything that comes out (the triangles kept for
 * the screen, their GS states, the ocean texture's triangles, the
 * counters) to a file: two builds can be compared byte for byte, and one
 * ARM build's instructions counted (armcount.c). argv: output file, or - for none; frames. */
__attribute__((noinline)) void roi_begin(void) { __asm__ volatile(""); }
__attribute__((noinline)) void roi_end(void) { __asm__ volatile(""); }
#include <stdio.h>
#include <stdlib.h>
#include "gs_ps2.h"
#include "ocean_chain.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }
int gk_ocean_tex_mscal(void* vu_mem, uint32_t prog, uint32_t top);
uint32_t gk_ocean_tex_strip_gif(uint32_t strip, uint32_t (*out)[4]);
int gk_ocean_mid_mscal(void* vu_mem, uint32_t prog, uint32_t top);
int gk_ocean_near_mscal(void* vu_mem, uint32_t prog, uint32_t top);
extern uint32_t gk_ocean_vu1_kicks, gk_ocean_vu1_bad_kicks, gk_ocean_vu1_unknown_calls;

static int hook(int bucket, uint32_t ofst, void* vu_mem, uint32_t prog, uint32_t top)
{
	(void)bucket;
	if (ofst == 0xC0u)
	{
		const int r = gk_ocean_tex_mscal(vu_mem, prog, top);
		if (r < 0) printf("texture program out of sequence\n");
		if (prog == 4u && r == 1)
		{
			static uint32_t pkt[199][4];
			gs_ocean_tex_begin();
			for (uint32_t s = 0; s < 32u; ++s)
			{
				const uint32_t n = gk_ocean_tex_strip_gif(s, pkt);
				if (!n) { printf("texture grid\n"); break; }
				gs_gif_kick((const uint32_t(*)[4])pkt, n);
			}
			gs_ocean_tex_end();
		}
		if (prog == 4u) gs_display_reset();
		return 1;
	}
	if (ofst == 0x76u) return gk_ocean_mid_mscal(vu_mem, prog, top);
	if (ofst == 0x10u) return gk_ocean_near_mscal(vu_mem, prog, top);
	printf("unknown offset\n");
	return 0;
}
static gs_frame out;
static uint32_t crc(const void* p, size_t n, uint32_t h)
{
	const uint8_t* b = p;
	while (n--) h = (h ^ *b++) * 16777619u;
	return h;
}
int main(int argc, char** argv)
{
	FILE* f = argc > 1 && argv[1][0] != '-' ? fopen(argv[1], "wb") : NULL;
	const int frames = argc > 2 ? atoi(argv[2]) : 1;
	gk_ee_base = oc_ee;
	uint8_t* vr = gs_vram();
	for (uint32_t i = 0; i < 16384u; i++) vr[OC_ENV_TBP * 256u + i] = (uint8_t)(i * 31u + (i >> 5));
	for (uint32_t i = 0; i < 1024u; i++) vr[OC_ENV_CBP * 256u + i] = (uint8_t)(i * 7u);
	gs_set_ocean_hook(hook);
	gs_set_display_fbp(0x80);
	gs_set_display_reset(511ull << 16 | 223ull << 48, (1936ull * 16u) << 32 | (1792u * 16u), 0x80ull | (8ull << 16),
	                     (1u << 16) | (2u << 17), 0x1C0);
	uint32_t h = 2166136261u;
	for (int k = 0; k < frames; k++)
	{
		const uint32_t c = ocean_chain(0.3f + 0.9f * (float)k, 0.12f + 0.05f * (float)(k % 3), (uint32_t)k);
		gs_set_bucket_group(OC_GROUP);
		if (k >= 2) roi_begin(); /* (the first two frames' ocean textures are also drawn by the CPU model, to compare) */
		else for (int t = 0; k == 1 && t < 2; t++) gs_ocean_tex_checked(); /* the renderer took the pictures */
		gs_frame_submit(oc_ee, OC_EE_SIZE, c, &out);
		if (k >= 2) roi_end();
		if (k < 4)
			printf("frame %d: mid tiles %lu (envmap %lu) seams %lu near %lu; screen tris %lu states %lu dropped %lu; "
			       "texture tris %lu; kicks %lu bad %lu unknown %lu; qw %lu\n", k, (unsigned long)oc_mid_tiles,
			       (unsigned long)oc_mid_env, (unsigned long)oc_seams, (unsigned long)oc_near,
			       (unsigned long)gs_ocean_tri_count, (unsigned long)gs_ocean_state_count,
			       (unsigned long)gs_ocean_dropped, (unsigned long)gs_ocean_tex_tris,
			       (unsigned long)gk_ocean_vu1_kicks, (unsigned long)gk_ocean_vu1_bad_kicks,
			       (unsigned long)gk_ocean_vu1_unknown_calls, (unsigned long)out.dma_qw);
		if (!f && argc > 1) continue;
		h = crc(gs_ocean_tris, gs_ocean_tri_count * sizeof gs_ocean_tris[0], h);
		h = crc(gs_ocean_states, gs_ocean_state_count * sizeof gs_ocean_states[0], h);
		if (f)
		{
			fwrite(&gs_ocean_tri_count, 4, 1, f);
			fwrite(gs_ocean_tris, sizeof gs_ocean_tris[0], gs_ocean_tri_count, f);
			fwrite(gs_ocean_states, sizeof gs_ocean_states[0], gs_ocean_state_count, f);
			fwrite(&out, 1, (size_t)((uint8_t*)&out.verts_buf - (uint8_t*)&out), f);
#if defined(JAK_OCEAN_TEX_GPU) && JAK_OCEAN_TEX_GPU
			gs_otex_gpu g;
			if (gs_ocean_tex_gpu(0, &g)) fwrite(g.tris, sizeof g.tris[0], g.count, f);
#endif
		}
	}
	printf("%d frames, hash %08lx\n", frames, (unsigned long)h);
	if (f) fclose(f);
	return 0;
}
