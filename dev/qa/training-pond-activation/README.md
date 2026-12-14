# Keep the authored Geyser Rock pond active independently of render visibility

The original Training pond is already in the player's privately supplied assets. Its render visibility group was never marked visible inside the actual lake, so its gameplay actor never spawned and the player fell through the water surface to the bottom. The other problem appeared only after admission: original water type registration had let the intermediate type inherit a placeholder idle state, and the Training water type was still using it.

1. Start with the preceding checkpoint, which generates and links the original `training-water` type from the user's own data.
2. Apply `repair-authored-training-pond-admission.py` (using the included `gk-training-water-logic-visible.h`). It leaves the stock decision unchanged for all other actors, then allows the original authored Training water actor to reach the original spawning code when the player approaches it. Its genuine volume and engine still decide contact and swimming.
3. Apply `repair-training-water-parent-states.py` (using the included `link-stock-training-water-parent-states.inc`). The late relink checks the family and exact method provenance, then restores only the Training leaf's original startup and idle slots. No position, animation, save, or renderer state is written by the repair.
4. Compile and run `test-activation-range.c` on the host for near, boundary, remote, elevated, and invalid positions. Validate again on a clean launch of the integrated build.

## Measured evidence (Azahar only)

- Exact 3DSX SHA-256: `90c781498cf7af4181b914a56a4246c54248bafb7a2c1fe7d885981467ca7f42`.
- Exact ELF SHA-256: `5dbc1c753aa88c63bcb22ea8b3829b5c2eac5c484f29122e5ea897d65e14fc70`.
- Cold load verified 2 earned Power Cells, 13 earned Precursor Orbs and all 7 Scout Flies. Ordinary movement worked before the isolated check. No emulator save state was imported.
- Isolated test used one clearly marked diagnostic placement beside the original pond, **not** part of the acceptance route. Original actor 20816 then spawned, attached its original water volume to Jak, and reported the original surface at Y=16 and the stock water flag. Jak rose toward the surface in the native swim state, and ordinary button input changed the native swim state and height. Both QA processes exited normally.
- A separate no-placement, ordinary-controls replay was started. Crossing the pond, finishing the training route and returning to Sandover were not yet proved by this checkpoint. No hardware claim or release.

Authored repair and host tests only. No original assets, extracted data, binaries, saves or emulator images included.
