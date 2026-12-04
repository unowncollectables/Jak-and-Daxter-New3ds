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
- 02:41 shift opened; lanes A/B/C dispatched in parallel. Each lane
  works in its own tree copy (spike2-b18-*) so main.c edits never
  collide; convergence merges.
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
