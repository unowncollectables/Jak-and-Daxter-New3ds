/* gs_raster.h -- draw a gs_frame into an RGB image (Build 79). */
#ifndef GS_RASTER_API_H
#define GS_RASTER_API_H
#include <stdint.h>
#include "gs_ps2.h"

#define GS_RASTER_W 400   /* 3DS top screen */
#define GS_RASTER_H 240
#define GS_VIEW_X   40    /* 4:3 window for the PS2 picture */
#define GS_VIEW_W   320
#define GS_VIEW_H   240

/* rgb: GS_RASTER_W * GS_RASTER_H * 3 bytes, row-major, R G B. */
void gs_raster_frame(const gs_frame* f, uint8_t* rgb, uint32_t clear_rgb);
/* Lower half of the original 4:3 field, 400x128 row-major RGBA. */
#define GS_TITLE_TEXT_Y 112
#define GS_TITLE_TEXT_H 128
int gs_title_font_draw(const gs_draw *d);
void gs_raster_title_overlay(const gs_frame *f,uint8_t *rgba);
/* Forget decoded textures (call after VRAM changes). */
void gs_raster_invalidate_textures(void);

#endif
