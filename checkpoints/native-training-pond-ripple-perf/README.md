# Original Training pond lookup QA
This source-only checkpoint is not part of build 64904. No game assets are included.

Run `audit-original-pond-grid.py TRA.DGO --terrain training-full-tfrag.j3dl` with authorized local assets. This verifies that the 1,271 vertices in the final canonical terrain chunk match the 29 original MERC packet fragments in order. It only prints aggregate results.

Build the math test with `cc -std=c11 -O2 -ffp-contract=off -Wall -Wextra -Werror -fsanitize=undefined gk-pond-packed-wave.c test-gk-pond-packed-wave.c -lm -o pond-test`. The scalar fixture and optimized kernel match in 1,179,648 byte comparisons and all 65,536 selector byte pairs. A negative-phase flooring control fails, as expected. The separate analytic cosine comparison differs by at most one encoded byte because it is not the stock polynomial lookup. The C unit also cross-compiles for ARM.

The stock visual path is a wrapped 16 by 16 displacement/slope table, not the separate interpolated ripple-height query used for physics. This kernel models the original signed packet components using ideal integer grid steps for the Training waves. Native GOAL coefficient and clock rounding, interpretation of the slope bytes in the 3DS material, and visual parity with the PS2 are not established. No live renderer or handheld result is implied.
