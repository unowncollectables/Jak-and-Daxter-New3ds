# Walk from the stock Sentinel Beach continue (Azahar)

A cold title and Load Game reached the stock Beach continue from a disposable
bank with no rewards added. Both variants then used only the Circle Pad.
The read-only QA frontend samples the native smoothed camera basis and
steers with the original input transform. It has no runtime position write.

Two runs reached about 52 m beyond the continue with the same native player
still active, live original character models and original queued sand
footsteps. The first render camera entered a cliff near the shore. The
shorter render-only arm uses the native camera heading and kept Jak and
Daxter visible at the near-identical endpoint (0.07 m horizontal difference).
No collision, input or gameplay camera logic was changed. This does not
verify all viewpoints, the Sandover transition, the later Orb, collectibility,
water visuals or physical 3DS performance.

## Reproduce privately

1. Use the existing one-sector packer on the owner's Beach background with
   `--roots beach-tfrag-normal beach-tie-0 beach-shrub-0 --x -151 -92 --y -16 39 --z -224 -91 --texture-cap 64`.
   Pack the adjoining Village background with
   `--roots tfrag-normal tfrag-dirt tie-0 tie-1 tie-2 --x -143 -102 --y -12 34 --z -116 -27 --texture-cap 64`.
   Join the Village pack first, Beach second using `merge_beach_entry.py`.
   The result uses 47,584 vertices and 37,022 triangles; its SHA-256 is
   `1d61c04b6797791ad1f08b01a8e97b47740e2ea106164771675a8fc27978fa28`.
2. Stage that pack privately at the borrowed `beach-original-cut.j3dl` path
   as in the previous standalone Beach preview. Prepare a separate virtual
   SD and call the previous `seed_stock_beach_bank.py`. Do not use the
   owner's live save or a VM state.
3. Apply `native-camera-readback.diff` to a copy of the existing disposable
   native frontend. Build it with the same EGL and libretro inputs. Start
   the stable Beach-player CXI (entry checkpoint), render first 6,150 frames,
   and run `beach_cold_corridor.py LANE corridor-waypoints.txt`. Repeat with
   the isolated camera candidate from `make_corridor_camera_preview.py`.
   The exact candidate SHA-256 is
   `d1bf4952d413026dcc2954e910dc3e24b5aaf43335d0124d0d1a840f727fc90a`.
   The adapter overlaps an otherwise unused QA reservation in this exact
   baseline; do not combine the test binary with the separate Orb probe.
4. Run `check_no_warp_route.py LANE PACK` on each run, with the existing
   entry and layer tools on PYTHONPATH. Three independent vertical rays
   check that exported surfaces match live floor contact. Inspect the native
   endpoint frame to confirm character visibility. No screenshot, CXI, save,
   logs, or original game assets should enter source control.
