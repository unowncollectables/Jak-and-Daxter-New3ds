# Source-integrated native cinematic dialogue

The original PLAYSTR request names the cinematic. Use the existing
animation ISO-name resolver to open only the matching local VAG. Decode
its authored ADPCM to PCM16 with the original sample rate and continuous
predictor history. No source audio is bundled with this checkpoint.
The title/play scene flow and GOAL's own animation requests are unchanged.

NDSP queues six bounded buffers where available. Otherwise CSND uses a
prebuffered 448 KiB looping PCM ring and only rewrites blocks behind the
play cursor, leaving a block of safety. Use the audio playback clock for
the existing animation position and preserve silent timing where a voice
asset or both audio services are unavailable. The portable fixture tests
length checks, nibble order, sign, filter validation and clipping. A local
real asset decode had equal sample count to another decoder, with slight
predictor rounding differences, not a bit-exact codec claim.

In the integrated Azahar New Game run, original Samos opening dialogue
SAISA.VAG used CSND at 48 kHz and produced sustained nonzero emulator
audio. All 22 original SAISA animation chunks loaded, and the original
engine ended that stream. The top display during the sequence is still
black; this does not claim verified art output, later opening scenes,
source-level gameplay SFX or physical New 3DS audio.
