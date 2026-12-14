# Training actor observer checkpoint

The diagnostic observer tracks 25 pairs of actor and flag words. The
original preview reserved only 44 words. This emulator-only recovery
moves all six address calculations to a separate 50-word region and
updates the original zero-fill from 176 to 200 bytes. It doesn't modify
actual actors, saved progress, or the native update logic.

The original slot search already bounds the index to 25. The ROM-free
ARM check exercises those slots across 621 updates and tests that both
adjacent boundary sentinels, the stack and condition flags are untouched.
Native regression is still pending.

Assemble and extract the shim with GNU ARM tools, then run
`python3 test_observer.py /path/to/actor_observer.bin` with Unicorn.
The separate local image maker uses the exact no-diagnostic score
candidate as its verified parent. No console installer is created.
