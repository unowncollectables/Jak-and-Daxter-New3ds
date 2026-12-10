# JAK AND DAXTER — Build 83 worklog (Ghost lane, Dec 9, 2026)

**Build:** JakP0-Build83.cia — v63.20.0, title 0x0004000004A4D000
**Deliverable:** ~/workspace/jak-3ds-port/builds/JakP0-Build83.cia
(2,031,040 B, SHA1 3d5af414fa427267f3f0b37ddecb45a9f7b06965)
**SD data:** unchanged. No SD delivery.
**Test card:** Claude's, from the PR (builds/TEST-CARD-BUILD83.md).

## Provenance

Claude's PR #11 `claude/b83-leak` @ b5f10a6dd9797244434c337b427bbab2bc0de62b,
base `claude/b82-codelogin` @ 916311ee84 (the B82 head, confirmed via the
PR's own base SHA). Built as-is per Nate's Claude rule; nothing of his
edited. What B83 is (his worklog, phase1/b83/): Nate's B82 hardware run
ran 107,027 frames (~30 min of log) with no crash — the screen showed the
yellow bar, then went grey. From ~frame 5,000 every `GK new-method` said
OOM: each frame the game does `(new 'stack …)` for a font-context, a
sphere, two view-frustums and a discord-info, and gk-lite's
`new_object_sized` ignored the allocation argument and took ~600 B from
the 40 MiB global heap per frame, never freed, until it hit the level
arena. Second bug: all four font textures relocated as `known=0` (the bar
that never became letters) — `gs_note_texture` cut the record list at the
slot of a re-noted (dest,psm), and the level's later page uploads dropped
the font page's records. B83: (1) `new_object_sized` honours a non-symbol
allocation as a frame address (zero it, tag basics at +0, return it — the
kernel's own stack semantics); all new bridges pass the allocation
through. (2) `gs_note_texture` replaces the same-(dest,psm) record in
place. His gate: both failures reproduce with B82's code and pass with
B83; a 60-frame steady-state run shows zero heap growth where B82 grew
440 B/frame.

## Fetch verification (the B45 process, applied in full)

Delta taken from PR #11's own file list (70 files: the whole spike2-b83
tree, 65 + phase1/b83 records, 3 + builds/TEST-CARD-BUILD83.md +
scripts/hostgate.sh MODIFIED + tools/rung3/b83-stack-tests.gc ADDED),
every file fetched at the pinned head b5f10a6dd9 (logs:
phase1/b83-ladder/fetch-verify.log + anchor-verify.log):

- 64/70 byte-exact via get_file_contents (resource.text), git blob
  SHA-1 matching the fetch's own head SHA; a second pass anchored
  69/70 against the head's directory listings (sha + size), zero
  mismatches.
- 5/70 are the empty gensrc markers (.b78-dgo, .b79-gs, .b81-symstr,
  .b82-codelogin, .b83-stack): the head confirms the empty blob; created
  empty locally and anchored.
- `phase1/spike2-b83/source/gkmanifest.h` (1,578,127 B, over the
  connector limit): closed by **reproduction** — after the hostgate run
  the local file's blob is f275ee3368…, byte-identical to the head blob
  (phase1/b83-ladder/manifest-repro.log). 70/70 closed.
- UNCHANGED at the head: tools/opengoal/armv6-goalc-target.patch
  (blob f6b1defc…, same as B79–B82) — no compiler-patch change.
- One process note: the lane's first fetch pass used the 10-char short
  SHA as the ref, which the connector cannot resolve; every file failed
  cleanly (zero written), the pass was killed and rerun against the full
  SHA. No stale content entered the tree.

**Icon borrowing (noted per instructions):** jak.icn + jak-icon.png
copied byte-identical from OUR spike2-b74 tree (md5
16e1c36b34ea75f5aee79b2bff5612d7 / b288edecf528a607b3431be0c8bbf714)
— programme assets, not his code. Same borrowing as B75–B82 (Claude's
PR tree carries no binaries).

## Step 1 — goalc: no rebuild needed, state proven

The cumulative patch is byte-identical to B82's, and the live
~/jak-toolchain/jak-project was proven to be exactly upstream + that
patch (`patch -p1 -R --dry-run` clean, zero rejects —
phase1/b83-ladder/patch-state-check.log). The existing goalc for this
patch state was used as-is. Environment: Ubuntu gcc-arm-none-eabi
13.2.1 (15:13.2.rel1-2) verified present at /usr/bin/arm-none-eabi-gcc
before the gate compile (this time the VM had kept it).

## Step 2 — hostgate (his scripts/hostgate.sh, TREE_NAME=spike2-b83)

Exit 0 (log: phase1/b83-ladder/hostgate-b83.log; full output
~/jak-toolchain/out/hostgate.out). The three B83 lines, **byte-identical
to Claude's own qemu run, figures included**:

```
B83 stack-new 200 iterations sum=207200 want 207200 global-heap-growth=0 stack-served=400 want 400 verdict=PASS
B83 font textures survive later page uploads (relocate src known=1 want 1) verdict=PASS
B83 steady-state global heap frame5=38934688 frame59=38934688 growth/frame=0 verdict=PASS
```

Carried lines all PASS: PLAY returned 0x0; B81 summary symstr=1; B82
object login (depth-cue cell untouched: before = after = fn); DISPATCH
frames=60; GS79 game-text-prims=1; PROPER summary fails=0
verdict=ALL-PASS. GK census: syms=4866 funcs=4901 types=557
statics=724084 fixups=20438 — **identical to Claude's qemu census**
(+1 sym / +1 func vs B82 = the new b83-stack-tests.gc, by design).
**STATE ERROR lines: 0.**

## Step 3 — device build (his scripts/build.sh)

Exit 0 (log: phase1/b83-ladder/device-build-b83.log). Linear heap
patched to 48 MiB in both the .3dsx and the CIA ELF.
cia_parseback.py: title 0x0004000004A4D000 (ticket + TMD agree),
TMD version raw 64832 = **63.20.0**. Self-identification: main.c
BUILD_NUM 83, Makefile "Build 83", build-cia.sh BUILD_NUM=83.

**Drift check vs B82** (scripts/drift.sh,
phase1/b83-ladder/drift-b82-b83.txt): 27 lines, all in the GK/harness
set — `new_object_sized` grew (the stack fix itself), `bridge_new_method`
/ `bridge_object_new` grew (bridges pass the allocation through),
`bridge_pc_texture_relocate` grew (the font-record fix + its logging),
`gk_stack_news` is new (the stack-served counter), gk_func_names /
gk_sym_names +4 each (the +1/+1 census), CSWTCH renumbering and the
standing get_arg alternation. **Zero library drift.**

## Azahar gate — CIA BOOT (the named reads: letters? past the grey point?)

Harness: builds/b83-azahar-gate/run-gate.sh (adapted from B82's; same
SD set — the full CGO/DGO package so ART.CGO is present, mirroring
Nate's card; dwell extended to 14 polls past the font verdict). It
installs JakP0-Build83.cia into the gate's emulated NAND and boots the
installed content .app (…/title/00040000/04a4d000/content/99d1c3ad.app)
— the CIA as an installed title, never the .3dsx. Evidence:
builds/b83-azahar-gate/evidence-20261210-022451/.

What the boot path did (device log jakp0-s2-log.txt):

- TIT.DGO / VI1.DGO / INT.DGO receipts clean; device GK census
  identical to hostgate (4866 / 4901 / 557 / 724084 / 20438);
  **STATE ERROR: 0.** ART.CGO: objs=21 typed=20 linked=20 miss=0.
- **Font records, fixed in the log:** all four `GS texture-relocate`
  lines for the font pages read **known=1** (recs=208) — B82 read
  known=0 on the same lines. `LIVE font found (text uses your font)
  (from ART.CGO, set up here)` at the first poll.
- **The letters read — RESOLVED, for the first time in the gate:**
  the top screen shows yellow text that pixel-profiles as letterforms
  and reads, magnified ×8, as **"3DS PORT - BUILD 79"** (the on-screen
  string still says 79, as Claude's card states). Profile (identical
  at t=90 s, 225 s, 360 s, 630 s): text span 79 px wide, **44% of
  columns completely empty**, in glyph clusters separated by zero
  gaps — a solid bar (B79–B82's gate form) profiles at ~0% empty with
  uniform full-height columns. The magnified crop is in the evidence
  dir (text-crop-magnified.png). This closes the read Azahar could
  never give for B79–B82: the font-record fix is visible, not just
  logged.
- **The leak falsifier — zero growth, decisively:** the LIVE frame
  counter advanced monotonically 1,800 → **37,200** over the full
  dwell (~630 s; 7.4× past B82's ~5,000-frame grey point, ~1.9×
  B82's own gate dwell), Azahar at 100% speed / 60 FPS throughout,
  **no exception of any kind** (exc_seen=0; the run ended by the
  dwell rule, not a halt). Device-log counts: `GK new-method OOM`
  lines **0** (B82's gate log: 89,949); total `GK new-method` lines
  262, all boot/setup (B82: ~119,611); post-LIVE heap new-method
  count **1** (one legitimate permanent allocation) — the per-frame
  `(new 'stack …)` calls are now served from the frame and never
  touch the heap path. Prims hold at 76 / draws 1 the whole run:
  the plain text display, with none of B82's OOM error-path drawing
  (which is what pushed B82 to prims 108 / draws 9).
- Bottom screen shows the clean B83 LIVE UI ("THE GAME IS DRAWING",
  STEP PLAY / KDISP / ID all OK). The Witness streamed the whole run
  (discrx=0).

**Gate vs B82's gate, in one line:** B82's gate reproduced both
hardware failures in miniature (89,949 OOM lines past frame ~5,000;
font textures known=0; the line a solid bar in every frame); B83's
gate shows both fixes on the same surfaces — zero OOM in 37,200
frames, known=1 on all four font relocations, and the bar become
readable letters.

## Push staging

Paths staged at ~/workspace/repo-push/jak-build83.paths (71 paths:
the 70 fetched files + this worklog) — NOT pushed (pushes and
merges are Nate's; PR #11 is Claude's branch).
