# Build 74 worklog — the PR #2 reconciliation build

**Date:** Dec 8, 2026 (Ghost). **Tree:** `phase1/spike2-b74` (copied
from the shipped spike2-b73; the shipped tree was never edited).
**CIA:** `JakP0-Build74.cia`, 1,867,712 B, SHA1
`7734fd2187dc319fab1931183e9dc76a5ed01fd0`, title
0x0004000004A4D000, **version 63.11.0** (parse-back verified).
**Azahar gate: WAIVED by Nate for this build** ("no need to test
it or anything, just give me it after and i will [test it]").
The hardware log is the verdict, as always.

## What B74 is

Our B73 line (0-gap ladder, bridge-pointer fix, statics 0xA4000,
texture-pool admitted, TIT/VI1/INT linking — hardware FULL PASS)
plus the adopted subset of Claude's PR #2, per the reconciliation
audit in `phase1/b74-reconciliation.md`:

1. **Catch-frame stacks out of the global heap** (his fix f):
   GK_CATCH_OFF 0x600000 → 0x480000, plus his two layout
   _Static_asserts. Our catch region sat inside the global heap
   span (0x500000..0xD00000); it now sits directly above the
   process stacks, clear of GK_GLOBAL_OFF.
2. **Manifest parents re-derived from the type system** (his
   fix d2): the slice compiler now re-derives every type row's
   parent after all rows exist (inserted into
   goalc/armv6_slice_main.cpp; goalc rebuilt; the regenerated
   manifest changed **215 of 524 parent rows** — basic→structure
   (was type), type→basic (was root), number/integer/float/kheap
   and ~200 game rows got real parents; row order, names and
   sizes unchanged, compiled slice byte-identical to B73's).
   tools/opengoal/armv6-goalc-target.patch regenerated from the
   live tree (slice_main section spliced and verified
   byte-identical to the live file; the other 20 file sections
   untouched).
3. **Object is its own parent** (his fix d3): types_build maps
   object's negative manifest parent to the type's own offset
   instead of 0, matching GOAL's kernel.

**Not adopted** (audit has the full evidence): his compiler
dispatch flip (a) and type-layout change (d1) — the same
interface our B73 bridge fix already corrected from the kernel
side; landing both would double-correct method dispatch. His
bump-allocator global heap (b) — texture-pool's overrun does not
convict against our free-list heap (admitted clean on B73
hardware), and the bump heap is incompatible with B73's
free-translation design. His symbol-tag pair (c) — the defect
does not manifest in our convention (process creation proven
every boot since B69); it stays first in the suspect queue for
U4 (below). His statics raise (e) was already byte-identical in
our tree (duplicate).

Build-number bumps in the three places: main.c BUILD_NUM 74,
Makefile APP_DESCRIPTION, build-cia.sh BUILD_NUM 74. SMDH reads
"Build 74 (PR2 reconciliation: catch out of global heap +
manifest parents)".

## Hostgate record (construction record, per Nate's steer)

**Toolchain trap found and fixed first:** the VM had lost the
Ubuntu gcc-arm-none-eabi 13.2.1 package, so hostgate.sh silently
fell back to devkitARM 16.1.0 — whose gate ELFs spin forever
under qemu (the documented B72 trap). Proven by control: the
pristine B73 configuration rebuilt with 16.1.0 hung identically
(0 bytes out, timeout). Installed gcc-arm-none-eabi
(15:13.2.rel1-2) from apt; the gate then ran normally. First
(zero-byte) run's log kept as `b74-ladder/hostgate-b74.log`;
the real run is `b74-ladder/hostgate-b74-run2.log` +
`hostgate-b74.out`.

**Ship-image gate (spike2-b74, record ladder-b73-stop326.json):**
- Ladder replay: **5,898 forms** (B72/B73 record reproduced).
- GK init: **syms=4824 funcs=4398 types=524 statics=604796
  fixups=12589** — every B72/B73 number exact.
- GK top-level ran; PROPER summary fails=0; **verdict=ALL-PASS**.
- Null-parent state errors: **8** — unmoved, as in B69–B73 and
  in Claude's tree (upstream inherit-state ordering wart;
  neither lane's fixes touch it).

**U4 spot check (scratch tree spike2-b74x, ship record +
ADDENDUM 4 = *matrix-engine*): still CONVICTED in the gate.**
GK init for that image: syms=4825 types=525 (mood-context's
define registers), then `GK method-set BADTYPE off=0x390b0
id=17` (the known part-id-spray wart, same offset as B73) and a
segfault in top-level — the same signature family as B73's U4.
So the parent re-derivation did NOT root-cause U4; per the
audit's pre-registration, Claude's (c) symbol-tag mechanism is
the next suspect for the mood-context wild store. The ship
image is unaffected (B73 record, matrix-engine still denied).
U2/U3/U5 (particle systems, backup-load-state) were not
re-run: their B73 convictions were end-of-top-level heap
exhaustion, and B74 changes no heap capacity; they remain a
heap-geometry rung for a later build.

## Device build

scripts/build.sh (TREE_NAME=spike2-b74): make + build-cia.sh +
parse-back all clean (log: `b74-ladder/device-build.log`).
CIA ELF carries the 48 MiB linear-heap patch, same as B73.
**nm -S drift vs B73** (`b74-ladder/drift-b73-b74.txt`): no
library symbols moved; the only real change is `gk_init`
0x69c → 0x6b4 (+24 B, the types_build self-parent edit). (The
`get_arg` lines the check prints appear identically when the
check is run B73-vs-B73 — a pre-existing duplicate-symbol
artifact of the check itself, control run done.)

## For the hardware run

Same test shape as B73: install, boot, the Witness streams,
TIT/VI1/INT link at boot. What to watch in the log: GK numbers
(4824/4398/524/604796/12589), zero DOUBLE-FREE/OOM/heap faults,
the 8 null-parent errors (expected, named children as in B73),
and whether anything in the boot path behaves differently with
corrected type parents (method inheritance now walks the real
chains — the gate says the image is sound; hardware arbitrates).
No SD changes.
