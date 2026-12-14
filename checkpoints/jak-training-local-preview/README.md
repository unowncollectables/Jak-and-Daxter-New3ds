# Private Jak New 3DS training preview

**Source only. If you have only the PS2 ISO, skip these steps for now.**
This workflow needs the matching locally converted `jak3ds` files. The
ISO-only conversion is not complete, and this directory is not an installer.

The private Build 64864 test kit includes a pinned game-file checklist and
port-code payload; neither ships in this repository. The launch script calls
the existing Ports Builder engine directly while its regular Jak menu is
disabled. Do not upload the game, converted files, or saves.

## On your Windows PC

1. Use your existing Ports Builder source folder (the one with a `pb`
   subfolder). Use Python 3.11 or newer.
2. Point at the matching *converted* Jak files from your own PS2 copy.
   A raw ISO isn't enough for this step. If your converter outputs into
   separate folders, repeat `--overlay-folder` for each extra folder.
3. Open PowerShell in the test package folder. To check without copying:

   ```powershell
   py -3 .\preview-build.py --builder "C:\Ports-Builder" --owned-folder "D:\Jak-converted"
   ```

   When all 889 files are reported as verified, repeat the command with
   `--new-folder "D:\Jak-training-preview"`. Choose a new folder on the
   PC, not your SD card. Allow about 380 MB free. The existing Builder
   makes the installer locally and verifies the destination copies. It
   doesn't alter the inputs or overwrite an existing folder.

4. Back up existing Jak saves before any manual SD work. Its output has
   `jak3ds\` and `cias\Jak-New3DS-Training-Test.cia`, with no bundled save.
   Hardware behavior is not verified by the Builder.

## Copy verification of the prepared candidate

The existing Builder copied and hash-checked all 889 required local
assets and the matching code-only CIA in 19 disposable scratch batches
(359,633,214 bytes total), to fit available test storage. It copied no
saves and did not create a complete SD tree at once or install the game.
Build 64864 also passed the original Geyser Rock route through the real portal into playable Sandover in Azahar. A separate emulator cold boot of the Builder's extracted application content loaded the genuine four-Cell autosave and repeated the return. No CIA installation or physical New 3DS test was performed.

## Local conversion utility

If the original portal switch is missing from your converted files,
run the included `convert-owned/rebuild-original-warp-switch.py` with your
local Training `warp-gate-switch-lod0.glb` and the Jak source checkpoint's
`source-authored-geyser-background` folder. This Python step needs NumPy
and Pillow. An optional output must be a new path named
`warp-gate-switch.j3dl`; without it, the script verifies without writing.
The tested output is byte-identical to the Builder file, including
the original textured geometry. This recovers that one asset and is not
a replacement for the rest of the original file conversion.

All six locally regenerated training inputs, including the original swim
animation, both original lift appearances and the portal switch, can be
produced together with
`python convert-owned/rebuild-training-overlays.py --help`.
This narrower conversion uses your matching local PS2 extraction, the
original Jak joint annotation, and the existing port source packers.
It hash-checks every output against the same preview checklist. With no
`--output` it verifies in temporary local scratch; with `--output` it
writes into a new folder. The other required game files still need their
local extraction and conversion. The wrapper was verified in private cloud
tests, not by running it on a physical Windows device.
