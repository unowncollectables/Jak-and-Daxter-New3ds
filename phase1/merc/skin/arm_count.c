// arm_count.c -- cross-compile vehicle for instruction counting.
// Wraps Build 9's skinMerc and Build 10's skinopt_frame in
// non-static entry points so the hot loops can be disassembled and
// counted under the device build's exact flags:
//   arm-none-eabi-gcc -O2 -mword-relocations -ffunction-sections
//     -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef uint8_t u8;
typedef uint32_t u32;

typedef struct { float position[3]; float texcoord[2]; float color[3]; } vertex;
typedef struct {
	float pos[3], normal[3], uv[2];
	u8 rgba[4], mats[3], pad;
	float weights[3];
} merc_vert;

#define MERC_MAX_BONES 128
// Non-static + set from a parameter, so the compiler cannot prove
// values and gut the loops (a static NULL merc_src did exactly that).
merc_vert* merc_src = NULL;
vertex* merc_dyn = NULL;
u32 merc_vcount = 0;
int merc_bones = 0;
void arm_count_init(merc_vert* s, vertex* d, u32 vc, int b)
{
	merc_src = s; merc_dyn = d; merc_vcount = vc; merc_bones = b;
}
static const float SAGE_POS[3] = { 32.6f, -0.52f, -19.2f };
static const float SAGE_YAW = 0.0997f;
#define GSPGPU_FlushDataCache(addr, size) ((void)0)

#include "skin_old_extract.h"
#include "skin_opt.h"

void entry_old(void) { skinMerc(); }
void entry_new(const skinopt_layout* L, const float* W, float* out)
{
	skinopt_frame(L, &bones[0][0], merc_bones, W, out);
}
