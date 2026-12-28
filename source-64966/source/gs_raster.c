/* gs_raster.c -- draw a gs_frame into an RGB image (Build 79).
 *
 * A small software rasterizer for what gs_ps2.c pulls out of the game's
 * frame: triangles with Gouraud colour, PS2 texture functions
 * (MODULATE/DECAL/HIGHLIGHT), and the (Cs - Cd) * As + Cd blend the game
 * uses for text and menus. Draw order is the GS order. The image is
 * 400x240 (the 3DS top screen); the 512x224 PS2 field is scaled into a
 * 4:3 window in the middle (320x240 at x = 40).
 *
 * The same code runs in the qemu gate, which checks pixels of the
 * game's own text, and on the 3DS, which copies the image to the top
 * framebuffer. Software is plenty for 2D menus; 3D goes to the GPU.
 */
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include "gs_ps2.h"
#include "gs_raster.h"

typedef struct {
	uint64_t tex0;
	uint32_t w, h, gen, used;
	uint32_t* px;
} tex_ent;
#define TEXC_N 24
static tex_ent texc[TEXC_N];
static uint32_t texc_clock;
static uint32_t* texc_tmp;

void gs_raster_invalidate_textures(void)
{
	for (int i = 0; i < TEXC_N; i++)
		texc[i].tex0 = 0;
}

static uint32_t texc_gen;
static const tex_ent* tex_get(uint64_t tex0)
{
	if (texc_gen != gs_vram_gen)
	{
		gs_raster_invalidate_textures();
		texc_gen = gs_vram_gen;
	}
	/* never uploaded: draw with the vertex colour (no texture yet) */
	if (!gs_tex0_available(tex0))
		return NULL;
	int lru = 0;
	for (int i = 0; i < TEXC_N; i++)
	{
		if (texc[i].tex0 == tex0 && texc[i].px)
		{
			texc[i].used = ++texc_clock;
			return &texc[i];
		}
		if (texc[i].used < texc[lru].used)
			lru = i;
	}
	uint32_t tw = 1u << ((tex0 >> 26) & 0xF), th = 1u << ((tex0 >> 30) & 0xF);
	if (tw > 512 || th > 512)
		return NULL;
	if (!texc_tmp)
		texc_tmp = (uint32_t*)malloc(512u * 512u * 4u);
	uint32_t w, h;
	if (!texc_tmp || !gs_decode_tex0(tex0, texc_tmp, &w, &h))
		return NULL;
	tex_ent* e = &texc[lru];
	free(e->px);
	e->px = (uint32_t*)malloc((size_t)w * h * 4u);
	if (!e->px)
		return NULL;
	memcpy(e->px, texc_tmp, (size_t)w * h * 4u);
	e->tex0 = tex0;
	e->w = w;
	e->h = h;
	e->used = ++texc_clock;
	return e;
}

static inline int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static void render(const gs_frame* f, uint8_t* rgb, uint32_t clear_rgb, int title_overlay)
{
	/* clear */
	if(title_overlay)memset(rgb,0,GS_RASTER_W*GS_TITLE_TEXT_H*4u);
	else for (int i = 0; i < GS_RASTER_W * GS_RASTER_H; i++)
	{
		rgb[i * 3 + 0] = (uint8_t)(clear_rgb >> 16);
		rgb[i * 3 + 1] = (uint8_t)(clear_rgb >> 8);
		rgb[i * 3 + 2] = (uint8_t)clear_rgb;
	}
	if (!f||f->draws>GS_MAX_DRAWS||f->verts>GS_MAX_VERTS)
		return;
	const float sx = (float)GS_VIEW_W / (float)(f->frame_w ? f->frame_w : 512);
	const float sy = (float)GS_VIEW_H / (float)(f->frame_h ? f->frame_h : 224);
	for (uint32_t d = 0; d < f->draws; d++)
	{
		const gs_draw* dr = &f->draws_buf[d];
        if(title_overlay&&!gs_title_font_draw(dr))continue;
        if(dr->first>f->verts||dr->count>f->verts-dr->first)continue;
		const tex_ent* te = dr->tme ? tex_get(dr->tex0) : NULL;
        if(title_overlay&&!te)continue;
		uint32_t tfx = (uint32_t)((dr->tex0 >> 35) & 3u);
		uint32_t tcc = (uint32_t)((dr->tex0 >> 34) & 1u);
		for (uint32_t t = 0; t + 3 <= dr->count; t += 3)
		{
			const gs_vert* v[3] = {&f->verts_buf[dr->first + t], &f->verts_buf[dr->first + t + 1],
			                       &f->verts_buf[dr->first + t + 2]};
			float X[3], Y[3];
			for (int k = 0; k < 3; k++)
			{
				X[k] = GS_VIEW_X + v[k]->x * sx;
				Y[k] = v[k]->y * sy - (title_overlay?GS_TITLE_TEXT_Y:0);
			}
            if(title_overlay){
                bool safe=true;
                for(unsigned k=0;k<3;++k)
                    if(!(fabsf(X[k])<8192.f&&fabsf(Y[k])<8192.f))safe=false;
                if(!safe)continue;
            }
			float area = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0]);
			if (area == 0.0f)
				continue;
			int x0 = clampi((int)(X[0] < X[1] ? (X[0] < X[2] ? X[0] : X[2]) : (X[1] < X[2] ? X[1] : X[2])), 0, GS_RASTER_W - 1);
			int x1 = clampi((int)(X[0] > X[1] ? (X[0] > X[2] ? X[0] : X[2]) : (X[1] > X[2] ? X[1] : X[2])) + 1, 0, GS_RASTER_W - 1);
			int y0 = clampi((int)(Y[0] < Y[1] ? (Y[0] < Y[2] ? Y[0] : Y[2]) : (Y[1] < Y[2] ? Y[1] : Y[2])), 0, (title_overlay?GS_TITLE_TEXT_H:GS_RASTER_H) - 1);
			int y1 = clampi((int)(Y[0] > Y[1] ? (Y[0] > Y[2] ? Y[0] : Y[2]) : (Y[1] > Y[2] ? Y[1] : Y[2])) + 1, 0, (title_overlay?GS_TITLE_TEXT_H:GS_RASTER_H) - 1);
			float inv = 1.0f / area;
			for (int py = y0; py <= y1; py++)
				for (int px = x0; px <= x1; px++)
				{
					float cx = (float)px + 0.5f, cy = (float)py + 0.5f;
					float w0 = ((X[1] - cx) * (Y[2] - cy) - (X[2] - cx) * (Y[1] - cy)) * inv;
					float w1 = ((X[2] - cx) * (Y[0] - cy) - (X[0] - cx) * (Y[2] - cy)) * inv;
					float w2 = 1.0f - w0 - w1;
					if (w0 < 0.0f || w1 < 0.0f || w2 < 0.0f)
						continue;
					float r = w0 * v[0]->r + w1 * v[1]->r + w2 * v[2]->r;
					float g = w0 * v[0]->g + w1 * v[1]->g + w2 * v[2]->g;
					float b = w0 * v[0]->b + w1 * v[1]->b + w2 * v[2]->b;
					float a = w0 * v[0]->a + w1 * v[1]->a + w2 * v[2]->a; /* 0x80 = 1.0 */
					if (te)
					{
						float s = w0 * v[0]->s + w1 * v[1]->s + w2 * v[2]->s;
						float tt = w0 * v[0]->t + w1 * v[1]->t + w2 * v[2]->t;
						int tx = (int)(s * (float)te->w), ty = (int)(tt * (float)te->h);
						if (dr->clamp & 1u) tx = clampi(tx, 0, (int)te->w - 1); else tx &= (int)te->w - 1;
						if (dr->clamp & 4u) ty = clampi(ty, 0, (int)te->h - 1); else ty &= (int)te->h - 1;
						uint32_t c = te->px[(uint32_t)ty * te->w + (uint32_t)tx];
						float tr = (float)(c & 0xFF), tg = (float)((c >> 8) & 0xFF), tb = (float)((c >> 16) & 0xFF);
						float ta = (float)(c >> 24) * 0.5f; /* back to PS2 scale */
						if (tfx == 1) /* DECAL */
						{
							r = tr; g = tg; b = tb;
							if (tcc) a = ta;
						}
						else /* MODULATE (HIGHLIGHT treated alike) */
						{
							r = tr * r / 128.0f; g = tg * g / 128.0f; b = tb * b / 128.0f;
							a = tcc ? ta * a / 128.0f : a;
						}
					}
					float af = dr->abe ? (a >= 128.0f ? 1.0f : a / 128.0f) : 1.0f;
					if (af <= 0.0f)
						continue;
					uint8_t* o = &rgb[((uint32_t)py * GS_RASTER_W + (uint32_t)px) * (title_overlay?4u:3u)];
					float R = r > 255.0f ? 255.0f : r, G = g > 255.0f ? 255.0f : g, B = b > 255.0f ? 255.0f : b;
                    if(title_overlay){
                        const float back=o[3]*(1.0f-af)/255.0f, sum=af+back;
                        o[0]=(uint8_t)((R*af+o[0]*back)/sum);
                        o[1]=(uint8_t)((G*af+o[1]*back)/sum);
                        o[2]=(uint8_t)((B*af+o[2]*back)/sum);
                        o[3]=(uint8_t)(sum*255.f+.5f);
                        continue;
                    }
					o[0] = (uint8_t)(R * af + o[0] * (1.0f - af));
					o[1] = (uint8_t)(G * af + o[1] * (1.0f - af));
					o[2] = (uint8_t)(B * af + o[2] * (1.0f - af));
				}
		}
	}
}


/* The original title font is relocated to the high 4-bit GS formats.
   Never substitute the old untextured bars for missing glyph art. */
int gs_title_font_draw(const gs_draw *d)
{
    const unsigned psm=(unsigned)((d->tex0>>20)&63u);
    return d->tme&&d->abe&&(psm==0x24u||psm==0x2cu)&&
           d->count&&gs_tex0_available(d->tex0);
}

void gs_raster_frame(const gs_frame* f, uint8_t* rgb, uint32_t clear_rgb)
{
    render(f,rgb,clear_rgb,0);
}

void gs_raster_title_overlay(const gs_frame* f,uint8_t* rgba)
{
    render(f,rgba,0,1);
}
