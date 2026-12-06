# Build 34 worklog — the colour lane (the B32 verdict's items 1–3)

Tree: `phase1/spike2-b34/` (full copy of spike2-b32,
rebuilt). Identity frozen as ever: title
0x0004000004A4D000, CTR-P-JAK1, CIA version **34.0.0**
(parse-back verified with the parser calibrated on
B32's CIA first: ticket TID == TMD TID ==
0x0004000004A4D000 at file offsets 11292/12108 in
both files; TMD version at the calibrated offset
reads 32768 = 32.0.0 in B32's CIA and **34816 =
34.0.0** in this one).

**Why 34, not 33:** PROPER-0 landed first on this
title as 33.0.0 (its own tree, spike2-b33, its own
card). Per the version-coordination steer, this
build takes the next free major and does NOT rebase
onto PROPER-0's tree — the colour lane stays a clean
single-variable step on B32; PROPER-0's
kernel/compiler changes don't touch these renderer
surfaces, and B34's don't touch its.

Scope: the Build 32 hardware verdict
(phase1/hardware-verdict-build5.md), items 1–3, plus
item 4 (carry the B32 set whole). The palette/
lighting real step stays scoped-not-built
(build32-worklog.md) — item 1's outcome below does
not change it: nothing convicted here touches the
vertex-colour bake, and the one live suspect the
lane produced (the missing flush) is orthogonal to
it.

## Item 1 — the sampling-state diff: the prime suspect is ACQUITTED; the flush is convicted

### The enumeration

Every texture-creation site in the harness:

| path | site | serves |
|---|---|---|
| A preload | main.c `loadTextureBundle` | citadel; village1 under `vstream=0` |
| B vstream | main.c `vsTexInstallOne` | village1 (default), entry + service |
| C texcache | texcache.c `entry_load` (full + mip0_only partial) | lavatube streaming |
| P probe | main.c `probeLoad` | the TEXPROBE panels (instrument) |
| — checker | main.c `makeCheckerTexture` | the miss stand-in |

The cast has NO installer of its own: merc draw
tex_ids index the same J3DT records (village1's 667
+ GAME's 346 in combined.j3dt), installed by A/B
into the same `bundle_tex[]` array, bound through
the same `bindDrawTexture`, under the same single
global TEV (sceneInitFlight: stage 0 MODULATE
texture0 × primary colour; no per-surface TEV state
exists anywhere). So the brief's "reference
configuration (the cast's path)" resolves to a
finding, not a configuration: **cast and world share
the objects, the installers, and the state — no
install-time state difference can produce the
cast-correct / world-wrong selectivity.** Whatever
the fault is, it is not a field any installer writes
differently for the cast.

citro3d ground truth (installed headers,
c3d/texture.h + 3ds/gpu/enums.h): `param` carries
wrap S/T (bits 12–13 / 8–9), mag/min filters (bits
1 / 2), mip filter (bit 24); `lodParam` carries
lodBias / maxLevel / minLevel. `C3D_TexInit` births
maxLevel 0; `C3D_TexInitMipmap` births
`floor(log2(min(w,h))) − 3`. `C3D_TexSetFilter`'s
argument order is (mag, min) — every call site
passes (LINEAR, LINEAR), so the order never
mattered. No path touches border colour, minLevel,
or lodBias; TEV is set per render-mode, never at
install.

### The state table (host proof: `spike2-b34/statedump_host.c`)

The tool models citro3d's object writes from the
installed headers and runs each path's exact call
sequence over samples drawn from the shipped
bundles (village1 tfrag page #0 — tie chunks draw
it too — shrub #106, cast eichar combined #715,
lavatube #0, citadel #100, probe #0, plus two
synthetics). Full output: `statedump-before.out`
(B32 sequences) and `statedump-after.out` (B34) in
the tree. The result on every real sample:

```
A preload   param=01002206 wrap=REPEAT/REPEAT mag=LINEAR min=LINEAR mip=LINEAR maxLevel=CalcMaxLevel
B vstream   param=01002206 (identical, every field, every sample)
C texcache  param=01002206 (identical, every field, every sample)
C0 partial  single-level by construction (maxLevel=0, no mip filter) — correct for a level-0 entry; upgrades re-create whole
P probe     param=00000000 wrap=CLAMP mag/min=NEAREST — the instrument's own design, not a world path
```

**Paths A, B and C leave bit-identical sampler state
for the same texture on all shipped data.** The
B31→B32 symptom morph therefore did NOT come from
install-path sampler state — those fields are the
same calls in both paths (B's body is A's loop,
per-texture). The prime suspect, as an install-time
state divergence, is acquitted with the table as
the receipt.

### What the diff DID convict

1. **A latent divergence (texcache, record-keyed
   bookkeeping).** Pre-B34, texcache set the mipmap
   filter and its `has_mips` clamp bookkeeping from
   the RECORD (`mip_levels > 1`); the main.c paths
   key both on the levels the copy loop actually
   landed (`any_mip`). The statedump's synthetic
   short chain (declared 4 levels, data for level 0
   only) makes it visible: pre-fix C claims
   mip=LINEAR + has_mips=1 for a chain that isn't
   there; A/B claim neither. It never fires on
   shipped data — the chain census below — so it is
   a correctness fix, not the colour cause. **Fixed:
   texcache keys on the copied chain, like A/B.**
2. **A latent hole in ALL paths: maxLevel
   advertising un-copied levels.** Every installer
   left maxLevel at citro3d's CalcMaxLevel even if
   copies were to fall short. **Fixed: the invariant
   — after the copy loop, maxLevel := min(born
   maxLevel, highest copied level) — in A, B, C and
   P.** A no-op on shipped data (census), a closed
   hole in the tail.
3. **The uniform absence: no flush, anywhere.** No
   install path ever called `C3D_TexFlush` (or any
   data-cache flush) after its CPU memcpy upload —
   while the same main.c flushes every CPU-written
   geometry buffer (merc verts/indices at
   2131–2132, skinning buffers at 5514–5515, char
   positions at 6219). citro3d provides
   `C3D_TexFlush` for exactly this completion step;
   the GPU does not snoop the CPU cache; Azahar has
   no cache model (consistent with the fault never
   reproducing in the emulator); and SELF's 16/16
   readback is CPU-side memory — it exonerates the
   staging, and cannot see whether the sampler ever
   received the bytes. This is the one install-time
   step that differs between "bytes written" and
   "bytes sampled", it is uniform across paths (so
   it was never going to appear in a path-vs-path
   diff), and it is now the lane's leading suspect
   for the world symptom. **Fixed: `C3D_TexFlush`
   after the state setters in A, B, C (full and
   partial), P, and the checker texture.**
4. **Chain census (closes a theory).** All 3,180
   records across the five shipped bundles:
   data_bytes covers citro3d's full chain in every
   record, and citro3d's level-size math agrees with
   the bundle's stored sizes at every level — zero
   short chains, zero size disagreements. "maxLevel
   advertises levels the bundle doesn't contain" is
   dead on shipped data; some bundles carry one
   extra tail level past citro3d's maxLevel, which
   the loaders correctly never copy.

As an on-device witness, `TEXUP` lines in all paths
now carry the installed state (`param=%08lx
maxlvl=%d`; the texcache census callback signature
grew the two fields) — the next log can be checked
against this table directly: every world texture
should read `param=01002206` (or `...206` with the
mip bit clear for single-level records) and
maxlvl = its chain's top.

## Item 2 — FBMAP: the framebuffer mapping is proven in-run, or not at all

B32's FB leg invalidated itself: the portrait
offset formula was never validated against a known
presented pattern, and its reads (all solids
203040, a smooth position drift) are the signature
of sampling somewhere else. B34 retires the
assumption:

- Every probe visit now opens with a **calibration
  phase**: a full-screen known pattern drawn
  through the same overlay path as the panels —
  an R = x/400, G = 1 − y/240, B = 0.25 coordinate
  ramp; four pure-colour 32×32 quadrant blocks
  (white / blue / magenta / cyan — colours the ramp
  cannot produce); black and yellow corner markers.
- After the pattern's second presented frame, the
  visit scores **all 8 candidate mappings** (4
  portrait-store dihedral variants, incl. candidate
  0 = the B≤32 formula; 4 landscape-store variants)
  against the six solid centres + the two ramp
  monotonicity checks, and logs `FBMAP cand=%d
  blocks=%d/6 ramp=%d/2` per candidate plus
  `FBMAP chosen=%d proven=%d centres=...` (the
  chosen mapping's six centre reads, printed
  against the known wants — the coarse-dump
  evidence in the log itself).
- The arms phase then runs exactly as B32's visit
  (ship sample at frame 5, lvl0 sample at frame 5,
  session arm restored), with `probeSampleFramebuffer`
  reading through the chosen mapping; the
  `TEXPROBE-FB` header now states `mapping=%d
  proven=%d`. If no candidate wins cleanly, the
  visit still prints its samples flagged
  proven=0 — and per the B32 verdict's discipline,
  unproven FB numbers stay out of verdicts.

The calibration result itself is a property of the
device's framebuffer store, so it lands with the
hardware run: the FBMAP lines in Nate's log are the
proof, and the TEXPROBE-FB pair that follows them
is the mip-vs-base-level discriminator's first
trustworthy read.

## Item 3 — chunk 13: a void slot, convicted as an accounting artefact

Host census over `village1-trees.bin` + B32's log
(`jakp0-s2-log-1da0af6b.txt`):

- Chunk 13 is tree5's (tie) slot within=1; tree5's
  per-geo counts are **[2, 1, 1]** — at geo1 and
  geo2 the tree's payload is ONE chunk (chunk 12's
  segment carries the merged region; the
  converter's per-geo partitions are exact, per the
  B31 LOD data audit). Chunk 13 is a **void slot**
  at geo ≥ 1 by design.
- The log agrees, line by line: `LOD swap tree=5
  geo=2 chunks=1`, `geo=1 chunks=1`, then
  **`LOD swap tree=5 geo=0 chunks=2` followed by
  `VSINSTALL chunk=13 geo=0`** — it installed and
  drew the one time its tree visited geo0 — then
  `geo=1 chunks=1` freed it again, and the walk
  ended at geo=[4 2 2]. FINAL's 16/17 counts geo0
  slots resident; a void slot reads as a hole.
- Not starvation, not membership: chunk 13's AABB
  distance over the log's 320 sampled walk
  positions bottoms at **0.0 m** (the route walked
  through its footprint) and sits 1.7 m from the
  spawn — the wanted-set machinery never consulted
  distance because void slots are excluded before
  it, correctly: at the tree's geo, there is
  nothing to install. GEOMISS's 78 tiles fit the 4
  swap windows, not a starved chunk.

**Fix (accounting only, no behaviour change):** a
`VSVOID at entry geos:` line at LOD attach names
each void slot with its tree and geo (village1:
`13(tree5@geo1)`), and the VSTREAM STAT/FINAL line
now reports `void=%d` alongside `chunks=%d/%d` —
resident + void = full coverage, and a true hole
still shows as a shortfall.

## Item 4 — carried whole; gates

- The tree is B32's, copied; the diff is confined
  to the three items: main.c (item-1 installer
  tails + TEXUP witnesses, the FBMAP block + visit
  wiring, VSVOID + the void counter), texcache.c/.h
  (item-1 unification + the census fields).
  skin_asm.s / skin_opt.h byte-identical; every
  data bundle in the package byte-identical to
  B32's (package diff: CIA + .3dsx + config.txt
  only).
- Device build: clean link (warnings are B32's
  pre-existing strncpy set). CIA parse-back above.
- Host grid test: **ALL SETS EQUAL** (as B32).
- Host texcache test: output **byte-identical**
  between the B32 and B34 trees — byte-identity
  sections pass; the 10 pre-existing "reopen"
  failures appear on both trees in this
  environment, exactly as the B32 worklog recorded.
  No regression.
- Statedump: before = exactly 1 divergence (the
  synthetic short chain, texcache only); after =
  **0 divergences**, maxLevel ≤ highest copied
  everywhere, flush=1 on every path.
- Azahar smoke: attempted once (azahar-b34.sh,
  autofirst + autowalk village1, 240 s wall,
  evidence in spike2-b34/azahar-run/
  evidence-walk-20261205-174005). **STARVED — no
  harness log produced**, the B23–B32 pattern on
  this shared host (the environment still lacks
  the qt-config.ini seed; a hand-seeded minimal
  ini did not take effect as the sdmc pointer).
  The build ships on the host gates above;
  hardware is the verdict, as ever.

## Package

builds/jakp0-build34-sdcard.zip (79,778,746 B):
B32's sdcard contents with CIA + .3dsx replaced by
B34's and config.txt rewritten for B34 (defaults
only; the Build 34 section documents the lane).
Card: builds/TEST-CARD-BUILD34.md. Push paths
staged at repo-push/jak-build34.paths-nul (25
paths) — NOT pushed.
