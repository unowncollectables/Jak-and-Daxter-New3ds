# Original Geyser Rock action tracks

Apply the source patch on top of the integrated original gameplay pose
and registry-index checkpoints. The two extra animation packs are built
locally from the owner's matching GAME.CGO, linked OpenGOAL annotations,
and verified four-track rig files:

    python3 pack-training-motion.py GAME.CGO annotations checked-rigs dev/qa/jak-local-builder-hero-motion new-motion-directory

Use the previously pinned original extractor with data disassembly for
eichar-ag and sidekick-ag. The script reproduces the earlier animation
packs byte-for-byte as a prerequisite. Then it generates two add-on
files with 22 authored tracks each and checks the pinned SHA-256. Pass
--check-only instead of the output directory to verify without writing.

For an owner-local test, stage the two outputs beside the existing
four-track rigs. Packaging must add both pinned files to the candidate's
manifest; the public source checkpoint does not include these game data.
The runtime reads each file once and starts no asset loads when changing
animation. A missing or damaged optional pack falls back to four clips.

ARM compilation and host bounds/ownership/input-signature tests passed.
In one Azahar run, ordinary input selected authored walking, jump and
landing, punch, and ground-pound tracks for both characters. Jump and
landing were seen in the rendered scene. Ground-pound still needs a
visual pose correction; swimming, hold/portal route, and exact install
on physical New 3DS are not verified. Retained the prior Geyser indexing
and off-screen rejection changes. No retail assets, save, installer,
or test executable are included.
