# JAK AND DAXTER — Build 84, Lane 2: STREAM BYTE-STABILITY MEASUREMENT

**Lane type:** research, host-side, read-only on the trees. Nothing built,
nothing modified. All numbers below were re-derived from the archived
evidence in this session (counts recomputed from the raw logs, not copied
from the verdict prose).

**Headline:** Existing evidence proves **counter-stability**, not
**byte-stability** — and it proves it only for a stream that contains
**zero VU1 batches**, i.e. none of the traffic a content-hash batch cache
would ever cache. The level-content measurement cannot be made from
existing data and must wait for a level stream. Verdict: **design the
cache hooks IN from the start, defer the cache itself** (§5).

---

## 1. What the existing evidence actually proves

### 1.1 The B83 hardware log (`user/files/jakp0-s2-log-f2fe3fc9.txt`)

Recomputed from the raw 2,712-line log:

| Quantity | Value |
|---|---|
| Total frames run (LIVE end) | 94,169 |
| `GS frame=` stamps in log | 1,572 (frames 1, 2, 3, then every 60th frame — **sampled, not per-frame**) |
| Stamps with `tags=398 qw=1245 bad=0 direct=1245` | **1,571 / 1,572 (99.94 %)** |
| Stamps with the full steady tuple incl. `prims=76 strip=76 verts=228 draws=1 gif=110/0/0` | 1,569 / 1,572 |
| The 3 non-steady stamps | frame 1 (`tags=357 qw=713`, partial first frame) + frames 2–3 (steady tags/qw but `prims=0 draws=0`, font not yet set up) |
| `LIVE frame=` stamps | 316 (every 300 frames); 313 read `prims=76 verts=228 draws=1`, 3 read all-zero |
| Stream size per steady frame | 1,245 qwords = **19,920 bytes** of DIRECT GIF data, 398 DMA tags |
| VU1 content in every stamp | **`mscal=0 unpack=0`** — no VU1 batches at all |
| Texture uploads / drops per stamp | `xfer=0 drop=0` throughout |

### 1.2 The B83 Azahar gate log (same build, `builds/b83-azahar-gate/evidence-20261210-022451/jakp0-s2-log.txt`)

Byte-for-byte the same stamp structure, independently: 624 GS stamps,
621 with the full steady tuple, 623 with `tags=398 qw=1245` (99.84 %),
last stamp frame 37,260. Gate and hardware agree exactly on the counter
stream — the harness produces the identical *counts* on qemu/Azahar and
on silicon.

Output-side corroboration: the three text-crop screenshots in the gate
evidence (t=225 s, 360 s, 630 s) are **md5-identical files**
(`1babe7ce…`) — the *rendered pixels* of the boot text are bit-identical
across ~405 s of gate runtime. (Full-frame shots differ only because the
surrounding harness UI/clock differs; the game's own crop does not.)

### 1.3 Hostgate outputs (`jak-proper-work/phase1/spike2-b83/`)

**No stream evidence.** The archived outputs
(`gensrc/hostgate-proper2.out`, `hostgate-proper3.out`,
`hostgate_r3_b30_off.out`, `hostgate_r3_b30_on.out`) contain **zero**
`GS frame=` stamps and no GS79 summary line, although `hostgate.c`
(≈line 1108) contains a GS79 check requiring ≥60 submitted frames. The
hostgate receipts B83 is known by (stack-new growth 0, steady-state heap
growth 0 B/frame, census `syms=4866 funcs=4901 types=557`) are
kernel/heap facts, not stream facts. Hostgate as archived cannot speak
to stream stability either way.

### 1.4 Recorded stream material / hash code in the project

Searched both trees (`jak-3ds-port/`, `jak-proper-work/`) for stream
dumps, recorders, and payload-hash code:

- **No stream dump exists.** No `.bin` stream capture, no recorded
  level stream, no per-frame payload hash anywhere in either tree.
- **One embryonic recorder exists, off and inadequate:**
  `gs_ps2.c:796-803` — `#ifdef GS_DUMP` in
  `bridge_send_gfx_dma_chain` logs the first 24 qwords of the chain
  head for the first 2 frames only. It is not defined in the Makefile
  or build script, and `GSDUMP` appears **0 times** in both B83 logs.
  It dumps chain-head words (mostly DMA tags), not per-batch payloads.
- **No content-hash code exists in our tree.** The only hash-caching
  design on record is zero3ds's (`vu1hle_fullhash`, dossier §2.4) and
  our own texture cache lineage keys on GS state + page generations,
  not payload hashes. There is nothing to reuse; the measurement
  instrumentation in §4 is new code (small, harness-side).

### 1.5 The honest distinction

**Counter-stability ≠ byte-stability.** A stamp is ~15 aggregate
counters (tags, qwords, prims, verts, draws…). Identical counters are
consistent with identical payloads, but also with payloads that change
in ways the counters cannot see — e.g. the same 76 strip prims with
different vertex words, a different string of the same length, or a
blinking cursor built from the same prim count. No existing artefact
hashes, dumps, or diffs a single payload word across two frames.

Two circumstantial supports make byte-identity of the *boot-text*
stream very likely (but still unproven at the word level):

1. The content is one static line of text rebuilt by the same code
   path every frame; there is no per-frame input (no clock, no
   animation state) that could vary the payload.
2. The md5-identical gate text crops show the *decoded output* is
   bit-stable; a payload change that produced identical pixels and
   identical counters in all 1,572 samples would have to be a
   semantically null change (e.g. padding words).

**What is proven:** the boot-text stream's shape is invariant for
94,169 consecutive frames on hardware (1,571/1,572 sampled stamps),
at ≈59.3 fps, with zero bad tags and zero drops.
**What is not proven:** that any payload word is identical frame to
frame — for *any* stream. And the stream that is proven is the one
stream the cache would never touch: `mscal=0 unpack=0` means it is
100 % DIRECT GIF (EE-built HUD/text path), 0 % VU1 batch traffic.

The B83 verdict §3's sentence "the display list the game submits is
byte-identical" is, strictly, one level stronger than its evidence;
this lane's correction for the record: **counter-identical, output-
pixel-identical, payload-identity inferred but never measured.**

---

## 2. Structural stability: what should hash-stable, by construction

Read from the B83 feed path (`spike2-b83/source/gs_ps2.c` / `.h`):

- `bridge_send_gfx_dma_chain` → `gs_frame_submit` walks the DMA source
  chain (tag ids refe/cnt/next/ref/refs/call/ret/end, `gs_ps2.c:515-528`),
  feeding each tag's payload qwords word-by-word through `vif_word`
  (`feed_qwords`, `gs_ps2.c:465`). VIF DIRECT/DIRECTHL data goes to the
  GIF interpreter; **UNPACK and MPG payloads are currently skipped by
  word count and MSCALs merely counted** (`vif_word`, `cmd>=0x60` /
  `0x14/0x15/0x17`) — the VU1 batch traffic the translator will live on
  does not yet exist in this harness at all.
- Output frames are double-buffered in the harness itself
  (`static gs_frame frames[2]`, selected by `frame_count & 1`), and —
  per dossier §2.7 — **OpenGOAL double-buffers its frame packet data
  the same way on the game side.** Consequence: identical content
  alternates between two packet buffers frame to frame.

### 2.1 Stable by construction (expect hash hits)

| Segment | Why it should be byte-stable |
|---|---|
| Draw-environment / register setup packets (FRAME, ZBUF, XYOFFSET, SCISSOR, TEX0 blocks) | Constants per mode/level; rebuilt identically each frame |
| Texture IMAGE uploads for resident level pages | Same source data until a page streams in/out; already generation-tracked in the GS model (`gs_vram_gen`) |
| tfrag/tie level-geometry UNPACK payloads (vertex data) | Source geometry is resident level art, unmodified by gameplay; with a fixed camera and fixed visibility set, the same chains are rebuilt from the same data every frame |
| Sky / background chains | Same, modulo time-of-day uniforms (see volatile) |
| Static HUD elements, menus, boot text | EE-built GIF packets from constant data — the B83 stream is the degenerate proof of the class |

### 2.2 Volatile by construction (expect hash misses — correctly)

| Segment | Why it cannot be byte-stable |
|---|---|
| VU data-memory uniform regions: camera/view matrices, time-of-day, lighting | Recomputed every frame the camera or clock moves — i.e. almost every frame in play |
| Merc/skinned batches (bone matrices) | Animation state changes per frame |
| Sprite/particle batches (sparticle) | Positions/lifetimes simulated per frame |
| Dynamic actors' geometry batches | Model + animation state per frame |
| Animated textures / CLUT cycling, water | Payload written per frame by design |
| Changing HUD (counters, health, text strings) | Content itself changes |

### 2.3 Two structural traps the hash design must respect

1. **DMA tag words are not payload.** Tag address fields (`next`,
   `call`, `ref` targets) point into the double-buffered packet area
   and **alternate with buffer parity** even when every payload word
   is identical. A naive whole-chain hash would report 0 % stability
   for a perfectly stable stream. Hash per-batch *payload* only
   (post-tag qwords), never tag words, never addresses.
2. **Parity.** Because of the same double buffering, comparison must
   test frame *N* against both *N−1* and *N−2*; a batch that only
   matches at period 2 is stable, not volatile. (zero3ds's parity
   warning, dossier §2.7, is the same fact from the pacing side.)
3. **Uniform/geometry mixing.** If a renderer packs its per-frame
   matrix into the same UNPACK run as static vertex data, batch-level
   hashing classifies the whole batch volatile and the cache wins
   nothing on the biggest payloads. Granularity must therefore be
   **per UNPACK run, split at VU-address boundaries**, so the uniform
   region (low VU addresses / matrix block) and the vertex region
   hash separately — mirroring zero3ds's verts + uniform-block split
   (dossier §2.1).

---

## 3. What cannot be measured yet — stated plainly

There is **no level stream in existence** in this project: no level
has ever been loaded by the B79–B83 harness (the frontier is the boot
text; title screen and level loading are still ahead, per the B83
verdict §5). Every number in §1 is about a 19,920-byte/frame DIRECT
stream with no VU1 content. The tfrag/tie stability question — the
only one that decides the cache — **cannot be answered from existing
data, by any amount of further log-reading.** It becomes measurable
the first time a level's chain reaches `gs_frame_submit`, and the
instrumentation below should be in the tree *before* that build, so
the first level run is also the measurement run.

---

## 4. The level-content measurement (design, ready to implement)

### 4.1 Hook points (all in `gs_ps2.c`, harness-side, no game changes)

1. **Per-DMA-segment:** in `feed_qwords(ee, ee_size, a, qwc)` — the
   one choke point every payload passes through. Record
   `(frame, tag_index, qwc, hash(payload qwords))`. Tag words are
   excluded by construction (they never pass through `feed_qwords`
   as payload — the two VIF command words in the tag's upper half do;
   flag/exclude the first segment's leading words or hash them as a
   separate "tag-vif" class).
2. **Per-VIF-batch:** in `vif_word`, at command boundaries — when an
   UNPACK run completes (its `skip_words` drains) and at MSCAL —
   close a batch record: `(frame, vif_cmd, vu_dest_addr, num,
   payload_hash, qwc)`. This is the granularity the cache would use,
   so it is the granularity the measurement must report.
3. **Frame roll-up:** at the end of `gs_frame_submit`, emit one log
   line per frame (SD log only, per the quiet-screens rule):
   `BATCHSTAT frame=N batches=B bytes=Y hit1=% hit2=% by-class…`
   plus a per-batch detail dump for the first ~600 frames of the
   first level run only.

Cost when disabled: one branch per batch. When enabled: one pass over
payload words the feed already touches — no extra memory traffic of
consequence on the host; on device it is a measurement build, not a
shipping configuration.

### 4.2 Hash choice

**FNV-1a 64 over payload words** (word-at-a-time variant), matching
zero3ds's 64-bit payload hash (dossier §2.4) and our own draw-stream
FNV precedent in the dossier §2.12 discussion. Rationale: streaming,
branch-light, no tables, identical result host/device/qemu (integer
only — immune to the VFP issues of dossier §2.9). Collision risk at
64-bit over ~10³–10⁴ batches/level is negligible for a *measurement*;
for the eventual cache, store `(hash, qwc, vu_dest)` and verify on
hit during the measurement phase (memcmp on hit for the first N
frames) to convict collisions empirically rather than argue them.
xxHash64 is an acceptable substitute; CRC is not (linear, and the
point is content identity, not error detection).

### 4.3 Comparison method

- Keep a ring of the last 2 frames' batch records, keyed by
  `(batch ordinal in chain, vu_dest_addr)` — ordinal keying is safe
  because chain construction order is deterministic per renderer.
- `hit1`: hash(frame N) == hash(frame N−1) at same key.
  `hit2`: hash(frame N) == hash(frame N−2) (parity twin).
  A batch counts **stable** if hit1 ∨ hit2.
- **Volatile classification:** a key unstable for 8 consecutive
  frames is volatile; re-probe it every 32 frames (zero3ds's
  re-probe pattern) so a batch that settles (camera stops, cutscene
  ends) re-enters the stable set.
- Report **byte-weighted** hit rates (Σ qwc of stable batches /
  Σ qwc total), not batch-count rates — the cache saves decode time
  proportional to bytes skipped, and a thousand tiny volatile sprite
  batches must not mask 95 % of bytes sitting in stable tfrag chains.
  Report per-class (tfrag / tie / shrub / merc / sky / sprite / GIF-
  DIRECT / texture-upload) byte-weighted rates separately.
- **Scenes to capture** (first level that loads; village1 is the
  natural candidate): (a) 600 frames camera-still — the ceiling case;
  (b) 600 frames scripted camera pan/rotation — the realistic case,
  where geometry payloads should stay stable while uniform regions
  flip; (c) 600 frames free play with actors — the floor case.

### 4.4 Hostgate vs device

- **First run: hostgate/qemu.** The stream is produced by game code
  whose census is already proven byte-identical host↔device
  (hostgate discipline), the measurement is pure integer hashing of
  EE-memory bytes, and the host can keep full per-batch detail the
  device log shouldn't carry. Hostgate needs one extension first: it
  currently never reaches a level (its GS79 check covers the same
  boot-text stream) — the measurement lands with whichever lane
  first loads a level, and runs there.
- **Confirmation run: one device run** of scene (b), roll-up lines
  only, to confirm host numbers on silicon (expected: identical —
  the B83 gate↔hardware counter agreement in §1.2 is the precedent).
  Azahar CIA-boot gate is an acceptable substitute for the
  confirmation; Nate's hardware is the verdict if they disagree.

### 4.5 Decision thresholds

Decode cost is roughly proportional to payload bytes parsed, so
byte-weighted stable rate ≈ fraction of per-frame decode work the
cache can skip (minus hash cost, ~1 pass already paid by the feed).

| Byte-weighted stable rate (scene b, pan) | Decision |
|---|---|
| **≥ 70 %** in tfrag+tie+shrub combined | Cache is the translator's biggest single lever (dossier §2.4's expectation). Design it in as a first-class path. |
| **40–70 %** | Cache worth it, but only with sub-batch (VU-address-split) keying so uniform regions don't poison geometry batches; expect the split to be what pushes the effective rate up — re-measure with split keying before final call. |
| **< 40 %**, or tfrag/tie individually < 30 % | Defer the cache. The stream is being rebuilt with genuinely new payload per frame (e.g. CPU-transformed before upload); spend the effort on decode speed instead. |
| Any rate, if volatile misclassification is observed (a "stable" batch whose verified memcmp differs) | Stop: keying is wrong (ordinal drift across visibility changes); fix keying to `(vu_dest, renderer/MSCAL target, qwc)` before trusting any number. |

Prior expectation, stated so the measurement can falsify it: scene
(a) ≥ 95 % byte-stable overall; scene (b) ≥ 80 % with uniform-split
keying, ~50–60 % without it; scene (c) 60–80 %. If (b) lands far
below that, the interesting conclusion is that OpenGOAL rebuilds
geometry payloads with per-frame data mixed in — which would change
the translator design well beyond the cache question.

---

## 5. Verdict for the translator design

**DESIGN THE HOOKS IN FROM THE START; DEFER THE CACHE ITSELF until
the §4 measurement runs on the first level stream.**

Reasoning, tied to the numbers:

1. **The only measured stream is 100 % counter-stable for 94,169
   frames — and 0 % relevant.** It contains no VU1 batches
   (`mscal=0 unpack=0` in all 1,572 hardware stamps). Designing the
   cache *in* on this evidence would be designing on a proof about a
   different stream. Designing it *out* would be equally unfounded:
   §2 shows the level-geometry payloads are stable by construction,
   and zero3ds measured the same bet paying off on a comparable game.
2. **The hooks are nearly free now and expensive later.** The cache
   needs exactly three things from the translator's first commit:
   (a) batch boundaries preserved through the parser (per-UNPACK-run
   records with VU dest + payload span — the sink split of dossier
   §2.2 gives this naturally); (b) a payload-hash field computed at
   the feed choke point (`feed_qwords` equivalent); (c) decoded-batch
   output that is a pure function of payload bytes + declared uniform
   state, so a cached decode is substitutable. Retrofitting (c)
   after decoders grow side-effects is the expensive version.
3. **Keying, when the cache lands:** `(payload FNV-1a-64, qwc,
   vu_dest_addr, MSCAL target/renderer class)` over payload words
   only — never DMA tag words, never EE addresses (parity trap,
   §2.3). Uniform regions keyed separately from vertex regions at
   VU-address boundaries. **Volatile detection:** 8-consecutive-miss
   → volatile, re-probe every 32 frames, exactly zero3ds's safety
   valve; plus memcmp-verify-on-hit during the first level's
   measurement phase, removed only after a clean run.
4. **What would change this verdict:** the §4 measurement itself.
   ≥ 70 % byte-weighted stability on the pan scene promotes the cache
   to a first-class translator component; < 40 % kills it and this
   lane's §4.5 table is the pre-agreed trigger, so the decision
   doesn't need re-arguing when the numbers land.

**One-line summary for the coordinator:** B83 proves a 19,920-byte
DIRECT text stream counter-identical (1,571/1,572 stamps) across
94,169 hardware frames — byte-stability of any payload, and of any
VU1/level stream, remains unmeasured and unmeasurable until a level
loads; build the translator with batch-boundary + hash hooks in,
gate the cache on the §4 measurement with the §4.5 thresholds.

---

*Evidence index: `~/workspace/user/files/jakp0-s2-log-f2fe3fc9.txt`
(hardware log, counts recomputed this session);
`~/workspace/jak-3ds-port/builds/b83-azahar-gate/evidence-20261210-022451/`
(gate log + md5-identical text crops);
`~/workspace/jak-proper-work/phase1/spike2-b83/gensrc/hostgate*.out`,
`hostgate_r3*.out` (no stream stamps);
`~/workspace/jak-proper-work/phase1/spike2-b83/source/gs_ps2.c/.h`
(feed path, GS_DUMP stub at gs_ps2.c:796);
`~/workspace/jak-3ds-port/phase1/hardware-verdict-build83.md` §3/§5;
`~/workspace/jak-3ds-port/research/zero3ds-comparison.md` §2.1/§2.4/§2.7.*
