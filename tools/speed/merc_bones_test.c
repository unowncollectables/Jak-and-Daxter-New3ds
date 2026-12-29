/* merc_bones.h with and without JAK_BONES_KEEP on the same made-up draws:
 * after every batch the constants its bones use must be the same, bit for
 * bit. Built twice by check.sh; each prints a sum of what the GPU would
 * have had for every batch, and how many rows were written. */
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint8_t u8; typedef uint32_t u32;
typedef union { struct { float w, z, y, x; }; float c[4]; } C3D_FVec;
typedef enum { GPU_VERTEX_SHADER } GPU_SHADER_TYPE;
enum { BONES = 14 };
typedef struct { uint32_t first_index, num_indices; uint8_t num_bones, pad[3]; uint8_t bone[BONES]; } Bg3MercBatch;
static u8 gk_ee_base[1 << 16];
static C3D_FVec unif[96];
static uint64_t rows;
static C3D_FVec *C3D_FVUnifWritePtr(GPU_SHADER_TYPE t, int id, int n) { (void)t; rows += (uint64_t)n; if (id < 0 || id + n > 96) exit(2); return unif + id; }
static bool source_vs_span(u32 a, u32 n) { return a + n <= sizeof gk_ee_base; }
#include "merc_bones.h"
int main(void)
{
	static MercBonesHeld held;
	uint32_t sum = 2166136261u, missing = 0;
	srand(7);
	for (int frame = 0; frame < 300; ++frame) {
		for (u32 i = 0; i < sizeof gk_ee_base / 4u; ++i) {
			const float f = rand() % 50 ? (float)(rand() % 20001 - 10000) / 100.f : rand() % 2 ? INFINITY : NAN;
			memcpy(gk_ee_base + 4u * i, &f, 4);
		}
		held.count = 0;
		for (int i = 0; i < 96; ++i) for (int k = 0; k < 4; ++k) unif[i].c[k] = (float)(rand() % 100); /* the ground's */
		for (int model = 0; model < 6; ++model) {
			u32 slot[128] = {0};
			for (int i = 0; i < 60; ++i) slot[i] = rand() % 100 ? 16u + 112u * (u32)(rand() % 580) : 0u;
			for (int n = 0; n < 30; ++n) {
				Bg3MercBatch b = {0};
				static Bg3MercBatch last;
				b = last;
				b.num_bones = (u8)(1 + rand() % BONES);
				for (int k = 0; k < BONES; ++k) if (!(rand() % 3)) b.bone[k] = (u8)(rand() % 60);
				last = b;
				if (!merc_bones_write(&b, slot, 8, &held)) { missing++; continue; }
				const u32 *w = (const u32 *)(const void *)(unif + 8);
				for (u32 k = 0; k < 24u * b.num_bones; ++k) sum = (sum ^ w[k]) * 16777619u;
			}
		}
	}
	printf("bones: sum=%08x missing=%u\n", sum, missing);
	fprintf(stderr, "rows written: %llu\n", (unsigned long long)rows);
	return missing == 0;
}
