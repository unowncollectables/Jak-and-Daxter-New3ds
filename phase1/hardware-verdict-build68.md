# Jak 1 New 3DS — Build 68 hardware verdict

Filed Dec 7, 2026. Evidence: Nate's hardware run, log
`jakp0-s2-log-132b189e.txt` (flight log, `LOGWRITER stop:
dropped=0 bytes sync_timeouts=0` — the log lost nothing;
the file ends at `EXIT clean`, not a truncation). This is
the Grok proper line's first hardware receipt since B58,
and the first hardware anchor for the return claims audit
(`phase1/return-claims-audit.md`).

## Verdict: PASS — all four of the handover's GOOD lines met

| Handover criterion | Log evidence |
|---|---|
| `BOOT verdict=DISPLAY-LOOP-LINKED` | Printed **twice** — run=1 (`trigger=auto-launch`) and run=2 (`trigger=menu-start-game`), both ending `(play + display-loop linked; neither called)` |
| `dropped=0` | `LOGWRITER stop: dropped=0 bytes sync_timeouts=0` |
| clean EXIT | Full teardown sequence (`TEARDOWN begin` → `appExit done` → `C3D_Fini done` → `gfxExit done`) then `EXIT clean` |
| statics != 0 | `statics=563004` |

None of the BAD lines occurred: no `GK BAD statics image`,
no freeze (both runs completed the full ladder and the
session exited), no crash or dump.

## GK init — the handover's claim reproduces to the digit

Handover claim: `syms=4570 funcs=3999 types=509
statics=563004 fixups=11496`.

Hardware, both runs, identical:

```
GK init ee=0x8026000 size=33554432 symtab_off=0x1000 syms=4570 funcs=3999 types=509 statics=563004 fixups=11496
```

Corroborated by the boot census lines: `symtab_slots=4572`,
`types count=509`, `statics off=0xc000 bytes=563004`,
`fixups=11496`, `ee_size=33554432`. The gate-tier numbers
the claims audit verified are now hardware-anchored for
the boot leg.

## Memory — the qemu blind spot did not bite

The B68 image is ~45% bigger than the last
hardware-verdicted proper build, and qemu does not model
3DS memory limits — this was the run's named risk. On
hardware it fits, with headroom:

- `HEAPGRANT remaining=181501952 heap=100663296
  linear=80838656` — the heap/linear split is **pinned to
  B36's split**; the log itself records that libctru
  2.7.0's unclamped auto split would have been
  heap=147947520 / linear=33554432 (the pin is doing real
  work: the auto split would have starved linear).
- GK EE block: 33,554,432 B at 0x8026000 (app heap).
- Boot census after the full GAME image is resident:
  `ee_headroom=28835840` (~27.5 MiB spare inside the EE
  block), `common_heap … free=1048576 free_blocks=1`
  (the 1 MiB common heap untouched), stacks region
  524,288 B.
- Linear free through init: 79,225,856 (gfx) → 75,031,552
  (c3d) → 75,028,480 (bootgfx).

Boot-leg memory is therefore retired as an unknown for
this image size. It says nothing yet about level-load
memory — no level has loaded.

## How far the boot got

The full DiskBoot ladder ran **twice in one session**
(auto-launch, then menu-start-game), deterministically —
run 2 reproduces run 1's census numbers exactly.

- Probes: `KERNEL.CGO` 8 objs / 64,960 B; `GAME.CGO`
  328 objs / 6,625,072 B; `TIT.DGO` 15 objs / 1,325,888 B
  — all present on the card.
- Walks: KERNEL 8/8; GAME 328/328 (6,604,016 B walked,
  `main=1` found); TITLE 15/15.
- The GAME top-level **ran** on hardware (`GK top-level
  ran fv=0xf830bde8`; the long new-method/kmalloc stream
  is that execution), completing in both runs.
- BOOTARM: `have=21 miss=1` — the one miss is
  **title-start**; `kernel-dispatcher` and `play` both
  linked (`kdisp=1 play=1`); `display-loop` resolved.
  Self-test `identity(42)=42 … OK`;
  `*entity-debug-inspect*` global resolved OK.
- Core census as designed: core 1 create REFUSED
  (0xe0a01839), core 2 GRANTED — loader and log writer
  on core 2, render thread never touches the SD card.

## Named warts (non-blocking, on the record)

- **8× `[STATE ERROR] inherit-state got a null parent
  state`** during top-level execution (children 28120,
  21896, 11688, 0), identical in both runs; execution
  completed regardless. The state machinery is exactly
  what `play` / `title-start` will exercise — this is
  the first place to look when play is first called.
- `GK mips2c-lookup draw-string -> stub` — one expected
  bridge stub, both runs.

## What this proves / what stays open

**Proves**

- The full-GAME gk-lite image boots on real New 3DS
  hardware, end to end, twice, and exits clean — the
  proper line's foundation holds on real memory, not
  just in qemu.
- The handover's boot-leg claims (GK init line, ladder
  coverage of game.gd, gate shape) are hardware-true.
- Clean in-app exit on file (the class 44 HOME-park
  branch remains untested — this exit was the app's own
  teardown).

**Leaves open (the road, in the handover's own order)**

1. **The 311 gaps** — compile-side; this run neither
   exercises nor reduces them.
2. **Level loading from the user's DGOs** — TIT.DGO was
   walked/probed only; no level has loaded, so
   level-load memory and the DGO load path are still
   unproven on hardware.
3. **Calling play / display-loop** — linked, **not
   called**. No visible proper-line output exists yet,
   and `title-start` is still missing. The null-parent
   STATE ERRORs above are the named watch item for
   this step.
