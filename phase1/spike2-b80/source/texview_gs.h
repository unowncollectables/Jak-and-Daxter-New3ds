/* texview_gs.h -- PS2 GS local-memory addressing (Build 79).
 *
 * The GS stores textures swizzled: memory is cut into 8 KiB pages,
 * pages into 32 blocks of 256 bytes, blocks into 4 columns. The
 * layout depends on the pixel format. These functions turn a texel
 * (x, y) of a buffer `width` texels wide (a multiple of the page
 * width) into a byte address (a nibble address for PSMT4), from
 * the block/column arrangement documented in the GS User's Manual
 * (section 8, "Details of GS Local Memory"). Written for gk-lite;
 * checked texel-for-texel against OpenGOAL's texture_conversion.h by
 * tools/rung3/texview_gs_check.c.
 */
#ifndef TEXVIEW_GS_H
#define TEXVIEW_GS_H
#include <stdint.h>

/* block numbers within a page, [row][col] */
static const uint8_t gs_blk32[4][8] = {
	{ 0, 1, 4, 5, 16, 17, 20, 21}, { 2, 3, 6, 7, 18, 19, 22, 23},
	{ 8, 9, 12, 13, 24, 25, 28, 29}, {10, 11, 14, 15, 26, 27, 30, 31}};
static const uint8_t gs_blk16[8][4] = {
	{ 0, 2, 8, 10}, { 1, 3, 9, 11}, { 4, 6, 12, 14}, { 5, 7, 13, 15},
	{16, 18, 24, 26}, {17, 19, 25, 27}, {20, 22, 28, 30}, {21, 23, 29, 31}};

/* PSMCT32: page 64x32, block 8x8, word index inside a block */
static inline uint32_t gs_col32(uint32_t x, uint32_t y)
{
	/* a column is 8x2; inside it texels pair up as 2x2 quads:
	 * x bit0 -> +1, y bit0 -> +2, x bit1 -> +4, x bit2 -> +8,
	 * y bits1..2 select the column (16 words each) */
	return (x & 1u) | ((y & 1u) << 1) | ((x & 2u) << 1) | ((x & 4u) << 1) | ((y & 6u) << 3);
}
static inline uint32_t gs_addr32(uint32_t x, uint32_t y, uint32_t width)
{
	uint32_t page = (x / 64u) + (y / 32u) * (width / 64u);
	uint32_t blk = gs_blk32[(y % 32u) / 8u][(x % 64u) / 8u];
	return (page * 2048u + blk * 64u + gs_col32(x % 8u, y % 8u)) * 4u;
}

/* PSMCT16: page 64x64, block 16x8, halfword index inside a block */
static inline uint32_t gs_col16(uint32_t x, uint32_t y)
{
	/* same 2x2 quads as 32-bit, two of them interleaved per word
	 * pair: x bit3 picks the odd halfword */
	return ((x & 8u) >> 3) | ((x & 1u) << 1) | ((y & 1u) << 2) | ((x & 6u) << 2) | ((y & 6u) << 4);
}
static inline uint32_t gs_addr16(uint32_t x, uint32_t y, uint32_t width)
{
	uint32_t page = (x / 64u) + (y / 64u) * (width / 64u);
	uint32_t blk = gs_blk16[(y % 64u) / 8u][(x % 64u) / 16u];
	return (page * 4096u + blk * 128u + gs_col16(x % 16u, y % 8u)) * 2u;
}

/* PSMT8: page 128x64, block 16x16, 4 columns of 16x4 (64 bytes each).
 * Inside a column: x bits 0..2 walk the words (x0 +1, x1/x2 +4/+8
 * words, row bit0 +2 words), x bit3 picks byte pair (+2 bytes), and
 * row bit1 picks the odd byte while swapping the two 4-texel halves
 * (x ^ 4); the swap flips on odd columns. */
static inline uint32_t gs_addr8(uint32_t x, uint32_t y, uint32_t width)
{
	uint32_t page = (x / 128u) + (y / 64u) * (width / 128u);
	uint32_t blk = gs_blk32[(y % 64u) / 16u][(x % 128u) / 16u];
	uint32_t bx = x % 16u, by = y % 16u;
	uint32_t col = by / 4u, cy = by % 4u;
	uint32_t xs = bx ^ ((((cy >> 1) ^ col) & 1u) << 2);
	uint32_t in = ((xs & 1u) << 2) | ((cy & 1u) << 3) | ((xs & 6u) << 3) |
	              (((bx >> 3) & 1u) << 1) | ((cy >> 1) & 1u);
	return page * 8192u + blk * 256u + col * 64u + in;
}

/* PSMT4: page 128x128, block 32x16, 4 columns of 32x4 (128 nibbles
 * each); the same pattern one level finer. Returns a nibble address. */
static inline uint32_t gs_addr4(uint32_t x, uint32_t y, uint32_t width)
{
	uint32_t page = (x / 128u) + (y / 128u) * (width / 128u);
	uint32_t blk = gs_blk16[(y % 128u) / 16u][(x % 128u) / 32u];
	uint32_t bx = x % 32u, by = y % 16u;
	uint32_t col = by / 4u, cy = by % 4u;
	uint32_t xs = bx ^ ((((cy >> 1) ^ col) & 1u) << 2);
	uint32_t in = ((xs & 1u) << 3) | ((cy & 1u) << 4) | ((xs & 6u) << 4) |
	              (((bx >> 3) & 3u) << 1) | ((cy >> 1) & 1u);
	return (page * 8192u + blk * 256u) * 2u + col * 128u + in;
}
#endif
