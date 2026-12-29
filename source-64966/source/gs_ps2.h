/* gs_ps2.h -- the game's own draw commands, interpreted (Build 79).
 *
 * Each frame the game hands its finished DMA chain to
 * __send-gfx-dma-chain (drawable.gc, display-frame-finish). On a PS2 that
 * chain goes to the VIF1/GIF and the GS draws it. Here gs_frame_submit()
 * walks the chain itself (DMA tags), runs the VIF commands that carry GIF
 * data (DIRECT/DIRECTHL), and runs the GIF packets against a model of the
 * GS register file. Every primitive the GS would have drawn comes out as
 * screen-space vertices in a frame list, grouped into draws that share
 * the GS state that matters for them (texture, alpha blend, z test).
 *
 * VU1 programs (MSCAL and UNPACK data: the 3D renderers) are counted and
 * skipped: they need their own ports, the way OpenGOAL replaced them.
 * Everything the EE builds straight into GIF packets -- text, menus, HUD,
 * sprites, fades, screen filters -- comes through.
 *
 * Textures: the GS model keeps a 4 MiB local memory. The PC-port texture
 * path (__pc-texture-upload-now) and GIF IMAGE transfers both write it in
 * the GS's own swizzled layout (texview_gs.h); draws decode from it.
 *
 * No 3DS dependencies: the host gate runs it under qemu.
 */
#ifndef GS_PS2_H
#define GS_PS2_H
#include <stdint.h>

#define GS_VRAM_BYTES (4u * 1024u * 1024u)
#define GS_MAX_VERTS  12288
#define GS_MAX_DRAWS  1024

typedef struct {
	float x, y, z;     /* screen pixels (PS2 frame, offset removed), z 0..1 */
	float s, t;        /* texture coords, normalized 0..1 */
	uint8_t r, g, b, a;/* a: PS2 scale, 0x80 = opaque */
} gs_vert;

typedef struct {
	uint32_t first, count; /* vertices, a triangle list */
	uint64_t tex0;         /* 0 = untextured */
	uint64_t alpha;        /* ALPHA_1 when blending, else 0 */
	uint8_t  abe, tme, zte, fst;
	uint16_t clamp;        /* CLAMP_1 wms/wmt */
#if defined(JAK_DIRECT) && JAK_DIRECT
	uint8_t  bucket;       /* the chain bucket it was drawn from */
	uint8_t  linear;       /* TEX1_1 MMAG */
#endif
} gs_draw;

typedef struct {
	/* census */
	uint32_t dma_tags, dma_qw, dma_bad;
	uint32_t vif_direct_qw, vif_mscal, vif_unpack, vif_mpg, vif_other;
	uint32_t gif_tags, gif_packed, gif_reglist, gif_image;
	uint32_t prims, prim_kind[8]; /* point line lstrip tri tstrip tfan sprite - */
	uint32_t verts, draws, tex_uploads, dropped;
	uint32_t frame_w, frame_h;    /* from FRAME_1/SCISSOR, best guess */
	/* output */
	gs_vert verts_buf[GS_MAX_VERTS];
	gs_draw draws_buf[GS_MAX_DRAWS];
} gs_frame;

#if defined(JAK_MERC) && JAK_MERC
/* The game's merc draw requests (pc-merc-draw-request) seen in the last
 * submitted chain: EE address of each payload, its quadword count, and the
 * bucket it is in (255 when the chain's bucket tags are not known). */
#define GS_MAX_MERC_REQ 256
typedef struct { uint32_t data, qwc, bucket; } gs_merc_req;
extern gs_merc_req gs_merc_reqs[GS_MAX_MERC_REQ];
extern uint32_t gs_merc_req_count, gs_merc_req_dropped;
extern uint32_t gs_last_chain, gs_chain_sends, gs_pcport_other;
#endif

#if defined(JAK_GENERIC) && JAK_GENERIC
/* The generic renderer's DMA (the generic buckets: mercneric's output),
 * kept fragment by fragment as the generic VU1 program would get it:
 * each fragment's 7-quadword header (projection matrix, GIF tag, extra
 * GS settings), its adgifs (five A+D quadwords each, whose address words
 * carry the vertex range) and its vertices: camera-space positions
 * (V3_32), colours (V4_8) and texture coordinates (V2_16, bit 0 of s is
 * ADC). One gs_gen_bucket per generic bucket seen holds its constants. */
#define GS_GEN_MAX_FRAGS 512
#define GS_GEN_MAX_ADGIFS 2048
#define GS_GEN_MAX_VERTS 16384
#define GS_GEN_MAX_BUCKETS 16
typedef struct { float xyz[3]; uint8_t rgba[4]; int16_t s, t; } gs_gen_vtx;
typedef struct { uint32_t q[5][4]; } gs_gen_adgif;
typedef struct {
	uint32_t header[7][4];
	uint32_t vtx_first, adgif_first;
	uint16_t vtx_count, adgif_count;
	uint8_t bucket, gbucket;  /* bucket id; index into gs_gen_buckets */
	uint16_t tex_after;       /* texture uploads before it in the chain */
} gs_gen_frag;
typedef struct {
	float pfog0, fog_min, fog_max, hvdf[4];
	uint8_t bucket, zmsk, valid;
} gs_gen_bucket;
extern gs_gen_frag gs_gen_frags[GS_GEN_MAX_FRAGS];
extern gs_gen_adgif gs_gen_adgifs[GS_GEN_MAX_ADGIFS];
extern gs_gen_vtx gs_gen_verts[GS_GEN_MAX_VERTS];
extern gs_gen_bucket gs_gen_buckets[GS_GEN_MAX_BUCKETS];
extern uint32_t gs_gen_frag_count, gs_gen_adgif_count, gs_gen_vert_count, gs_gen_bucket_count;
extern uint32_t gs_gen_dropped, gs_gen_bad, gs_gen_incomplete;
#endif
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
/* The texture uploads of the last submitted chain, in chain order: the
 * texture-page, the mode (gs_texture_page_upload's) and the VRAM bytes. */
typedef struct { uint32_t page, lo, hi; int32_t mode; } gs_tex_up_rec;
uint32_t gs_frame_tex_uploads(gs_tex_up_rec* out, uint32_t max);
#endif

#if (defined(JAK_SPRITE) && JAK_SPRITE) || (defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD)
#define GS_PAGE_STAMPS 1
/* Highest upload number that wrote any 8 KiB VRAM page in the range. */
uint32_t gs_vram_range_stamp(uint32_t byte_addr, uint32_t bytes);
#if defined(JAK_LAZY_UPLOAD) && JAK_LAZY_UPLOAD
/* (With JAK_LAZY_UPLOAD the range stamp is a hash: compare it for equality
 * only.) A stamp for the texels TEX0 reads; the 8 KiB pages copied into
 * the VRAM model so far, and those whose data was gone by then. */
uint32_t gs_tex0_stamp(uint64_t tex0);
extern uint32_t gs_tex_pages_filled, gs_tex_pages_lost;
#endif
#else
#define GS_PAGE_STAMPS 0
#endif

#if defined(JAK_SPRITE) && JAK_SPRITE
/* The game's sprite chunks (sprite.gc sprite-add-2d/3d/shadow-chunk), as
 * VU1 saw them when each MSCAL started program 3 (2d group 0), 109 (2d
 * group 1, HUD) or 211 (3d and fake shadows). Each sprite keeps its three
 * vector quadwords and five adgif quadwords exactly as uploaded. A chunk
 * points at a snapshot of VU1 900..1023 (matrix, hvdf table, frame data)
 * as it stood at that MSCAL. */
#define GS_MAX_SPRITES 2048
#define GS_MAX_SPRITE_CHUNKS 128
#define GS_MAX_SPRITE_CTX 8
#define GS_SPRITE_CTX_BASE 900u
#define GS_SPRITE_CTX_QW 124u
typedef struct { uint32_t vec[3][4]; uint32_t adgif[5][4]; } gs_sprite_rec;
typedef struct { uint16_t program, ctx; uint32_t first, count; } gs_sprite_chunk;
typedef struct { uint32_t qw[GS_SPRITE_CTX_QW][4]; } gs_sprite_ctx;
extern gs_sprite_rec gs_sprites[GS_MAX_SPRITES];
extern gs_sprite_chunk gs_sprite_chunks[GS_MAX_SPRITE_CHUNKS];
extern gs_sprite_ctx gs_sprite_ctxs[GS_MAX_SPRITE_CTX];
extern uint32_t gs_sprite_count, gs_sprite_chunk_count, gs_sprite_ctx_count;
extern uint32_t gs_sprite_dropped, gs_sprite_bad_header, gs_sprite_masked_unpacks;
#if defined(JAK_SPRITE_DISTORT) && JAK_SPRITE_DISTORT
/* The distortion (heat haze) sprites as the sprite bucket hands them to
 * their VU1 program (MSCALF at 0): 3 quadwords each from VU1 512 (window
 * x, y, z; s, t, flag; three radii), the count at 511, the shape table at
 * 352 (128 offsets, 9 start indices, the GIF tag, the colour). */
#define GS_MAX_DISTORT 256u
typedef struct { float xyz[3]; float st[2]; uint32_t flag; float r[3]; } gs_distort_rec;
extern gs_distort_rec gs_distorts[GS_MAX_DISTORT];
extern uint32_t gs_distort_count, gs_distort_dropped, gs_distort_bad;
extern float gs_distort_entry[128][4];
extern uint32_t gs_distort_ientry[9], gs_distort_color[4];
extern uint64_t gs_distort_alpha; /* the GS ALPHA_1 its setup set */
#endif
/* The GS XYOFFSET in pixels: window position of the frame's top left. */
void gs_screen_offset(float* x, float* y);
#endif

#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
/* The draw hook's texture uploads in the last chain: packets seen, pages
 * copied, kept (still resident), covered (overwritten later in the same
 * chain), dropped (over the limit) and bad. */
extern uint32_t gs_tex_uploads_seen, gs_tex_uploads_copied, gs_tex_uploads_kept, gs_tex_uploads_covered,
    gs_tex_uploads_dropped, gs_tex_uploads_bad;
#endif
#if defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY
/* The display framebuffer's FRAME_1 FBP; prims drawn to any other frame
 * (render to texture) are left out of the frame's draw list and counted. */
void gs_set_display_fbp(uint32_t fbp);
extern uint32_t gs_offscreen_prims;
#endif
#if (defined(JAK_SKY) && JAK_SKY) || (defined(JAK_SHADOW) && JAK_SHADOW) || (defined(JAK_OCEAN) && JAK_OCEAN) || \
    (defined(JAK_GENERIC) && JAK_GENERIC) || (defined(JAK_SPRITE_DISTORT) && JAK_SPRITE_DISTORT) || \
    (defined(JAK_DIRECT) && JAK_DIRECT)
#define GS_BUCKET_TAGS 1
/* The EE address of the frame's bucket tags (display-frame bucket-group),
 * so the chain walk knows which bucket each packet belongs to. */
void gs_set_bucket_group(uint32_t addr);
#else
#define GS_BUCKET_TAGS 0
#endif
#if defined(JAK_SHADOW) && JAK_SHADOW
/* The shadow bucket (47): each MSCAL there calls the hook with VU1 data
 * memory (1024 quadwords, as the game's DMA left it) and the program
 * address, so the game's own shadow VU1 program runs on it. gs_shadow_rgba
 * is the last RGBAQ the bucket set (shadow-dma-end's colour, from the
 * mood's shadow colour); gs_shadow_mscals counts the last chain's runs. */
void gs_set_shadow_hook(void (*hook)(void* vu_mem, uint32_t prog));
extern uint32_t gs_shadow_mscals, gs_shadow_rgba;
#endif
#if defined(JAK_SKY) && JAK_SKY
/* The sky (sky-tng.gc).
 *  - Triangles drawn on screen from the sky-draw bucket (3) are kept with
 *    their raw window position, S T Q, colour and GS state (gs_sky_tris),
 *    for the port to draw behind the world.
 *  - Sprites drawn to a framebuffer other than the display from the two
 *    sky-blend buckets (32 and 39) are make-sky-textures blending the
 *    level's sky textures: they are drawn into the VRAM model, as the GS
 *    would, in chain order with the draw hook's texture uploads. */
#define GS_MAX_SKY_TRIS 768
typedef struct { float x, y, s, t, q; uint32_t u, v; uint8_t r, g, b, a; } gs_sky_vert;
typedef struct {
	gs_sky_vert v[3];
	uint64_t tex0, tex1, alpha, clamp;
	uint8_t tme, abe, fst, pad;
} gs_sky_tri;
extern gs_sky_tri gs_sky_tris[GS_MAX_SKY_TRIS];
extern uint32_t gs_sky_tri_count, gs_sky_tri_dropped;
extern uint32_t gs_sky_ops_seen, gs_sky_ops_run, gs_sky_ops_dropped, gs_sky_ops_unsupported, gs_sky_pixels;
/* What the draw tail chose for the sky this frame: 1 the dome
 * (render-sky-tng), 2 a solid fill with rgba (the hook's screen-gradient
 * with the erase colour or the display's clear colour). gs_sky_choice
 * returns 0 when no choice was made for the last chain or the one before. */
void gs_set_sky_choice(uint32_t mode, uint32_t rgba);
uint32_t gs_sky_choice(uint32_t* rgba);
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
/* The ocean (ocean*.gc), in buckets 4 (ocean-mid-and-far) and 63
 * (ocean-near).
 *  - Each MSCAL there calls the hook with the bucket, the VIF1 OFFSET (the
 *    ocean texture program's 0xc0, the mid's 0x76, the near's 0x10), VU1
 *    data memory, the program address and TOPS as the MSCAL found it.
 *  - gs_gif_kick takes the GIF packets the VU1 programs kick.
 *  - Triangles drawn to the ocean's page (between gs_ocean_tex_begin and
 *    gs_ocean_tex_end) are drawn into the VRAM model, in chain order with
 *    the texture uploads; each batch's result is kept as a snapshot.
 *  - Triangles drawn on screen are kept raw (window position, Z, S T Q,
 *    colour, fog) with their GS state, for the port to draw. */
void gs_set_ocean_hook(int (*hook)(int bucket, uint32_t ofst, void* vu_mem, uint32_t prog, uint32_t top));
void gs_gif_kick(const uint32_t (*qw)[4], uint32_t n);
void gs_ocean_tex_begin(void);
void gs_ocean_tex_end(void);
/* reset-display-gs-state's SCISSOR_1, XYOFFSET_1, FRAME_1, TEST_1 and
 * ZBUF_1 for this frame, set again by gs_display_reset after the ocean
 * texture */
void gs_set_display_reset(uint64_t scissor, uint64_t xyoffset, uint64_t frame, uint64_t test, uint64_t zbuf);
void gs_display_reset(void);
/* The ocean page as batch `batch` left it (RGBA8, alpha 0..255), with the
 * TBP it sits at; NULL if that batch did not draw. */
const uint32_t* gs_ocean_snapshot(uint32_t batch, uint32_t* tbp, uint32_t* w, uint32_t* h);
#define GS_MAX_OCEAN_TRIS 8192
#define GS_MAX_OCEAN_STATES 64
typedef struct {
	uint16_t x, y;  /* window position, 12.4 fixed, before XYOFFSET */
	uint32_t z;     /* as the GS takes it (XYZF2: 24 bits << 8) */
	float s, t, q;
	uint8_t r, g, b, a, f, pad[3];
} gs_ocean_vert;
typedef struct {
	uint64_t tex0, tex1, clamp, alpha, test, frame, zbuf;
	uint16_t prim;  /* PRIM's attribute bits as drawn */
	uint8_t bucket;
	int8_t snap;    /* the ocean texture batch drawn last before it, -1 none */
	uint8_t pad[4];
} gs_ocean_state;
typedef struct { gs_ocean_vert v[3]; uint16_t state; uint16_t pad; } gs_ocean_tri;
extern gs_ocean_tri gs_ocean_tris[GS_MAX_OCEAN_TRIS];
extern gs_ocean_state gs_ocean_states[GS_MAX_OCEAN_STATES];
extern uint32_t gs_ocean_tri_count, gs_ocean_state_count, gs_ocean_dropped, gs_ocean_mscals;
extern uint32_t gs_ocean_tex_batches, gs_ocean_tex_tris, gs_ocean_tex_pixels, gs_ocean_tex_unsupported,
    gs_ocean_tex_dropped;
#if defined(JAK_OCEAN_TEX_GPU) && JAK_OCEAN_TEX_GPU
/* JAK_OCEAN_TEX_GPU: an ocean texture batch the port draws on the GPU in
 * place of the VRAM model (native-ocean.inc). Its triangles as the chain
 * gave them (window 12.4 positions before XYOFFSET, S T Q or UV, colour),
 * its one GS state and its source texture decoded when the batch's turn
 * came in the chain (RGBA8, tw x th). The page in the VRAM model is not
 * drawn. */
typedef struct { uint16_t x, y, u, v; float s, t, q; uint8_t r, g, b, a; } gs_otex_vert;
typedef struct { gs_otex_vert v[3]; uint8_t state, gouraud, pad[2]; } gs_otex_tri;
typedef struct {
	const gs_otex_tri* tris;
	uint32_t count;
	uint64_t prim, tex0, tex1, clamp, xyoffset;
	const uint32_t* src;    /* decoded source texture */
	uint32_t src_id;        /* another number whenever src was decoded again */
	uint32_t tw, th;
	uint32_t w, h, tbp;     /* the page as a texture: size and TBP */
	const uint32_t* check;  /* the CPU model's own result for the same batch, while checking; else NULL */
} gs_otex_gpu;
int gs_ocean_tex_gpu(uint32_t batch, gs_otex_gpu* out);
/* The renderer has taken a batch's `check` picture. */
void gs_ocean_tex_checked(void);
extern uint32_t gs_ocean_tex_gpu_batches, gs_ocean_tex_cpu_batches;
#endif
#endif
/* VRAM the GS model draws textures from (lazily allocated). */
uint8_t* gs_vram(void);
extern uint32_t gs_vram_gen;               /* bumps on every VRAM upload */
int gs_vram_page_written(uint32_t byte_addr); /* any upload touched this 8 KiB page */

/* Walk one DMA chain starting at EE offset `chain` and fill `out`.
 * `ee` is the EE block base (gk_ee_base). */
void gs_frame_submit(const uint8_t* ee, uint32_t ee_size, uint32_t chain, gs_frame* out);

/* PC-port texture path: place a texture-page's data in VRAM the way the
 * PS2 upload did (32-bit transfer, 128 wide, at the page's segment dest).
 * `page` is the EE pointer of the texture-page basic. Returns bytes. */
uint32_t gs_texture_page_upload(const uint8_t* ee, uint32_t ee_size, uint32_t page, int mode);

/* Decode a texture from VRAM by its TEX0 register into RGBA8 (alpha
 * already doubled to 0..255). w/h out are the texture size. Returns 0 on
 * an unsupported format. dst must hold (1<<tw)*(1<<th) words. */
int gs_decode_tex0(uint64_t tex0, uint32_t* dst, uint32_t* w, uint32_t* h);

/* The latest frame the game submitted, and how many it has submitted. */
void gs_hero_eye_request(unsigned mask,uint32_t frame_page);
const uint32_t *gs_hero_eye_pixels(unsigned actor,unsigned side,uint32_t *seq);
gs_frame* gs_last_frame(void);
uint32_t gs_frames_submitted(void);

/* GOAL bridges: (__send-gfx-dma-chain bank chain), (__pc-texture-upload-now page mode) */
uint32_t bridge_send_gfx_dma_chain(uint32_t bank, uint32_t chain);
uint32_t bridge_pc_texture_upload_now(uint32_t page, uint32_t mode);
uint32_t bridge_put_draw_env(uint32_t packet);
uint32_t bridge_pc_texture_relocate(uint32_t dst, uint32_t src, uint32_t fmt);
/* (__pc-texture-relocate dst src fmt): the texture at block src now also
 * lives at block dst in format fmt (PSMT4HL/HH fonts). */
void gs_texture_relocate(uint32_t dst, uint32_t src, uint32_t fmt);
void gs_note_texture(uint32_t dest, uint32_t width, uint32_t psm, uint32_t clutpsm,
                     uint32_t clutdest, uint32_t w, uint32_t h);
int gs_tex0_available(uint64_t tex0);
uint32_t gs_tex0_kept(uint64_t tex0); /* uploaded (or relocated from an upload) */
void gs_gif_run(const uint8_t* ee, uint32_t ee_size, uint32_t addr);

#endif
