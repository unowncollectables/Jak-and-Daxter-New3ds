# Sentinel Beach gameplay entry (Azahar preview)

The stock Beach continue can boot from the real title and Load Game flow in
a **disposable** save. Only the original checkpoint name and its checksum
were written to the copy. The native engine loads the original Beach
package and collision and accepts normal circle-pad walking and jump.

On the unmodified preview the top screen was black. The isolated rendering
probe called the existing terrain renderer with the original Beach GLB
geometry; that rendered scenery but no ground at the stock start. The
first path is actually built by Sandover's adjoining geometry. The combined
probe joins the two original sectors; the displayed ground matches
the native collision at the three audited locations. It has 45,700 vertices,
107,487 indices, 42 textures and 58 draw groups. The preview shows this
terrain under actual controls; the character is not yet drawn in the
live Beach lane. Asset loading/activation here is not a production solution.

## Reproduce privately

- Use `pack_village_sector.py` on the owner's Beach background with
  `--roots beach-tfrag-normal beach-tie-0 beach-shrub-0 --x -180 -52 --y -31 67 --z -168 8 --texture-cap 64`.
- Pack the adjoining village background with
  `--roots tfrag-normal tfrag-dirt tie-0 tie-1 tie-2 --x -147 -98 --y -12 34 --z -103 -28 --texture-cap 64`.
- Set `PYTHONPATH` to the existing `sage-native-beach-layers-checkpoint`
  tool folder. Run `merge_beach_entry.py VILLAGE BEACH OUT` and
  `check_beach_entry_floor.py BEACH OUT`.
- `make_beach_preview.py BASE_CXI PRIVATE_PREVIEW` assembles the
  exact disposable renderer diagnostic. Stage OUT only under the
  exact borrowed `beach-original-cut.j3dl` path in that diagnostic's
  **isolated** Azahar home. The borrowed context and gate removal are
  intentionally standalone: do not combine that preview with other builds.
- `seed_stock_beach_bank.py` requires the existing `bank_check.py`. Use
  `beach_cold.py` and the companion native frontend on a disposable VM.
  Require a genuine stage entry, positive coordinate changes for normal
  walk/jump, and actual screenshots. No hardware claim.
- The next integration needs a dedicated Beach draw context, real live Jak
  and Daxter bindings, a normal boundary route, and authentic pickups and
  checkpoint persistence. The player-root camera helper is a bounded
  preview, not a substitute for the original authored camera.
