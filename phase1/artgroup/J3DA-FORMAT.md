# .j3da format (artdump v1)

One file per art group that has a joint group (art-joint-geo). All integers
little-endian, floats IEEE-754 f32. A `string` is u32 byte length + bytes
(no NUL). A `stream` is u64 byte count + that many raw bytes.

## Header

| field | type |
|---|---|
| magic | char[4] = `J3DA` |
| version | u32 = 1 |
| joint_count | u32 |
| anim_count | u32 |
| jg_name | string — ArtData map key, e.g. `sage-lod0` |
| art_group_file | string — object file in the DGO, e.g. `sage-ag` |
| dgo_name | string — e.g. `VI1.DGO` |

## Joints (joint_count entries, art-joint-geo order)

Position `p` in this list (0-based) corresponds to bone/palette index
`p+1` in the game. Joint 0 is `align`, joint 1 is `prejoint`.

| field | type |
|---|---|
| name | string |
| parent_bone | i32 — parent position + 1, or 0 for none |
| bind_pose | f32[16] — verbatim from extraction, `math::Matrix4f` storage order: element (r,c) at index r + 4*c (column-major) |

The bind pose is the **inverse-bind world matrix**:
`skin = boneWorld × bind-pose` (bones.gc `new-bones-mtx-calc-asm`).
Translations inside it are stored ×4096 (metres × 4096), as on disc.

## Anims (anim_count entries)

| field | type |
|---|---|
| name | string |
| speed | f32 |
| num_frames | u32 |
| fixed_qwc | u32 |
| frame_qwc | u32 |
| hdr_num_joints | u32 — K, the transformq joint count |
| hdr_matrix_bits | u32 |
| hdr_control_bits | u32[14] |
| fixed streams | stream64, stream32, stream16 |
| frame streams | num_frames × (stream64, stream32, stream16) |
| blerc | u32 byte count + bytes (blend-shape data, may be 0) |
| decompressed | see below |

The streams are the exact payloads extracted by upstream
`extract_animations` (the `data64/data32/data16` vectors, `*_size` bytes
each). Total on-disc compressed size per anim is
`(fixed_qwc + num_frames × frame_qwc) × 16` bytes.

Frame matrices: `matrix_bits` bit i clear (`fixed.mat[i] == true`) means
matrix i (64 bytes) sits at the head of the **fixed** block's data64
stream; bit i set means it sits at the head of **every frame's** data64
stream. Matrix 0 drives bone 1 (align), matrix 1 drives bone 2
(prejoint). Anim transformq `k` (0-based) drives bone `3+k` (jg position
`2+k`); bone 0 is the actor root.

## Decompressed section (per anim)

| field | type |
|---|---|
| K | u32 (= hdr_num_joints) |
| num_frames | u32 |
| data | frame-major: for frame in [0,num_frames), for k in [0,K): trans f32[3], quat f32[4] (x,y,z,w), scale f32[3] — 40 bytes per joint-frame |

Produced by a mirror of `fr3_to_gltf.cpp`'s `decompress_anim`: the fixed
block contributes the constant channels, frames the animated ones,
streams consumed in its exact order; constant channels are repeated for
every frame. Translations are in metres, quats are the stored (unnormalized
in general, ~unit) values, scales are raw multipliers. Framerate for
playback = `speed × 60` fps (30 if speed ≤ 0).
