# Private New 3DS recovery preview 64888

The [source patch](build-64888-source.patch) applies to the exact
[64881 source](../native-recovery-64881/README.md). It does not contain
game data, installers or saved games.

- The original intro sound is prepared before the scene loads and starts
  on the first submitted picture. If the picture path is unavailable,
  a bounded fallback lets the sound play. The original animation clock
  and later opening dialogue are unchanged.
- Each Training motion pack is read once instead of twice. The same
  bytes supply the stance and the rest of the animation bank.
- Four stock spin recovery clips per hero are recognized. The
  [local upgrade scripts](https://github.com/unowncollectables/Jak-and-Daxter-New3ds/tree/799eedf015eee33fbc3a8f36c1bdbbe996ec38f5/checkpoints/native-spin-exit-locally-prepared)
  rebuild those clips from the owner's local `GAME.CGO` and existing
  Training packs. All 27 previous clips per hero are preserved byte for
  byte. No other moves were enabled.

## Verification

The exact 64888 application cold-booted and played the two synthetic
test cues at the first picture of each scene in Azahar. A separate
exact-build replay loaded Geyser Rock, verified movement, jumping,
landing, punch and recovery, and exited normally. Both upgraded
character packs matched the local Builder checklist and exposed all
19 expected runtime clips. A separate controlled replay verified the
original spin exit rather than the old fallback pose.

With the same older 27-track packs, the instrumented read-only comparison
cut four animation reads to two and measured 1,104 ms versus 581 ms
in Azahar. This is a load-time measurement, not an FPS result. An NDSP
mock confirmed deferred playback, cancellation and the existing
immediate dialogue path. Original sound on the physical handheld and
hardware frame pacing still need testing.

## Local Builder

The private ZIP contains one code-only CIA and 616 matching owner-local
SD files. The input is a matching 64881 local package, not a raw ISO
alone. The only replacement game files are the two owner-locally
upgraded Training motion packs. The title ID is
`0004000004A4D000`; the build version is 64888.
