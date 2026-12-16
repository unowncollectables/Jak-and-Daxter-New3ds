# Azahar intro I/O experiment

Apply the source-only QA patch after the exact 64888 recovery source delta. It is not included in Build 64888 or on main.

The original level loader requested a 7,479,472-byte final VI1.DGO object during the Naughty Dog intro. The 64888 timing-only baseline blocked its native dispatcher for 1,404.53 ms. On matched controls, ordinary and direct reads had identical full-range FNV-1a and took 1,400.54 and 1,405.57 ms respectively: using a different read API alone does not fix the hitch.

The guarded experiment uses a read-only separate handle on a worker, and leaves the original GOAL DGO port busy until the worker has actually joined. Only the main thread publishes the original destination and result. In a cold Azahar spot-check the final object was read in 1,419.15 ms without blocking the normal frame loop. The first phase-1 window peak was 133.78 ms versus 1,420.67 ms in the 64888 timing-only baseline; median stayed 16.71 ms. Both synthetic startup cues fired on the first corresponding picture and the original title state was reached. Cancellation, native timing and low-memory handling need additional verification before packaging. Treat these as emulator startup measurements, not gameplay FPS.

The same trace exposed another hitch at the phase transition: one-time coastline setup took about 2.45 seconds in Azahar, about 1.47 seconds for geometry and 0.60 seconds for textures. The existing per-phase summary does not capture the crossing frame. Keep this separate from the VI1 read fix. No game files, logs, saves, screenshots, executables or original audio are contained here.
