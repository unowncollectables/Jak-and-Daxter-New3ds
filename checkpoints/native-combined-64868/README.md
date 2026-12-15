# Private preview 64868: moving sky and smoother animation swaps

[Combined source patch](build-64868-clean.patch), applied to the exact private 64867 source. This directory supplies source only, not an installer or original assets.

- The sky reader retains compatibility with the earlier sky package. The optional v2 asset restores both original Misty Island cloud layers and their original wind motion.
- The opening reads ahead by one B/C animation segment on an available loader core. The same clip decoder and synchronous fallback are retained. The worker is bounded to five files, 512 KiB each and 2 MiB in total.
- The pinned Ports Builder verified the code-only CIA and all 612 local SD assets. Windows reused 611 matching locally staged files from 64867 and rebuilt the original sky from a local export. This is not a first-time ISO-only build and does not enable a public Builder entry.
- The exact resulting CIA cold-booted in Azahar, loaded the moving clouds, prefetched 30 clip swaps, and passed the original coastline cue into the first Sage scene. In a separate Geyser Rock save replay, walking, jumping, landing, and punching used their original clips.
- A separate profiling build measured one matched clip swap at about 526 ms before the change and 22 ms after, in Azahar. Scene-load pauses remain; handheld performance is unverified.

The private package contains no save data. Do not publish it or copy it over a working SD without backups.
