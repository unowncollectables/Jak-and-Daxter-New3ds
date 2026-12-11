# Build 77: GOAL threads on ARM, the game's init runs, display-loop runs 60 frames

**Base:** Build 76 (`claude/b76-play` @ a108184), same convention (bridges
return base+4, tag at ptr-4, methods at 16+4·id).

**Gate:** qemu hostgate **ALL-PASS** (`phase1/b77/qemu-hostgate-b77.out`).
After the PROPER checks the gate now:

1. spawns the display process (`display-loop`) the way `(on #t)` does,
2. calls `(play #f #f)` (must return 0),
3. runs the GOAL `kernel-dispatcher` for 60 frames. Every frame must resume
   and suspend at least one process.

```
DISPLAY spawn proc=0x10f736c verdict=PASS
PLAY returned 0x0 verdict=PASS
DISPATCH frame=0 ret=0x1008 starts=7 resumes=8 suspends=8
DISPATCH frame=1 ret=0x1008 starts=2 resumes=6 suspends=6
DISPATCH frame=59 ret=0x1008 starts=2 resumes=6 suspends=6
DISPATCH summary frames=60 idle=0 verdict=PASS
```

Eight game processes start (display, camera master/combiner, time of day
and others the load spawns) and six of them run every frame. Nothing is
drawn yet. No level is loaded (no DGO RPC), so there is no geometry, and
the DMA chain is not turned into citro3d draws.

The device build (main.c) does the same after the PROPER summary: it
spawns display, calls play, runs 60 dispatcher frames, and flushes the
log after each frame.

## The thread layer (gk-lite)

GOAL threads in OpenGOAL are x86 asm. gk-lite now runs each GOAL thread
on its own 64 KiB host stack and switches with `gk_switch`:

- `thread-resume`: either starts a `set-to-run` (rreg0 = function,
  rreg1..6 = args) or continues a suspended thread.
- `thread-suspend` (`gk_thread_suspend_hook`, asm): switches out. On
  resume it returns with **pp = the thread's process**, as the kernel's
  resume does. The `(suspend)` macro sets pp to the top thread before the
  call, and leaving it there broke the second suspend of every process.
- `reset-and-call`, `return-from-thread(-dead)`, catch/throw (setjmp and
  longjmp), and `gk-state-jump`. That last one is used by an `enter-state`
  override that `tools/rung3/kernel_arm_overrides.py` generates from the
  checkout.

## Compiler fixes (tools/opengoal/armv6-goalc-target.patch)

| Fix | Symptom |
|---|---|
| Integer divide saves r0–r3, r12 and lr around `__aeabi_idiv` | sin's address in r3 was lost across `(/ 180 10)` (make-debug-sphere-table) |
| Method dispatch on a strict basic child reads the type at +0 | basics laid out inline (the levels inside `*level*`) have no ptr-4 tag. vis-clear jumped through 0 |
| `(-> x type)` reads the ptr-4 tag, and stores mirror to both words | the task-control fixup loop asks whether array elements are symbols |
| `(-> sym value)` reads +0 | it read the tag word |
| Static basics sit at 16k+4 | rtype-of tests the low 3 bits, so a 16-aligned static read as a binteger |
| `(-> arr i)` on boxed arrays reads data at +16 | it read one element early (`*task-controls*` 0 was its content-type) |
| Type heap-base goes in the manifest | `activate` put camera-combiner's main thread on top of its own fields |
| A function defun'd twice gets its own asm label | the play override broke the assembler |
| `pop {pc}` for `ret` (B77 WIP) | x86 push+ret jumps |

## gk-lite fixes

- `#f` and `#t` static fixups resolve (they are not in the symbol name
  list). `*hud-parts-pc*` battle-enemy read as 0, which GOAL treats as true.
- `rpc-busy?` returns 0 (idle). Returning #f spun the sound loader wait.
- Structures allocated with `new` no longer get a type word at +0
  (texscroll-globals `requests` was the type pointer).
- Gap stubs return their first argument, or #f for predicates.
  math-camera's new method returns `update-math-camera`'s value.
- def-mips2c functions (PC-port C++) get logging stubs too.
- `*run*` is #t when display spawns.
- The fake scratchpad (64 KiB) and the 32 KiB `*dram-stack*` live at the
  top of the EE block (`GK_SCRATCH_OFF`, `GK_DRAM_STACK_OFF`). Before this
  they were at 0, so the dispatcher's temp threads landed on the symbol
  table (`*sound-loader-rpc*` became 0x100).

## Corpus / ladder

- `mkcorpus_game.py`: base gaps from 64-bit shifts and constants are
  retried, because they compile since Build 65's wide mode
  (dma-buffer-add-buckets, set-display, the GS state setters). A
  `define-extern` no longer blocks the defun that follows it (set-display
  was lost).
- `game_ladder.py`:
  - Multi-line `(new 'static\n 'type` defines are deferred instead of
    dropped. That gives 101 more globals, including `*walk-mods*`.
  - **LADDER_BASEGAP** retries base functions that needed a later symbol:
    update-math-camera, init-for-transform and set-time-ratios.
  - **LADDER_GAMEINIT** admits the ladder objects' own load-time exec
    forms in load order after every define. That is 453 forms: set!s, mood
    and sky tables, the task-control fixup, the identity matrix, and so on.
  - Skipped on purpose:
    - debug-segment blocks and debug menus (retail has `*debug-segment*` #f);
    - `activate-hud-pc` (its skeletons need GAME.CGO art);
    - static load boundaries (their quoted-list templates read back as
      garbage, which is open for B78).
- The play override (`kernel_arm_overrides.py`) guards
  `(level-status-set! (level-get ...) 'active)`, because no level loads yet.

The record `gklite/ladder-b77-stop326.json` replays all of this. hostgate
regenerates the corpus from it.

## Still open (next rungs)

1. DGO level load: ART.CGO / village1 from the user's own disc files
   (BYO-ISO), through gklite_dgo.
2. Turn the DMA buckets display-loop fills into citro3d draws.
3. service-cpads is still a gap (`*cpad-history-list*` ordering), so there
   is no pad input in GOAL yet.
4. Static quoted lists (load boundaries, debug menus) read wrong on ARMv6.
