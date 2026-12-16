# Narrow background collision optimization

This opt-in source checkpoint applies after private preview 64896. The installed 64896 CIA and its ZIP are unchanged.

The native background sphere test now converts the integer query bounds once per walk. The old out-of-line `fmaxf` on the two finite distances is replaced by an ordinary comparison. Any choice of signed zero is immaterial because the next operation consumes only strictly positive distances. The ARM object no longer references `fmaxf` in this path. No model, surface, collider, motion setting or asset was edited.

The host fixture matched all 2,621,440 comparison decisions, including full-range bounds and non-finite and signed-zero samples. AddressSanitizer/UndefinedBehaviorSanitizer passed with leak checking unavailable under the launcher; the fixture does not allocate.

On identical neutral Geyser Rock traces in Azahar, ten paired windows (matching collision call counts and drawn work) reduced median background-collision CPU work from 2.330 to 2.049 ms per frame, about 12%. All nine matched position/clip/phase samples and the clip receipt order agreed. Steady full-frame p50 was 33.43 ms in both cases. Two final host-step images were not captured at an identical gameplay tick: their differences were confined to a small central rectangle, so they are not evidence of whole-frame equivalence. A separate movement replay showed the original spin, recovery, punch and jump in both paths, but input timing differed and is not a matched movement benchmark.

These are emulator measurements of one CPU pass, not a 12% game FPS gain, a physical hardware result, or a new installer.
