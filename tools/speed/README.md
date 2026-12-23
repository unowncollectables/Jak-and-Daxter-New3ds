# Speed checks

Host tools for making a frame cheaper without changing what it draws. No game data: the inputs are made up
in the shape of the game's own.

| File | What it does |
|---|---|
| `check.sh` | runs the two tests below with and without `JAK_FAST_CHAIN` and `JAK_LAZY_UPLOAD`: the outputs must be the same bytes |
| `vram_test.c` | texture pages taking turns in the GS memory, sky blends, every texture format read back |
| `chain_bench.c`, `ocean_chain.h` | an ocean frame (texture, mid tiles, seams, near) through `gs_ps2.c` and the ocean VU1 programs, on ARM |
| `armcount.c` | counts the ARM instructions a test program runs, by function (Unicorn). For comparing two versions, not a time: it knows no caches |
| `matrix.sh` | compiles `main.c`, `gs_ps2.c`, `gklite.c`, `gklite_dgo.c` with every switch set of `PC-RUN.md`, and all switches together |
