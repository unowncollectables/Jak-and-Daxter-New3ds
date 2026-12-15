# ARM compiler: reserve storage for quoted lists before layout

This optional source-only compiler patch fixes an ARM cold-boot crash
found during reference recovery. It does not modify gameplay rules or
implement the complete game, and is not yet a hardware or package result.

The original Naughty Dog → title transition supplies two quoted lists of
allowed level statuses. The old ARM backend lays out native statics without
calling the desktop object emitter, where pair storage and relocation
records were previously created. Those zero-byte pair objects ended up
aliasing one another and an unrelated diagnostic string. The title code
then traversed that string as a list.

Apply `eager-static-pairs.patch` to the pinned OpenGOAL checkout after the
ARM backend patch, and rebuild the compiler. This moves the same eight
bytes and pointer/symbol records into pair construction, before either
backend can lay them out. Generate `pair-fixture.gc` with the resulting
`goalc-armv6-slice` (`--corpus`, `--out-slice`, `--out-manifest`) and
pass its generated assembly and manifest to `verify-pair-fixture.py`.
No original asset files are needed. Do not mix the regenerated image
with previous absolute addresses or previous build manifests: allocating
real space for pairs changes the placement of later statics.

Verified against the unpatched compiler: the old fixture fails because
both list pointers address the same word, while the patched compiler emits
four distinct tagged cells with original car values, valid cdr links and
empty tails. A full reference compiler replay also emits both status lists
correctly, in their original order, without rewriting the original title
code. Replay the resulting native executable before using this compiler
for a new package.
