# Native Sequence E trio and original Beach terrain

The original Sage, Jak and Daxter character meshes now animate on the
original artist clock through the real Sandover Sequence E intro. All
three use their own original skeleton and verified animation chunks.
Each J3DL mesh is vertex-order-identical to its J3DM twin, so the native
vertex updater retains its original UVs, color, material and draw order.

The cutaway switches to the existing original Sentinel Beach terrain
asset at artist 937 and back to the original Sandover context at 1313,
as in the game. Original camera, SAISE stream/voice, gameplay, APT, and
V3 Field Journal remain. Beach sky, water shading and original animated
eye/face expression are incomplete. Repeated clip I/O still causes
recoverable audio hitches; don't treat this as an audio or hardware pass.

This bridge accepts only the exact V3 private emulator image. It uses a
separate committed text range / appended static state and does not
republish or presuppose any retail files, rendered images, or saves.
The private original actors/scene resources and regenerated bone files
are required to reproduce the native run.

- Assemble with `bash build_sage_e.sh /path/to/arm-none-eabi`.
- Run `python3 test_trio_beach_arm.py .` with Unicorn to verify the native
  scene gate, preservation of stock drawing arguments, actor uniqueness,
  documented 937–1312 inclusive interval, and asset-missing fallback.
- Use `make_scene_e_actor.py` to materialize an exact local emulator image.
  Its inverse-byte check guards against unrelated changes.
- The exact native walkthrough loaded an earned Training test save, used
  the original portal, rendered all three characters and original Beach
  terrain, returned to normal movement, and survived 460 held START frames
  in Azahar. Each actor activated all 13 bone segments. No hardware claims.
