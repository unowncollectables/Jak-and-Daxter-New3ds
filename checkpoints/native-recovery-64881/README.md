# Private New 3DS recovery preview 64881

The [combined source patch](build-64881-source.patch) applies to the exact
64869 source tree. It was applied to a clean copy and checked byte for
byte against the changed source files used to build 64881. It includes
the following changes:

- Read ahead by one bounded animation part during the original intro,
  and reuse the coastline during the transition to the title flyover.
  The original stream order and input handling stay intact.
- Route the original two startup audio streams and the common and
  Training sound-effect banks. A larger NDSP buffer is intended to
  cover longer stalls. This does not restore the full soundtrack.
- Restore the stock default ground-surface alias. Without it, the spin
  could get stuck at frame zero even though Jak was still moving.
- Record sampled Training frame timings and pose data. The preview
  contains no scripted control inputs, deliberate slowdown, or network
  diagnostics.

## Verification

The exact executable from the private Builder ZIP completed cold
startup and a separate Geyser Rock load, walk, jump, landing and attack
replay in Azahar. Both tests exited normally. The cold test used
synthetic sound streams; the original audio stayed on the owner's PC.
An isolated NDSP test used synthetic audio to confirm that the larger
buffer survived 500 ms and 900 ms gaps without dropping samples.

The same controlled spin replay stayed at frame zero before the
ground-surface fix, then advanced through the original spin and
returned control after it. A separate slow emulator comparison matched
49 sampled target positions over the same gameplay inputs. This does
not rule out other grounding or control issues on hardware.

## Local Builder

The private bundle matches one code-only CIA with 616 owner-local SD
files. The extra four files compared with 64869 are `VAG/NDINTRO.VAG`,
`VAG/LOINTRO.VAG`, `SBK/COMMON.SBK`, and `SBK/TRAINING.SBK`. A raw ISO
alone still cannot build this preview without the matching converted
game files. The title ID is `0004000004A4D000` and the build version is
64881. No game assets, converted assets, saves or installers are
distributed here.

Physical New 3DS sound, performance and playability still need
verification. The emulator checks are not handheld FPS measurements.
