# Cumulative original Eco dial
This source overlay is applied after the original live-eye overlay, on the
same cumulative Training / Sandover / Sentinel Beach source. It reads the
stock target fact, game display clock and live stock HUD owner. It does not
change the pickup, actor flags, save, or timer. Rendering uses the 3DS
top-screen tilted orthographic projection in 400 × 240 pixel coordinates.

Apply with `python3 apply-authored-eco-hud.py path/to/native/source`.
The optional local original-art packer takes three separately extracted
32 × 32, 32 × 32, and 128 × 128 RGBA images as inputs. Read its CLI help
before use. Neither those inputs nor any staged art are part of this
checkpoint. Missing local art leaves the overlay disabled.

Run the asset-free timer tests with
`cc -O2 -Wall -Wextra -Werror gk-eco-meter-state.c test-eco-meter-state.c -lm -o /tmp/test-eco-meter-state && /tmp/test-eco-meter-state`.

## Evidence at this source checkpoint
- The timer tests pass full, low-charge blink, expiry and native clock wrap.
- The first on-foot original Blue Eco pickup rendered the original three-part
  meter with real charge, but that first integration rendered it stretched
  in the wrong corner. Both original pickup voices were accepted by the
  emulated 3DS audio service.
- A native 3DS rendering fixture in Azahar verified that a 40 px square
  configured with the tilted orthographic matrix rendered as exactly
  40 × 40 px at tested positions. This cumulative build uses that matrix.
- Exact corrected cumulative build SHA-256:
  d769c565506d14aea2e85b406eda8747468699578b5deb20c4ebbb1a7ab02beb.
  A fresh stock title and Load Game reached original Training and both live
  hero eye textures still bind. The ordinary on-foot route to confirm the
  corrected visible dial was ongoing when this checkpoint was made.
- No physical New 3DS, complete Training acceptance, completed progression
  through the real warp, or resolved death/restart is claimed.
