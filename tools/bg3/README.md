# BG3: every level's ground, scenery and grass from the game's own data

`fr3_to_bg3` converts the per-level files OpenGOAL's own extractor writes
(`out/jak1/fr3/<level>.fr3`, tfrag3 version 43 at the jak-project commit in
`tools/opengoal/UPSTREAM_COMMIT`) into `<level>.bg3`, laid out for the PICA.
The 3DS side (`source-64966/source/native-bg3.inc` plus the shared core
`bg3_runtime.c`) draws it. Nothing is hand-authored or simplified.

| Part | From | In BG3 |
| --- | --- | --- |
| Ground (tfrag) | all three detail levels the PS2 has | yes; the game's own distance rule picks one per visibility node |
| Placed scenery (tie) | static draws, placed by OpenGOAL's `TieTree::unpack` | yes, most detailed level |
| Grass and bushes (shrub) | placed by `ShrubTree::unpack` | yes |
| Time of day | the trees' palettes | yes, blended each frame from the level's mood |
| Textures | the level's textures | with mip chains, rows stored for the PICA; compressed only where two levels would not fit in memory otherwise (below) |

Tie wind sway and the shiny second draw of envmapped tie (with each vertex's
normal and tint) are in BG3 too. Not in BG3 yet: animated-slot textures, the tie distance rule, sky, fog,
and occlusion data. The converter's `--report` prints counts for each.

## Making the files (owner PC, Linux or WSL)

```sh
ISO=/path/to/jak1.iso OUT=/path/to/sd/jak3ds/bg3 sh tools/bg3/make-bg3.sh
```

It builds jak-project at the pinned commit, runs OpenGOAL's extractor on the
disc, runs the self-test, then converts every level. Never commit `.fr3` or
`.bg3` files. The format is at version 10; files from an older converter are
refused by the game and have to be made again.

A file is cut into chunks of about 512 KB with no table, list or texture
across a cut, and the game puts each chunk in a block of memory of its own.
Memory is in pieces once a few levels have come and gone: in run 7 Jungle's
33 MB found 58 MB free but no single block over 24 MB, and was not drawn.

Two things make a file smaller without changing what is drawn: the ground's
and scenery's triangles are kept as strips, in the same order, wherever that
takes fewer indices than a list, and a table that several trees of a level
share (visibility nodes, time-of-day colours) is written once. `--report`
gives each tree's index count.

## Texture sizes

A texture keeps the game's own texels: RGBA8, or RGB8 where every texel has
the same alpha (nearly all ground), which is a quarter smaller and loses
nothing. The game holds two levels at once, though, and two neighbouring
levels may not fit in the New 3DS's memory that way. So `make-bg3.sh` measures
every level first and `budget.py` gives each one the most texture bytes that
let it fit beside every neighbour the game's own level tables pair it with. A
level that fits as it is stays untouched. For one that does not,
`fr3_to_bg3 --texture-bytes` compresses only as much as is needed: it picks
between the original, RGB565, ETC1 and ETC1A4 so that the texture furthest
from its original is as close to it as the size allows, and never goes under
31 dB (`--texture-psnr`). Never compressed at all: soft blended edges and
glows, textures under or in a shiny pass, and blended character textures.

`--report` lists every texture that changed (name, format, size before and
after, decibels from the original) and the totals for the ground, for
characters and for both; the last lines of `make-bg3.sh` say for each pair
whether it fits and by how much. `FREE_MB` (58 MiB, see `budget.py`)
is the memory the levels have; more of it means fewer changed textures.
A build with `JAK_ARENA_HEAP=1` has 13.4 MiB more: make its files with
`FREE_MB=71`, in a folder of their own.
Vertices listed more than once with every value equal are stored once; no
triangle changes.

## Checks (cloud, no game data)

```sh
JAK_PROJECT=/path/to/jak-project sh tools/bg3/build.sh
tools/bg3/build/fr3_to_bg3 --self-test
sh tools/bg3/check-copies.sh
```

The self-test writes synthetic levels with OpenGOAL's own serializer and
zstd, converts them, and checks against OpenGOAL's own code:

- triangles of every tfrag, tie and shrub tree against `TfragTree::unpack`,
  `TieTree::unpack` and `ShrubTree::unpack` read with OpenGL strip rules,
  including a tree split over five 16-bit segments;
- textures decoded back from PICA tiles, rows and mip level 1; compressed
  ones at every level with a decoder written from Azahar's, and the format
  each kind of use gets; exactly the original texels when there is no size
  limit, and the limit kept with the least loss when there is one;
- time of day against a verbatim copy of `interp_time_of_day_slow`;
- shrub colour against `shrub.vert` (within half a byte step);
- culling against `sphere_in_view_ref`, and planes from the port's own
  clip matrix against the clip-space test;
- the detail rule against a lane-by-lane model of the compare-and-branch
  code in `draw-inline-array-tfrag` (`game/mips2c/jak1_functions/tfrag.cpp`).
- merc models: every draw's triangles against OpenGL strip order, skinning
  against `merc2.vert`, the fixed and mod draws of effects with modifiable
  vertices, and blerc (face blend shapes) against Merc2's `blerc_avx`
  formula: positions bit-exact, normal direction within half a byte step;
  damaged mod or blerc tables are refused by `bg3_validate`; update-verts
  (vertices unpacked from the game's own merc fragments) against a
  transcription of Merc2's `model_mod_draws` over fake game memory;
- tie envmap second draws: each vertex's normal (OpenGOAL's 10-bit packing,
  read as GL does) and tint against the unpacked vertex.

## The distance rule

`draw-inline-array-tfrag` measures the near and far edge of each fragment's
sphere along the view axis and compares them with `*tfrag-work* frag-dists`,
which `update-subdivide-settings!` sets per level (defaults 70 m far, 30 m
close, so the bands are 70, 50, 38.6 and 30 m). Near edge beyond 70 m: base
geometry. 50 to 70 m: level 0. Closer: level 1 (with the closest fragments
drawn by tfrag-near, also at level 1). The PS2 blends between levels across
each band; BG3 switches at the band edge. The runtime reads frag-dists from
the running game each frame.
