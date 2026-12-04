//-----------------------------------------------------------------------------
// test_texcache_progress.c -- host check for the texcache pre-load
// progress callback (Build 17 loading bar, Lane B). Build with
// -DTEXCACHE_HOST against texcache.c:
//
//   gcc -std=c99 -Wall -Wextra -DTEXCACHE_HOST
//       texcache.c test_texcache_progress.c -o test_texcache_progress
//   ./test_texcache_progress ../lavatube/lavatube.j3dt
//
// Proves:
//   (a) with no callback set, texcache_preload() behaves exactly as
//       before: same return value and same stats as the callback run.
//   (b) with a callback set, invocations are monotonic non-decreasing
//       in `done`, never exceed `total`, end at exactly (total, total),
//       and number at most total/8 + 2 (throttle: one per 8 entries
//       plus the final call).
//   (c) `done` counts entries processed including already-resident
//       skips: a second preload over a fully resident bundle loads
//       nothing yet still reports progress up to (total, total).
//   (d) setting a NULL callback restores the no-op behaviour.
//-----------------------------------------------------------------------------
#include "texcache.h"

#include <stdio.h>
#include <string.h>

static int failures = 0;
#define CHECK(cond, ...) do { \
	if (!(cond)) { printf("FAIL: "); printf(__VA_ARGS__); printf("\n"); failures++; } \
} while (0)

typedef struct {
	uint32_t calls;
	uint32_t last_done;
	uint32_t last_total;
	int      monotonic;   // done never decreased
	int      within_total; // done never exceeded total
} Probe;

static void probe_cb(void* ctx, uint32_t done, uint32_t total)
{
	Probe* p = (Probe*)ctx;
	if (done < p->last_done) p->monotonic = 0;
	if (done > total) p->within_total = 0;
	p->last_done = done;
	p->last_total = total;
	p->calls++;
}

static int stats_equal(const TexCacheStats* a, const TexCacheStats* b)
{
	return a->hits == b->hits && a->misses == b->misses &&
		a->loads == b->loads && a->partial_loads == b->partial_loads &&
		a->upgrades == b->upgrades && a->purges == b->purges &&
		a->bytes_resident == b->bytes_resident &&
		a->peak_bytes_resident == b->peak_bytes_resident;
}

int main(int argc, char** argv)
{
	const char* path = argc > 1 ? argv[1] : "../lavatube/lavatube.j3dt";
	enum { S = 0 };

	// -- (a) baseline: no callback ever set ------------------------------
	texcache_init(64u * 1024u * 1024u); // big budget: no purge pressure
	int total = texcache_open_bundle(S, path);
	CHECK(total > 0, "open bundle %s failed", path);
	if (total <= 0) { printf("RESULT: %d FAILURE(S)\n", failures); return 1; }
	printf("bundle: %s, %d textures\n", path, total);
	int ret_plain = texcache_preload(S, false);
	TexCacheStats st_plain;
	texcache_get_stats(&st_plain);
	CHECK(ret_plain == total, "baseline preload returned %d != %d",
		ret_plain, total);

	// -- (b) same preload with a callback --------------------------------
	Probe probe;
	memset(&probe, 0, sizeof(probe));
	probe.monotonic = 1;
	probe.within_total = 1;
	texcache_init(64u * 1024u * 1024u);
	CHECK(texcache_open_bundle(S, path) == total, "reopen bundle");
	texcache_set_progress_cb(probe_cb, &probe);
	int ret_cb = texcache_preload(S, false);
	TexCacheStats st_cb;
	texcache_get_stats(&st_cb);

	CHECK(ret_cb == ret_plain, "callback preload returned %d != baseline %d",
		ret_cb, ret_plain);
	CHECK(stats_equal(&st_plain, &st_cb),
		"stats differ between no-callback and callback preload");
	CHECK(probe.monotonic, "callback `done` decreased");
	CHECK(probe.within_total, "callback `done` exceeded `total`");
	CHECK(probe.last_done == (uint32_t)total &&
		probe.last_total == (uint32_t)total,
		"final invocation (%u,%u) != (%d,%d)",
		probe.last_done, probe.last_total, total, total);
	CHECK(probe.calls <= (uint32_t)total / 8u + 2u,
		"too many invocations: %u > total/8 + 2 = %u",
		probe.calls, (uint32_t)total / 8u + 2u);
	CHECK(probe.calls > 0, "callback never fired");
	printf("callback run: %u invocations for %d entries "
		"(bound %u), final (%u,%u), return + stats identical to baseline\n",
		probe.calls, total, (uint32_t)total / 8u + 2u,
		probe.last_done, probe.last_total);

	// -- (c) resident skips still count as processed ----------------------
	memset(&probe, 0, sizeof(probe));
	probe.monotonic = 1;
	probe.within_total = 1;
	int ret_res = texcache_preload(S, false); // everything already resident
	CHECK(ret_res == 0, "resident preload loaded %d != 0", ret_res);
	CHECK(probe.calls > 0 && probe.last_done == (uint32_t)total &&
		probe.last_total == (uint32_t)total,
		"resident-skip preload: %u calls, final (%u,%u)",
		probe.calls, probe.last_done, probe.last_total);
	printf("resident-skip run: loaded 0, still %u invocations ending at "
		"(%u,%u)\n", probe.calls, probe.last_done, probe.last_total);

	// -- (d) NULL callback restores no-op ---------------------------------
	texcache_set_progress_cb(NULL, NULL);
	uint32_t calls_before = probe.calls;
	texcache_init(64u * 1024u * 1024u);
	CHECK(texcache_open_bundle(S, path) == total, "reopen bundle (NULL cb)");
	CHECK(texcache_preload(S, false) == ret_plain,
		"NULL-callback preload return differs from baseline");
	CHECK(probe.calls == calls_before,
		"callback fired after being reset to NULL");

	if (failures) {
		printf("RESULT: %d FAILURE(S)\n", failures);
		return 1;
	}
	printf("RESULT: ALL PROGRESS CHECKS PASSED\n");
	return 0;
}
