# Build 16 worklog — the re-issue + Rock Village gets its people

Dec 4, 2026. Nate approved the bundle re-issue ("do what you must
to make it right") and his Build 15 eyes verdict on Rock Village —
colours "starting to be right but not everything was there" —
named the second payload: the village was empty.

## Lane A/B — the re-issue (phase1/reissue/)

Two parallel lanes, one per level, each gated on reproducing the
shipped bundle byte-for-byte with the split flag off before
converting with it on:

- **village1:** chunk 8's single draw (79,672 tris) splits into two
  records (49,240 + 30,432 tris, same tex/flags, original order).
  16→17 chunks, 264→265 draws, 508,695 tris exact. Of the old
  draw's tris, 25,862 (32.5%) were corrupt on disk. New md5
  `7e59751201f233f9a3dad0a8a556b5df`.
- **village2:** chunks 4/6/13 each split 1 draw → 2 records, zero
  boundary duplication. 17→18 chunks, 269→272 draws, 590,437 tris
  exact, full triangle-soup multiset identity. New md5
  `b00d325e3ed66daa832b6ccd3585dbd9`.
- Every chunk in both bundles now satisfies verts ≤ 60,000,
  distinct_indices == vcount, max_index == vcount − 1.
- **Converter default flipped:** `--split-big-draws` is now the
  default in `fr3_to_j3d_v4.cpp` (`--no-split-big-draws` restores
  the old behaviour). Five byte-exact regression gates, including
  lavatube default == its shipped split bundle — table in
  phase1/reissue/README.md.

## Lane C — village2 cast integration (spike2-b16)

The cast spec (phase1/village2/cast-integration.md §5) integrated
as an **additive** `setupCharsVillage2()` — village1's setupChars
is byte-untouched. Selected by a new `cast=village2` config key.
Nine characters: sage-bluehut (Samos trap #2: apply_mtx=false,
fold ON, +1.057), assistant-village2 ×2 (blue hut + levitator;
flip main → fold OFF + feet-centre correction; 96 joints = exactly
ANIM_MAX_JOINTS), flutflut-bluehut (toe-centre correction),
warrior (fold OFF + feet corr), gambler (fold ON, +1.431),
geologist (fold OFF + feet corr; his main is a pure 180° flip),
oracle (bind pose at dump trans — its only clip is one identity
frame), sharkey (verbatim offshore, dump yaw). Ogreboss excluded:
no support surface exists, and placements are never invented.

Wiring: merc draws route through the same bindDrawTexture as the
static scene, and village2 merc tex_ids index village2's own J3DT
(no --tex-offset at conversion) — so the cast is correct in
texcache mode. The Build 15 texcache force-off is now conditional:
it still applies to the village1 cast (combined.j3dt space) and is
lifted only for cast=village2. Host verification: all 8 model names
present in village2-merc.j3dm, all 8 clip names present in their
.j3da files, constants transcribed from spec §5. BUILD_NUM=16
verified in the compiled ELF at both banner sites (mov r3/r1, #16).

## Package

`builds/jakp0-build16-sdcard.zip` — one binary, two runs:
run 1 = village1 exactly as Build 14 (re-issued geometry the only
change; config.txt), run 2 = village2 + cast through the texcache
(config-village2.txt, wide orbit cam so the whole cast passes
through the frame). Card: builds/TEST-CARD-BUILD16.md — run 2's
eyes asks are framed against Nate's Build 15 baseline
(completeness + where the colours still aren't right).

## Named leftovers

- Per-surface colour/shading gaps in village2 beyond the cast —
  Nate's run-2 verdict localises them; no lane has evidence to
  convict a specific surface yet.
- The ETC1A4 foliage-alpha question rides the card again (run 2's
  canopy layer is itself one of the re-issued chunks).
- Citadel flight through the texcache (range-top streaming proof)
  and lavatube flight (needs visgroup culling for frame rate)
  remain the standing next rocks after this reflight.
