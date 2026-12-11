# Private voice continuity test for Scene E

The original streaming cinema audio code kept twelve PCM16 blocks buffered
(about 245 ms at 48 kHz). In the matched Azahar face build, the original dialogue
recovered ten times from running out of playable bytes, including an early
58-block timing deficit. The candidate prebuffers 96 blocks and maintains up
to 80 blocks ahead after startup. The extra 16 slots leave room for the
hardware cursor's timing and the original fill mechanism.

Eight exact instructions change the PCM allocation, prefill, active channel
length in bytes, refill target and wrap calculation together.
The old decoder, original voice file, 48 kHz rate, CSND format, playing clock,
other sounds, frame authoring and cutscene triggers remain unchanged.

ARM fixture: runs the original and new machine words through 14,000 wrap
cases and checks that last-block end, playback size and allocation align.
Exact Azahar test with original SAISE assets: 2,501 blocks consumed, zero bytes
remaining, zero recovered underruns or restarts, and all 13 original cutscene
chunks. The normal portal, original animated faces and the return to gameplay
passed. This is one emulator comparison, not a physical-3DS, complete set of
other streaming scenes, or a frame-accurate audiovisual synchronization test.

- Qualified face baseline:
  `1cf9f28648210b5565159307a2aa0cabb2c96959182eb5f425cda0aa4abd6eb5`
- Exact temporary combined candidate:
  `b2ba17a3282baa87e1364b4dbb79b6fa8a454f4a9e85c767779a44c1fde02e91`
- Run `python test_voice_ring_arm.py` with Unicorn, then use
  `python make_voice_ring.py BASE_CXI OUTPUT_CXI` with a private exact image.
- Budget at 980 samples = 188,160 bytes, up from 23,520 bytes. This checks the
  cinema path only, separate from the score or gameplay audio systems.
- No assets, logs, binaries, or private saves accompany this authored patch.
