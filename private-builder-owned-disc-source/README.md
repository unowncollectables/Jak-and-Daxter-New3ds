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

`rebuild-jak-training-derived-assets.py` recreates 12 files byte for byte from
the matching OpenGOAL Jak 1 export: the original Training iris, pontoon
and Orb meshes/materials/animation, live hero eye textures, Eco dial
textures, and the Misty opening sky **with** its clouds. Run with Python
3.11 or newer and the packers' NumPy and Pillow dependencies:

```text
python rebuild-jak-training-derived-assets.py OPENGOAL_JAK1_EXPORT PACKER_CHECKOUT PRIVATE_ASSET_INDEX NEW_OUTPUT --index-sha256 EXPECTED_INDEX_HASH
```

Use the matching source checkpoint containing the authoring packers.
The two helper packers are bundled as source in `runtime-packers/`. The
private input index and the checked output are not a public artifact.
This is a partial conversion step, not a complete substitute for the
converted folder. It intentionally rejects a mismatched output, leaves an
existing directory alone, and writes only private regenerated assets.
