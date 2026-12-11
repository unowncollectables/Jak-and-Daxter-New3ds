/* gs_raster.h -- draw a gs_frame into an RGB image (Build 79). */
#ifndef GS_RASTER_H
#define GS_RASTER_H
#include <stdint.h>
#include "gs_ps2.h"

#define GS_RASTER_W 400   /* 3DS top screen */
#define GS_RASTER_H 240
#define GS_VIEW_X   40    /* 4:3 window for the PS2 picture */
#define GS_VIEW_W   320
#define GS_VIEW_H   240

/* rgb: GS_RASTER_W * GS_RASTER_H * 3 bytes, row-major, R G B. */
void gs_raster_frame(const gs_frame* f, uint8_t* rgb, uint32_t clear_rgb);
/* Forget decoded textures (call after VRAM changes). */
void gs_raster_invalidate_textures(void);

#endif
