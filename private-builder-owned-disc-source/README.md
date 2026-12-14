# Jak local asset and Ports Builder preflight

These scripts do not contain or download retail assets and do not install,
create, or modify a 3DS title or SD card. They are not a distribution package.

- `select-and-check-original-jak-disc-files.py` checks the matching owner's
  USA Rev 1 ISO against the checked asset list. It can extract the direct
  CGO/DGO/VIS/STR/English VAG files and the original SBK/MUS audio into a **new** private folder. It is not
  a substitute for converting the remaining models, textures, and audio.
- `prepare-local-jak-builder-inputs.py` verifies the manifest digest first
  and combines the matching ISO with its locally converted files. With no
  `--stage` it is read-only. With `--stage` it writes the exact checked input
  set into a new local staging directory, never into existing saves or an
  installed title. Use the resulting folder as the input to the checked
  Ports Builder workflow. Staging writes one copy of each file to a new
  local folder; allow enough free space for the asset checklist. A failed
  verification rolls back the files written by this attempt. It does not
  generate the converted files.
- `check-ports-builder-jak-inputs.py` takes an existing **converted** asset
  folder, the exact candidate's pinned checklist and code parts, and the
  expected SHA-256 values. With the matching Ports Builder checkout on
  `PYTHONPATH`, it uses the Builder's validator, code assembler, and copy
  planner. A successful check confirms the local inputs, not hardware play.
  A smoke container result is explicitly not an installer to use.

The check never bundles retail files or reads saves and does not write an
installer. Direct disc extraction and conversion are separate stages.

### Verified local conversion subset

`rebuild-jak-training-derived-assets.py` recreates 24 files byte for byte from
the matching OpenGOAL Jak 1 export: the original Training iris, pontoon
and Orb meshes/materials/animation, live hero eye textures, Eco dial
textures, the Misty opening sky **with** its clouds, and original crate,
Scout Fly and Power Cell geometry, materials and animations. Run with Python
3.11 or newer and the packers' NumPy and Pillow dependencies:

```text
python rebuild-jak-training-derived-assets.py OPENGOAL_JAK1_EXPORT PACKER_CHECKOUT PRIVATE_ASSET_INDEX NEW_OUTPUT --index-sha256 EXPECTED_INDEX_HASH
```

Use the matching source checkpoint containing the authoring packers.
The two helper packers are bundled as source in `runtime-packers/`. The
private input index and the checked output are not a public artifact.
This is a partial conversion step, not a complete substitute for the
converted folder. It intentionally rejects a mismatched output, leaves an
existing directory alone, and writes only private regenerated assets. Use `--check-only` to verify
without keeping the generated files.

### Original opening eye animation

`rebuild-jak-opening-eyes.py` can recreate the 280 segment eye tracks for
Misty B/C and Sage D1/D2/E from the matching local STRs and the pinned
OpenGOAL texture export and original STR linked annotations. It reads the
original span timings from the joint data; no generated camera files are
required. Follow `source-only-opening-input-recovery/README.md`
for the private animation annotation envelope. The original extraction
and all generated eye tiles stay local. The same five sequences and every
asset hash matched the integrated emulator build without any camera files
in the input folder. This is one local conversion step, not an ISO-only
installer.

```
python rebuild-jak-opening-eyes.py LOCAL_ORIGINAL_STR_FOLDER OPENGOAL_EXPORT_WITH_STR_ANNOTATIONS PACKER_CHECKOUT PRIVATE_ASSET_INDEX NEW_OUTPUT --index-sha256 EXPECTED_INDEX_HASH --check-only
```

Omit `--check-only` to write the exact files to a new output folder. Python
3.11+, NumPy and Pillow are required. Use `--group misty` or `--group sage`
to check them separately. Neither group overwrites existing files, and
the four legacy D2 fixture eye tracks are not part of this conversion.

### Original opening animation, cast meshes and materials

`rebuild-jak-opening-cast.py` recreated 441 files byte for byte: 407
original skeletal clips, 22 compatibility copies of the original Sage A
clips, and six original character/boat mesh and texture pairs. It builds
the skeletal basis from the owner's own matching OpenGOAL level exports
and reads the original timings and animation streams from six STR files
and their linked annotations. No cached rig, animation, or camera file is
required for this step. Keep the original disc sources and OpenGOAL
outputs local.

```
python rebuild-jak-opening-cast.py LOCAL_ORIGINAL_STR_FOLDER OPENGOAL_EXPORT_WITH_STR_ANNOTATIONS PACKER_CHECKOUT PRIVATE_ASSET_INDEX NEW_OUTPUT --index-sha256 EXPECTED_INDEX_HASH --check-only
```

Checking compares each file's byte count and digest without writing game
data. Omit `--check-only` to put verified outputs in a new local folder.
Use `--scene b` (or `a`, `c`, `d1`, `d2`, `e`) for a smaller run. This
does not recreate the camera files or complete the Builder input set.

To stage separate local converter outputs together, keep one directory as
the normal `converted_folder` argument and repeat
`--converted-from OTHER_LOCAL_FOLDER` for each additional output. The
preflight verifies the complete set before writing anything. A duplicate
is allowed only if every copy matches the tested bytes. With `--stage`,
the one merged output must be a new folder outside all input directories.
