# Read original opening STRs in the builder's nested layout

The old chunk reader only opened the flat path. A clean replay with the original nested `STR/SAISA.STR` returned a read error until the game data was duplicated into its flat path. The patch keeps the existing search order, then tries the nested directory for a bounded generated archive basename. Raw file and RAM disk requests are unchanged. No extra game file copy is required.

Add the included header next to the native reader and apply the patch to the matching source. The host fixture covers flat priority, nested-only, neither, and malformed names; it passed with strict warnings and UBSan. A clean Azahar replay with the nested input only preserves the original title and save slot flow and matches the flat reference for the first nine opening animation chunks. This verifies loading, not the cutscene picture, standalone installer, or handheld FPS. Source only; no game data in this directory.
