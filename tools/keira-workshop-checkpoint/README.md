# Sandover workshop actor QA checkpoint

Source-only Azahar diagnostic for the specific lower-workshop preview with
SHA-256 `1b8adbf834496f9dc99de0bdf4ec3b3020b47353a29594c1772867f57f9d2eca`.
This is not a release, a general actor scheduler change, or a claim that
Keira's scene is playable. No game files or saves are provided.

The disposable QA state is taken after walking from the original Training
portal through the voiced Sage scene and down to the workshop normally.
With no command, linked Assistant AID 15731 has no live process. Command 2
requests the original birth method and reproduces the art-error fallback.
Command 4 repeats that test using only the exact linked Assistant, verified
original initializer, and active Village stage. It reaches actual Assistant
type `0x10a710`, clears the art-error flag, and survives the end of the
normal Talk input probe. The actor does not enter her conversation yet.
Sage's existing admission gate remains unchanged. No blanket eligibility,
occlusion, progression, asset, save, or renderer changes were adopted.

The original full actor scheduler was separately sampled and dispatched an
unrelated unbound operation in this state. This checkpoint only exposes
commands 2 and 4 in its front end. Do not enable the full scheduler in a
gameplay build on the basis of this diagnostic.

Build with `bash build_probe.sh /path/to/host-egl-helper /path/to/out`.
Use a private copy of the exact preview and its own matching local Azahar
state and disposable asset/save mount; do not apply these memory offsets
to another image or a live player save. The front end verifies original
ARM hook words and zeroed QA scratch before writing. Limit emulator logs
and hold the single-emulator lock. Run `check_native_phase.py` against the
test lane with `JAK_QA_MODES=2` and `JAK_QA_MODES=4` from separate restores.
