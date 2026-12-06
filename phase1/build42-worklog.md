# Build 42 worklog — the colour lane: flush restore + the ETC1/RGBA8 A/B

Dec 6, 2026 (America/Toronto). Tree `phase1/spike2-b42` (a copy of
`spike2-b41`; the shipped B41 tree is untouched). AI-assisted.

## 1. The load-bearing find: the flushes were lost

B34 (the colour lane) added a `C3D_TexFlush` after every CPU-written
texture upload — the branch's only positive colour movement on device
(Nate: "jaks colors are getting better too!"). Those six calls exist
in the B34 and B36 trees, but **B35 (PROPER-1), B37 (PROPER-2) and
B41 have zero** — the PROPER merges were cut from the B35/B37
lineage, so every PROPER-line build since B35 shipped textures
unflushed to the GPU sampler. B41 restored them (main.c ×4:
checker init, legacy loader tail, vstream install tail, probe init;
texcache.c ×1: entry_load tail).

## 2. The ETC1/RGBA8 A/B (the discriminator)

`texprobe_gen_b31.cpp` grew an optional 5th output:
`probe-rgba8.j3dt` — the same 16 known-answer panels, each as the
generator's own HOST-DECODE of the ETC1/ETC1A4 payload, uploaded as
`GPU_RGBA8`, level 0 only (132,312 B; the ship bundle regenerates
byte-identical, verified against the SD copy). `probeLoad` split into
`probeLoadOne(path, tag)` + a wrapper that installs both bundles
(32 panels; grid A grows to 8 rows — rows 0-1 ETC1, rows 2-3 ETC1A4,
rows 4-5 the ETC1→RGBA8 twins, rows 6-7 the ETC1A4→RGBA8 twins;
grids B/C stay ETC1-only and their draw loop skips the twins). The
photo splits PICA base-level ETC1 decode from TEV/combine with no
framebuffer read: twins clean + ETC1 garbled = decode fault; both
garbled = TEV; both clean = sampler fine (world path).

## 3. Toolchain notes

- texprobe_gen.cpp (the B25 variant) got the twin writer first; the
  SHIPPED bundle is the b31 variant's output, so the final writer
  went into texprobe_gen_b31.cpp (ship bundle byte-identity verified
  against the SD copy after the change).
- The b38 GXCAL instrument is NOT recoverable from this repo (b38
  trees never committed); the A/B was designed to not need any FB
  read at all.

## 4. Ship

- Identity: BUILD_NUM 42 (main.c/Makefile/build-cia.sh), banner
  "PROPER-3 colour lane", selector "PROPER-3: colour lane (flush +
  ETC1 A/B)". Title ID frozen; version 42.0.0 (parse-back verified,
  TID 0004000004A4D000, CIA SHA1 2bf598a6…).
- Host gate against the b42 tree: ALL-PASS (67 PASS + 2 PROPER5).
- `nm -S` drift vs B41: only the probe path's own code moved
  (`probeLoad` split into `probeLoadOne` + wrapper,
  `probeDrawOverlay` grew the B/C cap) plus renumbered `CSWTCH.*`
  tables. No library drift; the flush calls are inline citro3d
  calls.
- Delivery: `builds/JakP0-Build42.cia` + SHA1, plus the SD changed
  file only: `builds/jakp0-build42-sd-changed.zip`
  (jak3ds/probe-rgba8.j3dt, 132,312 B; probe.j3dt unchanged
  byte-for-byte). Card: `builds/TEST-CARD-BUILD42.md`.
