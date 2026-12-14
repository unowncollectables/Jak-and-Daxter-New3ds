# Rebuild the six opening camera tracks locally

Use the same pinned OpenGOAL Jak 1 GOAL sources, the original actors exported from the owner's copy, and the J3DA folders produced by the local opening cast converter. The tool reads both original camera joints, the original spool cut commands, and the original entity positions. No cached camera table is required.

```text
python rebuild-jak-opening-cameras.py JAK1_GOAL_SRC EXPORTED_ENTITIES SOURCE_CHECKPOINT PRIVATE_ASSET_INDEX NEW_OUTPUT --index-sha256 EXPECTED_INDEX_HASH --clips LOCAL_CAST_OUTPUT --check-only
```

The source checkpoint contains `phase1/artgroup/validate_hero_anim.py`. Use `--clips` more than once for separate cast-converter outputs. Omit `--check-only` to write to a new local folder after all requested outputs match the pinned checksums. `--scene` accepts `a`, `b`, `c`, `d1`, `d2` and `e`.

All six reproduced exact camera bytes in the current 884-file corpus, bringing repeatable local sources to 825. The code-only Ports Builder round-trip is separate, and this is not a release or an ISO-only installer. No game data is distributed here.
