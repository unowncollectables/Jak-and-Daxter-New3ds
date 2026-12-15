# Native Training collision joints

This opt-in source checkpoint uses the original live animation decoder and
original parent hierarchy to publish world matrices for Training collision.
On the reproduced punch path, the hand joint had an all-zero transform.
The repaired path produces a moving, finite strike sphere with the original
1.3 m active radius. The sample buffer is explicitly 16-byte aligned even
when the runtime heap returns a pointer aligned to eight bytes. Only the
recognized actor types use this fallback, and it does not take over when
the runtime already has the original compiled joint method.

Verified in an isolated, 17,000-frame Azahar run with normal title/load and
Training controls. The original punch clip used the animated strike volume
and Jak stayed grounded after the punch. The run did not verify destruction
of an authored crate, the second fall-through, or performance on a New 3DS.
The full joint update needs more profiling: later emulator windows showed
longer frame intervals. This checkpoint is not enabled in the preview or
builder. It includes no telemetry, retail files, saves, or game binaries.

For a compatible private reconstructed runtime, use
`python install-animated-collision-joints.py /path/to/runtime/source --check`
before applying it without `--check`. The installer refuses nonmatching
entry-point anchors or differing source files. The host matrix contract is
`cc -std=c11 -O2 -ffp-contract=off test-native-joint-matrix.c native-joint-matrix.c -lm -o test-joints && ./test-joints`.
