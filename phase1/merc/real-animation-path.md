# Jak 1 — how the real game produces merc bone matrices

Source: upstream OpenGOAL `jak-project` @ `acf0c39`. All citations are paths in that tree.
**Bottom line: FR3 gives you skinned geometry + per-vertex bone indices/weights only. The skeleton, bind poses, and animation channels that produce the bone matrices are a separate data path (art groups in the DGO/CGOs) and a separate runtime system (joint-control → cspace/bone → bones-mtx-calc → DMA). A from-scratch 3DS renderer must re-implement/re-extract all of it.**

## 1. GOAL side: joint-anim → skeleton/cspace → merc matrices

### Key types

| Type | Where | What it holds |
|---|---|---|
| `joint` | `goal_src/jak1/engine/anim/mspace-h.gc:19` | `name`, `number`, `parent` (joint), `bind-pose matrix` — hierarchy + bind pose only, no per-frame data |
| `bone` | `mspace-h.gc:35` | the **output**: world-space `transform matrix` (+ `position`/`scale` overlays, scratchpad `bone-cache`) |
| `skeleton` | `mspace-h.gc:42` | inline array of `bone`s, one per node, for one character |
| `cspace` | `mspace-h.gc:59` | links `parent cspace`, `joint`, `joint-num`, `bone`, and a control fn (`param0`). Tree mirrors the joint tree; node 0 = no joint, 1 = `align`, 2 = `prejoint`, 3 = `main`, 4+ = real joints (`mspace-h.gc:49-57`) |
| `joint-anim` / `joint-anim-compressed` | `goal_src/jak1/engine/data/art-h.gc:14,33` | per-joint anim metadata; the compressed form is "the only type actually used" and is just a pointer — real data lives in the control block below |
| `joint-anim-frame` | `art-h.gc:38` | one **decompressed** frame for *all* joints: 2 full `matrix` slots, then dynamic array (in practice `transformq`s: trans + quat + scale, 48 B each) |
| `joint-anim-compressed-control` | `art-h.gc:76-82` | `num-frames`, `fixed-qwc`, `frame-qwc`, `fixed` block, `data[]` of compressed frames |
| `joint-anim-compressed-hdr` | `art-h.gc:51-55` | `control-bits[14]` (per-joint 4-bit flags: which of trans/quat/scale are stored, and at what width), `num-joints`, `matrix-bits` |
| `art-joint-anim` | `art-h.gc:112-122` | the anim art element: `frames` → the compressed control block, plus dynamic `joint-anim-compressed` entries, eye/blerc data |
| `art-joint-geo` | `art-h.gc:138-140` | the skeleton art element: dynamic array of `joint`s (hierarchy + bind poses) |
| `joint-control` ("skel") | `goal_src/jak1/engine/anim/joint-h.gc:53` | per-actor runtime state: 3 inline `joint-control-channel`s, `generate-frame-function`, pre/post-bind hooks |
| `joint-control-channel` | `joint-h.gc:37` | one playing animation: `frame-group` (`art-joint-anim`), float `frame-num`, `frame-interp` (blend weight), `num-func` (frame advance fn), group sub-index/size (partial-body channels) |

### Per-frame pipeline

1. **Setup (once per actor):** `initialize-skeleton` loads the art group, builds `node-list` (cspace array) from the joint geo via `make-nodes-from-jg`, creates the `joint-control`, and seeds channel 0 with the skeleton-group's default anim — `goal_src/jak1/engine/common-obs/process-drawable.gc:324,370` and the `janim` seeding at the end of that method. Actor code then drives channels with `ja-channel-set!` / `joint-control-channel-group!` etc. (`joint.gc:755-787`).
2. **Decompress + blend → one interpolated frame:** `do-joint-math!` calls `(-> obj skel generate-frame-function)`, which is `create-interpolated-joint-animation-frame` (`process-drawable.gc:229,241-245`; `joint-h.gc:59`; set at `joint.gc:495`; def at `joint.gc:1433`). With the new decompressor it:
   - evaluates the channel blend tree (`push`/`blend`/`push1` commands, weights from each channel's `frame-interp`) — `joint.gc:63` (`eval-blend-tree!`), `:128` (`output-blend-tree!`);
   - turns each weighted channel into a request: integer `base-frame` + fractional `frame-interp` from the float `frame-num` — `joint.gc:135` (`build-requests!`);
   - **accumulates** into a zeroed `joint-anim-frame`: fixed (base-pose) data at weight `amount`, frame *n* at `amount·(1−frac)`, frame *n+1* at `amount·frac` — `joint.gc:358-377` (`process-request!`, calling `decomp-fixed`/`decomp-frame`). Compressed values are fixed-point: quats are s16 × `0.000030517578125`, scales s16 × `0.000244140625`, trans s16×4 or f32, selected per-joint by the hdr control bits (`joint.gc:225-356`). Quats are sign-flipped to the accumulator's hemisphere before adding, then all quats are normalized at the end (`finalize-frame!`, `joint.gc:379`).
   - So blending is **additive accumulation of transformqs**, not slerp/lerp of matrices: multiple channels + intra-anim frame interpolation fall out of the same weighted-sum mechanism.
3. **Local transformqs → world bone matrices:** back in `do-joint-math!`, nodes 1–2 run their `param0` hooks, then for each real joint `cspace<-parented-transformq-joint!` (mips2c, `joint.gc:1163`) computes `bone.transform = transformq→matrix × parent bone.transform`, walking the cspace tree in parent-before-child order (`process-drawable.gc:246-262`). Joint mods/aligners can override individual cspaces via `param0` instead of this default.
4. **Bone matrices → merc skinning matrices:** `draw-bones` (`goal_src/jak1/engine/gfx/foreground/bones.gc:1042`) registers a `bone-calculation` (joints = `jgeo data 0`, bones = `draw-control.skeleton`, count = `merc-ctrl.num-joints + 3`). Later `bones-mtx-calc-execute` (`bones.gc:469`) runs `new-bones-mtx-calc-asm` (`bones.gc:361`): per bone, `pris-mtx.t-mtx = camera × bone.transform × joint.bind-pose`, and `n-mtx` = its inverse-transpose 3×3 × camera — i.e. the classic `world × inverse-bind` skinning matrix, pre-multiplied by the camera, 128 B/bone (7 qwords used by merc). **That pris-mtx array is what merc consumes**, not the raw bone transforms.

## 2. Where the skeleton/anim data lives — and the FR3 verdict

- **In code (GOAL):** a `skeleton-group` is only an *index table* into an art group — `art-group-name`, `jgeo` index, `janim` index, `mgeo[4]` (merc-ctrl LOD indices), bounds/LOD distances (`art-h.gc:143`). `defskelgroup` builds it by name lookup (`art-h.gc:300+`). Example, Samos: `*sage-sg*` → art group `sage`, jgeo `sage-lod0-jg`, default anim `sage-idle-ecorocks-breathe-ja`, geo `sage-lod0-mg` (`goal_src/jak1/levels/village1/sage.gc:13`).
- **In data files:** the art group itself (`<actor>-ag`) is an object inside the level's **DGO** (common actors in `GAME.CGO`); sage's code is `(bundles "VI1.DGO")` (`sage.gc:3`). Its elements, in order (`goal_src/jak1/engine/data/art-elts.gc:1859-1865`): `sage-lod0-jg` (0, `art-joint-geo` = joints + bind poses), `sage-lod0-mg` (1, `merc-ctrl` = skinned mesh), `sage-shadow-mg` (2), then one `art-joint-anim` per animation (`sage-idle-cannon-ja`, `sage-idle-ecorocks-breathe-ja`, `sage-idle-ecorocks-peer-ja`, `sage-idle-levitate-ja`, …). Jak 1 naming is therefore **-jg / -ja / -mg**, not -skel/-anim. Joint *names/indices* are also mirrored for compile-time use in `goal_src/jak1/engine/data/joint-nodes.gc`.

### FR3 check — claim CONFIRMED

- Extraction only looks for `merc-ctrl` objects in the art-group object file: `find_objects_with_type(..., "merc-ctrl")` (`decompiler/level_extractor/extract_merc.cpp:1692`, entry `extract_merc` at `:1680`). Joint geo and joint anims in the same art group are never read by this path.
- The serialized model is exactly: `tfrag3::MercModel { name; effects; max_draws; max_bones; st_vif_add; xyz_scale; st_magic }` (`common/custom_data/Tfrag3Data.h:610-620`; serialize at `common/custom_data/TFrag3Data.cpp:554-570` — those fields and nothing else). `max_bones` is not even a skeleton property: it's derived as the max per-vertex matrix index seen, `pc_ctrl.max_bones = max(cvtx.mats[i])` (`extract_merc.cpp:1745`).
- What FR3 *does* carry per vertex: position/normal, 3 skin weights, UV, RGBA, and `mats[3]` — up to 3 bone-matrix indices (`Tfrag3Data.h:520-548`). Plus blend-shape (blerc) targets in `MercEffect.mod`. 
- **Absent from FR3: joint hierarchy/parents, joint names, bind-pose matrices, skeleton node structure, anim channels, compressed anim frames, frame counts — everything in §1 except the final mesh.** (The glTF level rip is a different, optional path and likewise consumes only the merc data + art-group lookup for textures.)

## 3. PC renderer side: where Merc2's bone matrices actually come from

- `Merc2BucketRenderer::render` just forwards its DMA range to `Merc2::render` → `handle_all_dma` (`game/graphics/opengl_renderer/foreground/Merc2BucketRenderer.cpp:8`; `Merc2.cpp:778,821`). There is **no skeletal animation in the C++ renderer at all**.
- The matrices arrive *inside the DMA stream the GOAL game built that frame*. GOAL's `pc-merc-draw-request` (`bones.gc:927`) emits, per model: name (128 B), lights, Jak1 water flag, a 128-byte **matrix slot string**, then pointers into the bone-matrix buffer filled by `bones-mtx-calc-execute` — it walks each merc effect/fragment's `mat-dest-data`, de-dups by `matrix-number`, and writes the slot byte + a pointer to that bone's 128 B pris-mtx (`bones.gc:955-985`).
- `Merc2::handle_pc_model` (`Merc2.cpp:394`) parses exactly that layout (documented at `Merc2.cpp:399-408`): looks the model up by name in the loader (the FR3 data), reads lights, then for each non-`0xff` slot byte copies a `MercMat` from the GOAL-supplied address into `skel_matrix_buffer[slot]` (`Merc2.cpp:506-524`), and finally `alloc_bones(bone_count = model->max_bones + 1, skel_matrix_buffer)` uploads them to the shared bone UBO the skinning shader indexes with the vertices' `mats[]` (`Merc2.cpp:612`; cap `MAX_SKEL_BONES = 128`, `Merc2.h:108`).

**What a from-scratch implementation must replace:** (a) the whole §1 GOAL pipeline — channel playback/blending, compressed-anim decompression, cspace hierarchy walk; (b) the `bones-mtx-calc` step (`camera × world-bone × bind-pose` + normal matrix); (c) the DMA hand-off — instead of slot-string + pointers, feed your own skinning shader a per-draw bone palette built from (a)+(b), ordered by the merc fragments' matrix numbers (the FR3 vertex `mats[]` are skeleton-bone indices, so the palette must be indexed the same way); and (d) the data itself — extract `art-joint-geo` + `art-joint-anim` from the DGO/CGO art groups with a new extractor, since FR3 doesn't contain them (§2).

## 4. Data volume estimate (Sage / Samos)

- **Joints:** `sage-lod0-jg` has **74 joint nodes** (indices 1–74; e.g. `"belly" 74` at `joint-nodes.gc:2759`). Per the node convention (§1) 3 are align/prejoint/main, so **71 real joints**, `merc-ctrl.num-joints = 71`, 74 bones/matrices per frame (Jak is bigger: 83 nodes for `jak-white-lod0-jg`). Well under Merc2's 128 cap and trivial for the 3DS: 74 × 128 B = **9.5 KB** of skinning matrices per character per frame.
- **One anim, uncompressed:** channels = one `transformq` per real joint ≈ 71 (+ 2 root matrices). Per frame: 71 × 48 B + 128 B ≈ **3.5 KB**. An idle loop is not frame-counted in the GOAL sources (the count lives in the binary `joint-anim-compressed-control.num-frames`, `art-h.gc:76`), so parametrically: **~3.5 KB/frame → ~175 KB for a 50-frame loop, ~350 KB for 100 frames**, per animation, if stored raw f32 transformqs.
- **As shipped (compressed):** far less — most joints store only a quat (4×s16 = 8 B) or nothing per frame (control bits mark channels constant, folding them into the `fixed` block), so a realistic compressed frame is on the order of **0.3–1 KB**, i.e. tens of KB per idle loop. Either way this is not a capacity problem on New 3DS; the cost is the *extractor + decompressor/blender code*, not the bytes.
