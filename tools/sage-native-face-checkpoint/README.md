# Scene E native faces

The ROM-free calibration tools in the preceding facial-weight checkpoint turn
the owner's matching original streams and meshes into three private J3FM
inputs. This runtime patch consumes those inputs, retains the artist clock
for each actor, and writes each sparse bind-space position before the old
skeletal skin routine. Each update starts with the original position instead
of adding to a previous frame.

The native loader sorts positions into one-, two-, and three-influence groups.
The first runtime probe did not account for that and visibly deformed the
cast. The image linker now maps every sparse index to the exact native order,
preserving all clocks, weights and positions. The cached update skips duplicate
artist frames. Eyes, mesh loading, the original event and cutscene sequence,
authentic Beach crop and Field Journal are retained.

- Build: `bash build_scene_faces.sh [arm-none-eabi-prefix]`.
- Validate compiled code: `PYTHONPATH=... python test_face_skin_arm.py .`,
  `python test_scene_face_wrapper.py .`, and
  `python test_packed_face_indices.py`. To compare seven old/new render
  veneer ABIs, run `python test_draw_abi_arm.py EYES_BASE_CXI .`.
- Private linker:
  `python make_scene_e_face.py EYES_BASE_CXI . PRIVATE_J3FM_DIR PRIVATE_MESH_DIR OUTPUT_CXI`.
  It verifies the exact baseline and original geometry hashes, the tight NCCH
  code/data layout, and the exact inbound call-site manifest. Only the scoped
  native bridge and compact equivalent draw entry points are changed. Private
  shape tables are mapped into appended data pages, not into executable space.
- Output requires the same private Scene E test inputs/copies as the prior eyes
  build. No original data, model files, current save files, binaries, or images
  are checked in here. Physical New 3DS and a full legacy D2 replay are open.
  The 30 Hz integer shape positions do not include original texture lighting,
  normal morph deltas, or lip/audio correction for underruns.

## Exact native test

Private remapped test image SHA-256:
`1cf9f28648210b5565159307a2aa0cabb2c96959182eb5f425cda0aa4abd6eb5`.
Isolated Azahar run: genuine earned-gen5 cold load, normal portal, all 13
Sandover chunks, visible open/closed mouth poses, intact animated eyes and
Beach cutaway, movement after the cutscene, and no exit after 460 presented
START-hold frames. Nine original voice progress witnesses and ten recovered
underruns: no claim of gap-free sound or timing-equivalent lip sync. The
previous eye-only capture remains a fallback. Original source saves untouched.
