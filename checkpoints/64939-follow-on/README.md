# Jak follow-on checkpoint (source only)

Start from the exact [64938 source stack](../64938-fidelity/README.md). The delivered 64938 CIA and SD files are not replaced by this checkpoint.

1. `15-cinematic-eye-use-existing-render-fence.patch` moves original eye-texture updates behind the frame's existing synchronization point rather than waiting twice. A focused Azahar run retained all four visible original eye-layer actors in Misty B segments 0–3.
2. `16-exact-clip-xyw-terrain.patch` computes only the homogeneous X/Y/W coordinates used in terrain visibility, with the installed ARM library's original accumulation order and unchanged clipping rules. The final live Geyser Rock comparison matched 602,112 visibility decisions with zero differences. The cumulative ARM build passes.
3. `17-authored-beach-sky-anchor.patch` centers the original Beach sky roof in world coordinates for the D2 cutaway. The same-camera Azahar comparison restored the authored sky while the water, foreground, and Field Journal stayed identical. The separate foreground water coverage gap remains open.

These are renderer changes with scoped validation, not a physical New 3DS FPS measurement or an installer release. No original game assets are part of this checkpoint.
