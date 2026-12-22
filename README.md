# Jak and Daxter for New 3DS

An experimental native New Nintendo 3DS port of **Jak and Daxter: The
Precursor Legacy**, built on the [OpenGOAL project](https://github.com/open-goal/jak-project).
It uses an ARM11 backend for GOAL and a citro3d renderer. This is a work in
progress, not a complete port or a public release.

## Proposed next baseline: 64965

**[64965 source](source-64965/README.md)** is 64964 plus two fixes (Scout
Flies 5-7 and the tutorial speaker had no character slot; the build script
checked only two of its four local inputs) and three opt-in speed changes,
each behind its own switch and all on in `build.sh`: mipmaps for the
see-through Training terrain textures, mipmaps for the Sandover terrain,
and 20-byte packed Training terrain vertices. It compiles for ARM but has
not been linked or tested.

## Current development baseline: 64964

**[64964 source](source-64964/README.md)** is the cumulative 64963 recovery
plus the floating Training tutorial-camera fix. This checkpoint compiled
and linked; the guide has not been playtested on hardware in this revision.
No new SD assets or public installer are published.

**[64963 tester source](source-64963/README.md)** matches the previous
private ZIP. It contains the recovered Training, Sandover and Beach work
and the original celebration assets are supplied locally. See the known
guide regression and its 64964 correction before choosing what to test.
[64959](source-64959/README.md) remains an earlier reproducible snapshot.

## What works now

**Geyser Rock → Sandover Village** passed on one integrated build in
Azahar on December 14, 2026. A fresh New Game rendered the five opening
scenes, finished their original dialogue streams, and returned control in
Geyser Rock. In the training run, Jak opened and crossed the original Blue Eco
door, swam out of the training pond, earned all four Power Cells, rode the
original lift, and used the original portal. Sandover rendered and normal
movement resumed. The test used ordinary controller inputs and verified
continuity across replay checkpoints; it did not use a test warp.

The exact application content from **Ports Builder test build 64864**
also cold-booted in Azahar, loaded the genuine four-Cell autosave, and
returned to playable Sandover through the original portal.

**Not yet verified for this build:** installation, performance, and play
on physical New 3DS hardware, or a full playthrough beyond the training
return. Earlier [hardware measurements](phase0/hardware-verdict-build2.md)
were for a terrain renderer prototype, not this playable build or a
60 FPS claim.

### Latest private test: 64935

One owner-local ZIP passed the original title → New Game → opening → Geyser
Rock → native Orb pickup → Field Journal update in a clean Azahar profile.
This build brings the cutscenes, first-picture intro audio, restored ambience,
original Orb assets and pickup sound, Field Journal, and terrain culling into
one tested package. The Beach cutaway's Power Cell is restored; distant water
still has a visible seam. New 3DS hardware performance and audio sync remain
unverified for 64935. See the
[exact package checks and source checkpoints](checkpoints/native-cumulative-64935/README.md).

### Previous private test: 64904

Build 64904 adds the original Geyser Rock pond actor, swimming and jump
recovery, while keeping 64896's shorter startup stalls. A targeted Azahar
replay swam and jumped onto the bank after one diagnostic placement. The
exact private installer separately passed the original title, then normal
Geyser Rock spin, punch, jump and landing checks without the diagnostic.
The measured collision optimization is not a handheld FPS result.
See the [source and test notes](checkpoints/native-recovery-64904/README.md).

### Previous private test: 64896

Build 64896 keeps the spin and audio fixes from 64888 and moves two large
startup reads out of the time-sensitive part of the intro. The exact
installer passed the original title and a separate Geyser Rock movement,
jump, and punch replay in Azahar. All 616 SD files are unchanged from
64888. This is a startup improvement, not a measured handheld FPS gain.
See the [source, local builder, and test notes](checkpoints/native-recovery-64896/README.md).

### Previous private test: 64888

Build 64888 restores the original spin recovery poses, starts the intro
sound with the first picture, and removes duplicate Training animation
reads. The exact private installer passed cold startup and a separate
Geyser Rock replay in Azahar. The audio timing test used synthetic
streams. Sound, FPS and playability on a physical New 3DS still need
testing. See the [source and local Builder notes](checkpoints/native-recovery-64888/README.md).

### Previous private test: 64881

Build 64881 shortens several intro transitions, reconnects the original
startup sound and Training sound effects, and fixes a ground-surface
initialization bug that could leave Jak stuck in a spin. The exact
installer passed a cold startup and a separate Training replay in
Azahar. Physical New 3DS audio and FPS still need testing.
See the [combined source and verification notes](checkpoints/native-recovery-64881/README.md).

### Previous private test: 64869

The exact private Builder package passed the opening through the first
Sage scene, including the original Misty Island clouds, and a separate
Geyser Rock movement, jump, landing, and punch check in Azahar. This build
cuts two different loading stalls without changing the game files.
Physical New 3DS performance is still unverified.
See the [combined source and test notes](checkpoints/native-combined-64869/README.md).

## Bring your own game files

Use your own legally obtained PS2 disc. The reference pressing is the
North American release, **SCUS-97124, Rev 1**. No disc images, converted
geometry, textures, audio, saves, or installers are distributed in this
repository.

The private test kit uses the existing
[Ports Builder](https://github.com/unowncollectables/Ports-Builder). It
requires the matching locally converted game files; **a raw ISO alone
cannot build this preview yet**. See the
[local Builder workflow](checkpoints/jak-training-local-preview/README.md).
The main branch carries the source and verification records, not the
private kit’s code package or an install-ready download.

## Source and testing

- [Training-route evidence](checkpoints/private-training-route-proof/azahar-training-evidence.json)
  and [fresh New Game evidence](checkpoints/private-training-route-proof/azahar-fresh-opening-evidence.json).
- [Verification tool and tests](checkpoints/private-training-route-proof/README.md).
- [Native Training source checkpoints](checkpoints/native-training-gait/README.md):
  original visibility, grounded movement and authored walk-to-idle verified in
  Azahar from a fresh New Game on December 15. These are source fixes, not a
  new installer. Broader collision and respawn tests are still open.
- [Native Training respawn memory fix](checkpoints/native-training-respawn-memory/README.md):
  two falls now return Jak to playable ground in the Azahar replay. The
  underlying terrain collision holes still need a separate fix.
- [Native Training collision bounds](checkpoints/native-training-finite-shape-bounds/README.md):
  a grouped collision box no longer loses every valid sphere to one invalid joint.
  The first Geyser Rock fall-through replay stayed grounded in Azahar. The second
  corridor and physical New 3DS remain unverified; no new installer.
- [Training punch collision joint](checkpoints/native-training-animated-collision-joints/README.md).
  The original punch now moves a valid strike volume in Azahar. This is an
  opt-in source checkpoint while frame pacing and crate contact are tested;
  it does not change the preview installer.
- [Geyser Rock opaque draw culling](checkpoints/native-geyser-opaque-draw-culling/README.md).
  Four fixed-camera Azahar comparisons matched every top-screen pixel while
  removing off-screen draws. Handheld frame pacing is not verified.
- [Training actor-work feedback](checkpoints/native-training-actor-work-feedback/README.md).
  On the matched Azahar route, frame intervals fell from about 67 ms to
  50 ms while the original punch collision still worked. Handheld timing
  and a new installer are not verified.
- [Original Training crate spawning](checkpoints/native-training-crate-birth-guard/README.md).
  Original crates now initialize and draw in Azahar instead of loading as
  debug viewers. Close-range destruction is a separate test.
- [Original Training crate collision](checkpoints/native-training-original-foreground-mesh/README.md).
  The authored wood crate mesh now participates in normal collision in
  Azahar, and a live crate broke and was removed during a gameplay replay.
- [Original pond crash fix and build guard](checkpoints/jak-training-original-pond-statics/README.md).
- [Clean-machine build recovery](checkpoints/native-toolchain-recovery/README.md) and
  [optional ARM compiler regression tests](checkpoints/native-static-pair-compiler/README.md).
  These are source tools, not changes to the current test installer.
- [Verified original title text source](checkpoints/native-title-glyph-recovery/README.md).
  Azahar shows the blinking original prompt; menu handoff and a new
  combined installer are not yet verified.
- [Early renderer and extractor work](phase0/extractor-run.md),
  [Phase 0 scope](docs/phase0-scope.md), and [technical research](research/).

## Licence

The port code, tools, and project documents are Nate's project work.
OpenGOAL is MIT-licensed; derived code retains the applicable upstream
licence terms. This project does not grant rights to the original game
data.
- [Misty Island opening handoff](checkpoints/native-misty-sequence-c-pool-reuse/README.md).
  A fresh Azahar New Game now passes the previously blocked transition into
  the next original Misty scene and reaches the following Sage dialogue.
  This is a source checkpoint, not a replacement installer.
