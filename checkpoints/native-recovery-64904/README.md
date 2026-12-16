# Private New 3DS recovery test 64904

This is a source checkpoint after [64896](../native-recovery-64896/README.md), not a public installer. The owner-local builder uses the 64896 ZIP as its input and emits a single new CIA with the same 616 SD files. No disc image, converted art/audio, save, ROMFS, or compiled executable is published here.

## What changed

- Restored the original Geyser Rock inland pond actor and its checked parent states, so water detection doesn't depend on the render-only visibility hint. Only the original Training water entity is eligible for that exception.
- Repaired four missing inherited swim-jump callbacks using the original compiled handlers, and enabled the five swim clips already present in each hero's original local animation pack.
- Integrated the [background collision arithmetic improvement](../native-background-sphere-math/README.md). Its matched Azahar comparison saved about 12% of that CPU pass, not 12% of the full frame. The previous startup and audio fixes are retained.

## Reproduce from local inputs

1. Start with the exact 64896 source and private compiler inputs. Use the original narrow Training-pond form extractor and the ordered symbol seed from the current manifest. The locally generated appendix starts at aligned address `0xec500`.
2. Use `prepare-train-pond-64896.py` with the pinned earlier stager and locally generated appendix. It preserves the old static prefix and emits the exact one-type append and an isolated backing assembly module. Use the original ARM legalizer for the isolated module and apply `pond-visibility-asm.patch` to the merged source.
3. Apply `build-64904-runtime-source.patch`. It **already includes** the collision arithmetic patch. Do not apply that patch twice. Rebuild all objects that consume the updated manifest, including `gklite`, `gklite_dgo`, and `gk-native-world-joints`. Do not reuse object dependency paths from another checkout. The link audit verifies all 27,858 static relocations and the original three-wave object without changing the prior static image prefix.

## Verification

- In a bounded Azahar diagnostic replay using one marked placement near the pond, the original water volume activated. Jak treaded water, used the original swimming stroke and jump animation, and reached the dry bank through normal controller input. The placement and diagnostic code are **not** in the private installer. This is not a full Geyser Rock route test.
- The exact 64904 installer program (`8a7fa54b9046091e522903d88e1a4a50b03132cec85bd8083e24c0e77f3bb173` SHA-256) separately passed the original cold title with first-picture synthetic cues, then a normal Geyser Rock Load Game replay with stock spin recovery, punch, jump and landing. Both hero packs cached 24 of 24 expected clips.
- Physical New 3DS audio, frame pacing, full water effects, and the full route remain to be checked. The [handheld log summary](../native-recovery-64896/summarize-handheld.py) accepts `--expect-build 64904`.
