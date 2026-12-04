# JakP0 Build 21 — test card

**What this is:** a measurement build, not a fix build. Build 20
proved the village2 cast defect survived the 48 MiB heap raise
(6/9, not 9/9) and that lavatube's geometry can't load at all —
both failures sit just under a ~30–32 MiB effective ceiling even
though the shipped .3dsx header reads 48 MiB. Build 21 carries
the instruments that settle WHY, plus two small real fixes.
Full lane doc: `phase1/build21-lane.md`.

Build 21 changes, harness binary only (data side byte-identical
to Build 20 — CRC-verified 44/44 zip entries, only the .3dsx
differs):

- **Split LOADFAIL stages** — the old combined `alloc-pos-sbuf`
  check is now three stages (`alloc-pos` / `alloc-sbuf` /
  `alloc-newslot`), so a failure names WHICH pool ran dry.
- **`linearSpaceFree()` telemetry** — a `HEAP level=<id>
  lfree=<bytes>` line at every level entry, `lfree=` appended to
  every merc LOADFAIL line, and a `GEOFAIL after <n> chunks
  lfree=` line on geometry failure.
- **Geometry fail-path leak plugged** — a failed load no longer
  leaks the in-flight chunk (~2 MiB) into the next level's pool.
- Heap patch unchanged and re-verified in THIS binary:
  `__linear_heap_size = 50,331,648` (48 MiB) read from the
  shipped .3dsx header; banner `JakP0-Build 21` verified at all
  three banner sites in the compiled ELF.

## Install (~2 min)

1. Unzip `jakp0-build21-sdcard.zip` to the SD card root (carries
   `3ds/JakP0-Build21.3dsx` and the `jakp0/` data folder — same
   layout as Build 20, ~174 MB unpacked).
2. Launch **JakP0-Build21**. No config.txt edits anywhere on
   this card — the culling A/B stays parked (its subject is
   lavatube, which can't load yet; it unblocks when the
   residency lane lands).

## ⚠️ The test ORDER is the experiment — cold boot, this sequence

Do these in ONE launch, in this order, starting from a cold
boot (build freshly launched, no level flown yet). Don't warm
up on Sandover first — flying anything before Rock Village
spoils section A.

### A. Rock Village FIRST — the ceiling verdict (~2 min)

1. Cold boot → selector → **Rock Village** as the FIRST level.
2. Load bar **Characters** stage: watch the count; the log's
   `HEAP` line at level entry and any `LOADFAIL ... lfree=`
   values are the real verdict.
3. Fly it. Eyes: **warrior, gambler, geologist** are the three
   still missing from Build 20 — are they standing in the
   village now, alongside sage-bluehut, both Keiras (assistants),
   flutflut, oracle and sharkey? Anyone missing, doubled, or
   stiff in bind pose — name who.
4. **Exit the level cleanly** (START back to the selector) so
   the flight closes with its FINAL + texcache lines.

**How Ghost reads it (both outcomes are answers):**

- **9/9 cast on a cold boot** → session residue/fragmentation
  from earlier levels in the launch was the Build 20 cause.
  The fix direction becomes pool hygiene, not size.
- **The same three fail cold, with a SMALL `lfree=`** (under
  ~1 MiB) → the runtime grant really is ~32 MiB class: the
  48 MiB header patch is not taking effect under this loader,
  and the fix moves to the packaging/loader layer.
- (Third reading, if it happens: same three fail with `lfree=`
  LARGE → fragmentation inside village2's own load, or the
  failing pool isn't the one `lfree` measures — the new split
  stage names say which pool.)

### B. Lavatube — the failure IS the deliverable (~1 min)

1. Selector → **Lavatube**.
2. **It is EXPECTED to fail loading** — back to the selector at
   the Geometry stage, graceful, exactly like Build 20. Its
   geometry alone needs 48.43 MiB of linear memory, more than
   the whole heap; no pool tuning fixes that, and this build
   does not pretend to. **The deliverable is the log line:**
   `GEOFAIL after <n> chunks lfree=<bytes>` — it sizes the
   residency redesign (chunk streaming window) that comes next.
3. Nothing to judge with your eyes here — if it unexpectedly
   DOES load, fly it and say so (that would be news), but a
   clean failure + the GEOFAIL line is a complete pass for
   this section.

### C. Sandover — foliage alpha + half-rate motion eyes (~1 min)

1. START → selector → **Sandover Village**.
2. **Foliage alpha (ETC1A4):** leaves, shrubbery, grass fringes
   and other foliage fades/cutout edges — with the corrected
   bundles (in the package since Build 19, still not
   eyes-confirmed) they should be **smooth and clean**, not
   blocky or permuted. Your eyes close this one.
3. **Half-rate background-cast motion:** watch the BACKGROUND
   villagers. Their idle motion updates at half rate — does it
   read as stepping on the far characters, or is it
   unnoticeable? Heroes (Jak/Daxter/Samos) should stay smooth.

### D. The Citadel — LAST, and a HANG RISK (~2 min if it loads)

**⚠️ Do this section LAST — after sections A–C are done and
their evidence is in the log.** Build 20's citadel flight did
not just truncate its log: **the machine HARD-FROZE during the
cast load and had to be powered off by holding the power
button.** No crash dump, no error — a freeze. Host replay of
the Build 20 package (Dec 4, hang lane) has since walked every
one of the 14 cast rows' model + clip data exactly as the
loader walks it: the data is clean and every walk terminates,
so the prime suspect is the linear allocator at its effective
~30–32 MiB ceiling — citadel's geometry alone parks 29.23 MiB
of linear memory before the first character loads. **No guard
is in this build** (no single row could be convicted, and a
guessed skip could mask the real wall), so treat this flight
as a live hang risk:

1. Selector → **The Citadel**.
2. **If the machine freezes during the load — the freeze IS
   the datum.** Don't wait it out and **don't retry it**.
   Before you power off, **note the last "Characters n/14"
   line visible on screen** (the loading stage text / console
   line) and tell Ghost that number — it names where the cast
   load stopped, and it is the single most valuable citadel
   fact this build can produce. Then hold power to shut down
   and send the log anyway: sections A–C are already in it.
3. If it loads: **14/14** at the Characters stage (5 Babaks,
   Keira, 4 cages, 4 sages). Fly it. Eyes (these close
   still-open items from earlier builds — they ride here, no
   re-runs of old builds needed):
   - Babaks standing ON the ground.
   - Each sage **inside** his hanging cage at the right size —
     **stare at the green sage** (he carries the 1.5× Samos
     trap; if he's half again too big for his cage, say so).
   - Keira upright at the exit by the warpgate.
   - Overall framing/cast look: anything doubled, missing, or
     stiff in bind pose — name it.
4. If it flew, **exit cleanly back through the selector, then
   exit the build** (the normal exit path) so the log closes
   with the citadel FINAL line.

## Log back

Send the ONE log: `sdmc:/jakp0-s2-log.txt` — all flights from
the launch land in that one file. Ghost separates flights by
banner.

## Log verdict lines (Ghost checks these)

- Banner `JakP0-Build 21`; `selector levels found=4`.
- **Village2 (flown FIRST): `HEAP level=... lfree=` at entry;
  cast 9/9 `merc model=` lines, ZERO `merc FALLBACK`** — or, if
  not, the LOADFAIL lines' split stage names + `lfree=` values
  (either outcome convicts a cause; see section A).
- Village2 flight closes with FINAL + texcache lines (clean
  exit).
- **Lavatube: `GEOFAIL after <n> chunks lfree=<bytes>`** — the
  residency lane's sizing input. Expected, not a failure of
  the build.
- Citadel (flown LAST): Characters **14/14**, flight closes
  with FINAL + texcache lines — **or a hard freeze during the
  cast load, with the last on-screen `Characters n/14` value
  reported by Nate** (the freeze + that number are a complete
  citadel verdict for this build; see section D).
- Per-character FINAL lines with the skinning sub-timers
  (`sub_tq/sub_walk/sub_fold/sub_bucket/sub_flush`, `skip_pose`,
  `skip_rate`, `rate_div`, `b1_unit`).
- Texcache FINAL line per level.
