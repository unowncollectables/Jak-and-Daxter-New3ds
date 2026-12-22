# Jak New 3DS: 64966 development tree (general ground renderer)

64965 (PR 15 at `8edc88b`) plus the general BG3 renderer for ground, placed
scenery and grass. Each switch is its own commit and all are on in
`build.sh`. Without BG3 files on the SD card the game runs exactly as 64965.

| Switch | What it does |
| --- | --- |
| `JAK_BG3` | Geyser Rock's terrain chunks are drawn from `sdmc:/jak3ds/bg3/training.bg3` instead: tfrag ground at the detail level the game's own distance rule picks, tie scenery, shrub grass, time-of-day colour from the level's mood, textures the right way up. The sky and pond chunks stay. |
| `JAK_BG3_LEVELS` | Jungle through Final Boss (18 levels): when `<level>.bg3` exists, the level draws its ground, scenery and grass with the game's camera, plus Jak, Daxter and the eco HUD. Without the file the level stays on the old path. |
| `JAK_BG3_ENVMAP` | Off in `build.sh` until it has had its own test. Draws the shine on envmapped tie scenery as OpenGOAL's Tie3 second draw: right after each envmap category's first draw, texture coordinates from the camera-space point and normal (`bg3_etie.v.pica`, step for step as `etie.vert`), colour from the prototype's tint and the game's `*time-of-day-context*` envmap colour. Needs `JAK_BG3` and BG3 version 6 files. |
| `JAK_MERC` | Off in `build.sh` until it has had its own test. The draw tail also does the hook's first steps, which nothing did before: `*vu1-enable-user*` from the menu mask (it is 0 until the hook sets it, so `draw-bones` sent no merc request at all) and the merc reset before the foreground (`*merc-global-array*`, `*merc-globals*`, the shadow queue's run counter, which otherwise runs past its 15 runs within a few frames). The tail now runs the hook's steps in its order: enables, texture uploads, sky, time of day, foreground, shadows, sprites. Runs the foreground half of the game's own `real-main-draw-hook` (both foreground engines, then `bones-mtx-calc-execute`) where the port's draw tail runs (Geyser Rock, Sentinel Beach, Sandover), and draws the merc requests the game's `draw-bones` then sends: characters and objects from the level's BG3 file plus `GAME.bg3`, skinned on the GPU with the game's bone matrices and lit with its lights. The older per-actor drawers step aside for any model the game's request draws. Eyes come from the eye textures the game's own update-eyes draws (Jak and Daxter, where the port captures them). Face blend shapes (blerc) are applied to each effect's mod vertices from the game's own weights, the envmap (shiny) pass is drawn after all base draws as Merc2's emerc, and models in a water bucket blend without depth writes, as in Merc2. Vertices the game changes in its own merc data (texture scroll, ripple) are unpacked from its merc fragments as Merc2's update-verts. Not done yet: other models' eyes, mercneric (generic) effects, animated textures, fog. Needs `JAK_BG3`; BG3 files must be version 6. |
| `JAK_LEVEL_ACTORS` | Off in `build.sh` until it has had its own test. Sandover and the 18 levels after Sentinel Beach run the same tail of the game's own `real-main-draw-hook` that Geyser Rock and the Beach already run: touching-list events, then the game's `actors-update`, so their actors are born, live and die as the game decides. Before this, Sandover ran only the eye pass and later levels ran none, so their actors never spawned. With `JAK_MERC`, those levels' foreground draws too. Needs `JAK_BG3_LEVELS`. |
| `JAK_MIPS2C` | Off in `build.sh` until it has had its own test. Links OpenGOAL's own mips2c versions of `particle-adgif`, `sp-launch-particles-var`, `sp-process-block-2d` and `sp-process-block-3d`, built for the 3DS from the pinned OpenGOAL checkout by `../tools/mips2c-gk/check.sh` (nothing copied into this repo), and binds them where the port had empty gap stubs, so the game's particle system launches and moves particles. The build stops with a message if `libmips2c_gk.a` is missing. |
| `JAK_MIPS2C_JOINT` | Off in `build.sh` until it has had its own test; needs `JAK_MIPS2C`. Also binds OpenGOAL's own mips2c versions of the game's joint animation, `calc-animation-from-spr` (with the frame decompression it calls) and `cspace<-parented-transformq-joint!`. Without it both are gap stubs, so the game's own skeletons never animate, and `JAK_MERC` would draw characters in whatever pose their joints were left in. |
| `JAK_MIPS2C_TEXTURE` | Off in `build.sh` until it has had its own test; needs `JAK_MIPS2C`. Also binds OpenGOAL's own `adgif-shader<-texture-with-update!`, which the game's art login (`adgif-shader-login` and its kin) uses to point every shader at its texture. Without it that login leaves each shader as loaded. |
| `JAK_MIPS2C_SKY` | Off in `build.sh` until it has had its own test; needs `JAK_MIPS2C`. Also binds OpenGOAL's own mips2c versions of the sky renderer's helpers (`init-sky-regs`, `set-tex-offset`, `render-sky-quad`, `render-sky-tri`, `set-sky-vf27`, `set-sky-vf23-value`), which the game's `render-sky-tng` calls. |
| `JAK_MIPS2C_SHADOW` | Off in `build.sh` until it has had its own test; needs `JAK_MIPS2C`. Also binds OpenGOAL's own mips2c `shadow-execute` and `shadow-xform-verts` (with the helpers `shadow.cpp` calls), which the game's `shadow-execute-all` uses to build each shadow volume. |
| `JAK_MIPS2C_OCEAN` | Off in `build.sh` until it has had its own test; needs `JAK_MIPS2C`. Also binds OpenGOAL's own mips2c versions of the ocean's helpers: `init-ocean-far-regs` and `render-ocean-quad` (`ocean.cpp`, with the helpers it calls), and `ocean-interp-wave` and `ocean-generate-verts` (`ocean_vu0.cpp`), which the game's ocean code uses to build the wave surface and the far ocean. Nothing draws the water yet; the ocean renderer is still to come.
| `JAK_SHADOW` | Off in `build.sh` until it has had its own test; needs `JAK_SPRITE`, `JAK_MERC` and `JAK_MIPS2C_SHADOW`. Runs the shadow part of the game's own `real-main-draw-hook` in the draw tail (`shadow-execute-all`, after the bones). `gs_ps2.c` unpacks the shadow bucket into its VU1 model (UNPACK V4_32 and V4_8) and, for each MSCAL there, runs the game's shadow VU1 program: OpenGOAL's translation `Shadow_PS2.cpp`, built from the pinned checkout by `../tools/mips2c-gk/check.sh` against the port's own `ShadowRenderer` stand-in. The volumes it draws come back as world points (`shadow_vu1_gk.cpp`) and `native-shadow.inc` draws them into the stencil buffer against the port's depth, then darkens where the count is set with the mood's shadow colour, after the world and the characters and before the sprites. Host tests: `../tools/mips2c-gk/check.sh` (vertex round trip) and `../tools/sprite/check.sh` (the bucket's VU1 data). |
| `JAK_OCEAN` | Off in `build.sh` until it has had its own test; needs `JAK_SPRITE`, `JAK_TIME_OF_DAY` and `JAK_MIPS2C_OCEAN`. Runs the ocean part of the game's own `real-main-draw-hook` in the draw tail (`update-ocean`, then `draw-ocean`, after `update-time-of-day`). `gs_ps2.c` knows the two ocean buckets (4 and 63) and calls `native-ocean.inc` for each MSCAL there, which runs the game's own VU1 program for it on the VU1 model: the ocean texture (OpenGOAL's `OceanTexture_PC.cpp`), the mid ocean (`OceanMid_PS2.cpp`) and the near ocean (`OceanNear_PS2.cpp`), all built from the pinned checkout by `../tools/mips2c-gk/check.sh` against the port's own stand-ins for their classes. What they kick goes through the GS model: the ocean texture is drawn into the ocean's page in VRAM (in chain order with the draw hook's texture uploads, with a snapshot of the page for the ocean draws after it), then the GS state `reset-display-gs-state` sets is put back, as the PS2 game does (the PC-port game leaves that call out). The triangles the two buckets draw on screen (the far ocean from `render-ocean-quad`, the mid and near ocean from their programs) are kept, each vertex is taken back to its world point with the game's own camera (`ocean_math.h`), and they draw through the port's camera with their GS state (texture, MODULATE, blending, the framebuffer alpha the near ocean's envmap pass reads, write mask, depth test and write): bucket 4 after the sky, bucket 63 after the world and the characters. The port's baked Beach/Sandover sea steps aside while it draws. Not done yet, and counted in the log line `OCEAN`: fog, the texture's mipmaps. Host tests: `../tools/mips2c-gk/check.sh` (the texture program's strips, the programs' GIF kicks) and `../tools/sprite/check.sh` (the ocean buckets in the GS model, the unprojection). |
| `JAK_SKY` | Off in `build.sh` until it has had its own test; needs `JAK_SPRITE`, `JAK_TIME_OF_DAY` and `JAK_MIPS2C_SKY`. Runs the sky part of the game's own `real-main-draw-hook` in the port's draw tail: `render-sky-tng` when the level's mood has a sky and its textures are made, otherwise the hook's fill with the erase colour (or the display's clear colour when the sky renderer is switched off). `gs_ps2.c` is given each frame's bucket tags, keeps the sky-draw bucket's triangles as the GS gets them, and draws `make-sky-textures`' blends of the level's sky textures into its VRAM model in chain order with the texture uploads. The port draws the dome and clouds behind the world: each vertex goes back to its direction through the game's own `camera-temp` and its Q, then through the port's camera, so the sky fills the wider screen with the game's own perspective on its textures. The port's baked sky roofs (Geyser Rock's chunk 0, the Beach and Sandover roof) stay off whenever the game's sky draws. The sun, moon and stars are the game's particles (`weather-part.gc`), so they draw with `JAK_SPRITE`. Host tests: `../tools/sprite/check.sh`. |
| `JAK_SPRITE` | Off in `build.sh` until it has had its own test. Runs the game's own `swap-fake-shadow-buffers` and `sprite-draw` in the port's draw tail, as `real-main-draw-hook` does, keeps each sprite chunk as VU1 holds it when the game starts the sprite program, and draws them the way that program does: particles and 2d sprites (program 3), 3d sprites and fake shadows (211), HUD sprites (109), with their GS texture, filter, clamp, depth write and blend settings, textures from the port's GS VRAM model. The port's own Eco dial steps aside when the game's HUD sprites draw. Particles need `JAK_MIPS2C` (the launcher is mips2c code); with both on, the port's Geyser Rock eco-vent and pickup-flash stand-in steps aside. Not done yet: fog on world sprites, mipmaps, the distortion sprites, the per-frame level texture uploads of the draw hook (so a sprite whose texture is only uploaded there is skipped and counted), blend weights above 1.0. Host tests: `../tools/sprite/check.sh`. |
| `JAK_TEX_UPLOAD` | Off in `build.sh` until it has had its own test. Runs the texture-upload part of the game's own `real-main-draw-hook` in the port's draw tail: `add-tex-to-dma!` for every active level's tfrag, pris, shrub, alpha and water pages and `upload-one-common!` for the common page, with the enable mask the hook uses. `gs_ps2.c` applies the uploads those send, after the chain, so the port's GS VRAM model holds what the PS2's VRAM holds when the sprite bucket draws (the common-page bucket is the one before it). An upload that a later one in the same frame overwrites completely is skipped, and when the frame's uploads match the last frame's and nothing has written their VRAM since, nothing is copied. With `JAK_SPRITE`, sprites textured from the shared segments then draw instead of being skipped. A page whose texels change in EE memory without a new page, id or data pointer would not be seen; I found nothing in the game that does that. |
| `JAK_TIME_OF_DAY` | Off in `build.sh` until it has had its own test. Runs the game's own `update-time-of-day` in the port's draw tail, where `real-main-draw-hook` runs it (after the texture uploads, before the foreground): each level's mood function, the blend of the two levels' moods into `*time-of-day-context*` (the light groups merc requests carry, fog, sun and shadow colours) and the sky textures. Before this nothing ran it, so lighting, fog and the mood times the BG3 ground follows stood still. `gs_ps2.c` is told the display framebuffer each frame and leaves render-to-texture draws (the sky textures, the eye textures) out of the frame's draw list; the eye capture still sees them. |

## Build (owner PC)

```sh
# 1. the four owner-local inputs, as for 64965, into source/
# 2. from this directory:
sh build.sh -j4
# 3. BG3 files for the SD card (Linux or WSL, needs the disc image):
ISO=/path/to/jak1.iso OUT=/path/to/sd/jak3ds/bg3 sh ../tools/bg3/make-bg3.sh
```

`build.sh` checks the four inputs exist. `make-bg3.sh` is described in
`tools/bg3/README.md`; it has not been run yet.

## Checked in the cloud

- `main.c` and `bg3_runtime.c` compile for ARM11 with every switch on, with
  no new warnings against 64965.
- With `JAK_BG3_LEVELS` off, and with both switches off, the compiled code is
  unchanged (all of `main.c`'s sections match 64965 with both off).
- `tools/bg3/build/fr3_to_bg3 --self-test`: ALL PASS (see tools/bg3/README.md).
- The runtime files in `source/` match the tested ones (`tools/bg3/check-copies.sh`).

## Not checked

Linking, the CIA, the qemu gate, Azahar, hardware, and the BG3 files
themselves (no disc image in the cloud). Open questions only a run can
answer: that the BG3 ground lines up with the collision Jak walks on (both
come from the same OpenGOAL extraction at game units / 4096, as the old
converter used), the real triangle counts per detail level, and memory with
both the old scene and the BG3 file loaded on Geyser Rock.

## Test card

1. Copy the `bg3` folder `make-bg3.sh` wrote to `sdmc:/jak3ds/`. Install the
   CIA with FBI.
2. Geyser Rock: rocks, trees, grass and buildings are all there, and textures
   with a clear up and down (grass clumps, signs) are the right way up.
   Distant ground may change detail as you walk toward it.
3. Stay a few minutes: the light should shift with the time of day instead of
   staying at midday.
4. If you have a save past Sentinel Beach, load it: the level's ground and
   scenery should show with Jak and Daxter. No sky, enemies, villagers or
   objects there yet.
5. Send the log. Look for `BG3 training loaded`, `BG3 inputs from the game`,
   `BG3 training frames=120 tris_per_frame=...`, and `TRAINPERF` (64951:
   86.89 ms per frame on Geyser Rock).
