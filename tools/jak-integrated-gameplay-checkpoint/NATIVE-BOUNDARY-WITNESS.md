# Original native level boundary: register, evaluate, cross

These exact-image witnesses are deliberately isolated native QA tests.
They are not part of a distributable playable build. Keep the original
generated route data, banks, generated images, logs, and game assets private.

- The earlier prototype had reached stock Sandover in Azahar but never
  entered its three original draw and boundary routines during play.
  A separate ARM entry counter stayed zero on those three routines.
  One previously assumed constructor address was a DMA-buffer routine;
  the linked function table and load-boundary type method identify the
  actual typed constructor instead. Do not call the earlier address.
- The first replacement runs once after real GOAL top-level initialization.
  It executes the native class constructor and fills a single original
  player-driven line from the authorized template source. It checks the
  method identity before calling it and publishes only after the fields
  are populated. It never changes a region or player's position.
- The second replacement runs the existing original boundary evaluation
  after the ordinary native target post-movement step, not inside the GPU
  submission path. Exact ARM compilation and both native A/B boot tests
  passed. Both had the same unmodified stock Sandover start and original
  57,968-vertex Village bank. The boundary remained uninitialized
  (triangle count 0) without the simulation call and initialized (count 1)
  with it. The updated camera/player vector history advanced with input.
- A third **warp-assisted** diagnostic started near the original trigger
  with private original approach terrain. Ordinary analog input crossed
  the line. Native Beach changed from loaded/hidden to active/displayed,
  and the game logged "Displaying level beach [display]". Jak remained
  assigned to Sandover; no normal same-save handoff or full level
  playthrough is claimed. No hardware result is claimed.

Use the local authorized original boundary source and exact v81 image.
Build with the ARMv6 toolchain:
`build_boundary_boot_witness.py` emits the registration test.
`build_boundary_update_witness.py` adds the separately qualified native
update. The readback front and verifier take A/B captures from stock
Continue and normal movement; `--expect-active` selects the update test.
The crossing verifier deliberately distinguishes scene activation from
player ownership. No QA position seed belongs in the integrated build.

Next: connect the normal Sandover approach, preserve both real adjacent
level states, and align player/collision/render routing once native player
ownership changes. Retry both directions using a single disposable
ordinary save, without a QA position seed or forced level-state writes.
