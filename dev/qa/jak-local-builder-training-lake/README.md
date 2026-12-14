# Rebuild the original Training lake surface locally

The original lake's indexed geometry, texture and tint are taken from the
matching privately extracted OpenGOAL files. The FR3 preserves authentic
primitive restarts and strip winding; the GLB provides geometry and
materials. The helper cross-checks both files describe the same
triangles before packing using the winding and color conventions of
the tested New 3DS asset. This converter is separate from the fix that
activates the lake's native gameplay volume.

Compile the host topology reader using the matching x86-64 OpenGOAL
source checkout, C++20, fmt headers and libzstd:

```sh
g++ -std=c++20 -O2 -msse4.1 -DFMT_HEADER_ONLY -ffunction-sections -fdata-sections \
  -I"$OPENGOAL" -I"$OPENGOAL/third-party/fmt/include" \
  read-original-training-lake-strips.cpp "$OPENGOAL/common/custom_data/TFrag3Data.cpp" \
  -Wl,--gc-sections -lzstd -o read-original-training-lake-strips
```

Call `rebuild-jak-original-training-lake.py` with the matching caller-
supplied `training.fr3` and `water-anim-training-lake-lod0.glb`, topology
reader, source checkpoint containing the existing original background
reader, verified builder asset index, path for a new output file, and
SHA-256 values for the two local inputs and the index. Use
`--check-only` to avoid writing any asset. NumPy and Pillow are required.

The output matches the tested `water-anim-training-lake.j3dl`
byte-for-byte (115,382 bytes; one 1,520-triangle draw). Previously
reproducible local sources were at 825 of 884; this brings them to 826.
This proof does not represent a new binary or a hardware test. No
retail file or extracted triangle stream is included here.
