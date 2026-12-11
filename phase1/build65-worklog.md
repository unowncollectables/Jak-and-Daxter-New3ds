# Build 65 worklog: 64-bit register pairs + ladder to 281

Dec 7, 2026 (batch; qemu-gated; no hardware test planned).
Tree `phase1/spike2-b65`. Baseline: the B64 qemu gate.

## 1. 64-bit register-pair support (goalc ARMv6 "wide mode")
When a function has a 64-bit need that the B40/B41/B64 special rules can't prove,
it switches to wide mode:
- A multi-use true 64-bit constant, or
- a shift >= 32 outside the high-word rule.

How it works:
- The low word stays in the allocated register.
- The high word lives in a frame shadow slot (`IGenARMv6Text::hi_off`).
- **Taint:** only variables that can be wider than their low word get a slot.
  - Seeds: non-sign-extended constants, shl/shr/shlv/shrv, imul64, 8-byte loads, and 128->GPR moves.
  - 64-bit math and moves propagate the taint.
  - Untainted operands use the type's extension (int family = sign, else zero).
  - This keeps main-cheats inside the 4 KiB addressing reach.
- Ops handled as pairs:
  - add/sub (carry/borrow), and/or/xor/not
  - const shifts 0..63, variable shifts (mod 64)
  - imul64 (low 64 of the product)
  - eq/ne/lt/ge/gt/le compares (signed and unsigned)
  - 8-byte loads and stores
  - GPR<->128 moves (lane 1 = high word, so `static-sound-name` packs right)
- Not handled as pairs: IMUL_32, div and mod keep the 32-bit result, extended (MIPS mult3/div semantics).
- **8-byte store audit (all functions):** an 8-byte GPR store now writes the high word too.
  - Outside wide mode, that word is the type's extension of the 32-bit value.
  - Before B65 it was left as stale memory.
- `GOALC_WIDE_ALL=1` forces every function into wide mode, for testing. The whole
  corpus then also gates ALL-PASS (the slice is 21 MB), which is a broad
  self-consistency check of the pair codegen.
- Gate: new `W64` lines from `tools/rung3/w64-tests.gc`, appended to the gate
  corpus. 23 bit-exact checks against native C uint64 math cover const multi-use,
  carry/borrow, shl/shr/sar const and variable (4 and 36), mult3 vs imul64,
  compares, load64, store8 sign/zero extension and the sound-name 128 pack.
  All PASS.

## 2. Ladder
- The retry recovered 64-bit forms:
  - main-cheats (main is now fully linked)
  - collectables 25/35: add-blue-motion, the jump/wait/notice-blue states, fuel-cell init, …
  - collectables-part 27/116 (the B64 failures caused by the goalc rebuild during the run)
- Walked gd 276..281: process-taskable, pov-camera, powerups, crates, hud, hud-classes.
- Totals: 243 objects, 3,814 forms, 1,116 defuns.
  Gate init: syms=3445 funcs=2988 types=367 statics=182992 fixups=5037.
- Record `gklite/ladder-b65-stop281.json`. The replay is byte-identical.

## Remaining gaps
- **Texture IDs (next big blocker class).** defpart `(:texture (name tpage))`
  needs the texture-ID table, which "could not be evaluated at compile time".
  Most new gaps (powerups, crates, hud-classes, collectables-part) come from this.
  The table is disc-derived (tpage dir), so under BYO-ISO it has to be built at
  install time from the user's ISO, or resolved at runtime. That needs a design decision.
- 64-bit values passed across calls/returns are 32-bit (GOAL args on this port are
  one register). No failure is known to come from this.
- The other gaps are named forward refs (e.g. draw-string-xy-scaled, a pc-port
  joint callback) and the old `_M_range_check` codegen bug (1 per object).
- Lesson: goalc links libcompiler.so from the build dir, so never rebuild goalc
  while a ladder runs (this caused B64's 98 false gaps).
