# Jak night shift 1 — Dec 4, 2026 (from ~02:41 EST)

Nate's order: Jak crew into night-shift mode like Sam's. Autonomous,
no check-ins. Quick Azahar tests authorized (~1 min each); hardware
is the final verdict. Nate is running Build 17 (selector + loading
bar + lavatube/citadel first flights) as the shift starts; his log +
verdicts land via the parent agent and get folded in when they arrive.

## Baseline state at shift start
- Build 17 shipped (commit eb77af08): level selector (card scan,
  session loop), honest loading bar (LOADPROGRESS lines, real work
  units), four levels on card: village1 (legacy tex, 13-char cast),
  village2 (texcache, 9-char cast), lavatube + citadel (texcache,
  NO cast yet, first-approximation orbits from vertex bounds).
- Citadel data ready: geo bundle (17 chunks / 666,996 tris),
  citadel-merc.j3dm, citadel.j3dt (1,216 textures → texcache only),
  placements.csv (307 actors, 134 with support).
- Lavatube data ready: geo bundle (34 chunks / 1,087,696 tris,
  split-fix applied), lavatube-merc.j3dm, lavatube.j3dt (268 tex),
  placements.csv (436 actors). Unculled estimate ~13–14 fps.
- Skinning baseline: Build 10 optimised pass = 0.93 ms/char class;
  Build 14 full 13-char Sandover cast ≈ +14 ms over the empty scene
  (53.6 ms total vs 39.6 empty); per-character FINALs on record in
  hardware-verdict-build5.md.

## Queue
1. Citadel cast — Lane A (dispatched)
2. Lavatube cast + visgroup culling / LOD — Lane B (dispatched)
3. Skinning cost round 2 — Lane C (dispatched)
4. Selector/bar polish from Nate's Build 17 verdicts — WHEN THEY LAND
5. Convergence builds (numbered, full zips) after lanes report

## Iterations
- Lane H (Build 19 convergence) DONE: `phase1/spike2-b19/` merges
  all three B18 trees (citadel base + skin round 2 + lavatube
  cast/culling); hand-resolved collisions: BUILD_NUM banner block,
  Char/MAX_CHARS 16, LEVELS[] (citadel cast=3 kept, lavatube
  cast=4 + cull=1/cell=100), applyLevel cast chain; one
  merge-introduced fix (Lane C skin-field init added to the citadel
  + lavatube cast setups). Builds clean; BUILD_NUM=19 verified in
  the ELF at all three banner sites (disassembly). Citadel
  validator PASS 14/14; lavatube census clean. **qemu-arm STILL
  absent — Lane C's bucket-1 bit-exact qemu check remains owed.**
  Package: builds/jakp0-build19-sdcard.zip (44 files, ~174 MB);
  all five .j3dt md5s match Lane G's corrected values; lavatube
  cast files added — plus `lavatube-merc.j3dm`, which was NOT in
  sdcard-b18 despite the brief (cast cannot load without it;
  flagged in phase1/build19-merge.md). Card:
  builds/TEST-CARD-BUILD19.md; manifest:
  phase1/build19-push-manifest.md.
- 02:41 shift opened; lanes A/B/C dispatched in parallel. Each lane
  works in its own tree copy (spike2-b18-*) so main.c edits never
  collide; convergence merges.
- Lane C (skinning round 2) reported: tree `spike2-b18-skin/`
  (builds clean, banner 18). Decomposition from B12 hardware FINALs:
  anim eval is 24–34% of per-char cost, skinChar ≈156 cycles/vert;
  the inside-compose / inside-skinChar split was not measurable from
  records, so the lane build adds per-char sub-timers (sub_tq /
  sub_walk / sub_fold / sub_bucket / sub_flush + skip counters) to
  the FINAL lines — the next hardware run prices everything.
  Landed: (1) unchanged-pose skip (bit-exact, host-simulated over
  the full idle cycle, 0 diffs; 1-frame clips now evaluate at
  frac=0, ≤1 ULP, so statues engage it); (2) half-rate anim+skin
  for background cast (heroes/riders/parents full rate; tradeoff
  named: background idle updates at ~10–13 Hz); (3) bucket-1
  unit-weight asm path — census shows EVERY model in all three
  bundles has all bucket-1 weights exactly 1.0f; new asm loop is
  23 vs 28 instr/vert, bit-exact (disassembly-diff + C-mirror
  proof; qemu vanished from the VM mid-task, re-run at
  convergence). Modelled cast effect: 13-char cast ≈13.98 →
  ≈9.4 ms, frame ≈53.6 → ≈49.0 ms — MODELLED, hardware decides.
  Azahar smoke blocked in-lane (app produced no log in 120 s in
  two GL configs); an `autofirst=1` config hook was added so the
  next attempt needs no input injection. Full record:
  phase1/merc/skin-round2.md. Remaining: bucket-3 asm (yakow is
  41% bucket-3 in C), 2-verts/iteration interleave, distance-based
  rate policy, partial flush.
- Lane A (citadel cast) DONE: CIT.DGO extracted (2,434/2,434 blocks
  exact), 14-row cast integrated in spike2-b18-citadel (5 babak,
  Keira-at-exit, 4 cages + 4 sages — green sage is the Samos 1.5×
  trap, third instance; everything fold OFF, suspended cast at dump
  trans verbatim), builds clean, host validator PASS 14/14. Azahar
  run produced no harness log — hardware is the verdict. Evil
  twins / robotboss / bunny named as non-placements with reasons.
  Detail: phase1/citadel/cast-integration.md.
- ~02:51 Nate's Build 17 log landed (~/workspace/user/files/
  jakp0-s2-log-bfe39930.txt): SELECTOR HARDWARE-PROVEN — both
  villages flew in ONE launch, no config swapping. village1 FINAL
  total_AVG 53.53 ms (in line with Build 14's 53.61), village2
  FINAL total_AVG 50.02 ms populated. Texcache exact again:
  737 loads, 0 misses, resident 3,108,544 B. Eyes items still
  open (loading-bar look, selector feel, lavatube/citadel tries)
  — queue item 4 stays armed for his comments.
- ~02:53 Shift window confirmed by Nate: night shift runs until
  07:00 America/Toronto (~4 h). Pacing plan: (1) converge Lane A's
  citadel cast into Build 18 as soon as a merge slot opens — it is
  shippable standalone; (2) fold Lane B (lavatube cast + culling)
  and Lane C (skinning r2) into the same or following build as
  they land, highest-value first, never holding a ready item for
  a slower lane; (3) Azahar quick tests per build where the
  selector can be driven (Lane A found it can't headless — so
  host validation + log-line review is the in-shift evidence,
  hardware stays the verdict); (4) morning report complete by
  07:00 regardless of lane state, with unfinished items named.
- ~02:53 Nate: "make them crews big ass too" — crew size MAXIMUM
  for the whole shift. Lanes B/C are leaf workers (cannot split),
  so fan-out is from the coordinator: Lane D (Build 18 convergence
  for the citadel cast), Lane E (Phase 0 exit report + status
  docs), Lane F (ETC1A4 alpha host-side audit) dispatched in
  parallel with B and C.
- Lane F (ETC1A4 alpha audit) DONE — VERDICT: **SWAPPED**. The
  converter packs alpha row-major, high-nibble-first; PICA hardware
  (per Azahar's validated decoder) reads column-major sequence
  `n = x*4 + y`, low-nibble-first. Hardware decode of shipped bytes
  = source alpha permuted (transpose + pair swap) inside every 4×4
  block, proven byte-exact on all 6 witnesses vs FR3 ground truth:
  binary Tex 38/293/shrub-112 go from RMSE 0.0 (intended) to
  103/67/74 (hardware), 7–16% of pixels fully flipped; graded
  Tex 13 RMSE 7.1 → 30.2. Tex 4 alone was inconclusive
  (near-constant alpha) as suspected. Fix is one packing loop in
  fr3_to_tex.cpp `encode_level`; re-issue scope = all 6 j3dt
  bundles, 1,275 ETC1A4 textures. NOT applied tonight (analysis
  only) — convergence item. Detail:
  phase1/textures/etc1a4-alpha-audit.md.
- Lane E (Phase 0 exit report + status docs) DONE:
  `phase1/phase0-exit-report.md` written per scope §4 — Spike 1
  PASS (Build 7 ALL-PASS, SOAK-REAL 1.103 ms), Spike 2 graded
  STOP-AND-DECIDE exactly on Nate's gate (no full-scene 60 fps;
  ~25–35 fps static unculled, sub-30 with casts, culling road
  unbuilt — not a pass, not a fail), fidelity ledger with the
  open items named (ETC1A4 alpha eyes, blerc/eyes, 2 stubbed
  128-bit IR ops, per-level 60 fps status), Phase 1 re-priced
  (culling/LOD first, casts per level, skinning r2, streaming's
  async/crossfade/neighbour items), decision asked: go /
  redefine / park. Lanes B/C described as in-flight, no results
  claimed. `phase1-status.md` refreshed through Build 17 +
  night-shift state (Build 8 verdict, Build 15/16/17 verdicts,
  rocks reordered with culling first; the unsupported Dec 3
  re-graded odds retired and flagged in the report). Record
  gaps named in the report: no screenshot evidence pack on
  disk; dynamic time-of-day price never measured.
- Lane G (ETC1A4 alpha fix + full texture-bundle re-issue) DONE:
  the audit's prescribed packing fix applied to `fr3_to_tex.cpp`
  `encode_level()` (column-major sequence `n = x*4 + y`,
  low-nibble-first; pre-fix source kept as `fr3_to_tex.cpp.prefix`;
  TEXTURE-SPEC.md ETC1A4 paragraph updated, its hardware warning
  closed). ALL SIX bundles re-issued from the same FR3s (combined
  via merge_j3dt.py, MERGE VERIFY PASS): sizes, texture counts and
  manifests byte-identical to pre-fix. Scope verified per bundle:
  header + all records identical, non-ETC1A4 payloads identical,
  diffs confined to ETC1A4 alpha halves (colour halves identical,
  per-block alpha nibble multisets preserved) — 1,275 ETC1A4
  textures, 2,228,575 alpha bytes changed, no scope escapes.
  Witnesses re-decoded under hardware semantics vs FR3 ground
  truth now match the audit's INTENDED column exactly (Tex 38 /
  293 / shrub-112 → RMSE 0.00, 100% exact; Tex 13 → 7.11
  quantisation-only; shrub-107 → 3.33); control decode of the old
  bundle reproduced the audit's hardware RMSEs to the digit.
  Re-issued bundles staged into phase1 level dirs +
  builds/sdcard-b17 + builds/sdcard-b18 (b5–b16 staging and
  shipped zips untouched — frozen build records). No package
  built; Build 19 convergence lane packages. Full record with
  old/new md5s: phase1/textures/etc1a4-reissue.md.

## Lane D — Build 18 convergence (Dec 4, night shift 1)

- **phase1-status.md NOT edited by Lane D**: the docs lane has
  live edits in it tonight (Lane C/E/F lines appended after the
  Build 17 paragraph), so per the lane brief the Build 18 status
  note went here instead of risking a collision. Suggested status
  text for the docs lane to fold in: "Build 18 — the Citadel cast
  (builds/TEST-CARD-BUILD18.md, phase1/citadel/cast-integration.md):
  14 harness rows (5 Babaks, Keira at the exit, 4 sages in their
  cages); host validator PASS 14/14; BUILD_NUM=18 verified in the
  compiled ELF at all three banner sites; package = Build 17's
  full SD package + binary swap + citadel-merc.j3dm + 7 cast
  .j3da files, everything else byte-identical; lavatube still
  cast-less. Awaiting Nate's hardware verdict."
- Rebuild verified by Lane D: clean `make` in
  phase1/spike2-b18-citadel/ (devkitARM), exit 0, 253,432 B .3dsx
  (same size as Lane A's build); only the pre-existing b17
  warnings (texcache snprintf, linker GNU-stack note).
- ELF banner check (disassembly): log-header snprintf —
  `mov r3, #18`, fmt "JakP0-Build %d\n"; console printf
  (printStats) — `mov r1, #18`, fmt "\x1b[1;0HJakP0-Build %d
  spike2\n"; selector printf — `mov r1, #18`, fmt "JakP0-Build %d
  -- LEVEL SELECT\n\n". All three sites carry 18.
- Package: builds/sdcard-b18/ + builds/jakp0-build18-sdcard.zip
  (40 files, ~172 MB unpacked). File-list delta vs sdcard-b17:
  binary JakP0-Build17.3dsx → JakP0-Build18.3dsx; added
  jakp0/citadel-merc.j3dm + babak / assistant-lavatube-end /
  citb-sagecage / bluesage / redsage / yellowsage /
  green-sagecage (-lod0.j3da). `diff -rq` on all shared files:
  byte-identical.
- Test card: builds/TEST-CARD-BUILD18.md. Push manifest (code +
  docs only, no game data): phase1/build18-push-manifest.md.
  Nothing pushed — coordinator's call.
- ~03:00 Coordinator convergence: Build 18 PUSHED (commit
  0bed02bc — spike2-b18-citadel tree, citadel cast docs/scripts,
  TEST-CARD-BUILD18, this log) and Lane E docs PUSHED (commit
  0af5ee9a — phase0-exit-report.md + refreshed phase1-status.md).
  Sync records appended (18 entries). Build 18 zip is Nate's
  first test of the morning queue.
- Lane B (lavatube cast + culling): DONE. Cast: LAV.DGO extracted
  (25 art groups, reconciliation EXACT 1,687/1,687); lavatube has
  exactly ONE character actor — Keira (assistant-lavatube-start,
  flip main 178.4° → fold OFF + feet-corr (4.804, 5.717),
  auth_face +172.80°, offset −0.976 off support 32.312, K=92) —
  plus the energy-hub set-piece (hub bind pose; base idle, fold
  OFF, main is a +18.576 m translation; both doors BIND POSE —
  their janim is a one-shot open/close seek cycle, seam RMS
  23.88 m). All 90 mass-prop instances measured per type and
  named non-placements (spec: phase1/lavatube/cast-integration.md).
  CastEntry table + setupCharsLavatube() in spike2-b18-lavatube
  (cast code 4 — Lane A took 3 for citadel), builds clean.
  Culling: bundle carries NO visgroups (format has no section —
  named wall). Plain chunk/draw AABB frustum culling is a dead
  end on the orbit camera (host bench: 99.4% / 97.8% drawn —
  instancing-inflated AABBs). Shipped instead: load-time
  spatial-cell partition (100 m XZ cells, tight AABBs, index
  buffer re-permuted per draw so cull-OFF renders identical
  geometry), frustum-culled in flight; host bench draws 54.1%
  of tris (588k of 1,088k) for ~990 draws/frame. LOD honestly
  NOT implemented (geo0-only bundle; geo2/geo3 potential
  measured for a future bundle lane). STAT/FINAL lines carry
  cull= + drawn_tris_avg/drawn_draws_avg for the hardware A/B
  (config cull=0/1). Azahar: selector driven headless (xctl
  XTest works — A selected, bar ran, START exited, log
  flushed), BUT lavatube cannot load in Azahar: LOAD FAILED at
  chunk 20/34 on BOTH Build 18 and unmodified Build 17
  (Azahar's 3dsx linear heap exhausts ~30 MiB into the 48.4 MiB
  geometry) — emulator limit, not a regression; no Azahar frame
  numbers exist for this level. Hardware A/B is the verdict.
  Records: phase1/lavatube/cast-integration.md + culling.md.
- ~03:35 Coordinator: Lane G push (converter fix + audit docs +
  skin-round2 record) hit the runtime approval gate and the card
  TIMED OUT unanswered — the push did NOT execute. Staged and
  ready to re-run in one step: paths file
  ~/workspace/repo-push/jak-etc1a4.paths-nul (7 code/doc paths,
  no game data). Flagged to the parent as needing approval; per
  shift rules the queue continues around it (Build 19 convergence
  does not depend on this push).
