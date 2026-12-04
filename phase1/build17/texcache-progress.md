# Build 17 — texcache pre-load progress callback (Lane B)

Purpose: the last un-instrumented stage of the startup loading bar. The
texcache's full pre-load (`texcache_activate()` →
`texcache_preload(slot, false)`) installs/upgrades every texture in a
bundle synchronously — 737 entries for village2, 1,216 for citadel —
and previously gave the caller no feedback during it.

## API (texcache.h / texcache.c)

```c
typedef void (*TexCacheProgressCb)(void* ctx, uint32_t done, uint32_t total);
void texcache_set_progress_cb(TexCacheProgressCb cb, void* ctx);
```

- Set the callback **before** `texcache_activate()` and it fires during
  the full pre-load that activate performs; `texcache_activate()` itself
  is otherwise unchanged. It also fires for direct
  `texcache_preload()` calls (either `mip0_only` mode).
- Default is no callback. Passing `NULL` restores the no-op behaviour.
- The registration is not cache state: `texcache_init()` does not clear
  it, so it can be set once at startup.
- No other texcache behaviour changes: stats, residency, purge policy
  and return values are identical with or without a callback.

## Semantics of `done`

`done` is **entries processed so far**, out of `total` = the bundle's
texture count. "Processed" includes entries skipped because they were
already fully resident (or already partial, for a mip-0 preload) — the
loop index, not the load count. So a re-preload of a fully resident
bundle loads nothing yet still reports progress, and the bar always
reaches the end.

## Throttle rule

At most one invocation per **8 entries processed**, plus a final call:
after the loop, if the last throttled invocation was not already exactly
`(total, total)`, one final `(total, total)` invocation is made. Total
invocations ≤ `total/8 + 2`, `done` is monotonic non-decreasing, never
exceeds `total`, and the sequence always ends at exactly
`(total, total)`.

## Host verification

New test: `phase1/streaming/test_texcache_progress.c` (built with
`-DTEXCACHE_HOST`, run against the lavatube bundle, 268 textures,
read-only). It proves: (a) no-callback preload return value and full
stats are identical to the callback run; (b) callback invocations are
monotonic, bounded by `total`, end at exactly `(total, total)`, and
number ≤ `total/8 + 2`; (c) a fully-resident re-preload loads 0 yet
still reports to `(total, total)`; (d) resetting to `NULL` stops all
further invocations. Result:

```
bundle: ../lavatube/lavatube.j3dt, 268 textures
callback run: 34 invocations for 268 entries (bound 35), final (268,268), return + stats identical to baseline
resident-skip run: loaded 0, still 34 invocations ending at (268,268)
RESULT: ALL PROGRESS CHECKS PASSED
```

The pre-existing regression suite `phase1/streaming/test_texcache.c`
(remap ground truth, budget/LRU, pinning) also still passes unchanged:
`RESULT: ALL CHECKS PASSED`.
