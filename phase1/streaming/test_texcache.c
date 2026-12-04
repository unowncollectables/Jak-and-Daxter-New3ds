//-----------------------------------------------------------------------------
// test_texcache.c -- host validator for texcache.c (build with
// -DTEXCACHE_HOST). Runs against the REAL bundles in phase1/textures/.
//
//   gcc -std=c99 -Wall -Wextra -DTEXCACHE_HOST
//       texcache.c test_texcache.c -o test_texcache
//   ./test_texcache ../textures
//
// Asserts (streaming-design.md SS7):
//   1. village1/game/combined open simultaneously, independent slots.
//   2. Remap ground truth: combined[667+k] payload == game[k] payload and
//      combined[k] == village1[k] for every k (FNV-1a over full payload).
//   3. Every village1 texture served by the cache matches an independent
//      direct file read done by this test.
//   4. Under a 1 MiB budget, bytes_resident never exceeds the budget,
//      purges happen, and a purged texture reloads byte-identically.
//   5. Pinned GAME entries survive activation switches and purges.
//-----------------------------------------------------------------------------
#include "texcache.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static int failures = 0;
#define CHECK(cond, ...) do { \
	if (!(cond)) { printf("FAIL: "); printf(__VA_ARGS__); printf("\n"); failures++; } \
} while (0)

static uint32_t fnv1a(const uint8_t* p, uint32_t n)
{
	uint32_t h = 2166136261u;
	for (uint32_t i = 0; i < n; i++) { h ^= p[i]; h *= 16777619u; }
	return h;
}

// Independent ground-truth reader: parse a J3DT file directly and return
// the FNV-1a checksum + byte count of record `idx`'s payload.
static int direct_checksum(const char* path, int idx, uint32_t* sum,
	uint32_t* bytes)
{
	FILE* f = fopen(path, "rb");
	if (!f) return -1;
	uint8_t hdr[24];
	if (fread(hdr, 1, 24, f) != 24) { fclose(f); return -1; }
	uint32_t count; memcpy(&count, hdr + 8, 4);
	if (idx < 0 || (uint32_t)idx >= count) { fclose(f); return -1; }
	if (fseek(f, 24 + (long)idx * 76 + 28, SEEK_SET) != 0) { fclose(f); return -1; }
	uint32_t off, len;
	if (fread(&off, 4, 1, f) != 1 || fread(&len, 4, 1, f) != 1) { fclose(f); return -1; }
	uint8_t* buf = (uint8_t*)malloc(len);
	if (!buf) { fclose(f); return -1; }
	if (fseek(f, (long)off, SEEK_SET) != 0 || fread(buf, 1, len, f) != len) {
		free(buf); fclose(f); return -1;
	}
	fclose(f);
	*sum = fnv1a(buf, len);
	*bytes = len;
	free(buf);
	return 0;
}

int main(int argc, char** argv)
{
	const char* dir = argc > 1 ? argv[1] : "../textures";
	char p_village[512], p_game[512], p_combined[512];
	snprintf(p_village, sizeof(p_village), "%s/village1.j3dt", dir);
	snprintf(p_game, sizeof(p_game), "%s/game.j3dt", dir);
	snprintf(p_combined, sizeof(p_combined), "%s/combined.j3dt", dir);

	enum { S_VILLAGE = 0, S_GAME = 1, S_COMBINED = 2 };

	// -- 1. simultaneous open, independent index spaces -------------------
	texcache_init(64u * 1024u * 1024u); // big budget: no purge pressure
	int nv = texcache_open_bundle(S_VILLAGE, p_village);
	int ng = texcache_open_bundle(S_GAME, p_game);
	int nc = texcache_open_bundle(S_COMBINED, p_combined);
	CHECK(nv == 667, "village1 count %d != 667", nv);
	CHECK(ng == 346, "game count %d != 346", ng);
	CHECK(nc == 1013, "combined count %d != 1013", nc);
	printf("open: village1=%d game=%d combined=%d\n", nv, ng, nc);

	// -- 2+3. remap ground truth + independent direct-read agreement ------
	int mismatches = 0;
	for (int k = 0; k < 667; k++) {
		const TexCacheTex* a = texcache_get(S_VILLAGE, k);
		const TexCacheTex* c = texcache_get(S_COMBINED, k);
		uint32_t ds, db;
		if (!a || !c || direct_checksum(p_village, k, &ds, &db) != 0 ||
		    a->checksum != ds || c->checksum != ds ||
		    a->stored_bytes != db || c->stored_bytes != db)
			mismatches++;
	}
	CHECK(mismatches == 0, "village1/combined remap mismatches: %d", mismatches);
	printf("village1: all 667 textures byte-identical via slot %d, slot %d "
		"and direct read\n", S_VILLAGE, S_COMBINED);

	mismatches = 0;
	for (int k = 0; k < 346; k++) {
		const TexCacheTex* g = texcache_get(S_GAME, k);
		const TexCacheTex* c = texcache_get(S_COMBINED, 667 + k);
		if (!g || !c || g->checksum != c->checksum ||
		    g->stored_bytes != c->stored_bytes)
			mismatches++;
	}
	CHECK(mismatches == 0, "game/combined remap mismatches: %d", mismatches);
	printf("game: all 346 textures byte-identical via slot %d (local id) "
		"and slot %d (local id + 667)\n", S_GAME, S_COMBINED);

	// Same local id, different bundles = different pool entries/textures.
	const TexCacheTex* v0 = texcache_get(S_VILLAGE, 0);
	const TexCacheTex* g0 = texcache_get(S_GAME, 0);
	CHECK(v0 && g0 && v0 != g0, "slot remap does not separate index spaces");

	TexCacheStats st;
	texcache_get_stats(&st);
	printf("after full loads: hits=%llu misses=%llu loads=%llu "
		"resident=%llu B peak=%llu B\n",
		(unsigned long long)st.hits, (unsigned long long)st.misses,
		(unsigned long long)st.loads,
		(unsigned long long)st.bytes_resident,
		(unsigned long long)st.peak_bytes_resident);
	CHECK(st.bytes_resident == 2633920ull + 1614400ull + 4248320ull,
		"resident bytes %llu != village+game+combined payloads",
		(unsigned long long)st.bytes_resident);

	// Neighbour stage 1: mip-0-only preload on a fresh cache, then upgrade.
	texcache_init(64u * 1024u * 1024u);
	CHECK(texcache_open_bundle(S_VILLAGE, p_village) == 667, "reopen village1");
	int pre = texcache_preload(S_VILLAGE, true);
	texcache_get_stats(&st);
	CHECK(pre == 667 && st.partial_loads == 667,
		"mip0 preload: loaded=%d partial=%llu", pre,
		(unsigned long long)st.partial_loads);
	CHECK(st.bytes_resident == 1975360ull,
		"mip0 resident %llu != 1975360 (village1 level-0 total)",
		(unsigned long long)st.bytes_resident);
	const TexCacheTex* up = texcache_get(S_VILLAGE, 0);
	texcache_get_stats(&st);
	CHECK(up && st.upgrades == 1 && up->stored_bytes == 87392,
		"upgrade on bind: upgrades=%llu stored=%u",
		(unsigned long long)st.upgrades, up ? up->stored_bytes : 0);
	printf("neighbour stage-1: 667 mip0 entries = %llu B; bind upgraded "
		"entry 0 to full chain (%u B)\n",
		(unsigned long long)1975360ull, up ? up->stored_bytes : 0);

	// -- 4. small budget: LRU purge + byte-identical reload ----------------
	texcache_init(1024u * 1024u);
	CHECK(texcache_open_bundle(S_VILLAGE, p_village) == 667, "reopen village1 (budget)");
	uint32_t first_sum = 0;
	int over_budget = 0;
	for (int k = 0; k < 200; k++) {
		const TexCacheTex* t = texcache_get(S_VILLAGE, k);
		if (!t) { CHECK(0, "budgeted get %d returned NULL", k); break; }
		if (k == 0) first_sum = t->checksum;
		texcache_get_stats(&st);
		if (st.bytes_resident > 1024u * 1024u) over_budget = 1;
	}
	texcache_get_stats(&st);
	CHECK(!over_budget, "bytes_resident exceeded the 1 MiB budget");
	CHECK(st.purges > 0, "expected purges under a 1 MiB budget, got 0");
	printf("budget 1 MiB, 200 textures streamed: purges=%llu "
		"resident=%llu B (<= budget at every step)\n",
		(unsigned long long)st.purges,
		(unsigned long long)st.bytes_resident);
	const TexCacheTex* again = texcache_get(S_VILLAGE, 0);
	CHECK(again && again->checksum == first_sum,
		"texture 0 did not reload byte-identically after purge");
	printf("texture 0 reloaded after purge, checksum identical\n");

	// -- 5. pinning survives activation + purge ----------------------------
	texcache_init(16u * 1024u * 1024u);
	CHECK(texcache_open_bundle(S_GAME, p_game) == 346, "reopen game");
	CHECK(texcache_open_bundle(S_VILLAGE, p_village) == 667, "reopen village1 (pin test)");
	texcache_set_pinned(S_GAME, true);
	CHECK(texcache_preload(S_GAME, false) == 346, "preload game");
	uint32_t game0_sum = texcache_get(S_GAME, 0)->checksum;
	CHECK(texcache_activate(S_VILLAGE) == 667, "activate village1");
	texcache_purge_bundle(S_GAME);   // must be a no-op: pinned
	texcache_purge_bundle(S_VILLAGE);
	texcache_get_stats(&st);
	CHECK(st.bytes_resident == 1614400ull,
		"after purges resident=%llu != pinned GAME payload 1614400",
		(unsigned long long)st.bytes_resident);
	const TexCacheTex* g0b = texcache_get(S_GAME, 0);
	CHECK(g0b && g0b->checksum == game0_sum, "pinned GAME texture 0 changed");
	printf("pinning: GAME (1614400 B) survived activate(village1) + "
		"purge of both bundles\n");

	texcache_get_stats(&st);
	printf("final counters: hits=%llu misses=%llu loads=%llu partial=%llu "
		"upgrades=%llu purges=%llu\n",
		(unsigned long long)st.hits, (unsigned long long)st.misses,
		(unsigned long long)st.loads, (unsigned long long)st.partial_loads,
		(unsigned long long)st.upgrades, (unsigned long long)st.purges);

	if (failures) {
		printf("RESULT: %d FAILURE(S)\n", failures);
		return 1;
	}
	printf("RESULT: ALL CHECKS PASSED\n");
	return 0;
}
