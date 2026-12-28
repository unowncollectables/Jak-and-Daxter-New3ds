# Jak New 3DS: what runs as the original, what is missing, what is a stand-in

Read from `source-64965/` (64964 plus PR 15) on Dec 22, 2026. Code reading
only: nothing here was run, and the actor census per level still needs the
level data (see "Not yet counted"). Ordered the way a player meets things.

## How the port is built today

The game's own GOAL code runs on gk-lite: game logic, actors, collision,
cameras, progress menu, saves and level loading are the original code.
Drawing is not. The PS2 draws through VU1 microcode renderers (tfrag, tie,
shrub, merc, generic, sprite, ocean, sky, shadow). Those renderers are not
translated. Instead the port reads live game state and draws pre-converted
copies of the game's own models and terrain (`.j3dl` / `.j3dm` / `.j3da`
files built on the owner's PC) with hand-written C drawers, one per scene
and one per actor type. Anything without a drawer is invisible. That one
choice is the cause of most entries below. The real fix for all of them
together is the VU1 translator designed in `phase1/b84-lanes/` (lanes 4 to
6): run the game's own DMA chains through ARM ports of the renderers, so
every level and actor draws from the game's own data.

## List

| # | Where | What the port does | Cause | Real fix |
|---|---|---|---|---|
| 1 | Boot, title | Title flyover drawn by `native-startup-picture.inc` / `native-startup-coast.inc` from owner-prepared assets, camera and actors read from the live pre-menu STR | No tfrag/merc renderer | General renderer draws the title scene the game itself sets up Plan, Dec 23: title-start (level-info.gc) holds lev0 title (display special) and lev1 village1 (loaded, not displayed), with Jak in target-title. Which of them the game shows during the flyover, and *game-info*'s mode then, decide whether the general path can draw it; `LEVELS ...` lines (53322b2 onward) log each change of the levels' names and states, the mode and Jak's level, so the next run answers that before any switch is written. Written Dec 23 as `JAK_TITLE_GAME` (off, not run): the draw hook from the title's first frame, the title animations' own camera joint, `title.bg3` for the logo and character models, Sandover beside it when the game displays it (`JAK_BG3_BOTH`), text and menu by `JAK_DIRECT`. After run 7 (Dec 24, not run): menu text no longer lost after about 44 frames, 2D drawn at its right height, sky drawn; the logo, Jak and Daxter were hidden in run 7 because `clone-anim-once` lost its handle, which `JAK_WIDE_ARGS` repairs |
| 2 | Level loads | `loadProgress()` draws a port-made "LOADING" bar on both screens. Every native scene load (title, opening, Geyser Rock, Sandover, Beach) goes through `source_load_original_scene_data`, which suppresses it, so I found no normal-play path that shows it | Bring-up harness code left in | Done on the branch with `JAK_NO_LOADING_BAR`: the bar is never drawn, loads still log |
| 3 | Level entry | Native scene data (terrain, every actor model) loads in one blocking call on the frame the level turns active, so the picture freezes | Assets are separate files read at entry, not part of the game's own DGO stream | Load them while GOAL loads the DGO, or draw from the DGO data itself (#4). On the branch, `JAK_BG3_PREFETCH` reads a BG3 level's file on the second core while the game loads that level; the hand-built Geyser Rock, Sandover and Beach scenes still load at entry |
| 4 | Opening, Sequences A, B and C | Each shot's camera comes from an owner-prepared camera track file (`saisa-camera.j3ca` for A, one `.j3ca` per part for B and C), and the stage from baked `.j3dl` exports | The port does not read the live game camera or draw the shot with the game's own renderers | Draw the opening with the general path (BG3 ground, merc cast) from the game's own math-camera, once those have run. Corrected Dec 22: an earlier version of this row said B and C already read the game's camera; they read track files too. Plan, Dec 23: New Game starts the intro at village1's `intro-start` continue point (level-info.gc), with Jak spawned there, so with `JAK_GAME_CAMERA` and `JAK_BG3_HUB` the general path already draws Sequence A from `village1.bg3`, the game's actors and the game's camera, once the track-file renderers (`source_render_opening_a/_bc`) step aside. Sequences B and C are at Misty with village1 still active (lev0 village1, lev1 misty): the game draws every active level, but `misty.bg3` alone is 47.5 MB of linear memory, so both levels' files cannot be loaded at once as the files stand. Written behind `JAK_OPENING_GAME` (off until tested): the track-file renderers step aside, and the level drawn is Jak's while the game's camera is inside its bsp sphere, otherwise the other active level that holds the camera. Run 4 (build Q): the opening was black, as *math-camera* stayed at 0,0,0 through the intro while the camera combiner moved; c566911 took the shot from the combiner, which was wrong: the intro's camera is not the combiner (sequence-a-village1 puts it in cam-fixed) but the sequence's own camera joint, which its othercam copies into *camera-other-trans* while the spooled anim sage-intro-sequence-a plays, and update-camera then fills math-camera from that. 5c3f20b takes the combiner out. Exactly 0,0,0 fits a camera joint whose bone was never computed (OpenGOAL's vector<-cspace! returns zeros for a bone with w = 0; do-joint-math! skips a hidden or no-anim process); `SOURCE opening camera empty` now logs which. Still to see in a run: whether each shot's ground is the level the game shows, and the Beach shots inside part D. Dec 23: the black opening was the missing `do-joint-math!` (`JAK_JOINT_MATH`; run 5's own copy of it showed part of the opening), and the draw hook was off during the opening, now on with this switch (not run). Run 6 (without that) showed places but no people and many flat pictures: Jak stands at Misty from the first frame (`intro-start`), so once misty.bg3's level turned active the port drew it instead of Sandover, which is what the game still shows until 1210 frames in; the level the game displays now goes first, and the port's own Jak stays out of the opening's shots (not run). After run 7 (Dec 24, not run): the black screen with puffs and credits, the letterbox and Misty's ground were lost to a texture-memory leak, a wrong 2D window and one missing large memory block, all three fixed in the source |
| 5 | Opening, Misty sky | `native-source-opening-misty-sky.inc` picks baked sky snapshots by mood weight | No sky renderer | Port the sky renderer |
| 6 | Geyser Rock terrain | One baked export, `training-full-tfrag.j3dl`, drawn at full detail at every distance | No tfrag renderer, so none of its distance levels | tfrag port with its own LOD; this is also the largest remaining frame-time cost Dec 27: with `JAK_BG3_TRAINING` (in FULL from run 17, not run yet) Geyser Rock takes the general path too: `training.bg3` and the game's own actors, effects and water, none of the port's Geyser drawers |
| 7 | Geyser Rock actors | Separate drawers for Jak, Daxter, the iris door, Orbs, wood and iron crates, Scout Flies, Power Cells, pontoons, warp switch, lift and the tutorial speaker | No merc renderer | merc/generic port; until then, any other actor type at Geyser Rock is invisible Dec 27: with `JAK_BG3_TRAINING` (in FULL from run 17, not run yet) Geyser Rock takes the general path too: `training.bg3` and the game's own actors, effects and water, none of the port's Geyser drawers |
| 8 | Eco vents, pickups | `native-source-training-eco-effects.inc`: "Depth-tested subset of retail visual effect, not a port of the complete VU1 sprite launcher" | No sprite renderer | Port the sprite/particle renderer; other particles (pickup sparkle, Power Cell glow, splashes, dust) are absent today Dec 27: with `JAK_BG3_TRAINING` (in FULL from run 17, not run yet) Geyser Rock takes the general path too: `training.bg3` and the game's own actors, effects and water, none of the port's Geyser drawers |
| 9 | Shadows | None drawn anywhere | No shadow renderer | Port it |
| 10 | Water | Geyser pond ripple re-done in C; Beach/Sandover sea is a 64-frame baked archive | No ocean renderer | Port the ocean renderer Dec 27: with `JAK_BG3_TRAINING` (in FULL from run 17, not run yet) Geyser Rock takes the general path too: `training.bg3` and the game's own actors, effects and water, none of the port's Geyser drawers |
| 11 | Music | No music playback found | The IOP sound sequencer (989snd) is not ported | Done on the branch with `JAK_MUSIC` (the port's own player for the disc's `.MUS` files, driven as the overlord drives it); no reverb, as the game keeps it off |
| 12 | Sandover | Terrain, Jak and Daxter only. No Samos, Keira, other villagers, Orbs, crates, Power Cells, Scout Flies, birds or fish | Only TRAIN and BEACH load actor drawers (`native-source-world.inc`) | merc port (#7); a per-actor drawer for each is the stopgap  On the branch, `JAK_BG3_HUB` (off) draws Sandover from `village1.bg3` with the game's own actors, sky and sea |
| 13 | Sentinel Beach | Terrain, Orbs and crates only | Same | Same. On the branch, `JAK_BG3_HUB` (off) does the same for the Beach from `beach.bg3` |
| 14 | Every other level (Forbidden Jungle onward) | No 3D world drawn: `source_render_world` knows only training, village1 and beach, so the top screen falls back to the GS raster path, which shows 2D only | No general renderer, no per-level exports | The general renderer; per-level exports would repeat #6 to #13 for every level |
| 15 | Enemies | No enemy drawer exists | Same | Same |
| 16 | Bottom screen | Field Journal and progress panel mirrored there | A port addition; the PS2 has one screen | Fine to keep; it does not replace anything. Since Dec 24 the panel shows the game's own lists, text and values in every level |
| 17 | Saves | Native card reader with two banks, driven by the original Load/Save screens | No PS2 memory card | Fine to keep |
| 18 | Gameplay camera | Found Dec 23: the general path (`native-source-world.inc`, `gk-port-visible-eye.h`) replaces the game's camera with a port follow camera (7.5 m behind, 4 m up, pad orbit) when the game's is closer than 2 m, farther than 15.8 m or below Jak's head; Sandover and the Beach always use a port look-at; Geyser Rock's camera is pulled in against the hand-built walls | Not the game's camera | `JAK_GAME_CAMERA` (off until tested): the game's `*math-camera*` position, rotation and lens on every stage, none of the three port cameras |

## Game functions the port leaves as stubs

Found Dec 22. `gk_gapfns.h` names 76 of the game's own functions. At boot
each one whose symbol is still empty gets a stub that logs its name and
hands back its first argument, so the game runs on without that code (the
B83 boot log bound 37 such stubs). 54 of the 76 are declared `def-mips2c`
in the game source: they have no GOAL body, so they are always empty
unless the port supplies them. The port supplies two natively
(`moving-sphere-triangle-intersect`, `setup-blerc-chains-for-one-fragment`),
and the game's background collision runs through the port's own C
versions (`gk-native-background*.c`, `gk-native-primitive-sweep.c`,
`sphere-primitive-response.c`), which take the place of the collide-cache
path that would call the collision stubs below; I have not compared them
with the game's. OpenGOAL has its own mips2c versions of all 52 others,
which `tools/mips2c-gk` can build for the 3DS:

| Group | Functions | Bridge |
|---|---|---|
| Particles | `particle-adgif`, `sp-launch-particles-var`, `sp-process-block-2d/3d` | built, `JAK_MIPS2C` |
| Joint animation | `calc-animation-from-spr`, `cspace<-parented-transformq-joint!` | built, `JAK_MIPS2C_JOINT` |
| Shader login | `adgif-shader<-texture-with-update!` | built, `JAK_MIPS2C_TEXTURE` |
| Collision | `collide-do-primitives`, `collide-probe-node`, `collide-probe-instance-tie`, `__pc-upload-collide-frag` | not bridged: the port's own C collision stands in for this path |
| Time of day | `time-of-day-interp-colors-scratch` | not yet |
| Bones (PS2 paths) | `bones-mtx-calc`, `draw-bones-merc`, `draw-bones-check-longest-edge-asm` | not needed: the PC path skips them |
| Face blend shapes | `blerc-execute` | not needed: with `*use-fp-blerc*` (the PC default) the game sends its blend weights and the port applies OpenGOAL's C++ blerc to the model's mod vertices (`JAK_MERC`, BG3 version 6) |
| Sky and boundaries | `init-sky-regs`, `render-sky-quad/tri`, `set-sky-vf23-value`, `set-sky-vf27`, `set-tex-offset`, `init-boundary-regs`, `render-boundary-quad/tri` | not yet |
| Water | `init-ocean-far-regs`, `render-ocean-quad`, `ocean-generate-verts`, `ocean-interp-wave` | built, `JAK_MIPS2C_OCEAN` |
| Ripples | `ripple-execute-init`, `ripple-create-wave-table`, `ripple-apply-wave-table`, `ripple-matrix-scale` | built, `JAK_MIPS2C_RIPPLE` |
| Shadows | `shadow-execute`, `shadow-xform-verts` | not yet |
| Mercneric | `generic-merc-init-asm`, `generic-merc-execute-asm`, `mercneric-convert`, `high-speed-reject`, `generic-prepare-dma-single/-double`, `generic-light-proc`, `generic-envmap-proc` | built, `JAK_MIPS2C_GENERIC` |
| Generic tie | `generic-envmap-dproc`, `generic-interp-dproc`, `generic-no-light-dproc` | not needed: the PC game draws ties with Tie3 (BG3 here), not generic |
| PS2 background | `draw-inline-array-tfrag`, `stats-tfrag-asm`, `draw-inline-array-instance-tie`, `draw-inline-array-prototype-tie-generic-asm` | replaced by BG3 |

The other 22 are ordinary GOAL functions (`update-math-camera`,
`init-for-transform`, `render-sky-tng`, `draw-boundary-cap/side`,
`get-language-name`, the `build-*-options` menu builders, the subtitle
functions, `setup-speedrun-post-blackout`, and the kernel entry points the
port supplies natively). They get a stub only if the port's compiler lost
them in the current build; the B72 ladder record has `sky-tng`,
`subtitle`, `progress-pc`, `load-boundary` and `speedruns` with no gaps, so
most of them are probably compiled now. The boot log's `GK GAP-FN` lines
on a current build would settle it. `render-sky-tng` is one of the lost
ones: the port has its own C version of it now (see Sky below).

## Found while building the replacement

- **Upside-down terrain textures.** The PICA reads texture rows bottom-up
  (Azahar's `sw_rasterizer.cpp` inverts t the same way). The J3DL converter
  (`phase0/tools/fr3_to_j3d_v3.cpp`, and the later GLB path per
  `native-training-shrub-row-origin/README.md`) tiles rows top-down, and the
  shaders pass t unchanged, so every Geyser Rock and Sandover terrain texture
  samples upside down. Tiling textures hide it; atlases and decals show it.
  BG3 stores rows for the PICA, so its ground is the right way up.

## Progress (Dec 22)

Branch `claude/jak-whole-game-renderer`, tree `source-64966`, tools in
`tools/bg3`. Nothing on this branch has been linked or run yet.

- Ground, placed scenery and grass (items 6, 12 to 14): a general
  replacement for every level (`JAK_BG3`, `JAK_BG3_LEVELS`, on in
  `build.sh`), tested against OpenGOAL's own code. Swaying scenery bends
  with the game's own wind (`*wind-work*`), matching OpenGOAL's wind maths
  exactly.
  Lowres tfrag trees, skipped until now, draw with the normal and trans
  trees as OpenGOAL's jak 1 buckets draw them (`JAK_BG3_LOWRES`, off until
  tested). Tie draws at full detail, as OpenGOAL's Tie3 does with the PC
  game's default `lod-force-tie` of 0, so there is no tie distance rule
  to port for the PC game.
- Characters and objects (items 7, 12, 13): the game's own merc path
  (`JAK_MERC`, off in `build.sh` until its own test). The port now runs
  the game's foreground engines and bone step where its draw tail runs
  (Geyser Rock, Sentinel Beach, Sandover) and draws every merc model the
  game asks for, from the level's own art groups and `GAME.bg3`. The
  older per-actor drawers step aside for any model the game draws.
  Eyes: with `JAK_TEX_UPLOAD` as well, the draw tail runs the game's own
  `update-eyes` where `real-main-draw-hook` runs it (after the shadows),
  `gs_ps2.c` keeps all 11 eye slots' rows, and each merc eye draw uses its
  slot's row (eye id = slot × 2 + side, as Merc2 looks it up). The game
  draws a level's eyes inside that level's pris-tex bucket, right after its
  upload, and later uploads write over the same VRAM, so the eye sprites
  now run in chain order between the uploads (host test
  `tools/sprite/eye_upload_test.c`). Without `JAK_TEX_UPLOAD` the VRAM model
  does not hold the textures `update-eyes` reads, so the port's older eye
  pass for Jak and Daxter stays and other models' eyes are counted as
  skipped. Neither has run on the 3DS.
  `JAK_LEVEL_ACTORS` (off until tested) gives Sandover and the levels
  after the Beach the game's own actor updates and draw tail.
  Face blend shapes (blerc) are drawn as Merc2 draws them: fixed draws
  from the model's vertices, mod draws from a per-frame copy of the
  effect's mod vertices with the game's blend weights applied. Before this,
  every request carrying blend weights was refused (the port read the
  wrong pc-merc-bits bit) and every effect with mod draws was skipped.
  The envmap (shiny) second pass is drawn as Merc2's emerc does, after
  every base draw, with the game's own perspective for its texture
  coordinates (`bg3_emerc.v.pica`). Models in a level's water bucket blend
  and skip depth writes as in Merc2, and the light fade stays off for jak 1
  as Merc2 has it. Blend modes for ground and merc now follow OpenGOAL's
  `setup_opengl_from_draw_mode`, including the alpha channel that the
  envmap, ocean and sprites read back.
  The tie envmap second draw is in BG3 (normals and tints) and drawn as
  Tie3's etie with `JAK_BG3_ENVMAP` (off until tested).
  Models the PC game sends to generic instead of merc (a dying enemy's
  dissolve, models with a queried ripple) were not drawn at all. With
  `JAK_GENERIC` (needs `JAK_MERC`, `JAK_TEX_UPLOAD` and
  `JAK_MIPS2C_GENERIC`, off until tested) the draw tail runs the game's
  own `generic-init-buffers` and `generic-merc-execute-all`, `gs_ps2.c`
  keeps every generic bucket fragment by fragment (host test
  `tools/sprite/generic_capture_test.c`), and `native-generic.inc` draws
  them as the generic VU1 program and the GS would, with OpenGOAL's
  Generic2 as the model: GS state carried adgif to adgif, strips from the
  ADC bits, camera-space vertices through the merc clip matrix, the GS
  texture functions, blending from the GIF tag's PRIM and ALPHA_1, fog from
  the bucket's constants. Textures are found through the frame's uploads
  at the fragment's place in the chain, then the texture-page, then the
  same texture in BG3; a block no upload covers (pages uploaded once at
  load) through the game's own `*texture-page-dir*`. Fragments with a HUD
  projection are drawn too (with `JAK_SPRITE`), placed as the GS would and
  mapped as the port maps HUD sprites. Jak 1 has no animated
  texture slots (OpenGOAL makes none for jak 1), so none are missing. Fog on ground, scenery and merc is
  drawn as OpenGOAL applies it with `JAK_FOG` (off until tested), and so
  is the ocean's GS fog; sprites take no fog, as in OpenGOAL's sprite
  renderer. Vertex updates the game makes in
  its own merc data (update-verts: texture scroll and ripple) are unpacked
  from the game's merc fragments as Merc2 does; texture scroll is the
  game's own GOAL code, and ripple runs the game's four `ripple-*` mips2c
  helpers with `JAK_MIPS2C_RIPPLE` (off until tested).
- Particles and sprites (item 8, and the port's own Eco dial): the game's
  own `sprite-draw` now runs in the draw tail (`JAK_SPRITE`, off in
  `build.sh` until its own test), `gs_ps2.c` keeps every sprite chunk as
  VU1 holds it when the game starts the sprite program, and
  `native-sprite.inc` draws particles, 2d and 3d sprites, the fake
  shadows and the HUD sprites the way that program does, with the GS
  settings each sprite's adgif sets. OpenGOAL's own particle helpers
  (`JAK_MIPS2C`) launch and move the particles. When the game's HUD
  sprites draw, the port's own Eco dial steps aside. Host-tested: the
  VIF/VU1 capture, and the corner maths against the VU1 model (within
  0.07 px). Mipmaps come with `JAK_SPRITE_MIPS`, the distortion (heat haze) sprites with
  `JAK_SPRITE_DISTORT`. Still open within this item (sprites take no fog, as in OpenGOAL): blend weights above 1.0, and the
  draw hook's per-frame texture uploads (level pages, the start-menu HUD
  page) when `JAK_TEX_UPLOAD` is off: sprites textured from the shared
  VRAM segments those fill are then skipped and counted, not drawn wrong.
  `JAK_TEX_UPLOAD` (off until tested) runs those uploads, the game's own
  `add-tex-to-dma!` and `upload-one-common!`, and applies them to the
  port's VRAM model, so those sprites, and the GS raster path's 2D, see
  the textures the PS2 would. With both `JAK_SPRITE` and
  `JAK_MIPS2C` on, the eco-vent and pickup-flash stand-in
  (`native-source-training-eco-effects.inc`) steps aside too.
- Time of day: the port never ran the game's `update-time-of-day` (it sits
  in the draw hook the port replaced), so every level's mood function,
  the blended light groups that merc draws read, the fog and the sky
  textures stood still. `JAK_TIME_OF_DAY` (off until tested) runs it in the
  draw tail, in the hook's order, and keeps the sky textures'
  render-to-texture draws off the picture.
- Sky: `JAK_SKY` (off until tested; needs `JAK_SPRITE`, `JAK_TIME_OF_DAY`
  and `JAK_MIPS2C_SKY`) runs the hook's sky step in the draw tail: the
  game's `render-sky-tng` (dome, two cloud layers, the colour below
  the horizon) or its erase-colour fill. The compiled game code lacks
  `render-sky-tng`, so the step did nothing at all in runs 1 to 6;
  `gk-native-sky-tng.c` is the function in C, and `tools/sky/check.sh`
  runs the game's own source of it beside it: the same calls and the same
  DMA, word for word. Not run in the emulator yet. `gs_ps2.c` draws
  `make-sky-textures`' blends into its VRAM model in chain order with the
  texture uploads, and keeps the sky-draw bucket's triangles, which
  `native-sky.inc` draws behind the world, each vertex taken back to its
  direction with the game's own `camera-temp` and Q. While it draws, the
  port's baked sky roofs stay off: Geyser Rock's chunk 0 (with the BG3
  ground), the Beach and Sandover roof. The sun, moon and stars are
  particles and come through the sprite path. Host-tested: the bucket
  tracking, the dome capture, the GS sprite blend into VRAM and its order
  with the uploads (`tools/sprite/check.sh`). The opening's Misty sky (#5)
  is a separate path and is still baked.
- Merc never sent: the hook's first line copies `*vu1-enable-user-menu*`
  into `*vu1-enable-user*`, which is 0 until then, and `draw-bones` sends
  its merc request only when the merc bit is set. The port never ran that
  line, so `JAK_MERC` as first written would have drawn nothing; and the
  hook's merc reset was missing too, so the shadow queue's run counter
  would have run past its 15 runs within a few frames. The draw tail now
  does both, and runs the hook's steps in its order.
- Shadows: `JAK_SHADOW` (off until tested; needs `JAK_SPRITE`, `JAK_MERC`,
  `JAK_MIPS2C_SHADOW`) runs `shadow-execute-all`; the shadow bucket runs
  the game's own shadow VU1 program (OpenGOAL's translation, compiled from
  the pinned checkout), and the volumes it draws are drawn into the stencil
  buffer against the port's depth, then darkened with the mood's shadow
  colour, in the shadow bucket's own place: after the world's buckets and
  before the characters' (pris and water), so Jak is not darkened by his own
  shadow. Until Dec 23 the volumes were drawn as world points; they are in
  the game's camera space, as merc's vertices are, so they landed far away
  (110 m in the test) and no shadow could be seen. Host-tested: a whole
  shadow, from the game's functions to the stencil's count on the ground
  (`tools/mips2c-gk/shadow_frame_test.cpp`).
- Water: `JAK_MIPS2C_OCEAN` (off until tested) binds the ocean's mips2c
  helpers. `JAK_OCEAN` (off until tested; needs `JAK_SPRITE`,
  `JAK_TIME_OF_DAY`, `JAK_MIPS2C_OCEAN`) runs the hook's `update-ocean` and
  `draw-ocean`. The game's three ocean VU1 programs (texture, mid, near;
  OpenGOAL's translations, compiled from the pinned checkout) run on the
  VU1 model; the ocean texture is drawn into VRAM by the GS model and
  `reset-display-gs-state` is put back where the PS2 game does (the
  PC-port game leaves that call out); the far, mid and near ocean
  triangles are taken back to world points with the game's camera and
  drawn with their GS state, in their bucket places. The baked
  Beach/Sandover sea steps aside while the game's ocean draws. Fog is in
  with `JAK_FOG`, the ocean texture's mipmaps with `JAK_OCEAN_MIPS`. The four `ripple-*` helpers are
  bridged (`JAK_MIPS2C_RIPPLE`); the port's own Geyser pond ripple stand-in
  still draws until that pond is checked against them.
- Animated texture slots: OpenGOAL's extractor makes none for jak 1 (only
  jak 2 and 3 have a texture animator), so no BG3 draw of jak 1 uses one.
- Music (Dec 22, `JAK_MUSIC`, off until it has had its own test): the
  port now plays the disc's own `.MUS` files the way the game's overlord
  drives its sound library. The loader's LOAD_MUSIC / UNLOAD_MUSIC (fade
  out by 1/128 a 60 Hz tick, then swap), the player's SET_FLAVA,
  SET_MASTER_VOLUME (music group), PAUSE/CONTINUE/STOP_GROUP, sound 0
  started and restarted with the 1/64 fade-in, the flava written to
  adaptive-music register 0 on every player call, and TWEAKVAL.MUS volume
  tweaks. `gk-native-music-core.c` is the port's own player: the SBv2
  bank (programs, tones, PS2 ADPCM samples with their loop flags), the
  MIDI sequencer at 240 Hz (notes, running status, programs, channel
  volume and pan, pitch bend with each tone's bend range, tempo, end of
  track with the sound's repeat count) and the adaptive-music commands
  (excitement and register tests, skip blocks, macros, channel groups and
  their mute ranges, starting and stopping segments), 48 SPU-style voices
  with the SPU2's ADSR envelope and equal-power pan, mixed at 48 kHz into
  one NDSP channel from a mixer thread. Two differences from the PS2,
  said plainly: samples are resampled with 4-point cubic interpolation,
  not the SPU2's own Gaussian table, and there is no reverb, as in the game itself: its overlord sets reverb
  off on both SPU2 cores at start and the game never sends a reverb command. It plays through NDSP,
  or through CSND on a console without dspfirm.cdc. Host tests:
  `tools/music/check.sh`, and `tools/music/compare.sh` against OpenGOAL's
  player. Dec 23: nine faults fixed (volume set before the first song, pan
  table, held notes, pause across a song change and others). Never run.
- Sound effects (not in the list of 17, found Dec 23): `gk-native-gameplay-audio.c`
  is a simplified stand-in for the game's effects player: 8 sounds and 6
  loops at once, a straight-line fade with distance, no effects volume, no
  ramps, and most scripted sounds silent. `JAK_SFX` (off until it has been
  run, needs `JAK_MUSIC`) replaces it. `gk-native-sfx-core.c` runs the disc's
  `.SBK` banks as the PS2's sound library does (every kind of grain it documents: tones,
  waits, loops, random picks, child sounds, registers, LFOs; instance limits;
  32 voices given out by priority) under the overlord's own sound list (64
  sounds, falloff curves, panning round the camera, volume ramps, groups,
  master volumes). On 3,900 made-up banks its state is the same as OpenGOAL's
  after every one of 600,000 frames, falloff and panning are the same on
  400,000 places (`tools/music/sfx_compare.sh`), so far only on a PC.
  Said plainly: which voice gives way when all 32 are busy is the port's
  reading of the priorities, because OpenGOAL has no such limit; the SPU's
  noise source and sounds taken by name from another bank are not played,
  only counted in the `SFX` log line (`noise`, `other_bank`), which will show
  whether the disc uses any; a pitch changed over time would change at once
  (`auto_pitch`), and nothing in the game's code asks for that.
- Spoken hints (found Dec 23): away from Geyser Rock every "spool-" line the
  game starts was silent, and its wait for the voice timed out. `JAK_SFX`
  streams them as the overlord does (one at a time, dialogue volume, pause,
  place, a cinematic goes first) and gives the game the voice's clock. They
  come from `VAG/<NAME>.VAG` or the disc's own `VAGWAD.ENG` + `VAGDIR.AYB`.
  A cinematic's voice now also follows the dialogue volume.
- Pickups (Dec 23): crates, Orbs, Scout Flies, eco and Power Cells are the
  game's own code. Fixed: no actor was let in outside Geyser Rock, coloured
  eco and the blue eco pull lost who they belong to, 54 state handlers were
  never linked. Tests: `PICKUPS-MUSIC-RUN.md`. Never run.
- Handles and properties (Dec 24): a call passes and returns only the lower
  half of a 64-bit value, so a process given to a function or a state was
  lost, and an object's setting could be read as nonsense. Repaired in the
  compiler (`../../tools/wide-args`): 40 engine functions with `JAK_WIDE_ARGS`
  (off until it has been run) and the levels' own code in
  `LEVELS-WIDE.GKM`, which such a build takes. Tested on the game's own code under qemu, never in the
  emulator. The one-by-one repairs before it stay in place and do no harm.
- Level code (Dec 23): all 482 level types load with their levels under
  `JAK_LEVEL_CODE` (`LEVEL-CODE-RUN.md`), off until seen up close. Since Dec 24 the port also runs the
  levels' own draw lists, which it never had; before that no villager, enemy
  or title logo could ask to be drawn.
- Enemies are still open.

## What each remaining renderer needs (Dec 22)

Each of the game's own renderers comes back in the same three steps the
merc path took:

1. Native versions of the game's helper functions that the port still
   leaves as gap stubs (`gk_gapfns.h`), from OpenGOAL's C++ versions in
   `game/mips2c/jak1_functions/`.
2. The port's draw tail calls the game's own step for it, in
   `real-main-draw-hook`'s order.
3. A 3DS renderer for what that step sends, like `native-merc.inc`.

| Renderer | Stand-in items | Gap functions to port first |
|---|---|---|
| Sprites and particles | 8 | done on the branch: `particle-adgif`, `sp-launch-particles-var`, `sp-process-block-2d/3d` (`JAK_MIPS2C`) |
| Sky | 5, and the baked roofs in play | done on the branch: the helpers (`JAK_MIPS2C_SKY`), `render-sky-tng` (`gk-native-sky-tng.c`) in the draw tail and its renderer (`JAK_SKY`) |
| Water | 10 | done on the branch (fog with `JAK_FOG`, the ocean texture's mipmaps with `JAK_OCEAN_MIPS`): the helpers (`JAK_MIPS2C_OCEAN`), the three ocean VU1 programs and the renderer (`JAK_OCEAN`); the four `ripple-*` helpers are bridged (`JAK_MIPS2C_RIPPLE`) |
| Shadows | 9 | done on the branch: `shadow-execute`, `shadow-xform-verts` (`JAK_MIPS2C_SHADOW`), the VU1 program and its renderer (`JAK_SHADOW`) |
| Mercneric (generic) | part of 7, 12, 13, 15 | done on the branch, HUD-projection fragments included (with `JAK_SPRITE`): the helpers (`JAK_MIPS2C_GENERIC`), `generic-init-buffers` and `generic-merc-execute-all` in the draw tail, the fragment capture and the renderer (`JAK_GENERIC`) |

| Music | 11 | done on the branch (`JAK_MUSIC`; no reverb, as the game keeps it off): the overlord's music commands and fades, the port's own `.MUS` player |

The port's GOAL calling convention, from `tools/opengoal/armv6-goalc-target.patch`:
arguments in r0 to r7, the process in r9, the memory base in r10, the
symbol table in r11, results in r0. A bridge that runs OpenGOAL's own
mips2c functions on the port maps those to the function's a0 to a3, t0 to
t3, s6 and s7, and maps its calls back the same way.

## Not yet counted

- Which actor types each level actually spawns. That needs the level DGOs,
  which are owner-local. With them, the census is a script over the
  entity lists, and #7, #12 and #13 become exact lists.
- Whether the Geyser Rock export also holds tie and shrub scenery or only
  tfrag. The file name suggests tfrag only.

## What this means for "the whole game, working as intended"

Items 1 to 17 are not 17 separate fixes. Items 1, 5 to 10 and 12 to 15 all
come from the missing renderers. Adding hand-written drawers level by level
can make Sandover and the Beach look populated, but each drawer is itself a
stand-in, and there are about 16 more levels after them. The path that ends
with the game drawing itself is the renderer port, starting with tfrag
(terrain) and merc (characters), which also gives the frame rate the
distance levels it is missing now.

## Level-entry load (stand-in #3): memory and what a run must show

`JAK_BG3_PREFETCH` (off) reads a level's BG3 file on the second core while the
game is still loading that level's DGO. Memory: during the hand-over the old
level's file and the new one are both in linear memory, so the read starts only
when `linearSpaceFree() >= file size + 12 MiB`, the same reserve `bg3_load`
keeps. The largest BG3 files are a few MiB, so on the 48 MiB heap profile this
is expected to fit beside most levels; where it does not, the level loads at
entry as before and `no_room` counts it.

Only a run can confirm: that the `*level*` slot reads `loading`/`loaded` long
enough before activation for the read to finish (the `BG3 ... loaded` line's
`adopted` count), that the second core's SD reads do not slow the game's own
DGO reads, and the frame time of the activation frame with and without the
switch.

## Open after the pickups and music branch (Dec 23, that helper's report, not yet run)

- Sound effects: written since (`JAK_SFX`), not yet run.
- Eco vents, periscopes and some cutscenes can still lose the process that owns them.
- The pause menu is read in full now; see "The option menu" below. Not yet run.
- `JAK_QA_PICKUPS` is a test switch: off in the final build.

## The option menu (Dec 24)

All of `progress.gc`, `progress-draw.gc`, `progress-static.gc` and
`progress-part.gc` is in the compiled engine, and it is what runs: OpenGOAL's
PC option pages are not in it. What the console has to do for it was
incomplete:

- **Language** changed the voices' language only. The text loader read
  OpenGOAL's separate PC text language, and under a type name the object does
  not have, so it always loaded English. It reads the game's own setting now.
  Cutscene voices follow it too, from `VAGWAD.<language>` (`JAK_SFX`), and an
  English cutscene voice without a `.VAG` file of its own comes from
  `VAGWAD.ENG`.
- **Aspect ratio** and **Center screen** did nothing. Both work with
  `JAK_PS2_MENU`.
- **The date on a save** was always zero: `scf-get-time` was a stub.
- **The menu's rows** were OpenGOAL's smaller PC ones; `JAK_PS2_MENU` puts the
  PS2 game's drawing back.
- **The bottom screen** had fixed English rows, one general page for 15 of the
  game's 35 screens, "Y Back" where the game takes no Y, and nothing at all
  outside Geyser Rock, Sandover and the Beach. It counted all Orbs ever found
  where the game's menu and HUD count those Jak carries.
- The save files were only linked up from the Load and New Game screens, not
  from Save game (reached first only when a test starts in a level).

- **Printed text** (run 7's `?D%`, `?LNO ?OLO?L`): the kernel's `format` was a
  short version that knew no widths and no font codes. All of it is there now
  (`native-format.inc`), and the special cases for the save files' dates and
  Orb totals that covered for it are gone.
- **The Orb and Scout Fly totals** were read from nowhere: `ART.CGO`'s
  `game-cnt` was loaded, but its `relocate`, which hands it to the menu, was
  not run. The game's completion percentage uses the same totals.

What stays as it is: **Vibration** is kept and saved, but a New 3DS has no
motor. The memory-card pages about a missing or unformatted card can't come
up, because the SD card is always there. In 4:3 the port shows a wider view
than the PS2 did, and the game still leaves out actors that its 4:3 view
would not show; in 16:9 the two agree to within a few percent.

## Lines the compiled engine lost (Dec 24)

Run 7 found no music at Sandover when a save starts there. The game loads
music only while both of its sound banks are set; `gsound.gc` starts them as
two empty banks, and those four lines never reached the compiled slice.
`gk_sound_banks_start` runs them after the top level, for any slice.

To see whether anything else was lost, every top-level form of the 289 source
files in the slice was compared with what was compiled. What is missing
besides those four: debug menus and debug drawing, OpenGOAL's own PC pages,
subtitles and HUD, the hand-written functions the port supplies itself
(`def-mips2c`), and two hooks and the load boundaries that the port already
sets up at run time (`gk-native-boundaries.c`, the draw tail).
