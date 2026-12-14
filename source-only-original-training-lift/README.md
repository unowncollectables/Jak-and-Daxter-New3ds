# Geyser Rock original lift collision candidate

The original Geyser Rock Blue Eco lift (17717) is alive with its original indexed triangle mesh and authored path. The mesh references world joint zero. On the previous integrated build, the platform moved but joint zero remained uninitialized throughout that motion. The foreground collision cache rejects a matrix with invalid homogeneous W.

This narrow patch admits the original lift's rigid root publication in the current native world joints service. It keeps the exact entity, input callbacks and original primitive. It does not alter any trajectory, input, collision triangles, save data, or other platform. Apply after the cumulative native joints, switch, fuel cell, and original swim layers, not the earliest joint prototype. Keep the previously authored edge methods and ledge leave-parent linkage.

Synthetic root tests passed under UBSan: two actual input translations, a supported offset callback, and rejection for other actors, wrong types, nonexistent nodes, wrong primitive owner/index, unsupported callback, off-root argument and nonfinite input. The combined ARM build linked. Actual boarding, return portal and handheld play are not verified here.

This bundle contains only the authored C patch and synthetic host fixture. No retail assets, emulator states, saves, or binary.

For a source rebuild, check the generated native function table with `verify-training-water-function-table.py <source-directory>` before linking. An older cached slice omitted the two original Training-water pointers already declared in the manifest; combining that slice with the newer manifest made startup interpret code as a function pointer. The verifier's guarded `--repair` only restores those two known links in that precise incomplete layout. No replacement bytes or game data are needed. The final source build cold-booted and correctly loaded the original earned save (four Cells, 30 Orbs and seven Flies). It admitted the original lift's rigid root: the live matrix had W=1 and the same translation as the original platform. The final stock ride and a full run from above the lift still need testing.
