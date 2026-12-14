# Geyser Rock recovery continuation

This continues the same integrated build following `source-recovery-reset-merge`. It is a source-only checkpoint and does not modify main or ship commercial data, a test bank, or a binary.

Copy the supplied C/headers and authored ARM wrapper overlay into the cumulative `source/` directory. Apply `foreground-enable.patch` with zero fuzz, then rebuild using the same toolchain. Two native foreground fixes restore indexed collision queries and joint publication; a previously verified finite AABB path guards the actual original bounds. No gameplay actor is spawned or moved by the test harness. The common source tests, title and retained bank operate independently of the recovered geometry.

With prior private assets, the restored New 3DS target passed the normal title, first-slot load, native Geyser Rock render, and ~2.5 m of ordinary Circle Pad movement in Azahar. The same disposable bank kept 4 Power Cells and 7 Scout Flies and remained byte-identical. The previous lane logged 634 illegal collision-primitive warnings along that bounded path, while the new lane logged none. This does not certify every collider or imply real handheld testing.

For private art regeneration, use the matching owned US game extraction, OpenGOAL 0.3.6, and the prior authorized Training data. The extractor's level output should include Training GLBs, textures and actors; enable `dump_objs` and `disassemble_data` in a second run scoped to crate-ag, buzzer-ag, fuel-cell-ag, jng-iris-door-ag and pontoonfive-ag with GAME.CGO and TRA.DGO present. Run `rebuild-private-geyser.sh` with the v175 archive tree, the checkpoint-branch Git checkout with tools, the extraction output, the prior private assets, and a new private output directory. The reconstructed corrected Geyser Rock bundle matches the pre-reset hash exactly. Use it as `training-full-tfrag.j3dl` and put `authored-stage` model files in the same disposable SD staging directory, not on GitHub. Retail inputs and generated files are never included here.

Past and current emulator proof do not establish a new clean Blue Eco route or physical-New-3DS readiness.
