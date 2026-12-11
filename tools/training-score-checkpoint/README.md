# Training score refill checkpoint

This is a source checkpoint, not a new console build.

The experimental adapter gives the existing time-bounded score refill
one opportunity after native game dispatch. It doesn't bundle audio,
change the bank, or modify game rules. It preserves the original
after-dispatch call. The existing score logic still owns timing,
buffering, and what to do when no music bank is active.

The ROM-free ARM fixture covers 18 baseline, witness, and normal hook
cases. Actual playback is pending in the paired Azahar check (same
original score bank with and without the extra call, then a missing-bank
control). Do not infer physical hardware behavior from this.

To reproduce the ARM fixture, assemble `score_refill.S` with
`arm-none-eabi-as -mcpu=mpcore` and use
`arm-none-eabi-objcopy -O binary -j .text`. Name the output
`score-no-diag.bin` for the default build. For the two diagnostics,
use `--defsym QA_WITNESS=1` and `--defsym ADD_REFILL=0` or `1`, named
`score-0.bin` and `score-1.bin`. Then run
`python3 test_score_refill.py /path/to/local/shims` with Unicorn
installed. Outputs and original game data stay local.
