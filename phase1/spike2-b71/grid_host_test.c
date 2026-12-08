// Host test: the B32 incremental walk grid, verbatim section from
// spike2-b32/source/main.c, against stub types. Verifies the
// per-cell triangle SET always equals a brute-force reference
// build over the currently-"resident" chunks, across randomised
// add/remove sequences (the claim item 2 ships on).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>
static bool wg_live = false;
static void walkGridRemoveChunk(int c);
typedef uint8_t u8; typedef uint32_t u32; typedef int32_t s32;
typedef uint64_t u64;
static u64 tick_now = 0;
static u64 svcGetSystemTick(void) { return tick_now += 268123; }
#define TICKS_PER_MS 268123.480
typedef struct { float position[3]; float texcoord[2]; float color[3]; } vertex;
typedef struct {
	vertex* verts; uint16_t* indices;
	u32 vcount, icount;
	int resident;
} j3d_chunk;
#define MAX_CHUNKS 8
static j3d_chunk chunks[MAX_CHUNKS];
static int num_chunks = 0;
typedef struct { float bmin[3], bmax[3], cen[3]; } vs_slot_stub;
static vs_slot_stub* vs_slots = NULL;
// ---- ground grid: a uniform 4 m XZ grid of triangle refs over the
// resident chunks, built at walk entry from the chunks' index
// buffers read as flat triangle streams (the triangle SET is the
// same with or without the cell partition's reordering, so one code
// path serves both). Mirrors phase1/walk/ground_walk_test.py.
//
// Build 32 (item 2): INCREMENTAL. B31 rebuilt the whole grid over
// the full resident set (~458k tris) on every install landing --
// 49 rebuilds, 777-1,739 ms each, 65.2 s of the walk, ~+6.0
// ms/frame, which spent LOD's entire frame win. The grid is now
// per-cell linked lists over a growable ref pool: installing a
// chunk links ONLY that chunk's triangles in (vsServiceFrame),
// freeing a chunk unlinks exactly its own (chunkFreePayload),
// and the extent is fixed once at build from ALL chunks' AABBs
// (the vs_slots carry them even for non-resident chunks), so a
// late install can never outgrow the grid. walkSupport's rules
// are untouched -- same triangle set per cell, same best-surface
// pick (order-independent: it takes the max valid y) -- so the
// host gate's byte-identical walk proofs stand.
#define WG_CELL 4.0f
static int* wg_head = NULL;            // per cell: pool idx or -1
static u32* wg_refs = NULL;            // pool: (chunk<<25)|tri
static int* wg_next = NULL;            // pool: cell/free list link
static u32 wg_pool_cap = 0, wg_pool_n = 0;
static int wg_free_head = -1;
static int wg_gx0 = 0, wg_gz0 = 0, wg_nx = 0, wg_nz = 0;
static u32 wg_tris = 0, wg_ref_count = 0;
static u64 wg_adds = 0, wg_removes = 0;
static double wg_op_ms_sum = 0.0, wg_op_ms_max = 0.0;

static int wgPoolAlloc(void)
{
	if (wg_free_head >= 0)
	{
		int e = wg_free_head;
		wg_free_head = wg_next[e];
		return e;
	}
	if (wg_pool_n >= wg_pool_cap)
	{
		u32 ncap = wg_pool_cap ? wg_pool_cap * 2 : 65536;
		u32* nr = (u32*)realloc(wg_refs, (size_t)ncap * sizeof(u32));
		int* nn = (int*)realloc(wg_next, (size_t)ncap * sizeof(int));
		if (!nr || !nn)
		{
			if (nr) wg_refs = nr;
			if (nn) wg_next = nn;
			return -1;
		}
		wg_refs = nr;
		wg_next = nn;
		wg_pool_cap = ncap;
	}
	return (int)wg_pool_n++;
}

// Clamped grid-cell range covered by one triangle (B31's rule).
static void wgTriCells(const float* a, const float* b, const float* d,
	int* gx0, int* gx1, int* gz0, int* gz1)
{
	float lo_x = fminf(a[0], fminf(b[0], d[0]));
	float hi_x = fmaxf(a[0], fmaxf(b[0], d[0]));
	float lo_z = fminf(a[2], fminf(b[2], d[2]));
	float hi_z = fmaxf(a[2], fmaxf(b[2], d[2]));
	*gx0 = (int)floorf(lo_x / WG_CELL) - wg_gx0;
	*gx1 = (int)floorf(hi_x / WG_CELL) - wg_gx0;
	*gz0 = (int)floorf(lo_z / WG_CELL) - wg_gz0;
	*gz1 = (int)floorf(hi_z / WG_CELL) - wg_gz0;
	if (*gx0 < 0) *gx0 = 0;
	if (*gz0 < 0) *gz0 = 0;
	if (*gx1 >= wg_nx) *gx1 = wg_nx - 1;
	if (*gz1 >= wg_nz) *gz1 = wg_nz - 1;
}

static void wgOpNote(u64 t0)
{
	double ms = (svcGetSystemTick() - t0) / TICKS_PER_MS;
	wg_op_ms_sum += ms;
	if (ms > wg_op_ms_max)
		wg_op_ms_max = ms;
}

// Link one resident chunk's triangles into the grid.
static bool walkGridAddChunk(int c)
{
	if (!wg_live)
		return false;
	j3d_chunk* ch = &chunks[c];
	if (!ch->resident || !ch->verts || !ch->indices)
		return false;
	u64 t0 = svcGetSystemTick();
	for (u32 i = 0; i + 2 < ch->icount; i += 3)
	{
		const float* a = ch->verts[ch->indices[i]].position;
		const float* b = ch->verts[ch->indices[i + 1]].position;
		const float* d = ch->verts[ch->indices[i + 2]].position;
		int gx0, gx1, gz0, gz1;
		wgTriCells(a, b, d, &gx0, &gx1, &gz0, &gz1);
		for (int gz = gz0; gz <= gz1; gz++)
			for (int gx = gx0; gx <= gx1; gx++)
			{
				size_t cell = (size_t)gz * (size_t)wg_nx + (size_t)gx;
				int e = wgPoolAlloc();
				if (e < 0)
				{
					walkGridRemoveChunk(c); // roll back the
					                        // partial chunk
					wgOpNote(t0);
					return false;
				}
				wg_refs[e] = ((u32)c << 25) | (i / 3);
				wg_next[e] = wg_head[cell];
				wg_head[cell] = e;
				wg_ref_count++;
			}
		wg_tris++;
	}
	wg_adds++;
	wgOpNote(t0);
	return true;
}

// Unlink one chunk's triangles (called from chunkFreePayload
// while the chunk's verts/indices are still valid). The first
// tri touching a cell unlinks ALL of the chunk's entries in
// that cell; later tris find none -- total work is bounded by
// the chunk's own footprint, not the resident set's.
static void walkGridRemoveChunk(int c)
{
	if (!wg_live)
		return;
	j3d_chunk* ch = &chunks[c];
	if (!ch->verts || !ch->indices)
		return;
	u64 t0 = svcGetSystemTick();
	for (u32 i = 0; i + 2 < ch->icount; i += 3)
	{
		const float* a = ch->verts[ch->indices[i]].position;
		const float* b = ch->verts[ch->indices[i + 1]].position;
		const float* d = ch->verts[ch->indices[i + 2]].position;
		int gx0, gx1, gz0, gz1;
		wgTriCells(a, b, d, &gx0, &gx1, &gz0, &gz1);
		for (int gz = gz0; gz <= gz1; gz++)
			for (int gx = gx0; gx <= gx1; gx++)
			{
				size_t cell = (size_t)gz * (size_t)wg_nx + (size_t)gx;
				int* link = &wg_head[cell];
				while (*link >= 0)
				{
					if ((wg_refs[*link] >> 25) == (u32)c)
					{
						int dead = *link;
						*link = wg_next[dead];
						wg_next[dead] = wg_free_head;
						wg_free_head = dead;
						wg_ref_count--;
					}
					else
						link = &wg_next[*link];
				}
			}
		if (wg_tris)
			wg_tris--;
	}
	wg_removes++;
	wgOpNote(t0);
}

static void walkGridFree(void); // below; build's failure path

static bool walkGridBuild(void)
{
	// Extent over ALL chunks (slot AABBs when the vstream scan
	// ran -- they cover non-resident chunks too; otherwise the
	// resident set, which on the preload path is everything).
	float minx = 1e30f, maxx = -1e30f, minz = 1e30f, maxz = -1e30f;
	if (vs_slots)
	{
		for (int c = 0; c < num_chunks; c++)
		{
			if (vs_slots[c].bmin[0] < minx) minx = vs_slots[c].bmin[0];
			if (vs_slots[c].bmax[0] > maxx) maxx = vs_slots[c].bmax[0];
			if (vs_slots[c].bmin[2] < minz) minz = vs_slots[c].bmin[2];
			if (vs_slots[c].bmax[2] > maxz) maxz = vs_slots[c].bmax[2];
		}
	}
	else
	{
		for (int c = 0; c < num_chunks; c++)
		{
			j3d_chunk* ch = &chunks[c];
			if (!ch->resident || !ch->verts || !ch->indices)
				continue;
			for (u32 v = 0; v < ch->vcount; v++)
			{
				float x = ch->verts[v].position[0], z = ch->verts[v].position[2];
				if (x < minx) minx = x;
				if (x > maxx) maxx = x;
				if (z < minz) minz = z;
				if (z > maxz) maxz = z;
			}
		}
	}
	if (minx > maxx)
		return false;
	wg_gx0 = (int)floorf(minx / WG_CELL); wg_gz0 = (int)floorf(minz / WG_CELL);
	wg_nx = (int)floorf(maxx / WG_CELL) - wg_gx0 + 1;
	wg_nz = (int)floorf(maxz / WG_CELL) - wg_gz0 + 1;
	size_t ncells = (size_t)wg_nx * (size_t)wg_nz;
	wg_head = (int*)malloc(ncells * sizeof(int));
	if (!wg_head)
		return false;
	for (size_t i = 0; i < ncells; i++)
		wg_head[i] = -1;
	wg_tris = 0; wg_ref_count = 0;
	wg_live = true;
	for (int c = 0; c < num_chunks; c++)
		if (chunks[c].resident)
			if (!walkGridAddChunk(c))
			{
				walkGridFree();
				return false;
			}
	return true;
}

static void walkGridFree(void)
{
	free(wg_head); free(wg_refs); free(wg_next);
	wg_head = NULL; wg_refs = NULL; wg_next = NULL;
	wg_pool_cap = 0; wg_pool_n = 0; wg_free_head = -1;
	wg_live = false;
}


// ---- reference: B31-style full build over the resident set ----
static int cmp_u32(const void* a, const void* b) {
	u32 x = *(const u32*)a, y = *(const u32*)b;
	return x < y ? -1 : x > y ? 1 : 0;
}
static int failures = 0;
static void check_sets(const char* tag)
{
	// collect grid sets
	for (int gz = 0; gz < wg_nz; gz++)
		for (int gx = 0; gx < wg_nx; gx++)
		{
			size_t cell = (size_t)gz * wg_nx + gx;
			u32 got[8192]; int ng = 0;
			for (int e = wg_head[cell]; e >= 0; e = wg_next[e])
			{
				if (ng >= 8192) { printf("FAIL %s: cell overflow\n", tag); failures++; return; }
				got[ng++] = wg_refs[e];
			}
			// reference for this cell
			u32 want[8192]; int nw = 0;
			for (int c = 0; c < num_chunks; c++)
			{
				j3d_chunk* ch = &chunks[c];
				if (!ch->resident) continue;
				for (u32 i = 0; i + 2 < ch->icount; i += 3)
				{
					const float* a = ch->verts[ch->indices[i]].position;
					const float* b = ch->verts[ch->indices[i+1]].position;
					const float* d = ch->verts[ch->indices[i+2]].position;
					int gx0, gx1, gz0, gz1;
					wgTriCells(a, b, d, &gx0, &gx1, &gz0, &gz1);
					if (gx >= gx0 && gx <= gx1 && gz >= gz0 && gz <= gz1)
						want[nw++] = ((u32)c << 25) | (i / 3);
				}
			}
			qsort(got, ng, 4, cmp_u32); qsort(want, nw, 4, cmp_u32);
			if (ng != nw || memcmp(got, want, ng * 4) != 0)
			{
				printf("FAIL %s: cell (%d,%d) grid=%d ref=%d\n", tag, gx, gz, ng, nw);
				failures++;
				return;
			}
		}
	// ref_count consistency
	u32 total = 0;
	for (int gz = 0; gz < wg_nz; gz++)
		for (int gx = 0; gx < wg_nx; gx++)
			for (int e = wg_head[(size_t)gz * wg_nx + gx]; e >= 0; e = wg_next[e])
				total++;
	if (total != wg_ref_count)
	{
		printf("FAIL %s: wg_ref_count=%lu walked=%lu\n", tag,
			(unsigned long)wg_ref_count, (unsigned long)total);
		failures++;
	}
}

static float frand(float lo, float hi)
{
	return lo + (hi - lo) * (rand() / (float)RAND_MAX);
}

int main(void)
{
	srand(12345);
	num_chunks = 5;
	vs_slots = (vs_slot_stub*)calloc(num_chunks, sizeof(vs_slot_stub));
	for (int c = 0; c < num_chunks; c++)
	{
		j3d_chunk* ch = &chunks[c];
		ch->vcount = 90;
		ch->icount = 3 * 60;
		ch->verts = (vertex*)malloc(sizeof(vertex) * ch->vcount);
		ch->indices = (uint16_t*)malloc(sizeof(uint16_t) * ch->icount);
		float cx = frand(-40, 40), cz = frand(-40, 40);
		for (u32 v = 0; v < ch->vcount; v++)
		{
			ch->verts[v].position[0] = cx + frand(-14, 14);
			ch->verts[v].position[1] = frand(-2, 6);
			ch->verts[v].position[2] = cz + frand(-14, 14);
		}
		for (u32 i = 0; i < ch->icount; i++)
			ch->indices[i] = rand() % ch->vcount;
		ch->resident = 0;
		// slot AABBs (grid extent source)
		vs_slots[c].bmin[0] = vs_slots[c].bmin[2] = 1e30f;
		vs_slots[c].bmax[0] = vs_slots[c].bmax[2] = -1e30f;
		for (u32 v = 0; v < ch->vcount; v++)
		{
			float x = ch->verts[v].position[0], z = ch->verts[v].position[2];
			if (x < vs_slots[c].bmin[0]) vs_slots[c].bmin[0] = x;
			if (x > vs_slots[c].bmax[0]) vs_slots[c].bmax[0] = x;
			if (z < vs_slots[c].bmin[2]) vs_slots[c].bmin[2] = z;
			if (z > vs_slots[c].bmax[2]) vs_slots[c].bmax[2] = z;
		}
	}
	// entry: chunks 0,1 resident, build
	chunks[0].resident = 1; chunks[1].resident = 1;
	if (!walkGridBuild()) { printf("FAIL: build\n"); return 1; }
	check_sets("entry");
	// randomised install/free sequence (the walk's lived pattern)
	for (int step = 0; step < 300; step++)
	{
		int c = rand() % num_chunks;
		if (chunks[c].resident)
		{
			walkGridRemoveChunk(c);   // chunkFreePayload's hook
			chunks[c].resident = 0;
		}
		else
		{
			chunks[c].resident = 1;
			if (!walkGridAddChunk(c)) { printf("FAIL: add %d\n", c); failures++; }
		}
		char tag[32]; snprintf(tag, sizeof(tag), "step %d", step);
		check_sets(tag);
		if (failures) break;
	}
	printf("grid adds=%llu removes=%llu tris=%lu refs=%lu op_ms_sum=%.2f op_ms_max=%.2f\n",
		(unsigned long long)wg_adds, (unsigned long long)wg_removes,
		(unsigned long)wg_tris, (unsigned long)wg_ref_count,
		wg_op_ms_sum, wg_op_ms_max);
	walkGridFree();
	printf(failures ? "GRID TEST: %d FAILURE(S)\n" : "GRID TEST: ALL SETS EQUAL\n", failures);
	return failures != 0;
}
