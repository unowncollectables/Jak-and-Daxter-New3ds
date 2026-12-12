# Native background terrain in the combined source rebuild

The ARM source rebuild now reads compressed collision triangles directly from each
active game's original, linked BSP. The fallback traverses the original sphere
tree and instanced collision primitives, preserves authored winding and PAT,
transforms packed placements, and then fills the original GOAL background cache.
It does not patch position, inject a floor, or replace the actual zone collision.
No data from the original game is part of this source checkpoint.

The implementation was cross-checked against the public OpenGOAL packed collision
format and the generated ARM source's type/offset contract. The upstream format
reference is at open-goal/jak-project, commit
54b848a2eb1165c4553c818c5204e4c97fb05d5c,
decompiler/level_extractor/extract_collide_frags.cpp.
The ARM entry keeps the GOAL process register before crossing the C ABI.
The setup helper enables this only in the existing combined private source-smoke
checkout, not on main. It exposes read-only lookup of already-linked DGO types.

Run the standalone regression:
```sh
cc -std=c11 -Wall -Wextra -Werror -O2 -fsanitize=undefined \
    background-collision.c test-background-collision.c -o /tmp/jak-bg-test
/tmp/jak-bg-test
```

Native verification in Azahar, not a hardware claim: the same ARM build used
normal Press Start and Load Game inputs, restored generation 5 of a disposable
Sandover bank, and kept Jak around 34 m high above sea level through 1,022
emulated frames after loading. The unchanged save digest matched the test copy.
Runtime receipts showed original linked fragments decoding with valid PATs and
creating nonzero cache faces (7–29 at representative samples). Without the new
path, the same copied save produced falls down to -4.99 m and respawn cycles.
A small idle positional drift remained in the candidate. Deliberate traversal,
zone handoff, final rendering and hardware verification remain open. The
compiled test executable and its data are not distributed here.
