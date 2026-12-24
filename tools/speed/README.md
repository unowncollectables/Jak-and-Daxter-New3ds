# Speed checks

Host tools for making a frame cheaper without changing what it draws. No game data: the inputs are made up
in the shape of the game's own.

| File | What it does |
|---|---|
| `check.sh` | runs the two tests below with and without `JAK_FAST_CHAIN` and `JAK_LAZY_UPLOAD`: the outputs must be the same bytes |
| `vram_test.c` | texture pages taking turns in the GS memory, sky blends, every texture format read back |
| `chain_bench.c`, `ocean_chain.h` | an ocean frame (texture, mid tiles, seams, near) through `gs_ps2.c` and the ocean VU1 programs, on ARM |
| `otex_gpu.h` | for `chain_bench.c`: the sea texture as the GPU draws it (`JAK_OCEAN_TEX_GPU`), worked out on the CPU and compared with the GS model |
| `ground_check.sh` | `ground_bench.c` with and without `JAK_BG3_FAST` and `JAK_FAST_C3D`: the game's own `native-bg3.inc` and the real citro3d draw a made-up level; `ground_compare.c` checks that the GPU gets the same triangles, order, state and colours, less triangles wholly outside the view (`JAK_BG3_FAST`), and the very same command words (`JAK_FAST_C3D`). `EXT=` as for `matrix.sh` |
| `tod_test.c` | the ground's time-of-day palettes against their plain definition |
| `armcount.c` | counts the ARM instructions a test program runs, by function (Unicorn). For comparing two versions, not a time: it knows no caches |
| `matrix.sh` | compiles `main.c`, `gs_ps2.c`, `gklite.c`, `gklite_dgo.c`, `fast_c3d.c` with every switch set of `PC-RUN.md`, and all switches together |
