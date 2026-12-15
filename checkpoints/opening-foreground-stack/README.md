# Balance the original foreground collision probe's ARM stack

The original foreground vertical-probe method contained eight expansions of a four-byte vector shift. Each read the wrong stack half and released only 16 of 32 scratch bytes, allowing the method to return to zero after real scene geometry exercised this path.

Run the scoped script on the rebuilt original startup assembly, then test with both files. The script verifies the exact eight forms and keeps the instruction count unchanged. The test checks the direction, stack and scratch register restoration, and refusal to reapply. A clean ARM link preserves the full symbol map. Do not use temporary trace builds as packages.

No runtime validation beyond the linked and host-tested repair is claimed here. This source checkpoint contains no original game data, generated assembly, save or executable.
