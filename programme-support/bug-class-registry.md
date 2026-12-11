# Cross-Port Bug-Class Registry — Sam / Jedi Knight / Jak 1 (New 3DS)

Standing practice (Nate, Dec 4, 2026): *"make sure our ports don't have the
same bugs as one another once in a while."* Every root-cause conviction in
one port triggers a same-class audit of the other two, and this registry is
the scoreboard.

Seeded Dec 4, 2026 from: `programme-support/abi-audit.md`, Sam
`phase2/crash-analysis-build*.md` + `hardware-verdict-build*.md` +
`night-shift-1.md` + `patches/`, JK `phase2/crash-analysis-build*.md` +
`hardware-verdict-*.md` + `m3-*.md` + `m4-*.md` + `night-shift*.md`, Jak
`phase1/hardware-verdict-build5.md` + `crash-analysis-build13.md` +
`build22-*.md` + `night-shift-1.md`.

Extended Dec 4, 2026 with classes 43–72, mined from the **Pokémon
programme** (Platinum / SoulSilver-HeartGold / Black 2-White 2 — same
author, same hardware, years of hardware verdicts), under Nate's
explicit authorisation ("if there is anything the pokemon ports have
covered bug wise you can use that info too"). Pokémon sources:
`b2w2-3ds-port/` (`DEV-MEMORY.md`, `hardware-packet.md`,
`exit-path*.md`, `exp-path.md`, `audio-*.md`, `sfx-audit.md`,
`playdoh-diagnosis.md`, `hitch-audit.md`, `perf-round*.md`,
`battle-shear.md`, `battle-stereo-seams.md`, `stereo-geometry.md`,
`presentation-uniformity.md`, `tracks/settings-audit.md`),
`soulsilver-3ds-port/` (`reset-thread-leak-brief.md`,
`softreset-frame0-stall-brief.md`, `starter-reset-bugs-brief.md`,
`gts-*.md`, `nd-chain-brief.md`, `pokewalker-second-session-brief.md`,
`code-review-2026-10-29.md`, patches 0147–0179),
`port-deep-dive/{platinum,soulsilver,b2w2,differences}.md`, and the
dated memory logs. Pinball contributed no classes — its on-disk docs
are plan-stage only (Oct 28, 2026) and record no convictions.
Pokémon-origin entries are tagged "Pokémon programme" and grouped
after class 42.

## Status legend

- **FIXED** — root cause convicted and fix landed (build named).
- **PRESENT** — convicted (or strongly evidenced) in this port, fix
  directed / in flight / still open.
- **ABSENT** — audited or structurally inapplicable, with the evidence
  that settles it. Not a guess: a pointer is always given.
- **UNKNOWN** — the records do not settle it. The audit that would is
  named. UNKNOWN is a work item, not a shrug.

All per-cell dates are 2026-12-04 (the seeding audit) unless a build date
is given instead.

## Scoreboard

| # | Class | Sam | JK | Jak |
|---|---|---|---|---|
| 1 | Enum-size ABI mismatch | FIXED B16 | FIXED M4-3 | ABSENT |
| 2 | Texture row orientation / V-flip at upload | FIXED B11 (menu) · PRESENT-open (world fetch, §2) | FIXED M4-2 (M4) · PRESENT (harness) | ABSENT |
| 3 | Mip-chain overrun writes | ABSENT | FIXED B12 | ABSENT (inverse defect, guarded) |
| 4 | Texture byte-order (RGBA permutation) | ABSENT | FIXED B13 | ABSENT |
| 5 | GPU command-buffer accounting | FIXED B18 | ABSENT | ABSENT |
| 6 | Heap / memory-mode header & pool assumptions | ABSENT (RSF) | ABSENT (RSF) | CONVICTED B23 — the ~32 MiB clamp was the .3dsx/HB-launcher grant; CIA exheader reads 82,741,248 at level entry (2.61×) |
| 7 | stdio buffering eating evidence | ABSENT | ABSENT | PRESENT (fix spec'd B22) |
| 8 | Stack-size assumptions | ABSENT | FIXED B11 | ABSENT |
| 9 | Sub-8 / NPOT texture dimensions | FIXED B12 | ABSENT (padded) | ABSENT |
| 10 | Alignment faults from packed records | PRESENT (latent, netcode) | ABSENT | FIXED B14 |
| 11 | Clip-space depth fold vs PICA [−w, 0] | FIXED B8 | FIXED B6 | ABSENT |
| 12 | Texture-matrix default state (zero vs identity) | FIXED B10 | UNKNOWN | ABSENT |
| 13 | Frame/queue state desync (FrameBegin return, re-entry) | FIXED B4/B5/B7 | PRESENT (structural, unconvicted) | ABSENT |
| 14 | GPU-object state tracked outside authoritative state | FIXED B7 | FIXED B13 | ABSENT |
| 15 | Lazy-init load-order data loss | FIXED B7 | ABSENT | ABSENT |
| 16 | Silent load-failure swallowing | ABSENT | UNKNOWN | PRESENT (fix directed B22) |
| 17 | Fatal-error path routed to a discarded channel | ABSENT | FIXED B8 | ABSENT |
| 18 | Host-converter packing-order bug | ABSENT | ABSENT | FIXED B19 |
| 19 | u16 index wraparound | ABSENT | ABSENT (clamped) | FIXED B16 |
| 20 | Per-character data-treatment traps (scale/fold matrices) | UNKNOWN | UNKNOWN | FIXED B11–13 (standing trap) |
| 21 | Register-convention clobber in hand-written asm | UNKNOWN | UNKNOWN | FIXED B7 |
| 22 | Hard-coded content anchor in shared tooling | ABSENT | ABSENT | FIXED B15 |
| 23 | Failure-branch partial-allocation leaks | UNKNOWN | UNKNOWN | FIXED B20/B21 |
| 24 | Memory-pool accounting misattribution | UNKNOWN | UNKNOWN | CONVICTED B22 (budgets corrected) |
| 25 | PC-assumption resource pre-allocation | FIXED B17 | PRESENT (planning, unconvicted) | UNKNOWN |
| 26 | Fake TLS (process-global "threadlocal") | FIXED B16 | UNKNOWN | ABSENT |
| 27 | Unbounded GPU wait on main thread | PRESENT (fix in B19, unverified) | ABSENT | UNKNOWN |
| 28 | Residency-over-pool hard hang (Citadel) | ABSENT | ABSENT | PRESENT-open (unconvicted) |
| 29 | Staging-buffer overwrite of live data | FIXED B11 | ABSENT | ABSENT |
| 30 | NULL backend function-pointer dispatch | FIXED B16 | ABSENT | ABSENT |
| 31 | Data-side gating silently disabling a subsystem | PRESENT (verdict open) | ABSENT | ABSENT |
| 32 | Build identity / provenance discipline | FIXED B16 | UNKNOWN | FIXED B12 (procedural) |
| 33 | CPU memcpy into write-protected VRAM | ABSENT | FIXED B5 | ABSENT |
| 34 | Hand-written GL layer semantic drift | UNKNOWN | FIXED pre-B9 (×2) | ABSENT |
| 35 | Capability detection lies (stubs / unadvertised ext) | UNKNOWN | FIXED B8/B13 | ABSENT |
| 36 | NoMip textures built mipmapped (no demotion) | UNKNOWN | PRESENT (fix directed) | ABSENT |
| 37 | Present-path residue / cumulative present | ABSENT | PRESENT (unfixed) | ABSENT |
| 38 | Allocator freed-block reuse alias | UNKNOWN | PRESENT (hazard, unconvicted) | PRESENT (hazard, unconvicted) |
| 39 | Sub-image update leaving stale mips | ABSENT | PRESENT-latent | ABSENT |
| 40 | Parser scan-boundary assumption | ABSENT | FIXED B11 | ABSENT |
| 41 | Type-width symbol mismatch across TUs | UNKNOWN | FIXED (M2) | ABSENT |
| 42 | Draw-time texture fetch anomaly (unconvicted) | PRESENT-open (B23: first in-world eyes since B19 — Nate's photo of the frozen TFE intro frame shows per-face flat wedges, cyan/white/saturated yellow, on Hatshepsut's large surfaces while HUD/viewmodel render correctly; TEXCHK 384/384 clean and MIPCLAMP zero again, so uploads stay exonerated; the frame is a frozen mid-intro frame from a renderer entering the class-78 flood, NOT steady-state gameplay — symptom confirmed in B23, mechanism still unconvicted; discriminator scoped in `hardware-verdict-build23.md` §8: deepest-level readback vs source average + maxLevel=0 A/B) | PRESENT-open (tex 2097 floor; M4 menu branch mechanism classified M4-6 — VRAM-destination uploads land zeros at the recorded address; fix shipped in M5B1 (clamp + all-linear, 0 VRAM builds) and log-verified on hardware — eyes verdict on that run still open, no photo sent) | PRESENT-open (colour, B23+; B30: converter + upload EXONERATED by SELFLOG 16/16 ×2 — fault re-scoped to the sampling/TEV layer; B31: SELF 16/16 over full chains again, but the texmip A/B was never exercised (no Y toggle in the log) and TEXPROBE-FB produced zero lines (walk FB rejected on 240x400 portrait dims; flight visits died at frames=2) — eyes: symptom morphed rainbow → pale/dark shards under the new vstream install path, arrived textures read "starting to be proper" but too BRIGHT (lighting/bake filed as a separate item); prime suspect narrowed to sampling-state configuration at install; discriminator still owed, B32 must run it build-side. **B32 update:** the visit ran itself (frame-counted, both arms, FB captured) and SELF repeated 16/16 over full chains — but the FB values match neither arm's reference tables (four different-coloured solids' centres read identically 203040; the checker split reads 32334C in both arms vs 000000/7F7F7F expected): the portrait FB sample mapping does not land on the panels and has never been validated, so the A/B did not discriminate and mip vs base-level stays open; eyes (photo + 2 videos): Jak/cast palette-correct, world bright icy blue with dark navy shards on tfrag ground + shrub crowns; palette-4's measured bake (mean (0.147,0.145,0.205)) explains a cold cast, not the brightness or the surface selectivity — per-surface/sampling-state at install remains prime suspect; next: validate the FB mapping against a known full-screen pattern before any further A/B. **B34 update:** the statedump acquitted install-path state divergence and convicted a uniform absence — no installer ever flushed texture uploads (C3D_TexFlush now on every upload); on device, TEXUP receipts (1,894 lines) confirm state is a pure function of the record in all paths (one format bit 0x20 the host model missed), SELF 16/16 a fourth build. The FBMAP self-calibration failed stronger: all 8 mappings tie (1/6 blocks, 0/2 ramp) in all three visits and the six centre reads are one identical value (0B0E14) at six known colours — the sampled memory does not contain the presented pattern in any orientation; the question is now which buffer the FB sampler reads. FB pairs stay unproven; mip vs base-level OPEN. The flush's only witness is eyes: Nate — "jaks colors are getting better too!", the first positive eyes movement, under the ship arm throughout; directionally consistent, formally unconvicted — PRESENT-open) |
| 43 | Per-cycle worker-thread leak → slot starvation (Pokémon) | UNKNOWN | UNKNOWN | ABSENT |
| 44 | Exit-path teardown waits on a starved service (Pokémon) | PRESENT | PRESENT | FIXED B23 (voluntary path HW-proven; parked branch untested) |
| 45 | Shutdown refcount underflow breaking re-init (Pokémon) | UNKNOWN | UNKNOWN | ABSENT |
| 46 | ONESHOT signal collapse — lost wakeup (Pokémon) | UNKNOWN | UNKNOWN | ABSENT |
| 47 | Retail hardware-presence gate disabling a subsystem (Pokémon) | PRESENT (fix spec'd) | ABSENT | ABSENT |
| 48 | Stub return-value lies (Pokémon) | UNKNOWN | UNKNOWN | ABSENT |
| 49 | Audio coupled to frame rate (Pokémon) | UNKNOWN | ABSENT (no live audio) | ABSENT (no audio yet) |
| 50 | Tick-clamp discarding backlog after stalls (Pokémon) | ABSENT | ABSENT | ABSENT |
| 51 | Gated content consuming resources + polluting counters (Pokémon) | UNKNOWN | ABSENT | ABSENT |
| 52 | Re-implemented driver arithmetic drift — audio (Pokémon) | ABSENT | ABSENT (trigger set) | UNKNOWN (design-stage) |
| 53 | Voice-pool allocation policy / faithful-content ceiling (Pokémon) | UNKNOWN | ABSENT | ABSENT |
| 54 | Shared-budget starvation from a cap raise (Pokémon) | UNKNOWN | UNKNOWN | PRESENT (fix directed) |
| 55 | Retail fixed-pool exhaustion, session-cumulative (Pokémon) | UNKNOWN | UNKNOWN | ABSENT |
| 56 | Texture-cache key & eviction safety (Pokémon) | UNKNOWN | ABSENT | UNKNOWN |
| 57 | Synchronous streaming / save bursts on the game thread (Pokémon) | UNKNOWN | ABSENT (harness) | ABSENT (by design) |
| 58 | Save durability & write-path hazards (Pokémon) | UNKNOWN | UNKNOWN | ABSENT (no saves yet) |
| 59 | Config-default drift — copied defaults table (Pokémon) | UNKNOWN | ABSENT (harness) · UNKNOWN (M4) | PRESENT |
| 60 | Settings wiring & applied-state gates (Pokémon) | UNKNOWN | ABSENT (harness) · UNKNOWN (M4) | UNKNOWN |
| 61 | Fix eaten by regeneration of generated/staged files (Pokémon) | FIXED B16 (instance) | UNKNOWN | ABSENT |
| 62 | Link inputs missing as prerequisites — stale binary tested (Pokémon) | ABSENT | PRESENT (latent) | ABSENT |
| 63 | Release-build elimination of diagnostics (Pokémon) | ABSENT | UNKNOWN | FIXED B12 (procedural) |
| 64 | Vacuous build gates — checks that cannot fail (Pokémon) | UNKNOWN | UNKNOWN | UNKNOWN |
| 65 | Shim return-convention inversions (Pokémon) | ABSENT | ABSENT | ABSENT |
| 66 | Instrumentation-induced defects (Pokémon) | UNKNOWN | UNKNOWN | UNKNOWN |
| 67 | Log rotation / exit classification destroying failure logs (Pokémon) | ABSENT | ABSENT | PRESENT (fix spec'd) |
| 68 | Partial-coverage guards — one of N equivalent sites (Pokémon) | UNKNOWN | UNKNOWN | UNKNOWN |
| 69 | Fixed geometry-buffer overflow on largest content (Pokémon) | ABSENT | UNKNOWN | ABSENT |
| 70 | Garbage-vertex CPU stall — UNCONVICTED in origin (Pokémon) | UNKNOWN | UNKNOWN | UNKNOWN |
| 71 | Per-primitive stereo disparity shear (Pokémon) | ABSENT | ABSENT | ABSENT |
| 72 | Produced-vs-displayed frame gap + dishonest counters (Pokémon) | UNKNOWN | ABSENT | ABSENT |
| 73 | Declared-vs-granted core affinity — mask readback semantics | FIXED B22 (raw svcCreateThread probes: core 1 GRANTED rc=0 ran=1, core 2 GRANTED rc=0 ran=1 — both cores, unlike Jak; workers=2 ran every preload; mask logged record-only, never interpreted) | UNKNOWN | PRESENT (resolved B26: raw svcCreateThread — core 2 grantable, core 1 refused; mask edits alone never granted) |
| 74 | Replacement-path bookkeeping divergence (hand-replicated stock/dictionary bookkeeping in a new entry path) | FIXED B22 (both hardware preloads completed end-to-end: 77/77 + 186/186 TFE, 53/53 + 109/109 TSE, failed=0, zero SANITY rejections; workers=0 fallback is the verbatim pre-B21 serial body by construction; dump 33 did not recur — stays associated/unproven, weakened) | ABSENT | ABSENT |
| 75 | Frontend render-branch desync at a mode transition (view-branch predicate in frontend globals disagrees with the session/computer state after a transition; fallback branch paints a solid background indefinitely) | PRESENT B22 (NETRICSA polled exit proven, then the frontend latched into its C_dGREEN "bcg fill" branch — solid green over a live session; `hardware-verdict-build22.md` §5); B23 unexercised — no computer-on occurred in either run (TFE's invoke was drained by the now-working skip-drain; TSE died at session start), so the swallow never armed and the green screen neither recurred nor was cleared (`hardware-verdict-build23.md` §7) | UNKNOWN | UNKNOWN |
| 76 | Retail-name library aliasing in combined builds (two libraries share one shipped DLL name; name-based resolution ignores the active flavour) | FIXED B23 (flavour-first resolution at the DoOpen choke point; hardware LIBRES proof `Entities→EntitiesMP`, `Game→GameMP` under flavour=tse, and TSE's world load completed end-to-end — 926 entities, the B22 throw absent, game-on reached; `hardware-verdict-build23.md` §2. The silent-misresolution half is not separately acquitted per-class — it is the named suspect inside class 77) | ABSENT (no combined titles) | ABSENT (no combined titles) |
| 77 | Session-start entity-filter null destroy in combined builds (session-start spawn-flag filter destroys entities through class-side function pointers that the combined build's registration never populated) | PRESENT B23 — CONVICTED (TSE died seconds after game-on: PC=0, LR in `CWorld::DestroyEntities` at its `CEntity::Destroy()` call, stack `FilterEntitiesBySpawnFlags` ← SAMMP `CGame::NewGame` ← `StartSinglePlayerGame`; the null transfer is a tail jump inside the destroy path — a class destroy-dispatch pointer is null for at least one MP class; first-exercised in B23 because B22 died before entity creation; dump 35, `hardware-verdict-build23.md` §1/§2) | UNKNOWN | UNKNOWN |
| 78 | Draw flood without frame completion at a session transition (the main loop keeps drawing/submitting while endframes stop completing; the staging ring rewinds repeatedly and the GX command queue fills against a GPU that has stopped retiring work, ending in libctru's queue-full svcBreak guard) | PRESENT-open — took BOTH B24 runs (TFE after the skip-drain; TSE in early play with NO drain/computer antecedent — the common frame is the session-opening phase; `hardware-verdict-build24.md` §3). B24's watchdog never narrated the terminal floods: it watched a counter the budget force-cycle also increments, so resets masqueraded as completions, and its latch logged no close. B25 (patch 32): watchdog on an engine-only endframe counter, episode OPEN/CLOSE logging, last-stall in the heartbeat, 48-entry frame-event ring dumped at episode open. Cross-port staging audit in the same build CONVICTED Sam's mid-frame ring rewind of the JK staging-lifetime class (its "sync" polled vblank counters — a display tick, not GPU completion) and replaced it with a submit + bounded gxCmdQueueWait drain fence; forced (unfenced) rewinds are now counted/logged. Prime mover still open — the busy-wait sub-state (ranked #1) is the instruments' question | UNKNOWN | UNKNOWN |
| 79 | Combined-build asset-presence assumption (code unconditionally force-loads assets from BOTH sibling titles' trees; the set belonging to the non-session flavour is absent from the session's data root, the load leaves the object dataless without an error, and an unchecked dereference of the result aborts) | CONVICTED + FIXED B27 — `CWorld::ObtainMapData` (GameMP/Map.cpp) force-loads both encounters' NETRICSA map icons and calls `CTextureData::Force` on each `GetData()` with no NULL check; in a TFE session the SE icons (`TexturesMP\Computer\Map\…`) don't exist in the TFE root, `SetData_t` leaves them dataless, and Force dereferences NULL (B26 hardware dump 36: PC = Force entry, r0 = NULL, FAR 0x60; mirror exposure in TSE sessions — B23's 158 failed FE-icon opens). Fix (patch 34): every Force in ObtainMapData routed through a NULL guard that skips a dataless texture and logs the missing icon + session root once (`SAM3DS B27 MAPICON missing …`); all 37 call sites (13 SE icons + PathDot + 4 SE backgrounds + 15 FE icons + 4 FE backgrounds) | OPEN-check (audit owed: any code path that unconditionally touches assets from a sibling title's tree — JK ships Academy only today, so the exposure is latent until Outcast content lands; audit when JO data arrives) | OPEN-check (audit owed: the harness loads per-level bundles from one game's data only — no sibling-title union exists today; audit if a combined/multi-game Jak title is ever built) |
| 80 | Toolchain drift across machines (the same source links against a different libctru/citro3d/devkitARM on each builder; library behaviour differs, the emulator cannot see it, and the first symptom is a hardware crash before `main()`) | CONVICTED + FIXED B38.1 — B38.0 (built on the Grok box against pacman libctru 2.7.0) died at launch in `__system_allocateHeaps` (svcBreak; Luma dump: lr one past the app-heap `svcControlMemory`, r3 = 0x09089000 = 144.5 MiB): 2.7.0's auto split is `remaining - 32 MiB` with no clamp to the 96 MiB heap window; B36 was built where libctru carried upstream 5290d64 (2026-10-23, post-2.7.0). Fix: build against master libctru 0347d0d + citro3d 9f21cf7 (every libctru/citro3d symbol size then equals B36's) AND a link-time `--wrap` that pins B36's exact split (heap 96 MiB, linear remaining−96 MiB) — `build38_1-worklog` section | PRESENT-unaudited (shares `/workspace/devkitpro` libctru 2.7.0 on this box; audit: for every CIA built here, compare `__system_allocateHeaps` against the clamped form — `cmp rX,#0x6000000` — and any exheader >96 MiB app-memory) | UNKNOWN (audit: which libctru each shipped Sam/JK build linked; same `nm -S` size diff against the last hardware-proven ELF) |

---

## Class entries

### ABI & data layout

**1. Enum-size ABI mismatch**
*What:* toolchain default on devkitARM is 1-byte enums (C and C++); any
reader/writer assuming 4-byte enum stores corrupts adjacent fields.
*Signature:* heap corruption with migrating death points on an identical
input file; freed pointers that are suspiciously aligned; "headers"
containing bulk data. Sam's five-build "sprayer" saga.
*Origin:* Sam, convicted Build 16 (`patches/22-build16.md` §1:
`ReadProperties_t` 4-byte stores into ten 1-byte `CTrigger` enum fields
stomped `m_strMessage`'s pointer low byte).
- Sam — **FIXED B16**: `-fno-short-enums` in the N3DS CMake branch, full
  rebuild; probe `sizeof(EventEType)` 1→4, hardware-proven B17/B18.
- JK — **FIXED M4-3**: was PRESENT (abi-audit JK-1/JK-2b: DWARF
  `DW_AT_byte_size:1` in shipped objects; whole-struct `write<>` of
  `playerState_t`/`saberInfo_t` at the savegame boundary vs a 4-byte-enum
  desktop fixture). Flag-day landed in M4BOOT3 — flag verified in
  `phase2/m4/Makefile:33` and every harness Makefile (`build-m4-3.sh` §5).
  Still owed: rung-5 proof (ARM load of `auto_t1_inter.sav` + layout
  probe) — no save-compat verdict yet.
- Jak — **ABSENT**: pure C harness, zero `enum` tokens, no struct cast
  over file buffers; J3DT parsed by explicit `rd32()` offsets
  (abi-audit JAK-1). Re-audit trigger: transpiled GOAL C first linking
  into the .3dsx (host backend enums are width-pinned).

**10. Alignment faults from packed records**
*What:* file formats store records packed with no padding; a compiler
that fuses a copy into an aligned vector load (`vldr`) faults on ARM11
where scalar loads would have survived — so the bug is latent until a
recompile changes codegen.
*Signature:* data abort, DFSR alignment fault (0x1), in a loader's matrix
copy; appears after an unrelated recompile of identical source.
*Origin:* Jak, Build 13 crash → fixed Build 14 (`crash-analysis-build13.md`:
J3DA joint matrices at file offsets ≡1 mod 4; majority of joints
misaligned in every cast file).
- Sam — **PRESENT (latent, netcode/diff family only)** (sweep audit
  2026-12-04, `audit-class10.md`). The named hot loaders are clean:
  `.wld`/`.tex`/save parse via `CTStream` (`Read_t` = memcpy/`fread`
  into aligned live fields); the ZIP reader's `#pragma pack(1)` structs
  (`Unzip.cpp`) are never buffer-cast; `BrushImport.cpp:211` proven
  aligned-by-construction; no Sam dump shows DFSR 0x1 (analysed dumps
  are 0x100E/0x5/0x805). Three live unaligned-cast sites, all in
  multiplayer/session paths unexercised by single-player hardware
  tests: **S-1** UDP packet header, `Network/CPacket.cpp:129–164`
  (duplicated in `Packet.cpp`) — `*(ULONG*)` at packet-buffer +1
  (exactly Jak's ≡1 mod 4), live receive path
  (`CommunicationInterface.cpp:1325`); Build 18 ELF codegen is scalar
  today — the latent "scalar survived" state. **S-2** ack array,
  `Network/ClientInterface.cpp:418,565` — `ULONG*` at ≡3 mod 4,
  loop-dereferenced. **S-3** session diff scan, `Network/Diff.cpp:96–131`
  — byte-scan testing `*(ULONG*)pub`, every residue reachable (tooling
  only). Fix spec: memcpy-stage each header/ack field, both packet
  files; memcpy/memcmp probes in the diff scan; no wire-format change.
- JK — **ABSENT** (sweep audit 2026-12-04, `audit-class10.md`).
  Settled by arithmetic + a real-asset census: every record size in
  MD3/BSP/GLM/GLA is ≡0 mod 4; parsing Nate's retail pk3s found 57
  BSPs with 0 misaligned lump offsets, 595 MD3s with 0 bad offsets,
  193 GLM/GLAs with all struct offsets ≡0 mod 4; the sub-4 records
  (3-byte `mdxaIndex_t`, 14-byte `mdxaCompQuatBone_t` pool at ≡0/2
  mod 4) are consumed only at their own alignment (byte-wise /
  `unsigned short*` via `MC_UnCompressQuat`), confirmed scalar `ldrh`
  in the Build 16 ELF. Watch-notes (not PRESENT): a future consumer
  casting the comp pool to `int*`/`float*` would reopen the class,
  and misaligned offsets in a hostile mod file would be undefended —
  retail assets are uniformly aligned.
- Jak — **FIXED B14**: invbind + frame matrices staged via `memcpy` into
  aligned buffers; rest of loader audited; hardware-proven (13 chars).

**20. Per-character data-treatment traps (scale / fold matrices)**
*What:* character data carries constant matrices that look like pose data
but aren't (or, inversely, a real scale that looks like a trap). Applying
or ignoring them uniformly scales/flips characters.
*Signature:* one character giant/shrunk/flipped while siblings are fine;
bind-pose measurements disagree with in-game size by a constant factor.
*Origin:* Jak, Builds 11–13 (Samos `diag(1.5)`, evilplant `diag(6)`,
Jak's `diag(1.4)` proven REAL; invmain folds flipping Keira/explorer
~176°, pitching yakow 104.6°).
- Sam — **UNKNOWN**. No skeletal-follower analog audited. Audit: check
  Sam model/anim data paths for constant-matrix treatment assumptions
  before any model-heavy level ships.
- JK — **UNKNOWN**. Ghoul2 frame data has per-model treatment surface;
  never audited for this class. Audit: review Ghoul2 frame/palette
  construction for assumed-vs-measured per-model transforms.
- Jak — **FIXED B11–13, standing trap class**: per-character
  `apply_mtx` / `fold_invmain` flags, measured per character, never
  assumed (`lane-anim-worklog.md`; citadel cast all `apply_mtx=false`).

**21. Register-convention clobber in hand-written asm wrappers**
*What:* inline-asm wrappers that install a register (r10/sl) before
moving operands let the compiler allocate an operand into that very
register — the argument is destroyed before the call.
*Signature:* wrong-argument calls from a minority of call sites; source
reads correctly; failure depends on register allocation, so it moves
between builds.
*Origin:* Jak Spike 1 (GOAL call wrappers), fixed Build 7 with real
AAPCS trampolines (`goal_trampoline.s`); sibling conviction: under-
declared VFP clobbers d8–d15 at all five asm sites.
- Sam — **UNKNOWN**. Audit: grep the Sam tree + CTR glue for inline asm
  and hand-written wrappers; check clobber lists.
- JK — **UNKNOWN**. Audit: same grep over the GL layer and harness
  trees (skinbench-era asm included).
- Jak — **FIXED B7**, hardware-proven ALL-PASS (`lane-a-worklog.md`,
  `phase0-exit-report.md`).

**41. Type-width symbol mismatch across translation units**
*What:* a type that is one width on x86 is another on ARM EABI
(`int32_t == long`), so a definition silently fails to satisfy its
declaration — an upstream bug invisible on desktop.
*Signature:* link/runtime behaviour that differs between desktop and ARM
builds of identical source; missing or wrong-symbol definitions.
*Origin:* JK M2 (`G2_API.cpp` `int*` vs `G2.h` `qhandle_t*`), fixed by
M2 PATCH 02 in the Build 7 tree.
- Sam — **UNKNOWN**. Audit: cross-check `.es`-generated headers against
  their implementations for width-sensitive pointer types.
- JK — **FIXED (M2)**, `work-log.md` M2 section.
- Jak — **ABSENT**: single C harness family; host converters verified
  by byte-exact census gates.

### Textures & GPU submission

**2. Texture row orientation / V-flip at upload**
*What:* PICA's tiled layout samples the t axis from the far end vs GL's
row order; uploading rows verbatim renders textures mirrored/upside
down. The fix belongs at upload staging, and its *scope* (which paths)
is the trap — JK's identical code was correct in the harness only
because id Tech 3 feeds bottom-first data.
*Signature:* UI/text legible but mirrored, or a splash/logo upside down
with glyph shapes individually inverted while line order is preserved.
*Origin:* Sam menu (Build 10 symptom, fixed Build 11 t-axis row
reversal in `CTR_SwizzleLevel`); independently JK M4 splash (fixed
M4-2, `JKA_GL_FLIP_UPLOAD_ROWS`).
- Sam — **FIXED B11 (menu/UI path)**, hardware-proven (menu legible,
  unmirrored). **PRESENT-open (world path, re-characterised):** the
  Build 18 photo's flat single-colour faces match no bound texture's
  texels — upload content exonerated, defect is downstream in draw-time
  fetch; see class 42. A V-flip-class discrepancy in swizzle-write vs
  Morton readback (ORIENT staged corners) is assigned to that
  investigation (`build19/texture-engine-investigation.md`).
- JK — **FIXED in M4 (M4-2, hardware-proven)**: flip is a single choke
  point (`uploadStagedLevel()`, `gl_texture.c:487-500`), proven *global*
  not cinematic-only — every real upload path flips exactly once
  (`m4-3-flipscope.md` §7). **PRESENT in harness builds**: the gate is
  M4-only, harness builds compile it OFF (inverted); world orientation
  in harness builds remains an open question. Latent sibling H4: silent
  unflipped fallback if the flip buffer's malloc fails (no log, no
  occurrence on record).
- Jak — **ABSENT**: no runtime flip exists; orientation is baked in at
  host conversion (`fr3_to_tex.cpp`), device transfer runs
  `GX_TRANSFER_FLIP_VERT(0)` (abi-audit JAK-4). Jak's packing-order
  conviction is class 18, not this one.

**3. Mip-chain overrun writes**
*What:* uploading more mip levels than citro3d allocated (its chain
stops at the 8×8 tile floor) writes level bytes into neighbouring
textures in linear memory.
*Signature:* a texture (often the lightmap) corrupted by another
texture's tail; red/static smears that move with allocation order.
*Origin:* JK Build 12 (122 unchecked `C3D_TexLoadImage` writes).
- Sam — **ABSENT (checked, exonerated)**: chain length follows
  citro3d's own rule (`renderer-design.md` "hard 6" #2); the swizzle-
  overrun suspect was hardened in Build 4 (bounds + `C3D_TexCalcLevelSize`
  cross-check + 64 B tail canary) and the canary never fired across the
  whole load audit (`crash-analysis-build11.md` §4).
- JK — **FIXED B12**: layer drops beyond-chain levels (`gl_texture.c`).
  Recorded honestly: the fix did *not* cure the Build 12 photo — the
  overrun was real but wasn't the smear (`m3-ladder-mining.md`).
- Jak — **ABSENT (inverse defect, guarded)**: Jak generates full chains
  host-side; the audited mismatch runs the other way — citro3d's chain
  formula *under*-allocates vs stored bytes (−15,424 B over village2's
  737 textures) and the loader stops copying on size disagreement
  (`texcache.c:150-156,165`); citadel sweep found zero level-0
  mismatches across 1,216 + 737 records (`build22-citadel-audit.md` §2).

**4. Texture byte-order (RGBA channel permutation)**
*What:* PICA `GPU_RGBA8` texels are [A,B,G,R] in memory; feeding GL
order [R,G,B,A] makes every texel's "red" its alpha (255) and its alpha
the red channel.
*Signature:* uniform red wash over textured surfaces + alpha speckle/
static where alpha should be opaque. Permutation-invariant test
textures (white + alpha ramp) cannot detect it — JK's Build 9
"exoneration" was void for exactly that reason.
*Origin:* JK, fixed Build 13 (`convertPixels` now emits reversed order;
`m3-noise-hostcheck.md`).
- Sam — **ABSENT (checked on hardware, never fired)**: conversion loop
  writes ABGR order; Build 10 photos show correct colours; ORIENT probe
  corners decode as authored in the Build 18 log.
- JK — **FIXED B13** (also applied to the 5551/4444 branches).
- Jak — **ABSENT**: ETC1 colour path reproduces the FR3 source exactly
  under the intended decode; `TEXTURE-SPEC.md` §2 documents the
  `8_8_8_8_REV` word layout as a handled trap and RGBA8 fallbacks are
  written in A,B,G,R order. The ETC1A4 defect is class 18 (spatial
  nibble placement — alpha *values* were intact), not a permutation.

**5. GPU command-buffer accounting**
*What:* if the budget that protects the GPU command buffer counts
anything other than what actually fills it (queue submissions instead
of draws), a draw-dense frame fills the buffer to the word and
libctru's own guard panics.
*Signature:* `svcBreak` from `GPUCMD_AddInternal` (`gpu.c:28`) after
long, healthy sessions, at a view change / draw-dense moment — not at a
reproducible code path.
*Origin:* Sam, Build 17 death at ~frame 7,500 (`crash-analysis-build17.md`:
Build 5's GX budget counted queue submissions; `ctr_DrawElements`
booked none; buffer within 2 words of the end).
- Sam — **FIXED B18**: `CTR_GxBudgetCheck` tests live
  `gpuCmdBufOffset` vs a 75% high-water mark → `C3D_FrameSplit(0)`;
  per-draw booking in the heartbeat. Hardware-verified: session peak
  6,416/262,144 words (2.4%), splits=0, no panic.
- JK — **ABSENT (checked)**: accounting is per-submit
  (`jkaBackend_Submit` → `drawChunks` → `C3D_DrawArrays`, ~35–45
  `GPUCMD_Add` per submit); 1,609 frames clean; the flush audit rates
  the overflow mechanism DEAD for this layer
  (`m3-ghoul2-flush-audit.md` §3.4).
- Jak — **ABSENT (no incident on record)**: no manual accounting
  exists to overflow — fixed `C3D_DEFAULT_CMDBUF_SIZE` (262,144 B)
  through citro3d, flights to 1,801 frames with no overflow. Caveat:
  citro3d command-buffer growth on frame 0 is an *unproven* candidate
  in the still-open Citadel hang (class 28); Build 22 instrument I-5
  (frame-0 brackets) is the audit that would settle it.

**9. Sub-8 / non-power-of-two texture dimensions**
*What:* citro3d validates each texture axis as power-of-two *and*
≥ 8 (proven from `C3D_TexInitWithParams` disassembly); engines ship
1×1, 8×1, 1×4 textures that are then silently dropped.
*Signature:* hundreds of `C3D_TexInit failed` lines in one load;
missing textures with no other error.
*Origin:* Sam, Build 11 run (315 failures in one Hatshepsut load).
- Sam — **FIXED B12 (texpad)**: NPOT→POT padding extended so any axis
  < 8 is raised to 8 with edge-clamped staging (UV 0..1 unchanged);
  zero TexInit failures in Builds 12–14 logs.
- JK — **ABSENT as a fault (handled by padding)**: `padToPow2()`
  edge-replicates NPOT up to POT with a floor of 8 before any
  `C3D_TexInit*` (`gl_texture.c:422-443,810-813`); `R_CreateImage`
  fatals on NPOT upstream so layer dims never diverge. Flagged sibling,
  never convicted: sub-8 mip levels are staged raw/unswizzled.
- Jak — **ABSENT (by construction)**: host converter stores level-0 at
  `next_pow2(src)` with min 8 (hence multiples of 8) and every mip
  padded to `max(8,w)` rounded to a multiple of 8, edge-clamped
  (`textures/TEXTURE-SPEC.md`).

**11. Clip-space depth fold vs PICA [−w, 0]**
*What:* GL clip z is [−w, w]; PICA's is [−w, 0]. Folding depth with
GL assumptions (or sign-flipped fold constants) z-clips everything;
only GX clears show.
*Signature:* flawless log, solid clear-colour screen; or geometry
present but every textured triangle clipped while the menu (2D path)
works.
*Origin:* convicted independently in both GL ports — Sam Builds 6–7
(`ctr_SetOrtho` fold constants exactly sign-flipped), JK Build 5
(`uploadMvp` z-fold targeted [0,1] with near at +1, plus a transpose
and a wrong tilt permutation).
- Sam — **FIXED B8** (fold signs flipped; CLIPLOG z/w = −1000 as
  required).
- JK — **FIXED B6** (`jkaClipRows()`; Nate: "all visable").
- Jak — **ABSENT**: no GL projection layer; hardware flights render
  correct geometry across four levels.

**12. Texture-matrix default state (zero vs identity)**
*What:* GL defaults the texture matrix to identity; an engine that
only sets it for some paths (Sam: terrain only) leaves the backend's
zero-initialised static in place for everything else → projective
divide by zero → all textured draws degenerate while untextured draws
are immune.
*Signature:* geometry fine, textures invisible/black; the split
between textured and untextured draws is the tell.
*Origin:* Sam, Builds 6–9 green/black era; fixed Build 10
(identity-init at driver state reset; TEXMTXLOG read-back perfect).
- Sam — **FIXED B10**.
- JK — **UNKNOWN**. Audit: check the GL layer's texture-matrix state
  initialisation and which engine paths set it, against the Sam
  pattern (a state block that is only written by one content type).
- Jak — **ABSENT**: no texture-matrix state exists in its pipeline
  (textures baked host-side, drawn with explicit UVs).

**14. GPU-object state tracked outside the authoritative state**
*What:* bind/handle bookkeeping kept in a side array instead of the
state struct the change-detector compares — so bind-only changes never
re-trigger emission, and deleted handles are never invalidated.
*Signature:* draws sampling the *previous* texture; "bind unresolved"
on deleted names; bugs that depend on what was drawn before.
*Origin:* convicted in both GL ports — Sam Build 7
(`ctr_DeleteTexture` never reset the caller's handle to NONE), JK
Build 13 (bound names in `jkaTexBound[]` outside the 424 B `JkaState`
memcmp, so texture-only changes never re-triggered `emitState`).
- Sam — **FIXED B7** (patch 13).
- JK — **FIXED B13**: submit change-test now includes both units'
  bound names (`gl_core.c`).
- Jak — **ABSENT** (sweep audit 2026-12-04, `audit-class14-jak.md`;
  current tree `spike2-b22`, evict/bind logic byte-identical across
  b17–b22 texcache copies). All eviction funnels through
  `entry_evict` (`texcache.c:187-202`), which severs the mapping
  first (`remap[local_id] = -1`, guarded), then deletes the texture
  and flips `initialised=false` **in the entry itself** — no
  caller-held handle exists to go stale (the Sam B7 shape). The draw
  path has **no bound-texture cache at all**: `bindDrawTexture`
  (`main.c:1049-1053`) re-resolves through the authoritative remap
  on every draw, keyed by texture identity `(bundle slot, local_id)`,
  never by pool slot or pointer (the JK B13 shape is impossible);
  eviction can only trigger inside install/resolve, never between
  bind and draw. Hardening note: `texcache_get` trusts the remap
  invariant without re-verifying the entry — it holds because every
  freeing path clears the remap in the same breath; a future
  eviction path outside `entry_evict` is where this class could
  re-enter. Adjacent unexamined question (different class): an entry
  drawn earlier in a frame can be evicted by a later same-frame miss
  while citro3d commands may be deferred — a GPU-lifetime question,
  not stale bind bookkeeping.

**18. Host-converter packing-order bug**
*What:* a host-side converter packs sub-element data in the wrong
order inside a block (here: ETC1A4 alpha nibbles written row-major,
high-nibble-first; PICA expects column-major sequence, low-nibble-
first) — colour untouched, alpha transposed per 4×4 block with
adjacent-pair swaps.
*Signature:* cutout/fade textures look blocky or wrong in a regular
4×4 pattern while opaque colour is perfect; witness decode RMSE ~0
intended vs ~100 as-shipped.
*Origin:* Jak converter (`fr3_to_tex`), convicted by witness audit
(`textures/etc1a4-alpha-audit.md`: VERDICT SWAPPED, 65,536/65,536
witness pixels).
- Sam — **ABSENT**: no host converter; textures come from game data
  at runtime.
- JK — **ABSENT**: no host converter; runtime JPEG/TGA decode.
- Jak — **FIXED**: `encode_level()` ETC1A4 branch rewritten, all six
  bundles re-issued (1,275 ETC1A4 textures), first shipped Build 19;
  bundles loaded/flown on hardware (eyes verdict on the rendering
  still Nate's, open).

**29. Staging-buffer overwrite of live data**
*What:* a shared staging ring/buffer rewinds into data that is still
live for the current draw (Sam: index allocation landing on just-
staged vertices).
*Signature:* intermittent geometry corruption tied to buffer fill
level, worst in draw-dense frames.
*Origin:* Sam, fixed Build 11 (`CTR_StageEnsure()` reserves the
combined footprint before staging; `patches/17-build11.md` §3).
- Sam — **FIXED B11**.
- JK — **ABSENT**: per-submit chunking into a linear VBuf; no shared
  ring exists (`m3-ghoul2-flush-audit.md`).
- Jak — **ABSENT**: draws bind in place from linear buffers; no
  staging ring.

**33. CPU memcpy into write-protected VRAM**
*What:* swizzling/uploading by CPU `memcpy` directly into a `C3D_Tex`
image in VRAM, which the port's own RSF maps CPU read-only.
*Signature:* data abort, DFSR 0x80D, FAR inside VRAM, log ending
right after capability/init lines.
*Origin:* JK Build 4 GL smoke crash.
- Sam — **ABSENT**: staging is heap-based with `C3D_TexLoadImage`
  from the start (`renderer-design.md`; Build 4 hardening audited
  the staging path, no VRAM-memcpy fault on record).
- JK — **FIXED B5**: heap staging buffer + `C3D_TexLoadImage` only
  (DMA for VRAM, memcpy for linear).
- Jak — **ABSENT**: texcache installs via `C3D_TexLoadImage`
  throughout.

**36. NoMip textures built mipmapped (no demotion path)**
*What:* the layer decides mip allocation from the slot's *default*
min filter at TexImage time; a later `GL_LINEAR` setting only
promotes, never demotes, and a bind-time re-assert re-pins maxLevel —
so NoMip textures (font atlases) are mip-sampled anyway, and glyph
coverage (in alpha) box-dilutes at LOD ≈ 2.
*Signature:* font glyphs as solid slabs with faint ghosts; text
present but unreadable while world textures are fine.
*Origin:* JK M4 menu text (`m4-3-textslab.md` §5).
- Sam — **UNKNOWN**. Audit: review the CTR wrapper's min-filter /
  maxLevel handling for UI and font textures against this pattern.
- JK — **PRESENT**: convicted, fix directed (§7 of the audit) but
  NOT landed — M4-3 was census-only.
- Jak — **ABSENT**: mip chains are baked host-side per texture; no
  runtime filter-demotion surface exists.

**37. Present-path residue / cumulative present**
*What:* a frame that never clears leaves the presented buffer
cumulative — earlier stages (a loadscreen's progress fill) stay on
the panel under later content.
*Signature:* a UI element from an earlier phase (JK: the yellow bar
= the host loadscreen's 88% progress fill) persisting into the menu;
menu art submits present in the stream but not reaching the panel.
*Origin:* JK M4 (`m4-3-yellowbar.md`).
- Sam — **ABSENT**: present path hardware-proven through the Build
  17/18 sessions (Sam's present defect was class 13, fixed).
- JK — **PRESENT, convicted, not fixed**: persistence localised to
  the still-open present-path anomaly (client/submit census
  exonerated; fault at/below emit/sample/present). An off-switch
  exists (`M4_LOADSCREEN_DRAW 0`).
- Jak — **ABSENT**: flights present correctly across all verdict
  records (the Citadel static is class 28's symptom, not present-path).

**39. Sub-image update leaving stale mips**
*What:* `TexSubImage2D` re-uploads level 0 only; a mip-filtered
target then shows the pre-update frame at LOD > 0.
*Signature:* updated textures that look right up close and stale
from a distance. Latent wherever sub-updates meet mip filters.
*Origin:* JK M4 audit (`m4-3-flipscope.md` H3).
- Sam — **ABSENT**: uploads are whole-level; no sub-image path on
  record (`renderer-design.md`).
- JK — **PRESENT-latent, recorded**: not live — both cinematic
  routes force `GL_LINEAR`; self-heals on filter promotion.
- Jak — **ABSENT**: whole-texture installs only; no sub-image
  updates.

**42. Draw-time texture fetch anomaly (unconvicted)**
*What:* texture bytes, allocation, GPU struct fields, and live memory
all verify perfect at draw time — yet the sampled picture is wrong
(flat single colours per face in Sam; rainbow static on one floor
texture in JK). Everything upstream of the GPU is exonerated in both
ports; the fault, if it survives, lives at/below register-level
sampling state.
*Signature:* per-face flat colours or single-texture static with
100% checksum/struct agreement; emulator does not reproduce.
*Origin:* JK tex 2097 (`textures/rift/floor1b`), Builds 12–16;
Sam world path, Build 18 photo.
- Sam — **PRESENT-open**: upload content exonerated
  (`hardware-verdict-build18.md` Q2); Build 19 carries a 3-seam
  FNV/CRC checksum bracket (post-FRMS / at-upload / at wrapper
  capture) and the scene-path fetch audit is pending
  (`build19/texture-engine-investigation.md`). B22 added no new
  evidence: TEXCHK clean (384 lines/run, zero mismatches),
  MIPCLAMP zero, first-view WORLDCLIP staged == source on
  sampled faces — but no world photo was sent and the class-75
  green screen cut the run's in-world eyes short. **B23
  update (`hardware-verdict-build23.md` §8):** first
  in-world eyes since B19 — Nate's photo of the TFE run
  frozen in the Hatshepsut intro shows per-face flat wedges
  (cyan, white, saturated yellow) on the vista's large
  surfaces while HUD, viewmodel and subtitle render
  correctly; TEXCHK clean again (384 lines, zero
  mismatches, both runs) and MIPCLAMP zero again, so the
  upload side stays exonerated and the clamp instrument
  never firing means deepest-level sampling, if real, does
  not travel the instrumented clamp path. Weighed
  honestly: the frame is a frozen mid-intro frame from a
  renderer already entering the class-78 flood — it
  confirms the symptom persists in B23's in-world
  rendering, it is not steady-state gameplay evidence, and
  it does not separate deepest-mip sampling from per-face
  UV collapse or chain addressing. Discriminator scoped
  (verdict §8): deepest-level readback of named world
  textures vs the source average and the photo's wedge
  colours; a maxLevel=0 A/B with the same intro photo as
  the card; per-face UV census if the two split wrong.
- JK — **PRESENT-open**: log side closed in Build 16 (FLOORLOG 40/40
  DATA-MATCH, TEXLIVE 120/120 MATCH, tex2d=1 10/10) but no eyes
  verdict — the next passing look on a future build decides; if
  static persists, decision-table row 3 fires (register-level
  capture). Note: `m4-3-textslab.md` §5.2 re-opened one sub-item —
  Build 14's "LOD exonerated" inference is void (FLOORDIAG changed
  the param word, never `maxLevel`).
  **M4 demote branch — destination-convicted (M4-5,
  `hardware-verdict-m4-5.md`):** the menu-branch defect (every
  NoMip-demoted texture sampling as gold noise) graduated out of
  this class's "everything upstream verifies perfect" premise.
  M4-5's DEMOTECHK read the demote rebuilds' VRAM destinations
  back for the first time: deferred readbacks read **DIFF** for
  both watched textures (font 2083, cinematic 2056) with
  stagedAtRebuild == stagedNow and texSubDelta=0 — the
  destination does not hold the staged bytes. The shipped
  retire-list fix (staging/`C3D_Tex` kept alive ≥2 frames past
  the queued `GX_TextureCopy`) is **falsified on hardware**:
  log-confirmed retire path on every rebuild, picture unchanged
  across 10,010 frames. The freed-staging lifetime theory is
  dead; the losing step is now localised to the queued copy's
  source/destination addressing (or, as a companion caveat, CPU
  readback fidelity of the VRAM window — the two dest checksums
  share a `0x9dc5` low halfword). Next discriminator is named
  in the verdict §8 (sentinel-pattern upload through the demote
  path + synchronous-path control + multi-boundary readbacks);
  if it lands on the copy or the witness, this branch graduates
  into its own upload-path class. The tex-2097 floor branch
  above is unaffected and remains PRESENT-open.
  **M4 menu branch — mechanism CLASSIFIED (M4-6,
  `hardware-verdict-m4-6.md`):** the sentinel run split it.
  DEMOTE-LINEAR (identical demote rebuild, byte-identical
  pattern, linear destination) read back **MATCH at +1** and
  every boundary after — demote mechanism, staging, and source
  acquitted. Both VRAM arms (DEMOTE-VRAM and the
  synchronous-route CONTROL) read back the exact all-zero FNV
  signature at +1/+2/+10/+60, zeros=100%, landOff/srcOff −1,
  cross none — and Nate's photo shows no quad presenting the
  pattern, excluding branch (b) (copy landed, GPU samples
  elsewhere) for the VRAM arms and acquitting the readback
  witness (cross-checked by the zeros field, the FNV
  signature, and the photo; §5's void-verdicts consequence
  does not apply). DEMOTECHK's deferred readbacks for
  2056/2083 in the same run read exactly `545c9dc5` /
  `6abc9dc5` — M4-5's DIFFs reclassified as all-zero buffers
  at the recorded addresses. **Classification: uploads into
  VRAM destinations in this layer (`C3D_TexInitVRAM` +
  `C3D_TexLoadImage` / GX_TextureCopy) do not deliver the
  staged bytes to the recorded address — a property of VRAM
  destinations generally (the CONTROL arm had no demote),
  not of the demote or of queue timing.** The one open
  sub-question (copy wrote to an unrecorded address vs never
  wrote) changes no fix. The demote branch itself stands
  convicted by the cheat-sheet audit and is removed by
  M4-7's clamp, which lands NoMip textures in the
  sentinel-proven linear configuration. Forward-looking: any
  other path landing bytes in a VRAM texture through the
  same route shares the convicted destination pattern —
  initial VRAM builds (29 build lines in the M4-6 run, none
  ever destination-witnessed) and TexSubImage updates into
  VRAM textures (cinematic path; applied counts live but
  content unwitnessed under this classification) are the
  M5 line's open items: treat VRAM-texture content as
  unproven until a sentinel-class witness passes there, or
  prefer linear destinations (the harness line's exclusive,
  working configuration).
  **M5B1 hardware — clamp + linear shipped and read on
  hardware (`hardware-verdict-m5-1.md`):** the combined
  build (clamp + linear destinations as the default policy
  + the libjpeg fix + the workspace arena) ran on hardware:
  **171 CLAMP lines** (the watched font texture 2083 pinned
  maxLevel=0 on its load-time data pointer), **0 VRAM
  builds** in a 394-line storage census (every build
  linear-mipmap; M4-6's run had 29 VRAM), **zero
  rebuild/demote events**, and the client's own load
  reached MAP REACHED / CA_ACTIVE with gate-matching zone
  and sound-census numbers. The menu-branch fix is now the
  shipping configuration with its first hardware log
  reading; the VRAM-witness item is moot for this build
  (no VRAM route remains) and re-opens only if a VRAM
  path returns. The sampled picture for the run is still
  **eyes-open** — Nate sent no photo, so the menu branch
  is log-closed, not eyes-closed; the tex-2097 floor
  branch above is unaffected and remains PRESENT-open.
  Same run, not this class: the gate's 100 C3D_TexInitMipmap
  failures reproduced at exactly 100 on hardware (a
  property of the build's declared 48 MiB linear heap, not
  an emulator artefact), and the session ended on a
  256 KiB TAG_TEMP_PNG Z_Malloc failure absorbed into an
  orderly host shutdown (EXIT clean) — both filed in the
  verdict as next-rung items.
- Jak — **PRESENT-open (colour branch)**: a level-independent
  texture-colour defect on hardware since B23 — Nate's eyes:
  textures "rainbowy or dark or not right." B25's run video
  separated the two symptoms in one flight: most geometry
  renders as black silhouettes against the clear colour
  (surfaces that should sample render black/absent) while the
  surfaces that do sample (the energy-hub structures) render
  as rainbow static — same flight, texcache hits=1,694,518 /
  misses=0 / loads=268, counters perfect, picture wrong;
  Azahar never reproduces. Distinct from B19's ETC1A4 *alpha*
  defect (data-proven fixed) and from B21's bottom-screen
  "rainbow static" (an FB event, canary-cleared in B22). The
  named separator is TEXPROBE (known-answer ETC1 + ETC1A4
  panels vs the converter's reference decode): B25's
  boot-stage probe executed perfectly (16/16 census
  declared==passed) but presented nothing — a frame-level
  presentation failure, textures acquitted by the invisible
  untextured backdrop. B26 moved the probe into lavatube's
  opening flight frames: census 16/16 again, overlay ran its
  full 198-frame window through the proven flight renderer —
  but no photo was taken and the run's uploaded videos were
  another port's, so the separator has produced **no reading
  in either build** and the encoder / decoder / format-flag /
  colour-space question remains open. The probe rides B27
  unchanged; one photo of its lavatube opening is the
  outstanding evidence (`hardware-verdict-build5.md`,
  Build 25 and Build 26 sections).
  **B30 — SELFLOG: converter and upload EXONERATED
  on-device; the branch re-scopes to the sampling
  layer (`hardware-verdict-build5.md`, Build 30
  section).** B30's probe records its own evidence:
  per panel, expect FNV-1a (bundle bytes) vs a
  readback FNV-1a folded over the uploaded texture's
  own memory (DEMOTECHK discipline), plus a
  framebuffer sample leg. Two of three legs fired
  and both are clean. *Converter:* the host
  reference's software decode of the shipped
  payloads is clean (solids/ramps/checker as
  constructed), and every panel's on-device expect
  matches the reference's expect column **16/16** —
  the bytes are the right bytes. *Upload:* every
  TEXPROBE-SELF line reads match=1, expect ==
  readback on all 16 panels (ETC1 and ETC1A4,
  copied == bytes throughout) — the destination
  holds the staged bytes; the JK VRAM failure mode
  does not exist in Jak's linear-resident path.
  *Framebuffer:* **no data** — the overlay presents
  only inside lavatube's opening flight and B30's
  run never flew it (village1 walk only), so the
  third leg has still never fired. Classification,
  as precise as that allows: the garble is produced
  **between the uploaded texture and the presented
  frame** — the sampling path (PICA ETC1/ETC1A4
  decode interpretation, texcoord/swizzle
  interpretation, mip-chain level selection and
  per-level addressing, TEV combiner) — convicted
  by elimination and corroborated by eyes (Nate:
  the known-answer panels themselves present
  garbled; B30 video: terrain rainbow-garbled,
  hut/trees textured-but-noisy, characters
  noticeably cleaner — a minification gradient).
  Within the layer, ranked not convicted: (1)
  mip-chain sampling (fits the terrain-vs-character
  gradient and B25's black/rainbow split); (2)
  base-level ETC1 block-layout interpretation
  (garbles uniformly, fits the panel observation
  if drawn near 1:1; the census's declared==passed
  proves the format flag, not the block layout);
  (3) TEV intensity (the "dark" symptom's home).
  Named discriminator (next build, lane 1): an
  in-build `texmip=` A/B forcing level-0 sampling
  — terrain cleaning at mip 0 convicts the chain,
  garble at mip 0 convicts base-level decode/TEV —
  plus probe hardening so the FB leg fires in any
  active level at 1:1 and minified scales. The
  branch stays PRESENT-open, narrowed from "the
  whole texture path" to the sampling layer.
  **B31 — the discriminator shipped and never
  fired (`hardware-verdict-build5.md`, Build 31
  section).** SELF repeated at 16/16 over the
  full 3-level payloads (upload exonerated for
  whole chains). But the log contains no
  `arm=lvl0` line — Nate never pressed Y (his
  session was consumed by the load-time defect
  convicted in the same verdict: 2,534 one-second
  log-sync timeouts, 39.4 min of load screens) —
  and TEXPROBE-FB produced zero data lines: the
  walk visit's capture was skipped on a framebuffer
  dims check (240x400 portrait vs the expected
  400x240), and both flight visits ended at
  frames=2 under a wall-clock visit timeout inside
  ~5 s frames. Eyes did move the case: under the
  ship arm, with B31's new vstream install path
  replacing B30's preload loader, the symptom
  morphed — rainbow confetti gone; pale icy
  blue/white surfaces, banded striping, dark
  triangular shards on resident geometry, cast
  correctly coloured; Nate: textures "starting to
  load properly… starting to be proper." A symptom
  that changes when only the install path changes
  points at the sampling state the install path
  configures (filter/maxLevel/wrap setup differs
  between loaders) — now the branch's prime
  suspect — without splitting mip-chain from
  base-level. Two companion items filed separately
  in the verdict, not merged into this class: a
  coverage/pathing gap (walk ended chunks=15/17,
  GEOMISS 1,080 tiles/351 frames — non-resident
  chunks show sky through them; texture demand
  itself was byte-exact, texmiss_draws=61) and a
  lighting/bake item (arrived textures too BRIGHT
  — opposite polarity to this branch's "dark"
  symptom; the harness's only lighting is the
  baked per-vertex colour on TEV MODULATE, midday
  palette-4 stand-in since Build 2, with the LOD/
  streamed paths' vertex-colour carriage
  unverified). B32 owes: FB capture fixed
  (portrait dims, frame-counted visits) and the
  texmip arm exercised by the build itself.
  **B32 — the A/B ran mechanically and its FB
  leg invalidated itself (`hardware-verdict-
  build5.md`, Build 32 section).** SELF repeated
  at 16/16 over the full 3-level payloads
  (upload exonerated a third consecutive build).
  The hardened visit completed frame-counted
  (80 frames, reason=done, fb_ship=1 fb_lvl0=1)
  with the build driving the texmip arm itself —
  and the captured values match NEITHER arm's
  reference tables: at scale=1 the centres of
  the red/green/blue/magenta solid panels all
  read 203040 identically; the checker split at
  scale 0.5 reads 32334C in both arms (ship
  expects the levels' own checker, centre
  000000; lvl0 expects flat 7F7F7F); the
  greyramp reads off-diagonal and blue-heavy in
  both arms. The sampled field drifts smoothly
  with grid position — the portrait offset
  mapping over the 240×400 store does not land
  on the panels and has never been validated
  against a known presented pattern in any
  build. The mip-chain vs base-level question
  therefore remains OPEN; FB numbers are
  retired from verdicts until the mapping is
  proven (full-screen known pattern + coarse
  FB dump). Eyes moved instead (photo + two
  videos): Jak and the cast are palette-correct
  (the merc path takes no bake — acquitted by
  eyes), while the world is bright icy blue
  with dark navy shards clustered on tfrag
  ground (scattered triangles) and shrub crowns
  (whole masses). B32's host dump measured the
  palette-4 bake's content — village1 geo0 mean
  vertex colour (0.1467, 0.1446, 0.2048), dark
  and blue-leaning — which under TEV MODULATE
  predicts dark blue-grey terrain, not the
  bright icy blue on screen, and the cast is
  surface-selective besides (a correctly warm
  roof band shares a frame with blue terrain):
  the bake contributes but cannot be the whole
  mechanism; per-draw sampling-state
  configuration at install remains the prime
  suspect. The branch stays PRESENT-open,
  narrowed to the world surfaces'
  sampling/fragment region downstream of an
  exonerated upload.
  **B34 — the state suspect acquitted on
  device, the flush shipped, FBMAP failed
  stronger (`hardware-verdict-build5.md`,
  Build 34 section).** B34's host statedump
  acquitted install-path state divergence
  (bit-identical across preload/vstream/
  texcache) and convicted a uniform absence:
  no installer ever called C3D_TexFlush —
  geometry buffers were flushed, textures
  never were; the flush now completes every
  upload. On hardware: TEXUP receipts
  (1,894 lines) confirm state is a pure
  function of the record in all three paths
  (one correction: param carries a
  format-correlated bit 0x20, ETC1-only, the
  host model missed); SELF 16/16 a fourth
  build. The FBMAP self-calibration failed
  in all three visits — all 8 candidate
  mappings tie (blocks=1/6, ramp=0/2), the
  six centre reads are one identical value
  (0B0E14) at six different known colours:
  the sampled memory does not contain the
  presented pattern in any orientation, so
  the open question is which buffer the FB
  sampler reads, not which mapping; FB
  pairs remain unproven, mip vs base-level
  still OPEN. The flush has no log witness
  (SELF is structurally blind to it); its
  only admissible witness is eyes — Nate:
  "jaks colors are getting better too!",
  the branch's first positive eyes movement,
  seen entirely under the ship arm.
  Directionally consistent with the flush,
  formally unconvicted: the branch stays
  PRESENT-open. (Companion conviction, not
  this class: the run's "missing terrain"
  is LOD swap-window absence under B32's
  skip-non-resident discipline — GEOMISS 0
  until the first swap, 716 tiles/195
  frames around four swaps; fix directed:
  old geo stays drawable until the new geo
  is resident.)

### Memory

**6. Heap / memory-mode header & pool assumptions**
*What:* the binary's memory contract (RSF SystemModeExt, .3dsx heap
header words, allocator pools) vs what the code assumes it got —
including the sequel: a grant can be honoured on paper while the
*in-session* pool still fails small requests through residency and
fragmentation.
*Signature:* small allocations failing with megabytes "free";
failures that move one character later per fix attempt; levels whose
data alone exceeds the whole heap.
*Origin:* Jak (heap patch Build 20; village2 drain and lavatube
arithmetic, Builds 19–21).
- Sam — **ABSENT (RSF axis)**: every CIA RSF carries the identical
  pair (`SystemMode: 80MB`, `SystemModeExt: 178MB`); no crash
  analysis in Builds 3–18 attributes a failure to a profile mismatch.
  (Sam's heap-assumption conviction is class 25.) Emulator caveat on
  record: Azahar's .3dsx heap is 25.4 MB vs hardware's 178 MB
  profile — a fidelity gap, not a shipped defect.
- JK — **ABSENT (RSF axis)**: all four RSFs identical (80 MB +
  178 MB, 804 MHz), no 124/178 mix (abi-audit JK-3a). Environment
  note: the harness's 96 MiB + 48 MiB heap declaration requires the
  CIA exheader — .3dsx boot panics in `__system_allocateHeaps` under
  Azahar's loader; not a hardware/CIA bug.
- Jak — **PRESENT-open**: header patch applied and verified (32→48
  MiB linear, automatic Makefile step, shipped Build 20); the grant
  is *honoured* (libctru `allocateHeaps.o` disassembly: no 32 MiB
  clamp outside the defaults branch — the grant-cap theory is dead).
  What remains: effective in-session ceiling ~30–32 MiB; village2's
  drain **convicted as legitimate residency, no leak** (geometry
  27,842,494 B + texcache payload in *linear* 3,108,544 B + first
  four chars 583,072 B = 31,534,110 B; warrior's 53,240 B fails by
  13,640 B of arithmetic; ledger closes to a 56 B residual,
  `build22-village2-drain.md`). Fix lanes directed: A — trim texcache
  budget 1 MiB (all 9 chars fit, 773,076 B headroom); C — price the
  ~16–17 MiB held before level entry (only 1,302,016 B priced in app
  source so far). Lavatube: geometry alone is 48.43 MiB > the entire
  heap → residency redesign (converter re-tile to 100 m spatial
  tiles, 20 MiB window, fixed slot arena), not a heap bump
  (`lavatube-residency-design.md`).

**23. Failure-branch partial-allocation leaks**
*What:* a failed multi-block load leaks its partial allocations, so
every subsequent attempt has strictly less room — failures compound
and the *pattern* of who fails looks like data corruption.
*Signature:* later items fail while an earlier tiny item succeeded
*between* failures (Jak: oracle's 140 B load succeeding between
character failures); identical free-space reading at every failure
once the leaks are plugged.
*Origin:* Jak `loadMercFor`, convicted in the Build 19 village2
investigation.
- Sam — **UNKNOWN**. Audit: review the world reader's failure paths
  (entity/brush/texture load aborts) for partial-allocation cleanup.
- JK — **UNKNOWN**. Audit: review `R_LoadWorld` and model-load
  failure paths for the same pattern.
- Jak — **FIXED B20/B21**: failure-branch leak plugs + LOADFAIL stage
  logging (Build 20); the geometry fail path's in-flight chunk leak
  (~2 MiB) plugged in the Build 21 tree. Build 21's log proves the
  plugs: all three failures print identical `lfree=91776`.

**24. Memory-pool accounting misattribution**
*What:* a budget built on the wrong pool — Jak's Build 20 verdict
"corrected" the texcache payload to VRAM-backed; it is linear
(`C3D_TexInit{,Mipmap}` is `onVram=false`), and every budget built
on the VRAM reading understated linear by the resident texture
bytes (3,108,544 B).
*Signature:* a memory ledger that only closes when a "VRAM" item is
charged to linear; budgets that are exactly one texture-set short.
*Origin:* Jak, convicted in the Build 22 drain census (citro3d
headers + `libcitro3d.a` disassembly; ledger closes to 56 B only
with the linear charge).
- Sam — **UNKNOWN**. Audit: verify which pool each Sam texture
  allocation actually charges (wrapper VRAM vs linear choices) and
  that the load budget uses the same attribution.
- JK — **UNKNOWN**. Audit: same check for the GL layer's texture
  allocations and the M4 memory budget.
- Jak — **CONVICTED B22**: accounting corrected on the record;
  budgets rebuilt on the linear attribution.

**25. PC-assumption resource pre-allocation**
*What:* desktop code pre-allocates as if virtual memory were free
(Sam: every `CTMemoryStream` ctor reserving 128 MiB for a few KB of
payload) and the port's heap pays for it at the worst moment.
*Signature:* ALLOCFAIL / heap exhaustion immediately after a feature
first runs, in code that "only writes a small file".
*Origin:* Sam, Build 17 (first post-game-on stream — the session
CRC list).
- Sam — **FIXED B17**: 256 KB initial capacity on PLATFORM_3DS +
  doubling growth in `Write_t` (stock `Write_t` was an unbounded
  memcpy safe only because of the pre-allocation).
- JK — **PRESENT (planning, unconvicted)**: M4 client hunk/zone
  defaults need re-budgeting to the 178 MB profile
  (`night-shift-m4-scope.md` §1.4m/P3); no fault convicted yet.
- Jak — **UNKNOWN**. Audit: Lane C of the village2 work — log
  `linearSpaceFree()` from the first statement of `main()` to price
  the ~16–17 MiB held before level entry; any pre-allocation of
  this class will surface there.

### Engine & platform assumptions

**8. Stack-size assumptions**
*What:* desktop code carries locals sized for a desktop stack (JK:
a 65,636-byte lightmap image) on a main thread whose usable stack
is tens of KB — and the RSF `StackSize` field does not govern it.
*Signature:* crash inside a loader with a huge local in frame, at
the *first* real content load, while probes and menus (shallow
chains) all pass. Worst nested chain in JK was ≈425 KB.
*Origin:* JK, Builds 10–11 (`R_LoadLightmaps` via
`RB_ExecuteRenderCommands`).
- Sam — **ABSENT** (sweep audit 2026-12-04, `audit-class8-sam.md`).
  Measured from Build 18's ELF (prologue-derived frames over 12,476
  functions + call-graph DFS; no `.su` files exist). The load runs on
  the **main thread** (no worker-thread move); judged against the
  conservative 32 KiB floor (ELF `__stacksize__` = 0x8000, never
  overridden — the RSF's 256 KiB does not govern, per the JK lesson).
  Loader frames are uniformly tiny (`ReadState_new_t` 96 B,
  `ReadProperties_t` 120 B, deepest preload reader 304 B; per-entity
  work over 1,585 entities is a loop, not recursion); largest frames
  on the chain are `CNetworkLibrary::ChangeLevel_internal` 3,028 B
  and `StartSinglePlayerGame` 2,088 B — no JK-signature giant local.
  Worst nested sum 9,972 B (realistic deepest path 6,756 B) vs
  32,768 B = **3.3× margin**, reconciling with Builds 17/18
  completing the load on hardware. Watch item (not PRESENT):
  `lzrw1_compress` carries a 16,420 B frame (JK shape) but sits only
  on the compress/save/send path; load decompresses at 48 B and the
  Build 18 quicksave wrote successfully. Re-audit trigger: any
  loader patch staging a buffer in a stack local, or a deeper caller
  chain under Pack.
- JK — **FIXED B11**: engine moved to a worker thread with a 1 MiB
  stack (main thread pumps `aptMainLoop`); proven by the first
  completed LoadWorld (14,608 ms), 1,609 frames, clean exit.
- Jak — **ABSENT**: no stack-depth incident in any record; the only
  stack uses on record are audited-fine (aligned staging buffer in
  the Build 14 fix; `drawAllChars` arrays sized `MAX_CHARS`, checked
  against citadel's 14 in `build22-citadel-cast-audit.md` §1).

**13. Frame/queue state desync (FrameBegin return, re-entry)**
*What:* discarding `C3D_FrameBegin`'s FALSE return (citro3d still
in-frame) desyncs the glue's in-frame flag; the GX queue (reset only
in FrameBegin) accumulates submissions across frames until libctru's
queue-full guard breaks. Sibling: re-entrant BeginFrame from a
double lock/unlock presenting partial frames (3 presents per engine
frame = flicker).
*Signature:* queue-full svcBreak at the first busy screen; or fast
flicker with stale-end lines in the log at a fixed ratio to frames.
*Origin:* Sam Build 3 (dump 21) and Build 5/7 respectively.
- Sam — **FIXED B4/B5/B7**: honour the return + force-recover
  (F0), self-healing begin (B5-1), BeginFrame idempotent within an
  engine frame (patch 13).
- JK — **PRESENT (structural, unconvicted)** (sweep audit
  2026-12-04, `audit-greps-jk.md`). Exactly one `C3D_FrameBegin`
  site exists in all shipped JK code — `gl_core.c:328` inside
  `jkaBackend_BeginFrame()` — and its return is **discarded**; begin
  is not idempotent (no `if (jkaInFrame) return;`, contrast the
  guarded `jkaBackend_Present`). Re-entry is not hypothetical: M4's
  `WIN_Present` deliberately double-begins (`sys_3ds_window.cpp:58,65`)
  and the M4 LoadScreen begins on an already-open frame
  (`loadscreen.cpp:30→77→80`), leaving frames open across `Com_Init`
  stages — the Sam queue-accumulation shape (queue reset happens
  only in a successful FrameBegin). No JK symptom convicted yet (no
  queue-full svcBreak, no flicker on record). Fix spec (Sam-shaped):
  test the return in `jkaBackend_BeginFrame()` and/or early-return
  when `jkaInFrame` is set, then remove the `WIN_Present`
  double-begin that depends on the unguarded behaviour.
- Jak — **ABSENT** (sweep audit 2026-12-04, `audit-greps-jak.md`).
  Only two `C3D_FrameBegin` sites (`main.c:489` uiPresent,
  `:3454` flightLoop), each paired with an unconditional
  `C3D_FrameEnd`; the return is discarded at both, but Sam's
  mechanism cannot occur: the harness keeps **no in-frame flag of
  its own** to desync, never passes `C3D_FRAME_NONBLOCK` (both sites
  pass only `C3D_FRAME_SYNCDRAW`, which sync-waits), and re-entry is
  structurally impossible (`uiPresent`'s only callers are load-stage
  progress and the selector loop; `sceneRender` makes no frame call).
  Latent hazard recorded: adding NONBLOCK, or calling `loadProgress`
  from `sceneRender`, would reopen the class.

**15. Lazy-init load-order data loss**
*What:* data loaded before a subsystem's deferred init is silently
skipped by a gate that reads as a validity check (Sam: the FRMS
chunk skipped while `gl_ctRealTextureUnits==0`, leaving
`td_pulFrames==NULL` forever — every upload then dropped as
"bad source").
*Signature:* zero successful operations in thousands of log lines,
all failing with the same downstream reason; content loaded *early*
(the menu) is exactly the content that's broken.
*Origin:* Sam, fixed Build 7 (patch 13: FRMS always loads on
PLATFORM_3DS; upload-at-load stays context-gated).
- Sam — **FIXED B7**.
- JK — **ABSENT** (sweep audit 2026-12-04, `audit-greps-jk.md`).
  In every host (M4 client, M2 harness, smoke harnesses)
  `jkaGL_PlatformInit()` completes synchronously *before* any load —
  M4's worker thread fatals out if it returns 0, and only then runs
  `Com_Init`; there is no deferred second-stage GL init to race.
  No Sam-shaped gate exists: texture-unit count is a compile-time
  constant (`JKA_MAX_UNITS 2`), not an init-set variable, so the
  renderer's multitexture gate can never observe a zero-units
  window; texture upload checks only target/dims/bound-state and
  the unbound case fails LOUD (`GL_INVALID_OPERATION` + log);
  order-sensitive drops (caller mip levels with no chain) are
  logged and counted, never silent; the one deferred application
  (`jkaPendingClear`) is a deferral applied at next begin, not a
  loss.
- Jak — **ABSENT** (sweep audit 2026-12-04, `audit-greps-jak.md`).
  Boot order is init-before-load throughout: `gfxInitDefault` /
  `consoleInit` / `C3D_Init` (`main.c:3556-3558`) → `bootGfxInit`
  before any load (`:3575`) → per level, geometry
  (`loadRealData`, which doesn't touch the texture subsystem) →
  `texcache_init` (`:3335`) **before** `texcache_open_bundle`
  (`:3340`) and `texcache_activate` (`:3349`); cast loads resolve
  textures only at draw time. The one gate of Sam's shape,
  `texcache_get`'s `!b->open → NULL` (`texcache.c:410`), has no
  victim: no caller reaches it before open, and the draw path is
  additionally gated on `tc_slot >= 0`, set only after open
  succeeds. (The discarded `activate` return at `:3349` is class
  16's convicted swallowing, not a load-order skip.)

**26. Fake TLS (process-global "threadlocal")**
*What:* a `THREADLOCAL` macro that is a plain process-wide global
on the port (no TLS in devkitARM/newlib); a timer thread's bracket
clears the flag for everyone, permanently, and the next stream
construction calls FatalError.
*Signature:* a fatal error seconds after a feature starts, in a
thread that never touched the failing code; "thread-local" state
that behaves globally.
*Origin:* Sam, Build 15 Azahar death (`CNetworkTimerHandler`'s
CTSTREAM bracket vs `CTMemoryStream`).
- Sam — **FIXED B16**: bracket neutralised under PLATFORM_3DS
  (`patches/22-build16.md` §2).
- JK — **UNKNOWN**. Audit: grep the OpenJK tree as built for
  thread-local assumptions and any multi-thread access to globals
  that are per-thread on desktop.
- Jak — **ABSENT**: single-threaded harness; no threading anywhere
  in the records.

**27. Unbounded GPU wait on main thread**
*What:* a staging/rewind path calls an unbounded `C3D_FrameSync()`;
when the GPU stalls, the main thread never returns — hard lock,
forced power-off, no dump, no break line.
*Signature:* total freeze mid-session after a burst of streaming;
log tail ends at a rewind/telemetry line; the *absence* of any
crash artefact is the tell.
*Origin:* Sam, Build 18 hardware (9th sync after rewind #8 never
returned; GPU-side stall cause unconvicted — malformed draw /
force-cycled FrameEnd+Begin bookkeeping / queue saturation are the
named candidates).
- Sam — **PRESENT**: fix implemented in Build 19 lane LOCK
  (`CTR_StageSyncBounded()` — 500 ms poll on `C3D_FrameCounter`,
  entry marker, timeout → log + forced recovery) but **not yet
  hardware-verified** in the records.
- JK — **ABSENT**: the SYNCDRAW-wait hypothesis was investigated
  as a cost mechanism and killed (Build 12 FRAMET); no unbounded
  wait on record.
- Jak — **UNKNOWN**. Whether a GPU wait is inside the Citadel hang
  (class 28) is unsettled; Build 22 instrument I-5 (frame-0
  FrameBegin/sceneRender/FrameEnd brackets) is the audit.

**28. Residency-over-pool hard hang (Citadel)**
*What:* a level whose geometry + textures exceed the pool by
7,787,416 B *before* its cast loads, with failures silently
swallowed (class 16), hangs hard somewhere below the harness
source surface — exact call and the rainbow-static byte-writer
unconvicted; the precondition is convicted arithmetic.
*Signature:* freeze during/right after a big level's load with a
corrupted bottom screen; log truncated mid-line (class 7 compounds
it); no dump.
*Origin:* Jak Citadel, Builds 20/21.
- Sam — **ABSENT**: no analog on record (levels load within the
  178 MB profile; failures abort loudly).
- JK — **ABSENT**: no analog on record.
- Jak — **PRESENT-open**: ruled *down* — cast skinning (village2
  flew with failed rows), pool collapse as sufficient cause
  (village2 counterexample), every post-load loop termination-
  checked incl. texcache `enforce_budget`'s only `for(;;)`. Live
  unproven contributor: first-frame texcache miss-storm (no
  negative caching → up to ~200 SD reads/frame). Build 22
  discriminators: F-1 budget-by-`linearSpaceFree` preload, F-2
  loud/counted failures, F-3 negative cache; I-1…I-5 flush
  markers, heap probes, FB canary, capped-preload A/B, frame-0
  brackets (`build22-citadel-audit.md` §§2–4).

**30. NULL backend function-pointer dispatch**
*What:* a code path kept from the desktop backend calls raw GL
function pointers that are NULL under the port's backend — a
guaranteed crash on first use of that path, invisible until the
content that uses it appears.
*Signature:* crash on first LOD-0 terrain tile (Sam) — path-specific,
content-gated, absent from every earlier test.
*Origin:* Sam `TerrainRender`'s private texture-matrix path.
- Sam — **FIXED B16**: body replaced with an adapter over the CTR
  setters (`patches/22-build16.md` §6). No TFE retail level was
  affected; TSE/mod terrain worlds were the exposure.
- JK — **ABSENT**: the GL layer dispatches direct C functions; no
  function-pointer table on record (its stub problem was class 17/35,
  different mechanism).
- Jak — **ABSENT**: no GL dispatch layer exists.

**31. Data-side gating silently disabling a subsystem**
*What:* the code is complete but a shipped *data* preset gates it
off (Sam: the controls preset binds nothing to the joystick, and
`GameHandleTimer` only polls the joystick for presets that
`UsesJoystick()` — with no keyboard/mouse device on 3DS, 0/9 core
actions were wired in-game).
*Signature:* a feature that works in menus (separate translator)
and is totally dead in-game; zero log lines on any path — success,
missing file, and parse failure are log-identical.
*Origin:* Sam night shift, Lane G.
- Sam — **PRESENT**: fix is data-only (authored `Controls0.ctl`
  staged on SD from the night shift onward) but the **hardware
  verdict is still open** — only Nate's hands can verdict it, since
  the engine logs nothing.
- JK — **ABSENT**: input is harness-driven; no preset system.
- Jak — **ABSENT**: harness input is direct; no preset system.

**34. Hand-written GL layer semantic drift**
*What:* a hand-written GL emulation layer re-implements a GL
semantic with the wrong sign/format/side-effect — LUTs fed absolute
values where the hardware wants per-step differences; a state
function silently touching state GL forbids it to touch.
*Signature:* sawtooth/clamped fog; a two-pass stencil split that
never engages; defects that are *latent* until the content that
exercises them.
*Origin:* JK layer audits (`m1-audit-fog.md`, `m1-audit-stencil.md`).
- Sam — **UNKNOWN**. Audit: review the CTR wrapper's fog/light-LUT
  equivalents and state setters for side-effect drift against the
  GL originals.
- JK — **FIXED pre-B9 (two instances)**: fog LUT rebuilt as 129
  visibility samples packed values+differences with a corrected
  rebuild key; `jkaGLStencilFunc` stopped clearing
  `stencilSeparate` (latent, fixed anyway).
- Jak — **ABSENT**: no GL emulation layer exists.

**35. Capability detection lies (stubs / unadvertised extensions)**
*What:* capability checks that consult the wrong evidence — a stub
function's *address* (always non-NULL) instead of the loaded-pointer
verdict; or a capability the layer supports but never advertises,
sending the engine down a path 100× slower (JK: missing
`GL_EXT_compiled_vertex_array` → ~7–8k 3-vert submits/frame,
≈110 ms/frame in Ghoul2 view).
*Signature:* an unsupported feature initialising anyway; or a
frame cost dominated by submit count with no single expensive call.
*Origin:* JK Builds 7–8 (ARB glow gate) and Build 13 (submit storm).
- Sam — **UNKNOWN**. Audit: review the CTR backend's SDL/GL
  capability answers for address-vs-verdict checks and unadvertised
  supported paths.
- JK — **FIXED B8/B13**: glow gate early-returns on
  `!g_bDynamicGlowSupported`; the extension is advertised and the
  harness gate checks it (one DrawElements per stage after).
- Jak — **ABSENT**: no GL capability layer.

**73. Declared-vs-granted core affinity — mask readback semantics**
*What:* the exheader/RSF declares core access (AffinityMask,
CanAccessCore2), but what the kernel actually grants differs,
and the `svcGetProcessAffinityMask` readback buffer's semantics
(per-core booleans vs packed bitmask) are easy to misread — so
a probe can conclude "not granted" for a core that was in fact
available, or a mask edit can silently change nothing.
*Signature:* declared mask ≠ effective cores; worker threads
never created despite a permissive RSF; readback values that
are not booleans (e.g. `[3,0,0,0]`).
*Origin:* Jak B24–B26 affinity saga; Sam Build 21.
- Sam — **FIXED B22** (`hardware-verdict-build22.md` §4): the
  probe is now per-core raw `svcCreateThread` attempts with
  logged Results (the Jak B26 pattern), and on hardware BOTH
  came back granted — `probe core=1 rc=0x00000000 GRANTED
  ran=1`, `probe core=2 rc=0x00000000 GRANTED ran=1` —
  workers=2 created and ran every preload in both runs. The
  mask buffer is still read once and logged, marked "record
  only — not interpreted"; it reads the same `[3,0,0,0]` B21
  misread. Note the divergence from Jak (core 1 REFUSED there):
  grants are per-title/exheader, not a platform constant.
- JK — **UNKNOWN**: client runs single-core by design so far;
  the question arrives with the A5 skinning lane.
- Jak — **PRESENT, resolved B26**: mask widening (B24/B25)
  never granted core 1; raw `svcCreateThread` probes proved
  core 1 REFUSED and core 2 GRANTED, and the loader has run on
  core 2 since. Mask edits alone are not evidence of a grant.

**74. Replacement-path bookkeeping divergence**
*What:* a new entry path hand-replicates an existing
subsystem's bookkeeping (find-or-create, stock arrays,
dictionary state) instead of calling it — and the replica
diverges: a container ends up holding a value that was never
a pointer, which a later bulk operation (Clear/delete) then
dereferences. The "fallback" through the new path is not the
old code, so the replacement can break what it replaced even
with its headline feature disabled.
*Signature:* crash inside the new path's setup/teardown of a
container, on content the original path loaded fine for many
builds; faulting "pointer" is a small integer/offset value.
*Origin:* Sam Build 21 (phase2/hardware-verdict-build21.md §5).
- Sam — **FIXED B22** (`hardware-verdict-build22.md` §§1, 4,
  7): the deferred-upload list is a borrowed-pointer array that
  never clears elements, every element passes a heap-range
  sanity bracket before use (zero REJECTED lines in either
  run), duplicate dictionary entries are state-5 aliases, and
  the workers=0 fallback is the verbatim pre-B21 serial body by
  construction (diff-verified character-identical). Both B22
  hardware preloads completed end-to-end (TFE 77/77 + 186/186,
  TSE 53/53 + 109/109, failed=0). Dump 33 (the associated
  audio-thread abort) did not recur across two full parallel
  loads with the audio device opened before the windows and
  held across them (the B22 AUDIOLIFE bracket) — it stays
  recorded associated/unproven, weakened; the bracket found no
  lifecycle anomaly to charge.
- JK — **ABSENT**: no replicated-bookkeeping replacement path.
- Jak — **ABSENT**: no equivalent path.

**75. Frontend render-branch desync at a mode transition**
*What:* the frontend chooses per frame between rendering the
world view and a fallback branch (a solid background fill),
based on predicate state kept in frontend globals (menu-active
flag, running-game-mode) rather than in the state machine that
owns the transition just completed (computer/console/session).
A transition completes cleanly in its own machine, but a side
input path (e.g. the same button press, consumed twice — once
by a new polled path, once, late, by the legacy message path)
flips the frontend predicate afterwards, and every subsequent
frame takes the fallback branch while the session lives on
underneath.
*Signature:* solid single-colour screen (the fallback fill)
over an audibly/observably live session after a mode
transition; the owning state machine's log shows a textbook
clean transition; bottom-screen/status surfaces driven by the
session state keep reporting the pre-transition state.
*Origin:* Sam Build 22 (`hardware-verdict-build22.md` §5).
- Sam — **PRESENT B22**: the polled NETRICSA exit fired
  (buttons=0x2 → CS_TURNINGOFF → CS_OFF → ComputerOff, all
  logged), then the frontend latched into the
  `_gmRunningGameMode==GM_NONE || bMenuActive` else-branch —
  `pdp->Fill(LCDGetColor(C_dGREEN|CT_OPAQUE, "bcg fill"))`
  every frame; photo: solid green, music playing, bottom UI
  reading IN GAME. Ranked mechanism: the exit press
  double-consumed — the raw-HID poll does not consume the
  press from the SDL path, where B is Escape and the frontend
  menu toggle is gated on the computer being OFF, a condition
  that becomes true only after the fade; B20 proved SDL
  delivery during computer-on arrives late. The DoMenu-throw
  degradation (patch 10/F3's catch: "degrades to the green
  Fill background") explains the absent menu. Sub-steps not
  individually log-provable — the run's log tail was lost when
  the stuck session was killed (class 7). Kin to class 14
  (state held outside the authoritative machine) but the stale
  state is frontend view state, not GPU bind bookkeeping.
  **B23 update (`hardware-verdict-build23.md` §7):**
  unexercised — no computer-on occurred in either B23 run
  (TFE's scripted invoke was drained by the skip-drain now
  ported to TFE's player — DISARM armed ×3, consumed at
  PAA_STARTCOMPUTER, NETRICSA never opened; TSE died at
  session start), so the exit-press swallow never armed,
  the FRONTEND watcher printed only its menu initialisation
  line, and the green screen neither recurred nor was
  cleared. Stays PRESENT-open; its next exercise needs a
  computer-on the drain now makes opt-in (don't skip).
- JK — **UNKNOWN**: no equivalent dual-path exit yet; watch
  when polled/raw input paths are added beside message paths.
- Jak — **UNKNOWN**: harness mode switches are its own code;
  no legacy message path to double-consume from.

**76. Retail-name library aliasing in combined builds**
*What:* a combined/static build links two game libraries that
ship under the SAME retail DLL name (the second game's library
is built from differently-named sources but ships under the
first game's filename). Data files ask for libraries by their
retail name; if the build registers the libraries under their
source names, the retail name resolves to the wrong library —
loudly when the wanted symbol exists only in the correct one,
silently (wrong implementation, no error) when it exists in
both. Name-based resolution paths that bypass the build's
flavour remap are where it bites.
*Signature:* "class/symbol not found in package file '<shared
retail name>'" on content from the second game, in a build
whose headline library loads fine; or second-game content
quietly running first-game implementations.
*Origin:* Sam Build 22 (`hardware-verdict-build22.md` §2).
- Sam — **PRESENT B22, CONVICTED**: TSE's
  `Classes\EnvironmentParticlesHolder.ecl` (in SE1_00.gro)
  reads `Package: TFNM Bin\Entities.dll` — retail TSE's entity
  package is named "Entities" and is built from the EntitiesMP
  sources. `CEntityClass::Read_t` resolves the name through
  `CDynamicLoader::GetInstance` directly, which the combined
  build's flavour remap (DoOpen retry-with-MP) does not cover;
  "Entities" landed on the TFE registration, the MP-only class
  was not found, and the TSE world load failed after a full
  preload. Fix shape: flavour-scope every name-based library
  resolution, and audit all GetInstance callers, not just the
  one the spike exercised.
  **FIXED B23 (`hardware-verdict-build23.md` §2):**
  flavour-first resolution at the single choke point
  (`CFakeDynamicLoader::DoOpen` — the B23 census showed
  every in-build resolution funnels through it), proven on
  hardware by LIBRES (`Entities→EntitiesMP`,
  `Game→GameMP`, `amp11lib→NONE`, all flavour=tse; TFE
  runs log the canonical resolutions) and by TSE's world
  load completing end-to-end: 926 entities created, zero
  `not found in entity class package`, game-on reached.
  The session then died in the spawn-flag filter on a
  per-class null — filed as class 77, whose ranked
  suspects include this class's silent half (per-class
  resolution is not logged; LIBRES proves packages, not
  classes).
- JK — **ABSENT**: Academy and Outcast are separate titles in
  the current plan, not one combined install.
- Jak — **ABSENT**: single game, no combined build.

**77. Session-start entity-filter null destroy in combined builds**
*What:* at session start, the engine filters the loaded
world's entities by spawn flags and destroys the excluded
ones through the entity class's stored function dispatch.
In a combined build, a class can be *findable* (creation
works — the class-76 layer) while its registration never
populated the function pointers the destroy path tail-jumps
through; the first filtered entity of such a class takes
the process to address 0.
*Signature:* crash at PC=0 within seconds of game-on, LR in
`CWorld::DestroyEntities` at its `CEntity::Destroy()` call
site (never at the loop's own vtable call — the LR value
separates the two), stack through
`CWorld::FilterEntitiesBySpawnFlags` ← the flavour's
`CGame::NewGame`; the load itself completed clean
(FREEGUARD insane=0, all preloads failed=0).
*Origin:* Sam Build 23 TSE run (dump 35,
`hardware-verdict-build23.md` §1/§2). First-exercised in
B23 by construction: B22 died before entity creation, so
no TSE entity had ever been filtered in the combined
build.
- Sam — **PRESENT B23, CONVICTED**: TSE "In the last
  episode" — 926 entities created, game-on printed, then
  the filter died on a null destroy-dispatch pointer.
  Ranked: (1) an MP class whose combined-build
  registration leaves the pointer null; (2) a shared-name
  class silently served from the wrong registration
  (class 76's silent half — per-class resolution is not
  logged); (3) readahead heap damage, weakened (clean
  FREEGUARD, clean 0 fault, crash after both windows
  closed). Fix shape (verdict §10): log each destroyed
  entity's class name before Destroy + null-check the
  dispatch with a loud log-and-skip; host census of the
  level's referenced classes vs the EntitiesMP
  registration's populated tables; the gate must drive
  the real New Game path to first tick (B23's gate
  stopped at the game-on line, one step before the
  death).
- JK — **UNKNOWN**: single-game builds; no combined
  registration. Watch if a combined JK title is ever
  built.
- Jak — **UNKNOWN**: no entity-class registration layer;
  the harness's cast is its own code.

**78. Draw flood without frame completion at a session transition**
*What:* at a session-state transition (intro sequence →
gameplay), the main loop keeps rendering and submitting
draws while frame completion stops entirely: heartbeats
freeze, the vertex staging ring rewinds repeatedly, and
GX commands accumulate against a GPU that has stopped
retiring them until libctru's GX-queue-full guard
(`gxCmdQueueAdd`, gxqueue.c:65) takes the process with a
svcBreak panic. The visible symptom is a frozen last
frame over a process that is still furiously drawing.
*Signature:* heartbeat stall + RINGSYNC rewinds in a row
+ a run of per-draw budget resets with no endframe lines;
death dump is a USERBREAK_PANIC whose wrapper line shows
the libctru GPU command buffer nearly empty (off ≪ size)
— the buffer is not the constraint; the *queue* is.
Cross-ref class 13 (frame/queue desync — different driver:
there, a discarded FrameBegin return; here, frames stop
completing at a game-state transition) and class 27
(unbounded GPU wait — there, the CPU waits; here, it
submits).
*Origin:* Sam Build 23 TFE run (dump 34,
`hardware-verdict-build23.md` §1/§3); B22 showed the
same rewind pattern at the same transition after
computer-off (log tail lost at the kill), which ties the
flood to the transition itself rather than to the
computer exit.
- Sam — **PRESENT B23, CONVICTED**: after the (working)
  skip-drain, no frame completed past heartbeat 900;
  RINGSYNC #1–#3 (staged totals 20.7M → 43.5M → 51.8M),
  then the queue-full panic behind the frozen frame Nate
  photographed. Ranked driver: a busy-wait render in a
  sub-state reached at the transition, waiting on a
  condition that doesn't advance without frame
  completion; an independent GPU wedge is ranked second
  (transition-locked timing in two consecutive builds).
  Fix shape (verdict §10): frame-completion watchdog
  logging game/player/computer state + the FRONTEND
  predicate on a >2 s stall; GX queue depth in the
  heartbeat; PAA step logging after a drain.
- Sam — **B24 update (verdict build24 §3)**: the flood took
  both B24 runs and its scope broadened — TSE flooded in
  early play after first view with no SKIP/DISARM/computer
  line anywhere in the run, so the drain antecedent is
  proven OPTIONAL; the common frame is the session-opening
  phase in either flavour. B24's watchdog narrated only a
  recovering ~6.4 s first-view hitch (queue nearly empty —
  a long first frame, not a GPU backlog) and never the
  terminal flood: two readings filed, instrument gap named.
- Sam — **B25 (patch 32)**: the watchdog gap is closed in
  code — the B24 watchdog watched `CTR_ctFramesEnded`,
  which the GX-budget force-cycle also increments, so
  budget resets masqueraded as engine frame completions
  during the flood; B25 watches an engine-only counter,
  logs episode OPEN (state + 48-entry frame-event ring
  dump naming the last completion and its age) and CLOSE,
  and carries last-stall (`wdlast=`/`wdopen=`) in the
  heartbeat. The same build's cross-port audit (JK sweep)
  convicted a sibling mechanism in Sam's frontend: the
  staging ring's MID-FRAME rewind was "fenced" by polling
  citro3d's vblank frame counters (renderqueue.c: counters
  bumped by VBlank callbacks only) — a display tick, not
  GPU completion — while pending cmdbuf commands and
  FrameSplit-submitted in-flight lists still referenced
  the ring bytes being overwritten: the JK
  staging-lifetime class through the rewind door
  (per-draw rewrite and frame-begin rewind audited
  ACQUITTED — append discipline + FrameBegin's real
  gxCmdQueueWait drain). Fix shipped: rewind now submits
  pending commands (C3D_FrameSplit) and waits bounded
  500 ms on gxCmdQueueWait; timeouts proceed as B24's did
  but are counted/logged as FORCED rewinds. Whether the
  race is the flood's prime mover stays open — the
  busy-wait sub-state remains ranked #1 and is now
  decidable from the B25 log shape.
- JK — **UNKNOWN**: no equivalent transition flood on
  record; its queue discipline is class 13's watch.
- Jak — **UNKNOWN**: harness loops are its own code; no
  GX-queue panic on record (its GPU exhaustion incident
  was the command *buffer*, Build 24 — different
  resource).

**79. Combined-build asset-presence assumption**
*What:* code inherited from the single-game world
unconditionally loads assets from BOTH sibling titles'
trees and uses the results without a presence check. In
a combined build a session mounts only one flavour's
data root, so the sibling set is always absent; the
engine's load call treats a missing file as a normal
return and leaves the object dataless (NULL data
pointer), and the first unconditional dereference of
that result is a data abort. The retail code never
needed the check: on the retail PC install both sets
ship together, so every load resolves. Same family as
classes 76/77 (two games in one binary meeting
single-game data-layout assumptions), one level over:
not package routing, not symbol tables — asset-presence
assumptions.
*Signature:* a null-`this` call whose fault address is a
clean struct offset (here FAR exactly 0x60 = the first
field Force reads), on a texture/icon object belonging
to the NON-session flavour, reached from a UI/loading
path that renders content for both flavours (here the
NETRICSA map page, rendered by the loading progress
hook). Failed-open lines for the sibling flavour's
assets earlier in the programme's logs are the class
clearing its throat (B23 TSE: 158 failed opens of
`Textures\Computer\Map\Level00.tex`, filed as a side
note at the time).
*Origin:* Sam Build 26 TFE hardware run (crash dump 36,
`hardware-verdict-build26.md` §1/§3): the Hatshepsut
load's state-preload window rendered the loading
screen's map via `LoadingHook_t → RenderMap →
ObtainMapData`, which SetData_t'd the SE icon set
(absent from the TFE root) and Force()d the first
dataless object. The null slot exists from the first
frame of every combined-build session; only the
RenderMap cadence varies, which is why B23–B25's TFE
loads survived and B26's did not.
- Sam — **CONVICTED B26, FIXED B27** (patch 34): every
  `->Force(TEX_CONSTANT)` in `ObtainMapData` (37 sites:
  13 SE icons + path dot + 4 SE map backgrounds, 15 FE
  icons + 4 FE map backgrounds) now goes through
  `Sam3DSForceMapIcon`, which NULL-checks `GetData()`,
  skips the Force on a dataless texture, and logs the
  icon's filename + the session root once per icon per
  root (`SAM3DS B27 MAPICON missing <name> (root=<tfe|tse>)
  - Force skipped`). On a root where the file exists the
  call proceeds exactly as retail — a guard on a
  convicted null deref, not a behaviour change. Sibling
  audit of the same body: no other GetData() result is
  Force()d or dereferenced inside ObtainMapData; the one
  other unchecked GetData() deref in Map.cpp (RenderMap's
  icon-size reads) iterates only the ACTIVE encounter's
  icon set, which is the session's own — not exposed by
  this class (consistent with B23 TSE surviving its 158
  failed FE opens: the FE set was obtained, never drawn).
- JK — **OPEN-check**: no combined title today (Academy
  only), so no sibling tree exists to be absent; the
  exposure is latent. Audit owed when Jedi Outcast data
  lands (JK Phase 3): grep for unconditional loads
  spanning both games' asset trees and for unchecked
  dereferences of load results on those paths.
- Jak — **OPEN-check**: the harness loads per-level
  bundles from one game's data only; no sibling-title
  union exists. Audit owed only if a combined/multi-game
  Jak title is ever built.

### Evidence & visibility

**7. stdio buffering eating crash/hang evidence**
*What:* a fully-buffered log file (32 KB) means the entire death
window of a crash/hang sits unflushed in RAM; the file ends
mid-word and the most valuable lines never exist. A sibling failure
mode is instrumentation caps (markers that stop printing) — same
effect, different mechanism.
*Signature:* log file size an exact multiple of the buffer
(458,752 B = 14 × 32,768); screen visibly ahead of the file; death
bracketed only by what's *missing*.
*Origin:* Jak (the 32 KB `_IOFBF` was itself a Build 4 hitch fix —
the cure created the class).
- Sam — **ABSENT (by design)**: `CPrintF` flushes per call on this
  port (`crash-analysis-build3.md` §5); death capture hardened with
  dependency-free open-append-flush-close writers for asserts
  (Build 4) and the BREAK line (Build 5). Build 18's hard lock
  preserved its tail to rewind #8. The one blindness incident was
  marker caps (8 lifetime prints, Build 4) — fixed B5-4 (60 frames).
- JK — **ABSENT (log path)**: `HLog` is dual-sink (console + SD)
  with `fflush` per line; Builds 4 and 10 logs run complete to the
  fault. Sibling defect, fixed: unlocked multi-thread `printf`
  garbling — **FIXED M4-2** with a mutex at the HLog choke point
  (hardware-verified legible). Note: the m2 harness copy of
  `harness_log.cpp` has no mutex — M4 tree only.
- Jak — **PRESENT, fix spec'd**: `setvbuf(..., _IOFBF, 32768)`,
  `logLine()` never flushes; Build 20's log ends mid-word, Build
  21's at exactly 14 × 32,768 B while the screen had already shown
  Characters 14/14. Fix scoped in `build22-flush-spec.md`:
  line/stage flush during the load phase only (flight loop stays
  unflushed to protect the hitch fix) — not yet implemented.

**16. Silent load-failure swallowing**
*What:* a loader discards a subsystem's failure return and marks
the stage loaded unconditionally; progress counts entries
*attempted*, not loaded — a stage at ~7% real residency displays
100%.
*Signature:* "Characters 14/14 (100%)" behind which ~1,136/1,216
textures and effectively the whole cast had failed; every later
symptom is then misattributed downstream.
*Origin:* Jak Citadel (`build22-citadel-audit.md` §§3–4:
`loadLevelData` discards `texcache_activate()`'s return; no
negative caching either — every bind of a failed texture re-runs
malloc + SD fread + `C3D_TexInit` every frame).
- Sam — **ABSENT**: load failures are loud (TexInit failure lines,
  FREEGUARD/state markers, aborts) across Builds 11–18 records.
- JK — **UNKNOWN**. Audit: trace pk3/texture/model load failures
  in the harness + M4 paths — do they log and abort, or silently
  substitute? (The class-38 default-texture alias suggests a
  substitution path exists to inspect.)
- Jak — **PRESENT, fix directed (Build 22)**: F-2 loud/counted
  failures, F-3 negative-cache failed textures.

**17. Fatal-error path routed to a discarded channel**
*What:* live asserts write to stderr, which a CIA discards; the
abort bypasses the engine's error bridge, so a diagnosable death
presents as silence.
*Signature:* silent death mid-init with a complete-looking log;
the assert that fired is discoverable only by source audit.
*Origin:* JK Build 7 (death in `R_InitShaders`; the layer returned
0 for an unknown pname where the engine asserted −1).
- Sam — **ABSENT**: assert/terminate output was deliberately given
  a durable SD writer in Builds 4/5 (see class 7).
- JK — **FIXED B8**: layer answers −1 for
  `GL_PROGRAM_ERROR_POSITION_ARB` (0x864B) + the leak-stub family
  completed; error bridge work continued in M4.
- Jak — **ABSENT** (sweep audit 2026-12-04, `audit-greps-jak.md`).
  There is no live assert channel to discard: **zero `assert()` in
  the harness source** (no `<assert.h>` include; the only "asserts"
  are compile-time typedef size/offsetof pins), proven at object
  level — `build/main.o`/`build/texcache.o` carry no
  `__assert_func`/`abort` reference (the ELF's `__assert_func` is
  newlib gdtoa-internal). The Makefile sets no `-DNDEBUG`, so
  asserts would be live if used — they are never used. The only
  fatal sites are two deliberate `svcBreak(USERBREAK_PANIC)` calls
  (`main.c:340,371`) — a CPU break, not a discarded write — and
  durable error writers exist: log-file `merc LOADFAIL` / `GEOFAIL`
  / `LOAD FAILED` lines plus the bottom-screen console. (An
  unflushed-log loss on a svcBreak death would be class 7, already
  PRESENT, not this class.)

**32. Build identity / provenance discipline**
*What:* the build's self-report (banner, log header, generated
tables) disagrees with the build — a log attributed to the wrong
build corrupts every verdict drawn from it; a fix placed in
generated source is silently eaten by regeneration.
*Signature:* a log banner naming the previous build (Jak Build 11
shipped reading "Build 10"); an evidence line for a shipped fix
missing from the ELF.
*Origin:* Jak Build 11 (banner); Sam Build 16 (first LAYOUT-probe
hook placed in ECC-generated tables, eaten by regeneration —
caught only by the ELF string check).
- Sam — **FIXED B16**: durable site is the `.es` source;
  provenance verified via ELF strings.
- JK — **UNKNOWN**. Audit: does any JK build step verify the
  build tag/banner inside the produced ELF/CIA before packaging?
- Jak — **FIXED B12 (procedural)**: `BUILD_NUM` verified in the
  compiled ELF at both banner sites before packaging, every build
  12–22 (`build22-tree-ready.md`).

**38. Allocator freed-block reuse alias**
*What:* a freed block is reused for a different live object while
a stale reference survives — two texture names, one data pointer.
*Signature:* a data-pointer equality between objects that should
be distinct (JK: tex 2108 == tex 2048, victim the *default
texture); logged as a hazard, easily misread as a corruption cause.
*Origin:* JK Build 14/15 floor hunt (`m3-floorhunt-build15.md`).
- Sam — **UNKNOWN** (sweep audit 2026-12-04, `audit-class38.md` —
  the registry data cannot settle it, by construction and by
  truncation). The Build 14 registry never logs allocations; it only
  cross-checks a block's header *at free time*, and
  `Sam3DSRegInsert` silently overwrites an existing entry if a
  pointer is registered again while live — a duplicate-live alloc,
  the exact class-38 signature, would be merged invisibly. The
  supplied Build 14 log (1,503 lines) has 1× REGWINDOW open, **0
  closes**, 0 REGSIZE/REGROW/HDRCHG lines, 8 REGMISS (all distinct,
  all pre-window frees it cannot cross-check), and ends mid-load at
  entity 384/1585 — no delete/reload phase was ever reached. The
  texture sub-question IS settled ABSENT-shaped by source audit:
  `ctr_DeleteTexture` deletes, nulls all bound units, zeroes the
  name (names are monotonic, never recycled), and resets the
  caller's handle (the B7 fix); the engine's `td_pulFrames` is
  per-object and never retained by the wrapper; there is no
  default/fallback texture to alias onto. What would settle the
  rest: a duplicate-live-insert trap in `Sam3DSRegInsert` + one
  completed load→exit→reload log carrying the REGWINDOW close line.
- JK — **PRESENT as a hazard, unconvicted**: explicitly NOT the
  floor cause; no fix directed.
- Jak — **PRESENT (hazard, unconvicted)** (sweep audit 2026-12-04,
  `audit-class38.md`). The texcache itself is ABSENT for this class
  (eviction clears the remap before `C3D_TexDelete`; install/upgrade
  re-check residency after `enforce_budget`; draw lists store only
  `s32 tex_id`s re-resolved every draw; no `TexCacheTex*` is stored
  anywhere). The live mechanism is **cross-level `Char` animation
  state** in `spike2-b22/source/main.c`: `unloadLevel` does
  `free(ch->tq)` (`:3296`) but never NULLs it, never frees
  `fm_frame[]`, and never resets `anim_loaded`/`K`/`frames`; no
  setup function resets them either, and `loadAnimFor` sets
  `anim_loaded=true` only on success (`:1841`). `composeBonesFor`
  gates solely on that stale flag (`:1850`) and reads `ch->tq`
  (`:1874-1875`) — so on a second level, a character whose merc
  loads but whose `.j3da` fails skins from its predecessor's freed
  `tq` block, by then normally reused by another live allocation:
  two live names, one pointer, the JK shape (the previous level's
  clip in the default-texture role). First level is safe (zeroed
  statics); no log proves it has fired. Sibling: `fm_frame[]` is
  never freed/reset anywhere (`:1683`) and is preferred over fixed
  matrices (`:1907`) — a later character can be posed by a previous
  character's per-frame matrices even on a *successful* reload.
  Fix spec: NULL `ch->tq` and reset `anim_loaded`/`K`/`frames` +
  free/reset `fm_frame[]` in `unloadLevel` (and defensively in the
  char setup functions).

### Content & converter tooling

**19. u16 index wraparound**
*What:* geometry chunked past the 65,536-vertex cap wraps u16
indices back to the chunk's start.
*Signature:* scrambled-but-plausible geometry — wrapped indices
land on other verts of the same draw, so it survives casual
inspection and even hardware flights (Jak: two levels flown with
32.5% of one draw corrupt).
*Origin:* Jak converter, pre-Build 16 bundles (village1 chunk 8:
25,862 tris corrupt; village2 chunks 4/6/13: 210,252 tris).
- Sam — **ABSENT**: no occurrence anywhere in the records; Sam's
  staging uses its own ring bookkeeping (class 29 is its sibling).
- JK — **ABSENT (clamped by construction)**: tess batches cap
  < 1,000 verts; `drawChunks` clamps to 65,536; the indexed path
  chunks at triangle boundaries above 65,536.
- Jak — **FIXED B16**: `--split-big-draws` is the converter
  default; bundles re-issued, census-verified (all chunks ≤ 60,000
  verts, tri conservation exact).

**22. Hard-coded content anchor in shared tooling**
*What:* a converter/tool parameter measured from one level's
content (Jak: the sky/far-tree skip anchor at a village1 flight
spot) silently applies to every level sharing the world frame —
village2, ~1.7 km away, lost 57% of its geometry to a >300 m rule.
*Signature:* a later level converts dramatically short (252,093
tris vs 590,437 expected) with no error anywhere.
*Origin:* Jak converter, first village2 conversion.
- Sam — **ABSENT**: no multi-level host converter exists.
- JK — **ABSENT**: no host converter; runtime loads retail data.
- Jak — **FIXED B15**: anchor = bounds centre of the level's
  largest tfrag tree (+ `--all-tie` override); regression gate —
  village1 reconversion byte-identical.

**40. Parser scan-boundary assumption**
*What:* a parser searches for a field only within an assumed
window (JK: classname→`}` for "origin") while real data orders
fields differently (academy5's `info_player_start` lists classname
LAST) — the entity is unfindable by construction.
*Signature:* a spawn/entity that provably exists in the data is
reported missing; the parser is the only thing that can't find it.
*Origin:* JK Build 10 (FindSpawn), harness-only.
- Sam — **ABSENT**: retail parser, hardware-proven loads.
- JK — **FIXED B11**: scan the whole enclosing entity block.
- Jak — **ABSENT**: entity data is host-converted under census
  checks, not scanned at runtime.

---

## Pokémon-programme classes (43–72)

Convicted in Nate's DS Pokémon ports (Platinum / SoulSilver /
B2W2), imported Dec 4, 2026 under his standing cross-port rule.
The DS ports' substrate differs (decomp DS code, CPU rasteriser,
NDSP sequencer), so several classes are ABSENT here for structural
reasons — the entry says which fact the verdict is load-bearing on.

### Threading & lifecycle (Pokémon programme)

**43. Per-cycle worker-thread leak → slot starvation**
*What:* workers created detached / never joined accumulate per
soft reset (or per session cycle) until the OS thread-slot cap
(32 on 3DS) is hit; creation then fails and subsystems fall back
to slow synchronous paths instead of crashing.
*Signature:* progressive, reset-count-dependent degradation —
longer loads, then lag, then sound death; reslimit baseline
climbing ~+3 per reset. The diagnostic's own threads can be the
leak (SoulSilver's boot speed-check leaked 3 slots/reset after
the main fix).
*Origin:* Pokémon programme — SoulSilver reset-lag saga, closed
in layers (#548 join workers → #582 → **#585 worker teardown**
→ speed-check thread removal; `reset-thread-leak-brief.md`;
`port-deep-dive/soulsilver.md` §4). README: 20+ resets steady.
- Sam — **UNKNOWN**. Sam runs SDL timer / audio / network-timer
  threads and a menu↔game cycle, but no thread inventory across
  cycles exists. Audit: enumerate every thread created per boot
  and per menu→game→exit cycle; verify each is joined or
  provably once-per-process.
- JK — **UNKNOWN**. The harness's engine worker thread is
  once-per-process (class 8 fix), but the M4 client (OpenJK)
  spawns subsystem threads whose lifecycle is unaudited.
  Audit: thread inventory for the M4 boot/menu/exit cycle.
- Jak — **ABSENT**: single-threaded harness; no thread creation
  anywhere in the records (same fact as class 26's Jak cell).
  Re-audit trigger: any worker thread introduced (e.g. lavatube
  streaming prefetch — the design's reads are "off the frame
  thread", so this class goes live the day that lands).

**44. Exit-path teardown waits on a starved service**
*What:* shutdown sequences wait, unbounded, on the very service
the exit has starved: park checks placed *before* the wait they
guard (`gspWaitForVBlank` during HOME exit, when GSP stops
delivering), and library teardown (`C3D_RenderTargetDelete`,
`C3D_Fini`, `gfxExit`) opening with `gxCmdQueueWait(−1)` against
a queue that can no longer drain. Sibling of class 27 (the
mid-session version); this is the exit-path form.
*Signature:* exit/HOME almost never completes — forced power-off
is the only way out; the log dies mid-ladder with the last line
*before* the teardown step; only 3 clean exits in B2W2's first
25 boots.
*Origin:* Pokémon programme — B2W2 exit saga, three rounds
(`exit-path.md`, `exit-path2.md`, `exit-path3.md`), closed
Build 46 / Run 27 ("first clean exit in 28 boots"): park points
moved after the wait, and the unparked path skips the library
teardown waits whole, each skip a flushed SKIPPED line.
- Sam — **PRESENT, audited 2026-12-04**
  (`audit-class44.md`): no port calls a wait in its own
  exit code — the waits are library-internal (installed
  `libcitro3d.a`/`libctru.a` disassembly: both
  `C3D_RenderTargetDelete` drain sites and
  `C3D_Fini`'s queue exit call `gxCmdQueueWait(queue,
  −1)`, which has no deadline; `gfxExit` first waits
  unbounded on VBlank0 while holding the GPU right).
  Sam's quit path reaches all of them:
  `EndDriver_CTR` (`Gfx_CTR.cpp:775`) —
  RenderTargetDelete ×2 (`:781`, `:786`), `C3D_Fini`
  (`:801`), `gfxExit` (`:804`), then a second `gfxExit`
  via SDL_Quit, plus `threadJoin(U64_MAX)` in SDL's
  thread wait. No parked distinction is captured and
  Sam has no clean-exit log line — a teardown hang
  would die mute. Clean exits on record are all
  unparked START quits with GSP alive; the exposure
  is the HOME/APT exit. Fix spec'd (B2W2 form:
  capture parked state, skip the trio with flushed
  SKIPPED lines when parked, bracket lines when not);
  folds into Build 19.
- JK — **PRESENT (harness and M4), audited 2026-12-04**
  (`audit-class44.md`): harness `jkaBackend_Shutdown`
  (`gl_core.c:318`, `:321`) + `gfxExit` in every
  smoke/m2 main (m2 adds `threadJoin(U64_MAX)`);
  M4's `Sys_Quit` longjmps past platform shutdown, the
  host worker runs the same GL teardown, and main
  joins it with `threadJoin(U64_MAX)` before
  `gfxExit()` — a starved-queue hang in the worker
  becomes a hang in main, log dying before the
  teardown step (the class signature verbatim). The
  host already knows parked vs START
  (`g_m4ExitRequested`) but doesn't use it. Fix
  spec'd: parked flag on that channel, skip teardown
  + gfxExit with SKIPPED lines when parked; folds
  into M4BOOT4.
- Jak — **PRESENT, audited 2026-12-04**
  (`audit-class44.md`): `appExit()` target delete
  (`spike2-b22/source/main.c:3785`), `C3D_Fini`
  (`:3984`), `gfxExit` (`:3985`), single-threaded, no
  parked distinction. Sharpest single defect of the
  audit: `EXIT clean` is written and flushed at
  `:3978` — *before* the teardown — and Build 22's
  crash-log retention classifies the previous run by
  scanning for that marker (`:3866`), so a teardown
  hang would be recorded as a clean exit and its log
  not preserved: the guard sits before the waits it
  certifies, in log form (class 67 compounding).
  Fix spec'd: marker after `gfxExit()`, TEARDOWN
  bracket lines, skip-on-park; folds into Build 23.
  **FIXED IN B23, hardware-proven 2026-12-04**
  (voluntary path): the run's tail reads TEARDOWN
  begin → appExit done → C3D_Fini done → gfxExit
  done → EXIT clean — marker after the teardown it
  certifies, brackets flushed, clean START exit in
  the same run that flew all four levels. The parked
  branch (TEARDOWN SKIPPED on a HOME exit) shipped
  in B23 but was not exercised in that run — it
  remains the one untested branch, not a defect.

**45. Shutdown refcount underflow breaking re-init**
*What:* a refcounted service (NDSP/DSP) is released once too
often at shutdown; the count underflows and the *next* init
fails — the failure appears one full cycle after the defect.
*Signature:* sound dead from the *first* reset/relaunch while
everything else is healthy — distinguishable from class 43
only by onset (immediate vs progressive).
*Origin:* Pokémon programme — SoulSilver #578 (ndsp refcount
−1, sound dead from first reset; `reset-thread-leak-brief.md`).
- Sam — **UNKNOWN**. Audit: Sam's SDL audio init/exit pairing
  per boot and any service (FS, GPU, audio) with manual
  refcounts across the menu↔game cycle.
- JK — **UNKNOWN**. Audit folds into the M4 audio landing:
  NDSP init/exit pairing in the client backend, when it exists.
- Jak — **ABSENT**: the harness initialises no refcounted
  audio/DSP service (no audio engine exists in the spike2
  source). Re-audit trigger: audio landing.

**46. ONESHOT signal collapse — lost wakeup**
*What:* two job posts land on the same `RESET_ONESHOT` event
before the worker wakes; they collapse into one wakeup, the
worker runs half the work, and main waits on the completion
event forever.
*Signature:* frame-0 / early-frame hang with main parked in a
done-wait and the worker idle — everything *looks* posted.
*Origin:* Pokémon programme — SoulSilver run 65
(`softreset-frame0-stall-brief.md`); fixed with a `bPend`
counter the worker consumes, "do not regress".
- Sam — **UNKNOWN**. Audit: any event-based job handoff in the
  CTR glue / SDL layer where two posts can precede one wake.
- JK — **UNKNOWN**. Audit: the harness worker-thread job flow
  (class 8's thread) for ONESHOT-style handoffs.
- Jak — **ABSENT**: single-threaded; no worker handoffs exist.

### Hardware presence & stub honesty (Pokémon programme)

**47. Retail hardware-presence gate silently disabling a subsystem**
*What:* retail code interrogates hardware the port doesn't have
— a cartridge IR chip, a Wi-Fi association layer, a firmware
file, an ARM7 callback — and the negative answer quietly
disables or blocks an entire subsystem. No crash, no error; the
subsystem simply never works, and all instrumentation sits
downstream of the gate.
*Signature:* a feature is *totally* dead for the port's whole
life while every link downstream of one check is present and
correct (B2W2: zero EXP ever awarded — the party had never
gained a point). Boot variant: a synchronous wait on an absent
device's callback → no-boot (B2W2 Wi-Fi Stage 1). Network
variant: an uncleanable FATAL from a hardware-association
requirement before any traffic exists (SoulSilver DWC −50199).
*Origin:* Pokémon programme — B2W2 `IsExpGainEnabled` /
`IrCheck_IsGenuineCard` (convicted Run 26, closed Run 27;
`exp-path.md`); SoulSilver DWC AC bypass (patch 0178),
CleanupInet bound (0177), NVRAM NULL-fseek (0167).
Programme rule the ports earned: fix at the *check*, answer
for the absent hardware, never emulate the interrogation.
- Sam — **PRESENT (fix spec'd), audited 2026-12-04**
  (`audit-class47.md`): one live gate family, single
  root cause — the libctru SOC socket service is
  never initialised (no `socInit` anywhere in the
  engine source or the SDL2 n3ds backend), so every
  BSD-socket probe fails on hardware the first time a
  network path runs. Two LIVE RISK gates: the
  GameAgent master-server probe
  (`Engine/GameAgent/GameAgent.cpp:186–195` —
  browser empty forever, one log line as the only
  trace) and the session socket + local-host identity
  (`Engine/Network/CommunicationInterface.cpp:465`,
  `:376–386`, reached from the Network menu —
  multiplayer dead at the first click). SP never
  touches a socket (proven Builds 3–19), which is why
  it has been invisible — the origin shape exactly.
  Fix spec'd at the platform layer (engine probes
  untouched): `socInit` in the `PLATFORM_3DS` branch
  of `Init()` before `SE_InitEngine`, `socExit` at
  shutdown, loud boot log of the result; folds into
  a pre-multiplayer spike. Everything else HANDLED
  or DORMANT (CD check dead upstream, joystick probe
  answered by SDL's n3ds driver, OGL probe bypassed
  by the CTR backend's hardcoded capability report).
- JK — **ABSENT, audited 2026-12-04**
  (`audit-class47.md`): inventory complete for the
  M5 path — no CD check exists anywhere in the
  OpenJK SP tree (the retail check lived outside the
  source); the `default.cfg` base-path gate is
  ERR_FATAL-loud and hardware-proven; OpenAL/EAX
  dormant (MSVC-only); GL capability probes answered
  by the layer's fixed strings; SP loopback never
  reaches the fail-closed packet stub. Adjacent item
  (`S_RegisterSound` under the deliberate
  `s_initsound 0` gate) is already M5's named risk
  R-SND, not a hardware gate.
- Jak — **ABSENT**: no retail code executes in the harness —
  game data arrives host-converted, so no retail probe can
  fire. Re-audit trigger: transpiled GOAL C linking into the
  .3dsx (the GOAL kernel's own device assumptions arrive with
  it) — same trigger as classes 1 and 43.

**48. Stub return-value lies**
*What:* stubs whose return values are consumed as real state:
value-returning functions stubbed `void` (the caller reads
garbage in r0 — B2W2's sound stubs made every player report
"active" forever and hung the intro); always-safe stubs for
stateful checks (SoulSilver's comm-teardown check returning
TRUE without stopping anything); zero-stubs the game polls
forever (DWC driver entries).
*Signature:* hangs at state polls, features waiting on
conditions that are stubbed true/false, or behaviour that
depends on register garbage — all with the stub looking
"obviously harmless" in isolation.
*Origin:* Pokémon programme — B2W2 `snd_silent.c` conviction
(`work-log.md`, "void sound stubs return garbage"); SoulSilver
`gts-post-deposit-stall-brief.md`, `nd-chain-brief.md`,
patches 0173–0176.
- Sam — **UNKNOWN**. Sam's NULL-pointer sibling is class 30;
  the lying-stub axis is unaudited. Audit: inventory the CTR
  backend's stubbed/approximated functions and check each
  return contract against its callers.
- JK — **UNKNOWN**. The GL layer's stub family was completed
  for the *fatal-channel* axis (class 17), and the M4
  TexSubImage stub was honest (logged + counted). Unaudited:
  the M4 client's remaining subsystem stubs (sound is
  deliberately off via `s_initsound 0` — a declared disable,
  not a lie). Audit: stub inventory with return contracts,
  folded into M5 scoping.
- Jak — **ABSENT**: the harness implements what it uses; no
  stub layer exists in the records.

### Audio (Pokémon programme)

**49. Audio coupled to frame rate**
*What:* audio state advanced per rendered frame instead of
per audio clock — on the original hardware the frame rate was
locked, so the coupling was invisible; on the port, every
frame-rate dip becomes audible (fades stretch with fps,
envelope steps quantise to frames).
*Signature:* fades/timings that take wall-clock time inversely
proportional to fps (B2W2: a 60-frame BGM fade = 1 s at 60 fps,
~20 s at 3 fps); "the listener directly hears the frame rate".
Programme rule (Nate, standing): audio advances on the audio
clock only, never tied to frame rate.
*Origin:* Pokémon programme — B2W2 `UpdateBGMChange` stepping
one fade step per `GFL_SndUpdate` (once per VBlank-paced loop);
`audio-decoupling-audit.md` findings #5/#6. The port layer
itself (sequencer tick, ADSR) was proven NDSP-paced in the
same audit — the coupling was inherited game code, which is
why it hid.
- Sam — **UNKNOWN**. Sam's audio runs through SDL
  (`SDL_OpenAudioDevice`, callback + mixer timer handler —
  `phase1/startup-glue.md`), a pull model that points the
  right way, but whether any engine per-frame call *gates*
  sample advancement has never been traced. Audit: follow one
  second of music from the engine's frame loop to the SDL
  callback and confirm nothing frame-paced sits in the path.
- JK — **ABSENT (no live audio)**: M4 bakes `s_initsound 0`
  with a null backend; the harness is silent
  (`night-shift-m4-scope.md`). Re-audit trigger: the NDSP
  backend landing (M5) — it must be callback-driven from day
  one, per the programme rule.
- Jak — **ABSENT (no audio yet)**: no audio engine exists in
  the harness. Re-audit trigger: GOAL audio implementation.

**50. Tick-clamp discarding backlog after stalls**
*What:* a time-stepped audio simulation clamps `dt` (B2W2:
0.1 s) and *discards* the excess after a stall instead of
draining it in sub-steps — every hitch becomes permanent
tempo/loop drift.
*Signature:* music (and envelopes sharing the `dt`) lagging
wall time after heavy frames, drift proportional to discarded
time; nothing is ever "wrong" in a steady-state test.
*Origin:* Pokémon programme — B2W2 `SeqPlayer_Tick`
(`audio-decoupling-audit.md` finding #2).
- Sam — **ABSENT**: no tick-based sequencer with a clamped
  `dt` exists in the port; audio is stream/callback based.
- JK — **ABSENT**: no sequencer (no audio at all yet).
- Jak — **ABSENT**: no sequencer. Standing warning for all
  three: any future music sequencer drains backlog in
  bounded sub-steps or not at all.

**51. Gated content consuming resources + polluting counters**
*What:* content that is gated off (Gen 5's field-music drums
play only while the player moves — faithful retail behaviour)
still resolves samples, allocates real voices, and increments
the drop counters when it "fails" — so gated content starves
audible content and every drop statistic recorded near the
gate is contaminated.
*Signature:* drop/failure counters that fire while the gated
content is inaudible by design; logs recorded standing still
that cannot be trusted.
*Origin:* Pokémon programme — B2W2 ISS drum gate
(`audio-movement-drums-audit.md` §§2–3: gate faithful end to
end; the *accounting* was the defect). Fix shape: gate at
note-on, count gated notes separately (`gated=` counters
shipped Build 21).
- Sam — **UNKNOWN**. Sam has a real mixer with voice
  allocation. Audit (when audio work starts): do muted /
  distance-culled / gated sounds still allocate voices and
  pollute any drop accounting in the engine's mixer?
- JK — **ABSENT**: no audio path exists to gate.
- Jak — **ABSENT**: no audio path exists yet.

**52. Re-implemented driver arithmetic drift — audio instance**
*What:* a hand-written re-implementation of an original
driver's arithmetic diverges in the *law*, not the code path:
placeholder linear envelopes for a decibel-domain driver,
linear sustain where the law is square, the wrong volume
table applied uniformly, a missing `>>1` in pitch bend,
linear interpolation where the hardware holds (zero-order),
rounded `rate` used where the driver uses `timer`, a
resample ceiling capping pitch rises, bend-as-rate-delta
warping envelope timelines. Eight+ convicted instances in
B2W2's sequencer alone — the exact sibling of class 34
(hand-written GL layer semantic drift), one subsystem over.
*Signature:* everything plays, nothing is dropped, and it
still sounds wrong — dynamics compressed, bends overshooting
2×, jingles flattened; each defect is a *constant or table*,
findable only by measuring against the original driver.
*Origin:* Pokémon programme — B2W2 audio rounds 2–6 +
`sfx-audit.md` (`audio-round2.md`, `audio-round3.md`,
`audio-round5.md`, `audio-round6.md`); several fixes still
open on B2W2's default NDSP path (round 6 unlanded).
- Sam — **ABSENT**: Sam runs the engine's *own* mixer code,
  not a re-implementation of a foreign driver — there is no
  second arithmetic law to diverge from. (The SDL-3DS
  resampling choices are class 65's audit surface, not this.)
- JK — **ABSENT (trigger set)**: no audio implementation
  exists. The class goes live if the M5 NDSP backend
  re-implements id's mixer law instead of piping through it —
  named in the M5 scope as a design constraint.
- Jak — **UNKNOWN (design-stage)**: Jak's audio, when it
  comes, *will* be a re-implementation (PS2 GOAL sound
  driver law on NDSP) — this class is the audio lane's
  founding warning. Audit: before the first audio build,
  census the driver's laws (envelope domain, volume table,
  bend scaling, interpolation) from the decomp, per the
  B2W2 rounds' method.

**53. Voice-pool allocation policy / faithful-content ceiling**
*What:* two shapes, one symptom (dropped sounds): (a) the
port's allocator invents drops the original never had —
split allocators letting a sequence note veto a fixed
cry channel, per-track caps hard-cutting tails, flattened
channel priorities; (b) faithful content legitimately
exceeds a fixed pool (correct ADSR tails more than doubling
voice demand against 13 usable channels) — a ceiling, not a
defect, whose remedy is a budget decision, not a bug fix.
*Signature:* drops concentrated on the lowest-priority
tracks; a specific sound (the player's send-out cry)
deterministically missing while its sibling (the foe's)
always plays.
*Origin:* Pokémon programme — B2W2 `cry-alloc-fix.md`
(split allocators, fixed Build 40), `audio-round3.md`
(priority flattening, per-track caps), `adsr-drops-diagnosis.md`
(ceiling disposition — ADSR exonerated by simulation).
- Sam — **UNKNOWN**. Sam's engine has a voice pool and a
  parked voice-cull question (programme item D-E). Audit:
  the CTR mixer's allocation/steal policy vs the engine's
  PC behaviour — are there fixed/reserved channels a
  sequence can veto, and what is the real usable voice
  count on NDSP vs the engine's assumption?
- JK — **ABSENT**: no audio allocator exists yet.
- Jak — **ABSENT**: no audio allocator exists yet.

### Memory & budgets (Pokémon programme)

**54. Shared-budget starvation from a cap raise**
*What:* raising one subsystem's cap draws from a budget
shared with others, and the *victim* fails: B2W2's FS handle
pool 8→32 exhausted the 3DS FS service's open-file budget
(shared with archives, save, log) and wedged Continue —
emulator-blind, because Azahar has no such budget; a
GAMEEVENT heap raise starved the field carve zone-dependently.
Programme lesson (Nate's standing rule): every limit raise
is audited against the budget it draws from.
*Signature:* a raise lands, an unrelated subsystem starts
failing deterministically on hardware only; the failing
subsystem's own code didn't change.
*Origin:* Pokémon programme — B2W2 Continue-wedge saga
(Runs 1–4; `port-deep-dive/b2w2.md` §§1,4;
`memory/2026-11-27.md`).
- Sam — **UNKNOWN**. Sam has made raises (178 MB mode,
  cmdbuf 4× in B18, stream caps in B17) without a shared-
  budget inventory. Audit: list Sam's raises against the
  pools they draw from — linear heap, the 6 MiB VRAM, and
  the FS service budget (Sam opens many files through its
  .gro archives while the log and saves compete for the
  same service).
- JK — **UNKNOWN**. The M4 hunk/zone re-budget (class 25,
  PRESENT-planning) is the local instance: audit it against
  VRAM, linear heap, and FS handles (four pk3s held open)
  before the numbers are chosen, not after.
- Jak — **PRESENT (fix directed)**: the village2 ledger
  (class 6) *is* this class — texcache budget and cast
  residency compete for one linear pool, and the directed
  fix (lane A: trim the texcache budget 1 MiB so all 9
  characters fit) is a budget rebalance, not a code fix.
  The 32→48 MiB heap raise's sequel lives in class 6.

**55. Retail fixed-pool exhaustion, session-cumulative**
*What:* the inverse trap: an original fixed-size pool sized
for original session patterns (B2W2's retail 64 KiB game-
event heap) exhausts *cumulatively* across a long session —
and the failure dump couldn't decide leak vs fragmentation
because it discarded total-free / largest-block. Two
lessons: original pools are suspects, and failure dumps
must log total-free + largest-block.
*Signature:* a failure that needs session history (second
entry to the same place dies; first was fine), white-screen
with the frame counter still ticking.
*Origin:* Pokémon programme — B2W2 `HEAPID_GAMEEVENT`
(`memory/2026-11-27.md`); fixed by raising the heap under
the port define + failure dumps logging free/largest.
- Sam — **UNKNOWN**. Audit: inventory the engine's
  fixed-size pools/arenas as ported, and check Sam's
  allocator failure paths log total-free + largest-block
  (the FREEGUARD/registry data is the place to add it).
- JK — **UNKNOWN**. JK's instance is the same territory as
  class 25 (retail hunk/zone sizes in the M4 client);
  the audit folds into that re-budget: pool sizes chosen
  for 178 MB, and allocation-failure logging with
  free/largest from the start.
- Jak — **ABSENT**: the harness's pools are its own design
  (class 6 covers their sizing); no retail fixed heaps are
  inherited. Re-audit trigger: GOAL runtime pools arriving
  with transpiled code.

**56. Texture-cache key & eviction safety**
*What:* a texture cache whose key is a write-order stamp
rather than content (identical keys for different content,
guaranteed full re-upload per zone cycle), whose eviction
overwrites a victim *in place* while a queued command list
may still sample it, and which nothing invalidates on zone
transitions — interiors render flat ("playdoh") while every
host counter reports success. Sibling of classes 14/38;
this is the cache-correctness form.
*Signature:* first entry into an area is fine, later entries
degrade deterministically (byte-identical bad frames);
failure arrives at a cumulative-upload threshold, not a
place.
*Origin:* Pokémon programme — B2W2 `playdoh-diagnosis.md`;
attacked in layers (zone invalidation B11, content-hash in
the key B30, eviction policy B36); the GPU-path interior
case was still open at the Dec 2 audit.
- Sam — **UNKNOWN**. Audit: how the engine's texture cache
  keys entries across a level load, and whether any upload
  can overwrite a texture a queued frame still samples.
- JK — **ABSENT**: the GL layer's texture table has no
  eviction path at all (entries persist for the process;
  the budget question is class 25's, not this class's).
- Jak — **UNKNOWN**. The texcache is an LRU cache — the
  shape is present even though class 14's audit is about
  bind state. Audit: texcache key construction (content
  identity vs slot/stamp), eviction-while-bound, and
  invalidation on level transitions (selector switches are
  Jak's zone transitions).

### Streaming, saves & caches (Pokémon programme)

**57. Synchronous streaming / save bursts on the game thread**
*What:* content fills, readahead, and save writes execute
synchronously inside the frame update: B2W2's 301–350 ms
frames were 34 block fills on the game thread; a save was
~150 fopen+fsync+fclose cycles (one 3,998 ms frame); overlay
images were re-read from SD inside battle frames. Aggravator
worth naming: readahead the caller never asked for was
roughly half of all fills.
*Signature:* giant single frames whose update section is
nearly all I/O; spikes at transitions and saves; the
everyday hitch is usually *not* this (73% of B2W2's spike
windows had zero fills) — the class owns the big spikes.
*Origin:* Pokémon programme — B2W2 `hitch-audit.md`,
`perf-round3.md` §4, `hardware-packet.md` Run 27.
- Sam — **UNKNOWN**. Sam loads levels whole (blocking by
  design at load time), but its in-game I/O is unaudited.
  Audit: quicksave write pattern (per-block opens? fsync?)
  and any archive reads reachable from the frame loop.
- JK — **ABSENT (harness)**: the harness's scene is fixed
  and loaded up front; no in-game streaming exists. The
  class goes live with the M4 client's level streaming —
  named in the M5 scope.
- Jak — **ABSENT (by design)**: the lavatube residency
  design adopts this class's lesson in advance — installs
  capped per frame, a residency miss clamps draw distance
  and is counted (`GEOMISS`), never a stall
  (`lavatube-residency-design.md`). The verdict is
  load-bearing on that design actually shipping as specced.

**58. Save durability & write-path hazards**
*What:* the save path lying about durability or losing
data quietly: fsync failure discarded while success is
reported (SoulSilver patch 0070 + `ssWriteAtomic`); a
detached writer thread never joined, losing the last
minutes on clean exit (SoulSilver P3); per-block
open/sync/close bursts (class 57's save instance); and
the default-value hazard — a protective backup feature
shipping default-OFF against its design recommendation
(B2W2, still Nate's pending decision there).
*Signature:* saves that "succeeded" but aren't durable;
data loss with no error anywhere; corruption discovered
a session later.
*Origin:* Pokémon programme — SoulSilver
`code-review-2026-10-29.md` X4/P3; B2W2 `hitch-audit.md`
+ save-backup design record.
- Sam — **UNKNOWN**. Sam saves on hardware (quicksave
  proven, Build 17) through engine code whose SD write
  pattern is unaudited. Audit: save write path end to
  end — handle lifetime, flush/sync semantics, whether
  any failure return is discarded, and whether a failed
  save can leave a torn file as the only copy.
- JK — **UNKNOWN**. The client's savegame boundary is
  already flagged (class 1's rung-5); this class adds the
  write side. Audit: folded into rung-5/M5 save work —
  write pattern, sync honesty, backup behaviour.
- Jak — **ABSENT (no saves yet)**: the harness has no
  save system. Standing spec for when GOAL saves land:
  one open handle per burst, fsync results checked, and
  the backup-default question goes to Nate explicitly,
  per the B2W2 precedent.

### Config & settings (Pokémon programme)

**59. Config-default drift — copied defaults table**
*What:* a defaults *table* copied from a sibling project
is consulted before the caller's own default and wins —
so a fresh config runs an undocumented configuration
(Platinum fresh installs effectively had 60fps, sharp
text, ribbons, tracker, type-hints, celebrations and the
GTS picker ON against every doc), while the owner's
long-lived config file masks it completely.
*Signature:* fresh installs behave differently from the
developer's unit with no code difference; docs, code
comments, and the table disagree in both directions.
Programme rule: validate from a fresh config, not Nate's.
*Origin:* Pokémon programme — Gen 4 deep dive
(`port-deep-dive/differences.md` §3, "the defaults disease
— both Gen 4 ports, independently";
`code-review-2026-10-29.md` X9). Still open in origin
(graded Platinum's #1 open item).
- Sam — **UNKNOWN**. Sam's exposure is real and specific:
  its SD data folder (with `PersistentSymbols.ini`)
  persists across CIAs, so Nate's card is exactly the
  masking setup. Audit: diff the shipped .ini / any
  default config against the engine's compiled-in
  defaults and the test cards' claims, from a *fresh*
  data folder.
- JK — **ABSENT (harness)**: no runtime config file;
  settings are build-time defines whose values are
  verified in the ELF (class 32 discipline). **UNKNOWN
  (M4)**: OpenJK writes its own config on exit — the
  fresh-vs-returning config question arrives with the
  client; audit when M4 first persists settings.
- Jak — **PRESENT, audited 2026-12-04**
  (`audit-class59.md`): one copied `loadConfig()`
  parser family; key set grew 4 → 16 across the
  spike2 trees (+2 branch-only in spike2-lavatube).
  Live drift: `bench_seconds` — code default 0 (run
  until START) vs "auto-exits after 90 seconds" on
  the phase0 + Builds 4–17 cards; only the shipped
  config's explicit `bench_seconds=90` makes the
  cards true — the origin masking setup exactly.
  Fix spec'd: compiled default → 90, 0 stays an
  explicit opt-out; folds into the next Jak build.
  Historical drift (resolved post-17 by the selector
  / `applyLevel()` overrides): `data` default named
  a file absent from the B8–B10/B15 packages (missing
  key → synthetic fallback, not the card's scene);
  B15/B16-era texcache/chars/cast/cam defaults
  contradicted their cards. Current doc drift: the
  shipped config header (verbatim since B17) omits
  `cull` — the key the B19/B20 A/B cards instruct
  editing — and the parser comment lists 2 of 16
  keys. Branch-only `window`/`farclamp` are
  documented as config keys but silently ignored by
  mainline b19–b22.

**60. Settings wiring & applied-state gates**
*What:* a setting that doesn't do what its label says:
OR-wired apply points (`(A | B) != 0` passed as one
feature's enable, so two toggles control each other), and
per-frame applied-state gates (an unrelated register/bit
vetoing a presentation treatment on some paths — the
uniformity failures: wide/sharp/stereo dropping
intermittently by scene).
*Signature:* "the menu shows Off and the picture does not
change — reads exactly like the setting switched itself
back on"; features that disengage intermittently with
scene content.
*Origin:* Pokémon programme — B2W2 `tracks/settings-audit.md`
S1; `presentation-uniformity.md` §5 (D1/D2/D9).
- Sam — **UNKNOWN**. Sam has a standing unexamined
  settings-path hazard on record: every test card warns
  "don't open Video options". Audit: the engine's video/
  settings apply paths under the CTR backend — what each
  option actually changes, and whether any option's apply
  is gated on state the port never sets.
- JK — **ABSENT (harness)** (build-time defines, as
  class 59). **UNKNOWN (M4)**: the client's menu wiring
  arrives with M5; audit then.
- Jak — **UNKNOWN**. Audit: the harness's config-key
  handlers (cull / texcache / chars) — does each key
  control exactly its labelled feature, with no shared
  conditionals?

### Stereo & present (Pokémon programme)

**71. Per-primitive stereo disparity shear**
*What:* stereo disparity computed per-polygon or
per-triangle (from each primitive's own mean position)
instead of per-draw or in projection: adjacent polygons
in continuous scenery shift differently and shear along
their boundaries; a quad's two triangles take different
zones and split the sprite along its diagonal. Companion
defect: a stereo clip allowance applied as `max(wide,
stereo)` instead of additive is a silent no-op in wide
mode, vacating clear-colour strips at the eyes' inner
edges.
*Signature:* seams/splits visible only in stereo, worst
on continuous 3D backdrops and tall sprites straddling
the split row; flat mode byte-identical.
*Origin:* Pokémon programme — B2W2 battle shear
(`battle-shear.md`, `battle-stereo-seams.md`,
`stereo-geometry.md` §1); fixed per-draw (Build 41) and
additively (Build 39). SoulSilver has the identical code
and survives only because its battles have no continuous
3D scenery — content luck, not immunity.
- Sam — **ABSENT**: Sam's stereo is per-eye projection
  through citro3d; disparity is a projection property and
  no per-primitive disparity term exists in its pipeline.
  Load-bearing fact: Sam never adopts a CPU-rasteriser
  stereo model.
- JK — **ABSENT**: same structural reason (GPU per-eye
  projection via the GL layer).
- Jak — **ABSENT (no stereo path yet)**: flights are
  mono. Standing rule for when Jak stereo lands: disparity
  at projection level only; any per-draw zone logic must
  decide once per draw from the whole primitive group.

**72. Produced-vs-displayed frame gap + dishonest counters**
*What:* the game produces frames faster than the
vblank-locked, latest-frame-wins present path can show
them — produced frames coalesce unseen (B2W2 battles:
27.6–29.8 produced/s, 18–20 displayed), so the *felt*
frame rate is the displayed number while every counter
reports the produced one. Companion defect: a counter
that counts host re-presents (~2× over-report, B2W2
Run 10) instead of distinct frames.
*Signature:* "it's not 30 feeling yet, it's still jumpy
stuttery" while logs claim ~30; averages that hide a
bimodal present distribution.
*Origin:* Pokémon programme — B2W2 `perf-round3.md`
§§1–2; counter fixed by fingerprinting distinct frames
(Build 18); present side fixed in perf round 3 (Build 46).
- Sam — **UNKNOWN**. Audit: Sam's present path — can
  produced frames coalesce unseen, and does every frame
  figure Sam reports count distinct presented frames?
  (Sam's heartbeat frame counter is the first place to
  check.)
- JK — **ABSENT**: FRAMET accounting (Builds 12–16)
  separates produced/presented and its fps figures derive
  from distinct submitted frames; JK's present defect on
  record is class 37 (residue), a different mechanism.
- Jak — **ABSENT**: the harness's FINAL/STAT counters are
  distinct-frame counts over elapsed time from the flight
  records; no re-present path exists in its present code.

### Rendering leftovers (Pokémon programme)

**69. Fixed geometry-buffer overflow on largest content**
*What:* a fixed vertex/geometry buffer sized for typical
scenes aborts on the largest legitimate scene (Platinum:
g3soft vertex buffer 6144, overflowed at Spear Pillar —
the endgame blocker nobody reached in testing).
*Signature:* a crash at one specific large location,
late in the game, with the buffer size in the dump.
*Origin:* Pokémon programme — Platinum
(`port-deep-dive/platinum.md` §4); fixed by raising the
buffer to 24,576.
- Sam — **ABSENT**: Sam's geometry path is the staging
  ring + the class 5 cmdbuf budget, both proven across
  the 1,585-entity load and long sessions; the overflow
  that did occur was class 5's, and it is fixed.
- JK — **UNKNOWN**. Audit: tessellation capacity vs the
  largest maps' worst case (the M3 census measured BSP
  sizes, not tess overflow headroom).
- Jak — **ABSENT**: character arrays are checked against
  the largest cast (citadel's 14, class 8's entry) and
  geometry chunks are split at the 60k-vertex cap
  (class 19).

**70. Garbage-vertex CPU stall — UNCONVICTED in origin**
*What:* multi-second frame stalls preceded by a flood of
garbage 3D vertices, with GPU draw+readback time innocent
(1.4–2.3 ms) — a CPU-side transform bottleneck in
SoulSilver's software rasteriser (g3soft at 173–524 ms in
stall windows). **Root cause was instrumented but never
confirmed found** (`MEMORY.md`, verbatim) — this entry is
a recognition aid, not a conviction.
*Signature:* stalls on a fresh boot (so not class 43),
sound thread keeps playing while the game thread is stuck
transforming garbage (sound is a victim, not the cause).
*Origin:* Pokémon programme — SoulSilver, Nov 23
(`memory/2026-11-23.md`); unreported since.
- Sam — **UNKNOWN**: no matching stall on record; if a
  stall with a vertex flood ever presents, match this
  signature before opening a fresh investigation.
- JK — **UNKNOWN**: same standing note.
- Jak — **UNKNOWN**: same standing note (Jak's CPU
  skinning path is its transform bottleneck candidate).

### Build & evidence discipline (Pokémon programme)

**61. Fix eaten by regeneration of generated/staged files**
*What:* a fix hand-edited into a generated file is wiped
by the next regeneration, so the crash persists
*unchanged* while the tree appears fixed (SoulSilver
0160's ioreg edit vs `gen_ioreg.py`; the same review
found staged-tree re-sync skips and dual script copies).
Sam's own instance (generated ECC tables eating a probe
hook) is recorded inside class 32.
*Signature:* "fix is in the tree, crash persists
unchanged"; patch tooling reporting "up to date" while
the binary is old.
*Origin:* Pokémon programme — SoulSilver patches
0160/0163; `code-review-2026-10-29.md` S9–S11.
- Sam — **FIXED B16 (instance)**: the ECC-table instance
  was convicted and the durable fix placed in the `.es`
  source (class 32's entry). Standing rule from origin:
  fixes land in generators, never in generated output.
- JK — **UNKNOWN**. Audit: inventory JK's build steps
  for code generation / staging copies (M4 + harness);
  any file both generated and hand-edited is a live
  instance.
- Jak — **ABSENT**: bundle fixes have always landed in
  converter source (classes 18/22 fixes are in
  `fr3_to_tex.cpp`), with bundles re-issued by
  regeneration and census-verified — the discipline this
  class demands is already Jak's practice.

**62. Link inputs missing as prerequisites — stale binary tested**
*What:* staged archives are link *inputs* but not make
*prerequisites*, so changing only a library never
relinks; the tested binary silently predates the fix.
Clean doesn't help when the ELF lives outside the clean
tree. (SoulSilver: four test logs burned before the ELF
strings check acquitted the patch and convicted the
Makefile.)
*Signature:* a fix's marker/text is present in the
library, absent from the ELF; "the patch didn't work"
verdicts that are actually "the patch was never in the
binary". Ground truth is always the ELF, never the lib.
*Origin:* Pokémon programme — SoulSilver
(`gts-first-login-crash-brief.md`, Oct 31 updates;
corrected fix `ad06788`).
- Sam — **ABSENT**: Sam builds through CMake, whose
  dependency tracking makes inputs prerequisites by
  construction; the snapshot-push staging is a publishing
  step, not a link step.
- JK — **PRESENT (latent, unconvicted), audited
  2026-12-04** (`audit-class62.md`): every GL-layer
  consumer declares its ELF with only `$(OFILES)` as
  prerequisites while linking the project-staged
  `libjkagl.a` via `-L`/`-l` only — the archive is a
  prerequisite of none of them (`phase2/m4/Makefile:
  91-92`, `phase2/m2/Makefile:66-67`,
  `phase2/smoke/Makefile:58-59`; same smoke5/6/9). The
  gl-layer's own Makefile is correct; consumers never
  notice it change. No packaging script has any
  ELF-content check. Shipped builds are protected only
  procedurally (every build script cleans both trees
  first — `build-m4-3.sh:44-45,78-79`); the gap fires on
  any incremental `make` after a gl-layer-only change —
  exactly the SoulSilver shape, and the GL layer is
  where JK fixes live. Fix spec'd: add the archive as
  an ELF prerequisite in the six consumer Makefiles;
  folds into the next JK build.
- Jak — **ABSENT, audited 2026-12-04**
  (`audit-class62.md`): all 20 `phase1/spike2*/`
  Makefiles link no project archive at all (system libs
  only) and every project object flows into
  `$(OUTPUT).elf : $(OFILES)`; the crt0 patch step is a
  recipe line of the phony `all`, runs every top-level
  make, and verifies by re-reading the .3dsx from disk.
  The BUILD_NUM ELF check is identity-only (proves
  `main.o` is current, not every object) — no carrier
  today; re-audit trigger: a staged library entering
  the spike tree.

**63. Release-build elimination of diagnostics**
*What:* release defines turn diagnostic prints into
no-ops (`SDK_FINALROM` made `DWC_Printf` literally
`((void)0)`) and the linker garbage-collects unreferenced
marker strings — so a fix can be in the binary while its
evidence is compiled out, mimicking class 62.
*Signature:* a marker present in the staged library,
absent from ELF strings and logs; "patch not in binary"
conclusions that are wrong.
*Origin:* Pokémon programme — SoulSilver
(`nas-next-round-brief.md` §3, "do not re-litigate").
- Sam — **ABSENT**: Sam's discipline is ELF-string
  verification of per-build markers before packaging
  (Builds 15–18 records) — the mitigation this class
  demands, already practised.
- JK — **UNKNOWN**. Audit: same question as class 32's
  JK cell, sharpened — do JK release flags strip any
  log/marker path the crews rely on for verdicts?
- Jak — **FIXED B12 (procedural)**: `BUILD_NUM` verified
  in the compiled ELF at both banner sites before
  packaging, every build since (class 32's entry).

**64. Vacuous build gates — checks that cannot fail**
*What:* safety gates that always pass: a smoke script
with no `set -e` whose success echo becomes exit 0, an
artifact checker that checks 0 files when its directory
is missing and prints OK, tools pinned by mutable tag,
a ROM-hash mismatch that warns and builds anyway.
*Signature:* green checks around a broken artefact; the
gate's output is identical for good and bad inputs.
*Origin:* Pokémon programme — SoulSilver
`code-review-2026-10-29.md` S1–S3, S6.
- Sam — **UNKNOWN**. Audit: read Sam's build/package
  scripts for any check that cannot fail (missing
  `set -e`, echo-OK fallbacks, skip-if-exists reuse of
  stale binaries).
- JK — **UNKNOWN**. Audit: same, over the harness/M4
  build scripts (`build-m4-3.sh`'s verification section
  is the first place to look — in both directions).
- Jak — **UNKNOWN**. Audit: same, over the spike2
  packaging route (the CRC-compare step is a real gate;
  check its neighbours).

**65. Shim return-convention inversions**
*What:* platform shims mapping return conventions
backwards (libctru `TryLock` returns true-on-success;
SDL expects 0-on-success): mutexes that double-lock on
success, semaphores that drain while acquisition
succeeds and return when empty. Latent until the first
caller actually relies on the shim.
*Signature:* deadlocks / busy-drain / false timeouts
that appear the moment a previously-dormant subsystem
(online code, in SoulSilver's case) starts calling the
sync API.
*Origin:* Pokémon programme — SoulSilver
`code-review-2026-10-29.md` P6, "highest-severity
latent item", spot-checked against the cloned code.
- Sam — **ABSENT, audited 2026-12-04**
  (`audit-class65.md`): Sam builds upstream SDL2
  2.32.10 (not portlibs SDL 1.2 — SoulSilver's family);
  its n3ds sysmutex/syssem objects are what link, no
  Sam patch touches them, and every primitive's mapping
  verifies against both contracts. Premise correction:
  the installed libctru's `LightLock_TryLock` /
  `RecursiveLock_TryLock` / `LightSemaphore_TryAcquire`
  return **0 on success, exactly 1 on failure**
  (header + `libctru.a` disassembly) — numerically
  identical to SDL's 0 / `SDL_MUTEX_TIMEDOUT`=1, so
  even the shim's raw passthrough at
  `SDL_sysmutex.c:71` is correct. Engine code only
  uses blocking Lock/Unlock today; the dormant
  TryLock/Sem API is verified correct *before*
  multiplayer wakes it. Fragility note: the
  passthrough is one libctru semantic change away
  from inverting — optional one-line translation
  hardening next time SDL is rebuilt for other
  reasons.
- JK — **ABSENT (by non-use), audited 2026-12-04**
  (`audit-class65.md`): the 3DS target links no SDL
  at all (`phase2/m4/Makefile:42`; `sys_loadlib.h`
  states "there is no SDL") — SDL appears only in the
  desktop host build. Re-audit trigger: SDL linked
  on-target (e.g. at M5), when Sam's section applies
  verbatim.
- Jak — **ABSENT**: no SDL anywhere in the harness.

**66. Instrumentation-induced defects**
*What:* the probe breaks the patient: a diagnostic
probe dereferencing state its target allocates later
(B2W2's [BTL] probe crashed before its first log line);
a logger drip-flush moved onto the game thread causing
the soft-lock it was meant to observe. Probes that
change allocator behaviour sit in the same family.
*Signature:* a crash/lock whose call stack is the
instrumentation itself; a regression that appears in
the same build window as a logging change and nowhere
else.
*Origin:* Pokémon programme — B2W2 `hardware-packet.md`
Build 14 ledger; Build 10–13 logger saga (Run 5).
- Sam — **UNKNOWN**. Sam is heavily instrumented
  (FREEGUARD deliberately alters allocator behaviour;
  WORLDCLIP/registry probes read live state). Audit:
  probe-safety review — every instrumentation path
  checked for NULL/state assumptions and for behaviour
  changes when it fires.
- JK — **UNKNOWN**. Audit: STATELOG/FLOORLOG/TEXLIVE
  probe paths (they read GPU structs at submit time)
  for the same properties.
- Jak — **UNKNOWN**. Audit: the LOADFAIL/HEAP probes
  are print-only, but the class 7 flush change alters
  buffering behaviour — verify the flush fix doesn't
  become this class's instance.

**67. Log rotation / exit classification destroying failure logs**
*What:* the logger rewrites its file each boot and
preserves the previous one only if it didn't end
"clean" — but the failure mode exits *through* the
clean path (a soft reset after the sound died still
calls the clean exit), so the one log that mattered is
overwritten by the next boot. Sibling of class 7
(buffering); this is the retention-policy form.
*Signature:* a bug that takes ~15 cycles to appear
leaves no log at all; failure lines are written, then
destroyed by the next launch.
*Origin:* Pokémon programme — SoulSilver
(`reset-thread-leak-brief.md`); the origin fix (#585)
preserves failure runs as `log_crash.txt` across
resets, regardless of exit classification.
- Sam — **ABSENT**: Sam's logs are per-build files
  (`build14.log`, `build15.log`, …) — a new run never
  overwrites a previous build's evidence.
- JK — **ABSENT**: same per-build filename discipline
  (`build15.log` / `build16.log` on record).
- Jak — **PRESENT (fix spec'd)**: the harness writes a
  single log file (`jakp0-s2-log.txt`) rewritten every
  launch — the next launch destroys a hang's log
  exactly as in origin (Nate's uploads are all that
  file, re-saved). Fix spec, adopting the origin's
  remedy: preserve any run that logged a failure/hang
  signature as a crash log before overwriting, or move
  to per-launch filenames; fold into the class 7 flush
  work so both evidence classes close together.

**68. Partial-coverage guards — one of N equivalent sites**
*What:* a guard/fix written for the incident site
covers only one of several equivalent addresses/paths
(SoulSilver patch 0091 checked one DISPCNT address
while a raw read of the other engine's survived), and
spelling-narrow rewrite patterns (`vu32`-only) that
miss the same access in other spellings. Nate's
uniformity principle, in guard form.
*Signature:* the same crash recurring through a
different door after its fix shipped.
*Origin:* Pokémon programme — SoulSilver
`code-review-2026-10-29.md` X1.
- Sam — **UNKNOWN**. Audit: every per-incident guard
  in the CTR wrapper (texpad, FREEGUARD, budget checks)
  — does it cover all equivalent entry points, or only
  the one that crashed?
- JK — **UNKNOWN**. Audit: same question for the GL
  layer's per-incident fixes (beyond-chain drop,
  re-assert, flip gate).
- Jak — **UNKNOWN**. Audit: same question for the
  loader's guards (alignment staging, split-big-draws,
  LOADFAIL stages).

**80. Toolchain drift across machines**
*What:* the same source tree, built on a different machine
(or the same machine after a package update), links a
different libctru / citro3d / devkitARM and silently
changes run-time behaviour the source never mentions. The
emulator runs the same wrong code happily (Azahar has no
96 MiB heap-window enforcement and reports its own memory
grant), so the first witness is a hardware crash before
`main()`.
*Signature:* a build that differs from its hardware-proven
predecessor only in the builder machine crashes at launch
inside startup code (`__system_allocateHeaps`, `initSystem`,
`__libctru_init`), pc = `svcBreak`, with no log line (main
never ran). `nm -S` of the two ELFs shows dozens of
libctru/citro3d symbols with different sizes; the ELF's
embedded source paths name different libctru versions
(here `/home/hatch/.../src/libctru` vs `libctru-2.7.0`).
*Origin:* Jak Build 38.0 (crash dump, `phase1/build38_1-worklog.md`):
libctru 2.7.0's `allocateHeaps.c` lacked the app-heap clamp
(upstream 5290d64, Oct 23 2026); under the 178 MB grant the
auto heap came out 144.5 MiB against a 96 MiB window.
- Jak — **CONVICTED + FIXED B38.1**: libctru/citro3d rebuilt
  from the B36-matching upstream commits into
  `tools/ctru-b36-prefix` (provenance in `COMMITS.txt`;
  sources in `tools/ctru-src`), builds pass
  `CTRULIB=<prefix>`; the heap split is additionally pinned
  by `--wrap=__system_allocateHeaps` so a stock 2.7.0 link
  cannot reintroduce it. The log's 2nd line (HEAPGRANT)
  prints the live grant. Standing check for every build:
  `nm -S` size-diff vs the previous hardware-proven ELF —
  only edited user functions may differ.
- Sam — **PRESENT-unaudited**: this box's default toolchain
  is libctru 2.7.0; audit every CIA built here with the
  size-diff above and the allocateHeaps clamp check.
- JK — **UNKNOWN**. Audit: same size-diff against the last
  hardware-proven JK ELF.

---

## UNKNOWN watchlist (audit these before they convict themselves)

Ranked by blast radius if the class is live and unexamined:

1. **Class 42 (fetch anomaly) — Sam & JK, PRESENT-open in both.**
   The only class currently live in two ports at once; if a
   shared citro3d-level mechanism is behind both, one port's
   conviction closes the other's.
2. **Class 13 (frame desync) — JK, PRESENT-structural.** The
   mechanism is live in the shared GL layer (discarded FrameBegin
   return, non-idempotent begin) and re-entry is exercised by
   M4's LoadScreen/WIN_Present. Fix is Sam-shaped and directed
   in the class entry; land it before the queue accumulates a
   symptom. (Sweep 2026-12-04 settled the sibling cells: 13-Jak,
   15-JK, 15-Jak, 17-Jak all ABSENT.)
3. **Class 38 (allocator alias) — Sam, still UNKNOWN.** The
   Build 14 registry cannot see the signature (no alloc logging;
   duplicate live inserts silently merged). Settling instrument:
   a duplicate-live-insert trap in `Sam3DSRegInsert` + one
   completed load→exit→reload log. (Jak's instance graduated to
   PRESENT in the same sweep — cross-level `Char` anim state,
   fix spec'd in the class entry; JK's hazard remains
   unconvicted.)
4. **Class 10 (alignment) — Sam, PRESENT-latent.** Three
   unaligned-cast sites in the netcode/diff family (packet header
   at ≡1 mod 4 is the dangerous one); scalar codegen is the only
   thing standing between them and Jak's B13 crash. Memcpy-staging
   fix directed in the class entry — land it before any
   multiplayer work or toolchain change. (JK settled ABSENT by
   census in the same sweep; class 8-Sam also settled ABSENT,
   worst chain 9,972 B vs the 32 KiB floor.)
5. **Class 27 (unbounded GPU wait) — Jak**, via the class-28
   Citadel hang discriminators (Build 22 I-5).
6. **Class 14 adjacent (GPU lifetime) — Jak, unexamined.** The
   class-14 sweep found the bind bookkeeping clean but flagged a
   neighbouring question it did not settle: an entry drawn
   earlier in a frame can be evicted by a later same-frame miss
   (`enforce_budget` pass 1 takes active-bundle entries),
   freeing VRAM while citro3d commands may be deferred. Not
   class 14; route it with the class-28 Citadel work.
8. **Settled 2026-12-04 (Pokémon-extension sweep, items
   formerly 8–12):** class 62 — JK PRESENT (latent; fix
   spec'd, next JK build), Jak ABSENT (`audit-class62.md`);
   class 65 — Sam & JK ABSENT, premise corrected (installed
   libctru TryLock is 0-on-success) (`audit-class65.md`);
   class 47 — Sam PRESENT (`socInit` never called; fix
   spec'd for a pre-multiplayer spike), JK ABSENT
   (`audit-class47.md`); class 44 — PRESENT in all three
   (library-internal `gxCmdQueueWait(−1)` in citro3d
   teardown; fixes fold into Sam B19, JK M4BOOT4, Jak B23)
   (`audit-class44.md`); class 59 — Jak PRESENT
   (`bench_seconds` default; fix in the next Jak build)
   (`audit-class59.md`). Still open from this family:
   class 59 Sam (needs a fresh data folder) and class 59/60
   JK-M4 (arrives with client settings persistence).

## How to use this registry

1. **When a root cause is convicted in any port**, the crew that
   convicts it adds (or updates) the class row in the same work
   cycle: mechanism, symptom signature, origin build, and the
   origin port's new status.
2. **Before that cycle closes**, run the same-class audit on the
   other two ports and fill their cells — FIXED / PRESENT /
   ABSENT with an evidence pointer, or UNKNOWN with the audit
   that would settle it. A cell may never be filled from analogy:
   "JK had it, so Sam probably doesn't" is not evidence.
3. **UNKNOWN cells are work items.** When a crew is already
   inside the relevant subsystem for other reasons, closing an
   UNKNOWN in passing is free — do it and update the cell.
4. **Symptom signatures are the fast path.** When a new bug
   presents, match its signature against this registry *before*
   opening a fresh investigation — half the classes here were
   expensive precisely because they presented as a different,
   already-catalogued class (heap corruption that was an ABI
   flag; a smear that was byte order; a hang that was evidence
   buffering).
5. **Re-verify FIXED cells when the substrate changes** (toolchain
   bump, new loader, transpiled GOAL C linking into Jak, a JK
   renderer split out of the monolith): several ABSENT/FIXED
   verdicts are load-bearing on exactly one such fact, and the
   entries say which.
