# Build 76: `(play)` runs to the end

**Base:** Build 75 (`claude/b75-boot-fixes` @ b401d56), in B74's
convention: bridges return base+4, the tag sits at ptr-4, methods sit at
16+4·id.

**Gate:** qemu hostgate **ALL-PASS** (`phase1/b76/qemu-hostgate-b76.out`).
The gate now ends by calling the game's own entry point,
`(play #f #f)`, the way the GOAL kernel does after boot. It requires
`PLAY returned 0x0` (play's last form). The device build (main.c) makes
the same call after the PROPER summary. It logs and flushes before and
after the call, so if play crashes on hardware, the log shows where.

## What play does now (qemu)

```
PLAY call (play #f #f)
(play :use-vis ... :init-game ...) has been called!
*kernel-boot-message*: 0
DGO open FAIL path=sdmc:/jak3ds/ART.CGO      <- no disc files on the gate host
GK UNSET-METHOD obj=0x1000 caller=...        <- (level-status-set! #f 'active): no level loaded
PLAY returned 0x0 verdict=PASS
```

`alloc-levels!` allocates both 10.7 MiB level heaps. After that, play
runs `set-blackout-frames`, `level-get-for-use`, the load-state
requests and `(on #t)`, and returns.

## Fixes, in the order play hit them

1. **Kernel process pools** (`gklite/addendum-b76-kernel-pools.gc`).
   gkernel.gc's `*null-process*`, the dead pools, `*active-pool*` and
   the display/camera/target/entity/default pools, with their
   `change-parent` and `mask` forms. These are 23 top-level forms the
   ladder classed as exec. Without them, play's `(stop 'play)` read
   null pools.
2. **`*level*`** (`gklite/addendum-b76-level.gc`). This is level-h.gc's
   top-level `(if (zero? *level*) (set! *level* (new 'static
   'level-group ...)))`, which the ladder also skipped as exec.
   `(alloc-levels! *level*)` was a method call on 0.
3. **Static basics get a type tag at ptr-4.** This is a compiler change
   in `CodeGenerator_armv6.cpp`, in the patch. Virtual dispatch reads
   ptr-4. Bridge-allocated objects already had a tag there, but static
   ones (header-addressed, with the type at +0) had nothing, so
   `alloc-levels!` on the static `*level*` jumped through 0. Each static
   basic and string now gets a type fixup in the word just before it.
   That word sits in the 16-byte alignment padding, so the object stays
   16-aligned. Statics grew from 592,472 to 668,628 B. **The statics
   region is 671,744 B, so only ~3 KB is left. B77 must raise
   GK_STATIC_REGION before adding statics.**
4. **`object`'s new honours its size argument** (`gklite.c`
   `bridge_object_new`). In the GOAL kernel, `(method-of-type object
   new)` is `alloc_heap_object(heap, type, size)`. Every
   `(object-new alloc type size)` passes the real size: dead-pool-heap,
   process, and other dynamic sizes. gk-lite sized everything from the
   type, so `*nk-dead-pool*`'s record array ran past its 108-byte block
   and wrote a self-link into the global free list. play then hung
   forever in `gk_heap_alloc`. This was found with the new
   `-DGK_HEAP_CHECK` (debug only, off in the device build). basic and
   structure keep the 2-arg bridge, because `new_basic` ignores its
   size, as in the GOAL kernel.
5. **EE block 32 → 56 MiB; global heap 8 → 32 MiB.** With honest sizes,
   the dead pools (2.9 + 0.4 MiB), the 3.3 MiB nk heap and play's two
   10.7 MiB level heaps need ~23.4 MiB of global heap (qemu peak). The
   DGO level arena moves to 0x2500000 and stays 19 MiB. The app heap is
   pinned at 96 MiB (B38.1), so 40 MiB is left beside the EE block.
6. **Method inheritance** (`bridge_method_set`). GOAL's method_set
   copies a new method into every child type that still holds the
   parent's old one. gk-lite only wrote the named type, so a child
   without its own method called EE+0. This also **clears all 8
   `[STATE ERROR] inherit-state got a null parent state` lines** that
   B75's gate printed.
7. **Unset method slots** now hold `bridge_unset_method`, which logs
   `GK UNSET-METHOD obj= caller=` and returns #f instead of jumping to
   EE+0. The word before symbol slot 0 holds the symbol type, so
   dispatch on #f is defined.

## Ladder record

`gklite/ladder-b76-stop326.json` is the B75 record replayed with
`LADDER_ADDENDUM_APPEND=1`, plus the two addendum files: 38 addendum
forms in total, all admitted, with no new gaps.

## Not done yet (next rungs)

- **display-loop does not run.** `(on #t)` creates the display process,
  but nothing schedules GOAL processes. The GOAL thread primitives
  (`return-from-thread`, `return-from-thread-dead`, `reset-and-call`,
  `thread-suspend`, `thread-resume`, catch-frame `new`,
  `throw-dispatch`, `set-to-run-bootstrap`) are x86 asm in the PC port
  and have no ARM version. gk-lite already has a C context switch
  (`gk_switch`), and that is the base for them.
- **Level loading.** play asks for a level, but the DGO RPC path
  (`load-continue`) is not wired to `gk_dgo_load_file`, and the code
  objects in DGOs are MIPS (we compile that code from source instead).
- **Drawing.** The engine builds PS2 DMA chains for the GS. Drawing
  needs a DMA → citro3d translation layer, which is a big piece of
  work.
