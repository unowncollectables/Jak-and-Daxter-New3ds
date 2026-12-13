# Original gameplay sound: compiled integration candidate

This source-only change continues the cumulative Geyser Rock build.
First use the v176 recovery overlay and v177 foreground overlay. Install
the files in `overlay/` into `source/`; apply the binding patch with
`patch --fuzz=0 -p1` in that same directory. Use the established
devkitARM build and original owned/local SBKs. No assets or binaries
are included or sourced from a network at runtime.

The timing-only sound RPC keeps its original cinematic clock behavior.
Separately, port 0's standard 80-byte records feed the now connected
one-shot sampler. Port 1 admits named existing v1 sound banks. Use
authored cue names/envelopes and ADPCM. No substitute tones are
generated. The existing service owns all DSP initialization, and its
cinema channel is explicitly excluded from gameplay reservation.
Looping tones or unsupported scripts are skipped here. Volume,
pitch and positional preview use a bounded approximation; original
multi-curve attenuation, fully-authored envelopes, music, and CSND
pause/resume are not claimed. DSP stalls and audible output need live
validation before promoting this checkpoint.

The binding patch replay matched the candidate files exactly. Native
ARM linking succeeded; the metadata-extended synthetic cue test
passed with strict warnings and UBSan. No fresh Azahar sound claim,
release, main change, or physical New 3DS claim.
