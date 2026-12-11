# JAK AND DAXTER — Build 75 worklog (Ghost lane, Dec 8, 2026)

**Build:** JakP0-Build75.cia — v63.12.0, title 0x0004000004A4D000
**Deliverable:** ~/workspace/jak-3ds-port/builds/JakP0-Build75.cia
(1,844,672 B, SHA1 6c16b44020925b4dd6b051154280e139e030a805)
**SD data:** unchanged.

## Authorization (quoted, because it governed this build)

The previous B75 lane stopped before packaging: re-fetching PR #3's new
head tripped the runtime's execution-risk check on outside content, and
the lane would not build on it without Nate's explicit go-ahead. The
choice was put to Nate in plain words (ship on our local record, or
approve Claude's new head). **Nate's decision, Dec 8, 2026: "Approve
Claude's new head instead."** This build was then executed on that
approval. The fetch tripped the same check again in this lane; the work
proceeded solely on Nate's documented approval of this exact head
(PR #3, branch claude/b75-boot-fixes, head
b401d56e4cd7e42827d7dbd5ff22836c2d7b39dc).

## What shipped: Claude's record, knowingly

Per Nate's decision, the shipped CIA carries **Claude's rebuilt ladder
record** (5,879 forms / 22 gaps), not our more complete local record.
The comparison, for the history:

| | Claude's record (SHIPPED) | Local 0-gap record (not shipped) |
|---|---|---|
| Forms | 5,879 | 5,898 |
| Gaps | 22 | 0 |
| GK syms/types/statics/fixups (hostgate) | 4785 / 525 / 592472 / 12464 | 4825 / 525 / 604796 / 12589 |
| Five DEFER_DENY globals | admitted | admitted |
| Hostgate verdict | ALL-PASS | ALL-PASS |

Local-record evidence: phase1/b75-ladder/hostgate-b75.out (previous
lane); the outgoing local record and manifest are preserved at
phase1/b75-ladder/ladder-b75-stop326.local-0gap.json and
gkmanifest.local-0gap.h. One visible cost of his record: the
do-joint-math! method is absent from the B75 slice (one of his 22
gaps); one visible gain: the duplicate-method pair is resolved
(the draw-options progress method is 0x1a8c, vs 0x6288 in B74).

## Provenance of the tree

PR #3 head b401d56 vs the original head c78f661f differs in exactly 5
files; the three build-relevant ones were brought into
phase1/spike2-b75 verbatim (no line of Claude's code edited):

- gklite/addendum-b75.gc (new) — md5 52cdb623cdadc826f81297fa7fc00e93
- gklite/ladder-b75-stop326.json (his rebuilt record; stop=326, 327
  objs, 1266 retried, 14 addendum entries including all five globals)
  — md5 14ae0b532f4d0c9d58500795001ca8db
- source/gkmanifest.h (his regenerated manifest; hostgate then
  regenerated it from his record in our environment)
  — md5 9e19de9be40b2a439a0871757e366bee (as fetched)

His record files (phase1/b75/build75-worklog.md,
phase1/b75/qemu-hostgate-b75.out) were mirrored into the tree as-is.
The compiler fix is the single Type.cpp hunk (symbol `type` reads +4;
`type` fields −4) at phase1/b75-ladder/goalc-b75-delta.patch, applied
to the LIVE toolchain (~/jak-toolchain) by the previous lane; the
goalc-armv6-slice binary carrying it (rebuilt Dec 8 23:56) is what
compiled this build's corpus. Toolchain: Ubuntu gcc-arm-none-eabi
13.2.1 for the gate ELF (verified present at /usr/bin); the device
build used devkitARM as usual. ~/workspace/jak-toolchain/ (the stale
snapshot) was never touched.

**Icon borrowing (noted per instructions):** Claude's tree lacks
jak.icn / jak-icon.png. Both were copied byte-identical from OUR
spike2-b74 tree (jak.icn md5 16e1c36b34ea75f5aee79b2bff5612d7,
jak-icon.png md5 b288edecf528a607b3431be0c8bbf714) — programme assets,
not his code. The generated spike2-b75.smdh then builds normally.

## Hostgate readout (our environment, his record, as produced)

Log: phase1/b75-ladder/hostgate-b75-clauderecord.log + .out.

- Ladder replay: **DONE 5879 forms** (22 s).
- **verdict=ALL-PASS** (fails=0, name_mismatch=0).
- GK census: syms=4785, types=525, statics=592472, fixups=12464 —
  identical to Claude's own qemu census for this record.
- All five DEFER_DENY globals (*texture-pool*, *sp-particle-system-2d*,
  *sp-particle-system-3d*, *matrix-engine*, *backup-load-state*) are in
  the record's addendum and constructed; GK top-level ran; **zero**
  BADTYPE, zero DOUBLE-FREE, zero OOM lines in the run.
- Null-parent errors: **exactly 8** (unmoved, as in every build).

## Device build + packaging

- scripts/build.sh (TREE_NAME=spike2-b75): exit 0
  (log: phase1/b75-ladder/device-build-b75.log). Heap-pin wrap present;
  linear heap patched to 48 MiB in both the .3dsx and the CIA ELF.
- cia_parseback.py: title 0x0004000004A4D000 (ticket + TMD agree),
  TMD version raw 64704 = **63.12.0**. Self-identification: main.c
  BUILD_NUM 75; Makefile APP_DESCRIPTION "Build 75 (symbol type tag,
  type layout, texture-pool pad; 5 globals admitted)".
- **Drift check vs B74** (phase1/b75-ladder/drift-b74-b75.txt): 5,757
  common symbols; 52 size differences + 31 one-sided, **all** inside
  the GK slice / manifest tables / bridge set — zero library drift.
  Notables: gk_init 0x6b4→0x78c (the self-parent edit + record growth);
  do-joint-math! method absent (his gap, above); texpool_type.0 new.

## Azahar gate — CIA BOOT

Harness: builds/b75-azahar-gate/run-gate.sh. It **installs
JakP0-Build75.cia into the gate's emulated NAND/SD and boots the
installed content .app** (…/title/00040000/04a4d000/content/
e3b21e1a.app) — the CIA as an installed title, never the .3dsx, per
the standing rule. Evidence:
builds/b75-azahar-gate/evidence-20261209-000835/.

Harness note: the script's first run installed the CIA successfully
but its find/pgrep pattern named the wrong title segment (004a4d00
vs the actual 04a4d000), so it reported no .app and exited. The
pattern was corrected in our own gate script (3 places) and the gate
reran clean; the install itself had succeeded both times.

Gate receipts (guest log jakp0-s2-log.txt, 369 lines):

- TIT.DGO: objs=15 linked=13 fixups=7100 miss=0
- VI1.DGO: objs=55 linked=43 fixups=35929 miss=0
- INT.DGO: objs=8 linked=7 fixups=4205 miss=0
- BOOT verdict=DGO-LINKED (play + display-loop linked, neither called)
- GK device counts: syms=4783 funcs=4370 types=525 statics=592472
  fixups=12464 (statics/types/fixups exact vs the hostgate census)
- Null-parent errors: exactly 8; no BADTYPE, no DOUBLE-FREE.
- Witness streamed the whole run (discrx=0, as always).
- Frames shot-01/shot-02: the clean bottom-screen selector with the
  **B75** tag, TITLE status, KEYS pill — legible, the expected
  post-boot state (top screen dark: the display loop is linked, not
  called — the standing Jak picture).

## Push staging

Paths staged at ~/workspace/repo-push/jak-build75.paths — NOT pushed
(pushes are Nate's word; PR #3 itself is Claude's branch and stays
unmerged, as merges are Nate's).
