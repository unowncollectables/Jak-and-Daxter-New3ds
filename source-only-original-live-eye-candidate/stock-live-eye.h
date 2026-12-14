#ifndef GK_STOCK_LIVE_EYE_H
#define GK_STOCK_LIVE_EYE_H
#include <stdbool.h>
#include <stdint.h>

enum { GK_EYE_RGBA_BYTES = 32 * 32 * 4 };
typedef struct {
  float x, y, lid, iris_scale, pupil_scale, lid_scale;
} GkStockEye;
typedef struct {
  GkStockEye eye[2];
  float blink;
  unsigned slot;
} GkStockEyePair;
typedef struct { const uint8_t *rgba; unsigned w, h; } GkStockEyeMap;
typedef uint32_t (*GkEyeRead)(void *, uint32_t);

/* Inspect the managed eye array without changing an actor or the array. */
bool gk_stock_eye_read(GkEyeRead read, void *ctx, uint32_t eye_array,
                       uint32_t player, GkStockEyePair *out);
/* GS eye layers converted to the port's 32x32 ABGR tiled upload. */
bool gk_stock_eye_compose(const GkStockEyeMap *iris, const GkStockEyeMap *pupil,
                           const GkStockEyeMap *lid, const GkStockEye *state,
                           float blink, float lid_scale, uint8_t output[GK_EYE_RGBA_BYTES]);

#endif
