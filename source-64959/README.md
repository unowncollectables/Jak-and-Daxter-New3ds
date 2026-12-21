# Jak New 3DS: 64959 development checkpoint

This is the current cumulative source baseline and corresponds to the private
64959 tester ZIP. It preserves 64951's terrain/mipmap and Field Journal work
and the subsequent performance, opening, models and eye work. It combines
the original iris code, lift, animated warp switch, and Sandover portal;
the original Scout Fly reward actor's render and collision handling; Jak
and Daxter's crouch/roll; and original Blue/Green Eco assets, dial, and
bounded effects (including original crate drops). No extra Power Cell trace is
included. Eco effects are not pixel-for-pixel PS2 particle parity.

64959 was compiled and its package checked. No 64959 playtest, hardware
performance, proven Scout Fly spawn, or completed route is claimed here.
See [release-identifiers.json](release-identifiers.json) for fingerprints.

## Build and asset inputs

Use the repo's devkitARM/libctru/citro3d setup. Supply the three matching
owner-local generated inputs at the paths listed in release-identifiers.json.
Run `sh build.sh -j4` here; it verifies all 133 build inputs against
build-inputs.sha256 and retains the exact 64959 flags. The output is the
ELF, not the private installer. Do not substitute the matching generated
inputs from 64951; 64959 includes a relocated iris appendix and updated
portal procedure. Do not add owner-local game code, assets, installers,
saves, or private logs to Git. The matching, separately staged owner-local
SD set must accompany a hardware build (1082 entries).

The published code and flags are a source checkpoint, not a public release.
The earlier 64951 baseline remains at [source-64951](../source-64951).
