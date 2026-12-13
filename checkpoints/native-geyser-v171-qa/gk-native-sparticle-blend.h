#ifndef GK_NATIVE_SPARTICLE_BLEND_H
#define GK_NATIVE_SPARTICLE_BLEND_H
#include <stdbool.h>
#include <stdint.h>

typedef struct { uint8_t rgb[3],alpha; } GkSpGsPixel;
typedef struct {
    uint8_t a,b,c,d,fixed_alpha;
} GkSpGsBlend;
bool gk_sp_gs_blend_decode(uint64_t alpha_register,GkSpGsBlend *blend);
/* Scalar reference for differential QA against the handheld render path.
 * RGB operands already include texture shading; alpha is raw PS2 0..255.
 * This does not reorder particles, alter raw art, or discard negative masks. */
void gk_sp_gs_blend_pixel(GkSpGsPixel *result,GkSpGsPixel source,GkSpGsPixel destination,
                           GkSpGsBlend blend,bool color_clamp);
#endif
