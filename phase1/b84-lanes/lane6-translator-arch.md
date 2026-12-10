# JAK — BUILD 84, LANE 6: GRAPHICS TRANSLATOR ARCHITECTURE

**Status:** design lane, read-only against the B83 tree. This is the
architecture the hardware translator (GIF/VIF stream → citro3d/PICA) is
built against. It is not an implementation, it changes no shipped code,
and it copies no zero3ds code — it spends the applicable sections of
`~/workspace/jak-3ds-port/research/zero3ds-comparison.md` (§2.1, §2.2,
§2.5, §2.6, §2.7, §2.8, §2.12) as *design decisions in our terms*,
grounded in the harness as it exists at B83.

**Sources read for this lane**

- `phase1/spike2-b83/source/gs_ps2.c` / `gs_ps2.h` — the software
  interpreter: DMA-chain walk, VIF1 state machine, GIF state machine,
  GS register model, 4 MiB GS VRAM model, texture decode.
- `phase1/spike2-b83/source/gs_raster.c` / `gs_raster.h` — the software
  rasterizer that consumes `gs_frame` today (the LIVE display path's
  renderer).
- `phase1/spike2-b83/source/main.c` — thread layout, citro3d frame
  lifecycle, cmdbuf guard, log-writer/window-loader placement, the
  LIVE loop.
- `phase1/spike2-b83/source/witness_jak.c` / `.h` — the Witness client
  (waypoints, sampler thread, stamp discipline).
- `phase1/spike2-b83/source/bottomui.c` / `.h` — the clean bottom-screen
  UI (no on-screen verbose; status/load only).
- `phase1/spike2-b83/source/texcache.h` — the harness's existing
  streaming texture cache for the pre-converted J3DT scene path.

---

## 0. Where we are today (the anatomy this architecture must fit)

Everything below is a fact of the B83 tree, not a proposal.

1. **One fused consumer.** `bridge_send_gfx_dma_chain()` (gs_ps2.c)
   is called from GOAL code on the game thread. It calls
   `gs_frame_submit(gk_ee_base, GK_EE_SIZE, chain, f)`, which walks
   the DMA chain (`feed_qwords` → `vif_word` → `gif_qword` →
   `gif_packed` / `gs_write` → `vertex_kick` → `emit_tri` /
   `emit_sprite` / `emit_vert`), filling one of two static
   `gs_frame` buffers (`frames[2]`, selected by `frame_count & 1`).
   Parse, GS-state modelling, primitive assembly and the output
   format are one fused pass with exactly one consumer shape:
   screen-space triangle lists grouped by `draw_key_check()`.
2. **VU1 work is counted and skipped.** `vif_word` counts MSCAL
   (`vif_mscal`), UNPACK (`vif_unpack`) and MPG (`vif_mpg`) and skips
   their payloads by word count. That is precisely the hole the
   translator fills: everything the EE builds straight into GIF
   packets (text, menus, HUD, sprites, fades) already flows; the 3D
   renderers (tfrag, tie, shrub, merc, sky, sprites) arrive as VU1
   batches and currently produce nothing.
3. **The display path is software, and separate.** `gameLiveLoop()`
   (main.c) calls the kernel dispatcher, takes `gs_last_frame()`,
   rasterises it with `gs_raster_frame()` into a 400×240 RGB buffer
   (PS2 512×224 field scaled into a 320×240 window at x=40), and
   blits it to the top framebuffer with `topBlitRgb()` +
   `gfxFlushBuffers()` / `gfxScreenSwapBuffers()` / `gspWaitForVBlank()`.
   It does **not** use citro3d. The citro3d path in main.c
   (`bootGfxInit`, `sceneRender`, `flightLoop`) renders the harness's
   own pre-converted J3DL scene, not the game's stream. The
   translator therefore does not replace a citro3d consumer — it
   creates the first citro3d consumer of the game's own frames, and
   the LIVE loop is where it lands.
4. **Threads today.** Main/game thread on core 0 (selector, flight,
   LIVE loop, GOAL processes via the dispatcher). A log-writer thread
   on the affinity probe's grantable core (`aff_loader_core`, core 2
   on hardware; B28) draining a 64 KiB ring — the render path never
   touches the SD card for logging. A window/loader thread on the
   same probed core (B26ff). The Witness sampler on the first core
   its own probe grants, tried in the order 2 → 1 → 0 (witness_jak.c,
   B69/B70). The affinity probe in main.c tries cores 1 and 2 only,
   by raw `svcCreateThread`, and logs each Result. **Core 3 has never
   been probed in this tree.** That gap matters in §4.
5. **citro3d discipline already proven in-tree.** 4 MiB GPU command
   buffer (`CMDBUF_BYTES 0x400000`, 1,048,576 words), `cmdbufGuard()`
   calling `C3D_FrameSplit(0)` at 75% fill with per-frame word
   high-waters in the STAT line; frames are
   `C3D_FrameBegin(C3D_FRAME_SYNCDRAW)` → clear → `C3D_FrameDrawOn` →
   draws → `C3D_FrameEnd(0)`, one presented frame per loop iteration,
   distinct frames only counted. Witness waypoints already bracket
   exactly these points (BEGINFRAME 6, SUBMIT 7, UPLOAD 8, REWIND 9,
   FENCE_IN/OUT 10/11, ENDFRAME 12).
6. **Texture reality is split in two.** (a) The game's textures live
   in the GS VRAM model: `gs_vram()` (4 MiB, swizzled layout via
   texview_gs.h), written by GIF IMAGE transfers (`xfer_word`) and by
   `gs_texture_page_upload()`; `gs_vram_gen` bumps on every upload;
   `gs_decode_tex0()` decodes by full TEX0 register through
   `clut_lookup()` (CSM1 honoured). The software rasterizer caches
   decoded textures in a 24-entry LRU invalidated wholesale on any
   `gs_vram_gen` change — correct, and far too coarse for hardware
   rendering. (b) The harness scene path has its own mature cache
   (texcache.h: per-level J3DT bundles, LRU under a byte budget,
   demand install, non-blocking resident-only bind). The translator
   needs a cache of shape (b) keyed and validated the way (a)'s data
   demands (see §2.4).
7. **Standing directives that bind this design.** Full New 3DS
   hardware — all cores, native 400×240 per eye, no scaled-down
   internal resolution; CIA with a controlled exheader, so core
   access is ours by construction (no launcher/exheader patching);
   no on-screen verbose — full logs to SD file and the Witness,
   bottom screen is the clean shared UI (`bottomui`, status line +
   load bar only); the Azahar gate boots the CIA, and Nate's hardware
   verdict outranks every log.

**The one deliberate deviation from zero3ds, stated up front:** his
VU1 HLE has no fallback — an unknown program/entry is logged once and
the batch is skipped, i.e. silent geometry loss. That policy is safe
only under full-game enumeration of a four-program set. Jak's VU1
program set is larger (per renderer class) and our coverage is
thinner. **Our software interpreter is kept, permanently, as
fallback and oracle** (§1.5). An unrecognised batch in our design is
never silently dropped: it is counted, logged once per
(program, entry) pair, and routed to the software path or flagged as
a named hole in the frame census — the miss is visible in the log
and in the hash gate, not just absent from the picture.

---

## 1. The sink split — one parser, typed events, many consumers

*(Spends dossier §2.2. Verdict there: "worth adopting when the
translator is built; expensive to retrofit after." This section is
the retrofit-avoidance: the seam is specified now, against the
functions that exist.)*

### 1.1 Principle

`gs_ps2.c` today is a parser with its only consumer compiled in.
The translator makes it a parser with **several** consumers, and the
split must happen *before* the hardware renderer is written, because
every consumer added afterwards otherwise re-opens the parser.

The rule: **the parser owns the stream and the GS state model; it
knows nothing about any consumer's output format. Consumers own
their output; they never mutate parser state, never call back into
the parser mid-event, and never see a raw qword unless they asked
for that event class.**

### 1.2 Where the split lands in gs_ps2.c's current structure

The parser keeps, unchanged in responsibility:

- The DMA-chain walk in `gs_frame_submit()` (tag decode, the
  call/ret stack, `feed_qwords`), including its bounds discipline.
- The VIF1 state machine (`vif_word`, `vif_state`): DIRECT/DIRECTHL
  qword reassembly, skip-word accounting for STMASK/STROW/STCOL/MPG/
  UNPACK.
- The GIF state machine (`gif_qword`, `gif_state`): PACKED / REGLIST
  / IMAGE dispatch.
- The GS register model (`gs_state`, `gs_write`, `prim_bits`): the
  register file, the queued-vertex state (`q3[3]`, `nq`, strip/fan
  parity), and the IMAGE transfer engine (`xfer_word`) writing the
  VRAM model.
- The VRAM model itself (`gs_vram`, `vram_mark`,
  `gs_vram_page_written`, `gs_vram_gen`) and the texture bookkeeping
  (`gs_note_texture`, `gs_texture_relocate`, the `tex_rec`/`reloc_rec`
  tables, `gs_texture_page_upload`, `gs_decode_tex0`). VRAM is
  parser-side state: it is what transfers *wrote*, independent of
  how anyone renders.

What moves out, or gains an event emission at its existing seam:

| Today (fused) | Seam | Becomes |
|---|---|---|
| `vertex_kick()` assembles prims inline and calls `emit_tri`/`emit_sprite` directly | the kick, after strip/fan assembly | emits `EV_PRIM` (assembled triangle/sprite, raw GS vertices + effective PRIM bits); assembly logic itself stays parser-side because strip parity and XYZF/XYZ (draw/no-draw) variants are stream semantics, not rendering |
| `emit_vert()` writes screen-space `gs_vert` into `gs_frame` | — | becomes the **software sink's** internal: the software consumer receives `EV_PRIM` and does exactly today's transform (XYOFFSET removal, FST vs ST/Q divide, colour source rule) into `verts_buf` |
| `draw_key_check()` opens/coalesces `gs_draw` groups | the key computation (tex0/alpha/abe/tme/zte/fst/clamp) | the key computation stays parser-side and rides on `EV_PRIM` as the **draw key**; *grouping* is each consumer's own affair (the software sink groups exactly as today; the hardware sink groups into its batch format; the hash sink does not group at all) |
| `gs_write()` switch | each register case | emits `EV_REG` (register id, 64-bit value) *after* applying the write to the model; consumers that need state snapshots read the model through a read-only accessor, never the event payload alone |
| `vif_word()` counts MSCAL/UNPACK/MPG and skips payloads | the three command cases | emits `EV_MSCAL` (entry address), `EV_UNPACK_BEGIN`/`EV_UNPACK_DATA`/`EV_UNPACK_END` (descriptor + payload words, zero-copy pointer into EE memory where the chain layout allows), `EV_MPG` (upload address + words). This is the seam lane 4's recognition consumes |
| `gif_qword()` IMAGE branch + `xfer_word()` | transfer start (`GS_TRXDIR` case in `gs_write`) and completion | `EV_IMAGE_BEGIN` (BITBLTBUF/TRXPOS/TRXREG snapshot) and `EV_IMAGE_END` (destination range dirtied); the VRAM write itself stays in the parser |
| `gs_frame_submit()` entry/exit | — | emits `EV_TICK_BEGIN` (tick index = `frame_count`) and `EV_TICK_END` (the census: dma/vif/gif counters that today live in `gs_frame`) |
| `bridge_pc_texture_upload_now` / `bridge_pc_texture_relocate` / `bridge_put_draw_env` | the bridge functions | emit `EV_TEX_UPLOAD`, `EV_TEX_RELOCATE`, `EV_DRAW_ENV` respectively, so consumers learn about out-of-chain texture movement and environment packets in stream order |
| (new) any consumer's request to consume pixels the GS produced | — | `EV_READBACK_REQ` — see §2.5; the parser never satisfies it inline |

`gs_frame` survives as **the software sink's output struct**, not as
the parser's output. `gs_last_frame()` / `gs_frames_submitted()`
keep working for the LIVE loop and the gate, backed by the software
sink. This is what makes the split an incremental change instead of
a rewrite: with only the software sink registered, behaviour is
B83's, bit for bit — and the hash gate (§5) is the instrument that
proves it.

### 1.3 Typed event catalogue

Events are a tagged struct (tag + tick index + payload union),
delivered synchronously in stream order on the parse thread (§4).
The catalogue is closed: adding an event class is a design change,
not a convenience.

- **Frame regime:** `EV_TICK_BEGIN`, `EV_TICK_END`.
- **Register/state:** `EV_REG` (any `gs_write`), `EV_DRAW_ENV`
  (a bare GIF environment packet via `gs_gif_run`).
- **Geometry, EE-built:** `EV_PRIM` (assembled, with draw key).
- **Geometry, VU1-built:** `EV_MSCAL`, `EV_UNPACK_*`, `EV_MPG`,
  and — emitted not by the parser but by lane 4's recogniser, which
  is itself a sink consumer — `EV_BATCH` (one recognised VU1 batch:
  renderer class, entry, untransformed vertex block, uniform block;
  §2.2). An *unrecognised* MSCAL produces `EV_BATCH_UNKNOWN`
  (program/entry identity + UNPACK extent) — the event that makes
  the no-silent-loss deviation enforceable.
- **Texture/memory:** `EV_IMAGE_BEGIN`, `EV_IMAGE_END`,
  `EV_TEX_UPLOAD`, `EV_TEX_RELOCATE`.
- **Framebuffer:** `EV_READBACK_REQ` (a consumer-visible request
  object; satisfaction is a frame-level act, §2.5).
- **Trace-only:** `EV_QWORD` (raw GIF qword) and `EV_DMA_TAG` —
  exist solely so the trace sink can reconstruct the stream; they
  are the most expensive classes and the want-mask exists largely
  to keep them off (§1.4).

### 1.4 The want-mask discipline

Each sink registers, **before the first submit it will observe**,
a bitmask of the event classes it wants. The parser computes the
union of all registered masks once per registration change and
abides by three rules:

1. **Decode only what the union asks for.** The expensive decodes
   are payload decodes: UNPACK payload expansion, IMAGE pixel
   scatter into VRAM is *not* optional (it is model state, always
   done), but UNPACK payload *presentation* to sinks, raw-qword
   capture, and per-vertex ST/Q expansion are. If no sink wants
   `EV_UNPACK_DATA`, the parser skips payload words exactly as
   `vif_word` does today — by count. If no sink wants `EV_PRIM`,
   `vertex_kick` still runs (strip parity is stream state) but
   assembly output is discarded at the kick, not buffered.
2. **Masks never change mid-tick.** Registration/deregistration
   takes effect at the next `EV_TICK_BEGIN`. A consumer that
   appears mid-frame sees a whole frame or none — this is what
   keeps the hash gate's "same input → same stream" claim (§5)
   well-defined, and what prevents a half-grouped draw list.
3. **The trace/hash sink is always first in the dispatch order**
   when registered. It observes the event stream before any
   rendering consumer can act on it, so the recorded stream is the
   stream as parsed, never as filtered by a renderer's early-out.
   (Dossier §2.2: his trace sink is always first, for the same
   reason.)

Dispatch is a direct call per event per wanting sink, in
registration order, trace first. No queue inside a tick: within a
tick the parse thread is the only producer and sinks consume
inline (the threading boundary is at the *tick record*, §4.3 —
sinks that run on other cores are fed records, not live events;
see §1.6).

### 1.5 The consumers

Four consumers are designed in from the start. No fifth ships
without a design note.

1. **Software rasterizer sink** (exists today as the fused code;
   becomes a sink). Wants: `EV_TICK_*`, `EV_REG`, `EV_PRIM`,
   `EV_IMAGE_*`, `EV_TEX_*`. Produces `gs_frame` and feeds
   `gs_raster_frame()`. **Roles, permanently:** (a) the fallback
   renderer — the LIVE path can select it per frame or per batch
   class; (b) the **oracle** — its output is the reference the
   hardware renderer's output is compared against in the gate
   (§5.4); (c) the renderer of last resort for `EV_BATCH_UNKNOWN`:
   an unrecognised VU1 batch cannot be software-rasterised either
   (its vertices never exist without the VU1 program), so the
   fallback for a miss is *named absence* — the frame census and
   the log carry `batch_unknown` counts per (program, entry), the
   bottom UI status line can surface a degraded state, and the
   hash changes. What the fallback *does* cover is everything
   EE-built and every recognised batch class whose hardware path
   is disabled or broken: those still draw, in software, at
   whatever rate software manages. Geometry is lost only where
   recognition itself has not yet reached, and there it is lost
   **loudly**.
2. **Hardware renderer sink** (the translator proper). Wants:
   `EV_TICK_*`, `EV_REG`, `EV_PRIM`, `EV_BATCH`,
   `EV_BATCH_UNKNOWN` (to count and to mark the hole), `EV_IMAGE_*`,
   `EV_TEX_*`, `EV_READBACK_REQ`. Produces the backend record
   stream of §4.3. It does **not** call citro3d (§4.2).
3. **Trace/hash recorder sink.** Wants: whatever the gate run
   configures — at minimum `EV_TICK_*`, `EV_PRIM`, `EV_BATCH`,
   `EV_REG`, texture events; `EV_QWORD` only in full-trace mode.
   Produces the per-frame drawlist hash (§5) and, in trace mode, a
   bounded on-SD packet trace in the log file's channel discipline
   (file/Witness only, never the screen). Always first (§1.4.3).
   In shipping builds it compiles to the hash-only form.
4. **Witness sink.** Wants: `EV_TICK_BEGIN`, `EV_TICK_END`,
   `EV_BATCH_UNKNOWN`, `EV_READBACK_REQ` — counters and brackets
   only. It stamps existing/new waypoints and mirrors the per-tick
   census into the Witness cell using the established discipline:
   plain volatile stores + sequence bump, **no locks, no
   formatting, no I/O on the stamped path** (witness_jak.h's
   contract). The sampler thread does the formatting and sending,
   as today. New waypoint ids are *appended* (existing ids never
   change meaning): proposed 27 = PARSE_BEGIN, 28 = PARSE_END,
   29 = BACKEND_BEGIN, 30 = BACKEND_END, 31 = READBACK,
   32 = GOVERNOR_STEP. The bottom screen is **not** a sink: it
   keeps reading the status the harness sets (`bottomUiSetStatus`),
   at its own redraw-on-change rate; the translator may set status
   strings ("LIVE", a named degraded state) but never streams
   events at it.

### 1.6 Two delivery shapes, one event vocabulary

Live events (§1.3) exist only inside a tick, on the parse thread.
What crosses a thread boundary is a **record**: the serialised,
self-contained residue of one tick's events for one consumer
(§4.3). The hardware sink therefore has two halves with a record
between them: a *front half* (a true sink, on the parse thread)
that converts events into backend records, and the *backend
proper* (on core 3) that replays records into citro3d. The
software, hash and Witness sinks are whole: they consume live
events on the parse thread and finish their work within the tick
(the hash sink's per-tick cost is budgeted in §5.3).

---

## 2. PICA command flow — from decoded batches to draws

*(Spends dossier §2.1 — recognition output shape — and §2.5 —
framebuffer policy. Lane 4 owns recognition itself; this section
owns everything downstream of its output.)*

### 2.1 The frame the backend draws

The translator's frame replaces the LIVE loop's software blit, on
the same real-user path: the game boots to its own menus, the
player navigates, the game's own stream draws. The backend target
is the existing `boot_target` shape — 400×240 RGBA8 +
DEPTH24_STENCIL8, `GFX_TOP`/`GFX_LEFT`, the in-tree
`DISPLAY_TRANSFER_FLAGS` — extended to **both eyes at native
400×240** when stereo is enabled: native resolution per eye is the
directive, and a mono-upscale shortcut is a defect, not a phase.
The PS2 field's 512×224 picture is placed by the projection/
viewport the GS state dictates (FRAME/SCISSOR/XYOFFSET as parsed),
not by the software path's fixed 320×240 window: that window is a
software-path presentation choice and does not bind the hardware
path, whose obligation is to present what the GS frame describes
at the panel's native size.

### 2.2 Input contract: what lane 4 hands down

Per recognised batch (`EV_BATCH`), lane 4 delivers:

- **Untransformed vertices** — decoded zero-copy from the VIF1
  UNPACK descriptors where the chain layout allows, otherwise from
  a parser-owned staging copy; in the vertex format the renderer
  class's contract defines (position, normal, ST/UV, colour,
  weights/indices for merc), *not* screen-space. Screen-space
  `gs_vert` is the software sink's format and is never the
  hardware path's input.
- **A uniform block that mirrors the VU data-memory layout** for
  that batch (the dossier §2.1 discipline: one contract shared by
  the decode side and the shader side — world/view/projection
  matrices, light groups, fog, time-of-day, class-specific
  scalars). The PICA vertex shader for the class is a
  transliteration of the VU1 microprogram's transform, lighting,
  fog and clipping math, consuming exactly this block.
- **The GS state snapshot the batch draws under** (draw key +
  TEX0/CLAMP/ALPHA/TEST/FRAME/SCISSOR values as of the MSCAL),
  captured by the hardware sink's front half from the register
  model. A batch never reaches the backend without its state;
  state is part of the record, not a side channel.

EE-built geometry (`EV_PRIM`) enters the same backend through a
**screen-space batch** form: vertices already in GS screen space
are mapped by a fixed orthographic uniform (the inverse of the
software sink's transform) and drawn with the identity-class
shader. Menus/HUD/text therefore ride the same submission,
texture and framebuffer machinery as 3D — one backend, two batch
forms — instead of a second, special HUD path.

### 2.3 citro3d frame lifecycle (backend thread, core 3)

One drawn frame, in order — deliberately the in-tree shape, so the
proven guards carry over:

1. `C3D_FrameBegin(C3D_FRAME_SYNCDRAW)` — bracketed by the
   existing Witness FENCE_IN/FENCE_OUT and BEGINFRAME stamps.
   SYNCDRAW is retained: presented frames are distinct frames,
   counted once, exactly as the harness's house style already
   requires.
2. `C3D_RenderTargetClear(target, C3D_CLEAR_ALL, clear, 0)` where
   `clear` is what the GS frame regime specifies (the game's own
   clear via its FRAME/scissor regime and clear draws — the
   translator does not invent a clear colour for the game's
   frames; the harness `CLEAR_COLOR` remains the boot/UI colour).
3. `C3D_FrameDrawOn(target)` (per eye when stereo).
4. Per batch, in stream order: bind program for the batch's class;
   upload the uniform block (`C3D_FVUnif*` at the locations the
   class shader declares); set `C3D_BufInfo` over the batch's
   vertex buffer (linear memory, §2.6); apply the GS-state →
   PICA-state mapping (§2.4); bind texture (§2.5); 
   `C3D_DrawArrays` / `C3D_DrawElements`.
5. **cmdbuf guard, unchanged:** after each chunk of submissions,
   the B25 guard — if `gpuCmdBufOffset` crosses 75% of the 4 MiB
   buffer, bank the segment and `C3D_FrameSplit(0)`. The
   translator inherits the gauge and the STAT high-waters; a
   translator frame that splits is reported, not hidden.
   Citro3d frames may also be split mid-recording deliberately
   so the GPU starts before the command list is complete
   (dossier §2.8) — that is the same mechanism, used on purpose
   at record boundaries (§4.3), not a second one.
6. `cmdbufFrameDone()` fold + REWIND stamp; `C3D_FrameEnd(0)`
   bracketed by SWAP_CALL/ENDFRAME/SWAP_RET stamps, as the flight
   loop already does.

State mapping is **total and logged-once**: every GS state bit the
draw key carries has a named PICA counterpart or a named,
recorded approximation. The recorded-compromise rule is the
lesson of dossier §3.3 (a blending case with no PICA equivalent,
approximated): an approximation we choose is written in the
translator's state table and logged once per build; a state
combination with *no* table entry is a build-time enumeration
failure, not a runtime surprise. Two PICA traps are entered in
the state table now, from the dossier, before they cost a week:
(a) GS has no z-clipping behaviour of the kind PICA assumes —
caster-style clip-z must be clamped in-shader; (b) a clip *w*
near zero (≈1e-12, mirrored/degenerate cameras) makes the PICA
draw nothing — the shader/batching layer must guard w away from
zero rather than submit the batch as-is.

### 2.4 GS-state → PICA-state mapping (summary contract)

- **Texture enable/format** ← TEX0 (TME from PRIM/PRMODE via
  `prim_bits()` semantics, already parser-side).
- **Blend** ← ALPHA_1, through the recorded approximation table.
- **Depth** ← TEST_1 (ZTE and the ZTST function), FRAME's ZMSK.
- **Alpha test** ← TEST_1's ATEST/ATST/AREF, mapped to
  `C3D_AlphaTest` as the harness scene path already does for its
  shrub draws (GEQUAL + ref).
- **Scissor** ← SCISSOR_1, intersected with FRAME bounds.
- **Texture wrap/filter** ← CLAMP_1 + TEX1/TEX0 fields.
- **Fog** ← FOG register + PRIM fog enable, realised in the class
  shader's uniform block (fog is shader math on this path, as it
  was VU1 math on the PS2).

### 2.5 Texture flow for the hardware path

The hardware sink does not decode textures per draw. It maintains
a **GS-texture cache** with the texcache.h shape (byte budget,
LRU, demand install, non-blocking resident-only bind) but keyed
and validated against the GS model:

- **Key** = the full texture state: TEX0 (TBP/TBW/PSM/size),
  CLUT base/format/CSA, TEXA — the dossier §2.3 key discipline.
  A partial key is how stale-texture bugs are born; there is no
  partial key.
- **Validation, cheap first:** the cache entry records the
  `gs_vram_gen` epoch and per-page generation evidence for the
  pages its texels and CLUT occupy. (B83's model has the global
  `gs_vram_gen` and per-page *written* flags; per-page generation
  counters are a foundation item, §7 — the global epoch alone
  forces wholesale invalidation, which is the software cache's
  known coarseness and is not acceptable at world scale.)
- **Conversion** happens on install, on the parse thread's
  schedule or at load time — never inside a bind: unswizzle from
  the VRAM model, CLUT-expand through the same CSM1 rules
  `clut_lookup()` implements (one swizzle-faithful model, all
  reads through it — the colour programme's standing lesson),
  then tile to PICA order. **Format rule:** two-level texel alpha
  → RGBA5551, else RGBA8; **mip levels are carried through the
  cache from day one** (the dossier's §3.2 gap is not copied —
  Jak's harness scene path already uploads mip chains and the
  PICA does them natively). ETC1 compression is a later,
  separately-gated optimisation, not a launch property.
- **Budget discipline:** hard byte budget; LRU may not evict an
  entry used in the current or previous drawn frame; over budget
  at bind time the draw is issued **untextured** (checker/
  vertex-colour stand-in, the harness's existing fallback idiom)
  and counted — never a stall, never an unbounded cache.
- **Load-time warming:** our loader controls level loads, so
  pages a level is known to stream can be converted into the
  cache at load (the one lever the dossier's design lacks);
  demand install remains the correctness path, warming is only
  a latency optimisation.

### 2.6 Vertex/index residency

Decoded batches are staged in linear memory in the frame's
vertex arena (double-set, one per parity — see §3: the arena
follows the same parity discipline as the packet buffers).
A content-hash batch cache (dossier §2.4 — decoded batches keyed
by a 64-bit hash of every payload word; static tfrag/tie payloads
recur byte-identically frame after frame) is **designed for but
not built in B84**: the seam is that `EV_BATCH` carries the
payload hash from the start (§7), so the cache can be inserted
between recognition and the backend without touching either.
Volatile-batch detection (re-probe on a period; a batch whose
payload changes across consecutive frames is never frozen) is
part of that future cache's contract, written here so it is not
forgotten there.

### 2.7 Framebuffer policy — the RULES

*(Spends dossier §2.5. These are rules, numbered, citable in code
review. "Readback" means any path by which pixels the GPU
produced are consumed as data or as a texture.)*

- **FB-1. Display-as-texture is detected by FRAME-base match.**
  When a draw's TEX0 base (TBP0) equals the base of the frame
  buffer currently being rendered (the FRAME_1 FBP in the
  register model), the texture is **the render target itself**,
  bound as a texture (`bk_target_texture` equivalent in our
  terms: the citro3d target's texture face). No copy, no
  transfer, no CPU pixels.
- **FB-2. The other field's base is served from the retained
  picture.** A TEX0 base equal to the *other* field/frame base
  is served from a retained copy of the last presented picture
  (one retained target, updated at present time). The game sees
  last frame's pixels — which is what the real GS would give
  it for that pattern — and the pipeline never waits.
- **FB-3. Snapshot/alias before pixels.** Any other
  render-to-texture pattern is answered with a GPU-side
  snapshot + alias entry (a small retained set of target
  snapshots, replayed as textured quads). Pixels leave the GPU
  only under FB-4.
- **FB-4. A readback is a frame-level event, never a
  per-primitive one.** A genuine readback (the game consumes
  the pixels as data) is satisfied by **at most one**
  DisplayTransfer per picture state per frame, issued
  out-of-frame (after `C3D_FrameEnd`, or before the next
  `C3D_FrameBegin`), with `C3D_SyncDisplayTransfer` +
  cache invalidate, into a persistent linear destination —
  the primitive our own colour research already established
  for Jak probes. It is requested via `EV_READBACK_REQ`,
  coalesced per frame by the backend (multiple requests for
  the same picture state share the one transfer), and it
  **ends the current backend record** (§4.3): nothing after a
  readback in stream order may be recorded until the transfer
  is scheduled, because stream order after a readback may
  depend on its data.
- **FB-5. Probes and occlusion-style queries are answered from
  the last finished frame.** Any game-side query of the form
  "was this visible / what depth is here" is answered from
  the previous presented frame's retained depth/colour data,
  with **no synchronisation** in the query path. One frame of
  staleness is the designed answer, not an error. (The
  dossier's number is the warning: 8,701 such probes in a
  10,000-tick script — a syncing fast path would not be a
  path, it would be a wall.)
- **FB-6. No synchronous GPU→CPU path exists in a draw.**
  There is no API in the backend by which submitting a batch
  can wait for the GPU. If a future effect seems to need one,
  it is redesigned against FB-1…FB-5 or it does not ship.
- **FB-7. Retained pictures are a budgeted resource.** The
  retained set (FB-2/FB-3) is capped (design cap: 4 snapshots
  at target size); eviction is LRU and counted; an alias miss
  degrades to FB-4's once-per-frame transfer, never to a
  per-draw transfer.

Jak 1 is lighter on framebuffer effects than the dossier's
game, but the rules are written for the general case now
because retrofitting them after an effect lands is how a
per-primitive sync gets shipped under deadline pressure.

---

## 3. The parity LAW and the pacing governor

*(Spends dossier §2.7, including the warning its author flagged
as the paragraph that could save a week of heisenbugs. This
section states it as law for our translator, then specifies the
governor as a designed component, not an afterthought.)*

### 3.1 The LAW

OpenGOAL double-buffers its frame packet data: the game builds
tick *t*'s DMA chain into packet buffer `B[t mod 2]`, alternating
every tick, and the buffer a tick reads back / builds upon is the
one of the same parity two ticks back.

> **PARITY LAW.** Let *D* be the set of ticks the translator
> actually draws. For every drawn tick *t* ∈ *D*, the backend
> must consume exactly the packet buffer of parity *t mod 2*,
> in the state the game left it at the end of tick *t* — and
> the game's own assumption, that the buffer of parity
> *t mod 2* was last *drawn-from* at tick *t − 2* (or never),
> must not be violated by the drawing schedule. Equivalently:
> **the parity relationship between consecutive drawn ticks is
> a correctness property of the schedule, not a tuning
> outcome.** A schedule is admissible only if, for consecutive
> drawn ticks *t₁ < t₂* in *D*, either *t₂ − t₁* is even (same
> parity, the game's assumption holds trivially), or the
> translator has applied an explicit parity compensation for
> the odd step (§3.2) — silently drawing an odd-step tick
> against the wrong-parity assumption is a correctness bug,
> however good it looks in a still frame.

Why this bites: at a sub-tick draw rate the render side lags the
game side, and the natural implementation — "draw the newest
complete tick" — hands the backend whichever parity happens to
be newest. The game, meanwhile, built that tick's chain on the
assumption that its same-parity predecessor was consumed. The
failure mode is not a crash; it is intermittently stale or
torn packet data — a heisenbug with a two-tick period, which is
exactly why it is a law here and not a comment there.

**Corollaries.**

- **C1.** Tick processing is never gated by drawing. Registers,
  uploads, visibility and packet building process on **every**
  tick, drawn or not (see §3.3). Only the *draw* is decimated.
- **C2.** The double `gs_frame` buffers (`frames[2]`, indexed by
  `frame_count & 1`) and the double vertex arenas (§2.6) follow
  the same parity as the game's packet buffers, and a record
  (§4.3) carries its tick index so the backend can *check*
  parity, not assume it. A parity mismatch at record replay is
  a counted, logged defect — the gate (§5) treats any occurrence
  as a failure.
- **C3.** The governor (§3.3) may only emit admissible
  schedules. Admissibility is a property the governor's unit
  tests prove over its schedule tables, on the host, before any
  device run.

### 3.2 Admissible schedules for the ladder rates

Logic ticks run at 60 Hz (§3.3). Draw rates and their tick
periods:

| Draw rate | Tick period | Parity behaviour | Admissibility |
|---|---|---|---|
| 60 fps | 1 | every tick drawn | trivially admissible |
| 30 fps | 2 | same parity every draw | admissible as-is — the natural first sub-tick rate |
| 20 fps | 3 | **alternates parity every draw** | **not admissible as a uniform period-3 schedule.** Admissible forms: (a) paired schedule — draw intervals alternate 2,4,2,4,… (mean period 3, every draw same parity relationship as a period-2 schedule anchored on the anchor parity); or (b) parity compensation — on an odd-step draw, the translator first re-presents (copies) the retained picture bookkeeping so the buffer the game expects to find drawn-from is the one that was. Form (a) is the design choice: it costs no copies and keeps one invariant — *drawn ticks are always congruent modulo 2 to the anchor tick*. The cost is judder asymmetry (2-then-4 spacing), which is the honest price of 20 fps under this game's buffering, and is why 20 is a rung and not the default |
| 15 fps | 4 | same parity | admissible as-is |
| 10 fps | 6 | same parity | admissible as-is |

The anchor parity is fixed at the first drawn tick after the
translator starts (or after any resync, §4.4) and is recorded in
the frame census. Changing the anchor is a resync event: it is
logged, it resets the governor's probe timers, and it never
happens silently mid-scene.

### 3.3 The governor — specification

The governor is a **pure, host-testable component** (no device
calls, no globals beyond its state struct), in the dossier's
shape: the same code is unit-tested on the host and replayed
over console tick logs, so a pacing decision taken on hardware
can be reproduced and interrogated off it.

**Doctrine (non-negotiable inputs to the design):**

- **Logic ticks are never skipped.** A slow game runs in slow
  motion; the governor has no authority over tick rate. Its
  only lever is which ticks draw.
- **Undrawn ticks still process.** On an undrawn tick the
  parser runs fully: registers, uploads, texture installs,
  visibility — all state advances. What is saved is batch
  decode-for-draw and all backend work. A deeper shed level
  ("build no 3D packets at all" — visibility and uploads still
  run, game-thread time is also saved) exists as the ladder's
  bottom behaviour at 10 fps under sustained load; it is a
  distinct, named mode, not a side effect of dropping draws,
  because it changes what the *game* thread spends.
- **Present pacing is vblank-anchored**, with bounded lateness
  repayment: a late present may reclaim at most a bounded
  fraction of the next interval; unbounded catch-up spirals
  are prohibited by construction.

**State and inputs.** Per-tick interval history (tick cost and
draw cost separately, from the Witness-grade tick clock,
`svcGetSystemTick()`); clipped means over a sliding window
(outliers clipped before averaging, so one hitch does not
stampede the ladder); current rung; time-in-rung; probe
timer.

**The ladder.** Rungs: **30 → 20 → 15 → 10 fps** (60 is the
un-governed state above the ladder; entering the ladder means
leaving 60). Step **down** when the clipped mean tick+draw
cost exceeds the current rung's budget for a sustained window
(design: the window is counted in ticks, not wall time, so the
governor behaves identically in slow motion). Step **up** only
by **probe-back**: after a doubling wait (each failed probe
doubles the next wait: 1×, 2×, 4×, … of the base interval),
draw one interval at the higher rung and measure; the probe
is adopted only if it holds its budget for the full probe
window, otherwise the governor returns to the lower rung and
the wait doubles. **Gain test for 20:** the 20 fps rung must
demonstrate ≥7% real frame-time gain over 30 in the probe
statistics to be adopted at all — a rung that does not pay is
skipped in both directions (a schedule with 2,4 judder that
buys nothing is pure cost). **Event-scene clause:** when the
(future) audio stream lags beyond its threshold, event scenes
drop directly to 10 fps — sound staying real-time outranks
draw rate, per the audio seat's contract (§4.2). **Hysteresis
everywhere:** no two rung changes within the minimum dwell
(design: 30 ticks), in either direction, probes included.

**Outputs and observability.** Every rung change emits a
governor record (tick, from, to, reason code, clipped means)
to the log and a `GOVERNOR_STEP` Witness stamp (waypoint 32,
§1.5). The frame census carries the current rung and the drawn/
undrawn tick counts, so a hardware log alone can reconstruct
every pacing decision of a run — Nate's log remains the verdict
surface for pacing exactly as for everything else.

**What the governor is not.** It is not the degradation ladder
of §6: the governor sheds *whole draws* globally; §6 sheds
*detail within a draw*, per effect. They compose (a heavy scene
can be at rung 15 with two effects degraded) and they are
specified separately so each can be tested separately.

---

## 4. Threading — the three-stage pipeline, mapped onto our harness

*(Spends dossier §2.8. The stage boundaries are his proven shape;
the mapping onto cores accounts for the threads our harness
already has, which his design did not have to share cores with.)*

### 4.1 The target layout

| Core | Occupant (target) | Notes |
|---|---|---|
| 0 | **Game thread** — GOAL processes, the kernel dispatcher, harness main loop, input, selector/bottom-UI ownership | as today; the game thread *produces* ticks and hands each completed tick's chain reference to the parse stage; it never parses for draw and never calls citro3d for the game's frames |
| 1 | **Audio (future seat)** — IOP/SPU2 step + ndsp output when the audio milestone lands | reserved now, unoccupied until audio; the reservation is why nothing else below is assigned to core 1 permanently. (Dossier §2.8: audio after `APT_SetAppCpuTimeLimit(30)`, paced by ndsp demand so sound stays real-time at any game rate.) Until audio lands, core 1 is the overflow seat for the Witness sampler's existing probe order (2 → 1 → 0) |
| 2 | **Parse / GS-model stage** — DMA walk, VIF/GIF parse, GS register + VRAM model, all sinks' live-event halves, lane-4 recognition, hardware sink front half (record building), texture conversion/install | the stage that owns `gs_ps2.c`'s state. Single-writer by construction: only this thread mutates the GS model |
| 3 | **citro3d backend** — record replay into citro3d only | **no other thread calls any `C3D_*` function for the game's frames.** The harness scene path's existing citro3d use (flight/boot UI) is a separate mode from the LIVE translator path; while the translator owns the display, it owns citro3d |

Supporting threads, with their existing placements honestly
accounted: the **log writer** (today on core 2) and the **window
loader** (today on core 2) and the **Witness sampler** (today
probed 2 → 1 → 0) all contend for the parse core in the target
layout. The design's answer, in order of preference:

1. **Log writer stays on core 2 but is budgeted, not moved.**
   Its work is bounded memcpy-drain + SD writes on a 2 ms poll,
   and its B28 design already guarantees the frame path never
   waits on it. It yields to parse: parse records and log lines
   share the core, and the parse stage's per-tick budget (§4.3)
   is stated *net* of the writer's measured drain cost. If
   measurement convicts the writer of stealing parse budget,
   the writer — not the parser — moves (to core 1, until audio
   claims it, with the move itself logged).
2. **Window loader is a load-time thread.** Level streaming
   happens at loads and in the window's pre-frame service slot;
   in the LIVE translator path the loader's in-frame work is
   already capped (the 512 KiB/frame install discipline of the
   streaming design). It remains on core 2, below parse in
   priority, and its service slot is charged to the parse
   stage's budget.
3. **Witness sampler keeps its probe order** and its discipline
   (it only reads cells and formats lines). It is the cheapest
   thread in the process and the last to be moved.

**Core-access note.** We ship a CIA with a controlled exheader,
so cores 2 and 3 are ours by construction — no patched-exheader
dependency, no launcher lottery (dossier §3.5 lists his
launcher-dependent core access as a weakness; we do not import
it). But "by construction" must be *proven per build* the way
B26 proved the affinity mask: the boot log's affinity probe is
extended to core 3 (§7), and a build whose probe does not show
core 3 grantable does not get to claim the three-stage layout.

**Per-thread rules inherited from hard lessons in-tree:**

- Any thread that does stdio/formatting is created with
  libctru `threadCreate`, never raw `svcCreateThread` (B70: a
  raw thread has no per-thread reent and faulted on its first
  `snprintf`/`fopen`). Raw creates remain only as *probes*,
  whose Results are the product.
- Every thread that runs game or translator maths sets the
  boot-time FP environment (RunFast + round-toward-zero) for
  itself — FPSCR is per-thread (dossier §2.9, adopted as a
  checklist item for the translator's threads specifically).
- No thread allocates from the GOAL heaps (the Witness's
  standing rule, generalised): translator arenas are C-host
  allocations taken at translator start, sized in §4.3.

### 4.2 Stage boundaries

```
core 0            core 2                      core 3
game thread  ──▶  parse / GS-model stage  ──▶  citro3d backend
 (ticks)     tick   (events → sinks →           (records →
              ref    backend records)            C3D calls)
                          ▲
              software sink, hash sink, Witness sink
              consume live events on this thread (§1.6)
```

The game → parse boundary is a **tick reference**, not a copy:
the game thread, on completing a tick (the
`bridge_send_gfx_dma_chain` call site), enqueues (chain address,
tick index) into a small bounded queue and returns. The parse
stage performs `gs_frame_submit`'s walk on core 2. This changes
one B83 fact deliberately: today the walk runs on the game
thread inside the bridge. The bridge therefore becomes a
handoff, and its in-bridge census logging moves to the parse
stage's `EV_TICK_END`. The host gate (§5) is what proves the
move changed no output.

### 4.3 Ring / record discipline

- **Records are bounded and tick-scoped.** One record = at most
  one tick's backend work. A record is a linearised buffer:
  header (tick index, parity bit, rung, batch count, texture-
  install count) followed by batch descriptors referencing the
  parity arena's vertex data (§2.6) and uniform blocks by
  offset — no pointers that a later tick can invalidate.
- **Two rings, both bounded, both counted.** Game→parse tick
  queue (design depth 4) and parse→backend record ring (design
  depth 4 records). Depth is small on purpose: a deep queue is
  latency disguised as throughput, and at 60 Hz a depth-4 ring
  already spans 66 ms. Ring occupancy high-waters are census
  counters, logged like the cmdbuf high-waters.
- **Backpressure sheds draws, never ticks.** If the record ring
  is full when a tick ends, that tick is **not drawn** (the
  governor is informed — a full ring is a step-down signal of
  the strongest kind) and the tick's record is recycled without
  replay. The game thread never blocks on either ring; the
  parse stage never blocks on the backend ring. The only
  blocking waits in the pipeline are the backend's own
  SYNCDRAW present and FB-4's once-per-frame transfer sync.
- **Readbacks are record boundaries.** A record ends at an
  `EV_READBACK_REQ` (FB-4); the following work starts a new
  record. This is what makes FB-4's "at most one transfer per
  picture state per frame" implementable as a local property
  of the backend's replay loop.
- **Frame-buffer sets are token-flow-controlled.** The backend
  owns a fixed set of target/retained-picture slots (§2.7);
  a record that needs a slot the backend has not released is
  not replayed until the token returns — the parse stage is
  never told, it simply sees ring backpressure, which the
  governor already understands.
- **Texture installs are records too.** A texture install
  (conversion + upload) requested by the parse stage is a
  record in the same ring, ordered before the first batch
  record that binds it. The backend's bind path remains
  resident-only (§2.5): if an install record was shed, the
  batch draws untextured and counts it — ordering is a
  performance property, never a correctness one.

### 4.4 Resync

Any of — ring overflow beyond shed capacity, a parity check
failure (C2), an anchor change (§3.2), a level load — forces a
**resync**: rings are drained, the backend finishes or abandons
the in-flight frame at the next `C3D_FrameEnd`, the anchor is
re-established at the next drawn tick, and the event is logged
with its cause. Resync is a designed, counted event, not an
exception path; a run with resyncs is a run with a named pacing
defect, visible in the census.

---

## 5. The drawlist-hash gate

*(Spends dossier §2.12. Our hostgate already proves the GOAL
side byte-identical; nothing yet proves the graphics side
deterministic. This gate is built alongside the translator,
not after it.)*

### 5.1 What is hashed

Per drawn frame, an FNV-1a hash (the hash family already used
in-tree: texcache's host checksum, TEXPROBE's readback FNV) over
a **canonical serialisation** of the frame's draw stream, fed
by the trace/hash sink (§1.5.3) from live events — i.e. over
what the parser emitted, before any renderer consumes it:

- tick index and parity;
- per `EV_PRIM`: the draw key (tex0/alpha/abe/tme/zte/fst/
  clamp), vertex count, and the vertices' bytes as emitted
  (post-transform software-sink form is *not* used — the hash
  covers the raw assembled prim, so it is renderer-independent);
- per `EV_BATCH`: renderer class, program/entry identity,
  payload hash (§2.6), uniform-block bytes, vertex bytes,
  GS-state snapshot;
- per texture event: the full cache key (§2.5) and the
  **contents hash** of the decoded texture (hash of the
  RGBA output of the conversion, cached per (key, generation)
  so an unchanged texture is hashed once per generation, not
  once per frame);
- per `EV_REG`: register id + value, in stream order (state
  leakage and ordering bugs are the target class; a hash over
  draws alone would miss them);
- `EV_BATCH_UNKNOWN` occurrences, with identity — a frame that
  loses geometry hashes differently from the frame that didn't,
  which is the point.

Excluded, by design: wall-clock anything, pointers, ring
occupancy, governor decisions (the governor is replay-tested
separately, §3.3), and presented-pixel data (pixels are the
Azahar/hardware gates' jurisdiction).

### 5.2 Hostgate integration

The gate runs in the existing host harness shape (the qemu/
hostgate world that already runs `gs_ps2.c` with `GS_NO_GKLITE`
and checks the game's text pixels): a scripted, fixed DMA-chain
input (recorded chains from real frames, stored as test data —
never disc data) is submitted through the parser with a fixed
sink set, in three configurations:

1. **Single-threaded** (all sinks inline, B83-equivalent) —
   produces the golden hash sequence.
2. **Threaded-shape** (parse stage + record ring + a null
   backend that replays records into the hash sink) — must
   produce the *identical* sequence. This is the configuration
   that proves the §4 threading split did not reorder, drop or
   duplicate a single event.
3. **Software-sink regression** — the `gs_frame` census
   (tags/qw/prims/verts/draws/dropped) for the same input must
   equal B83's recorded census for that input, proving the §1
   split itself was behaviour-preserving before any translator
   code existed.

Golden hashes live with the gate, versioned with the event
catalogue (§1.3): a catalogue change that alters hashes is a
deliberate re-goldening, reviewed like a census change — never
a silent regeneration.

### 5.3 What it proves, what it costs, what it does not prove

**Proves:** the draw stream is a deterministic function of the
input stream — across the sink split, across the threading
split, across governor shed decisions (undrawn ticks hash
their *processed* stream identically; drawing is not an input
to the hash), and across texture-cache state (contents are
hashed, not residency). The bug classes it convicts are
exactly the ones graphics code breeds: state leakage between
frames, event reordering, cache staleness, parity violations
(a wrong-parity record serialises differently and the backend's
C2 check fires in the threaded configuration).

**Costs:** hashing is O(stream bytes) with a tiny constant;
the texture-contents hash is the only heavy term and is
amortised by the (key, generation) cache. On device, the hash
sink runs in dev builds and its per-tick cost is a census
counter (hashed bytes + ns), so its price is itself measured
rather than asserted. In shipping builds the sink compiles to
a per-frame census-only form (counts, no hash) — the gate
runs on the host, where the cost is free.

**Does not prove:** that the draws are *correct* — a
deterministically wrong picture hashes beautifully. Pixel
truth remains where it has always been in this programme:
the Azahar CIA-boot visual gate for presentation, and Nate's
hardware verdict above all. The hash gate's job is narrower
and it is stated narrowly so nobody over-claims it: *same
input, same stream, every time, on every configuration.*

### 5.4 The oracle use

Because the software sink is kept (§1.5.1), the gate gains a
second mode once the hardware path exists: for a recorded
input, the software sink's `gs_frame` and the hardware sink's
batch stream are cross-checked for *coverage equality* — same
prim count, same batch count, same texture keys, same state
snapshots. Coverage, not pixels: the hardware path will
legitimately differ in presentation (it draws real 3D), but
it may not legitimately differ in *what the game asked for*.
A coverage divergence names the batch class and tick, which
is the debugging surface the translator will actually need.

---

## 6. The degradation ladder — designed in, per effect

*(Spends dossier §2.6. His mirror room is the worked example;
Jak has no mirror room, and the pattern is what transfers:
any second-pass effect, and any heavy first-pass scene, costs
a full traversal plus queue contention. The ladder is
specified now, before Jak's heavy scenes arrive, because a
ladder retrofitted under deadline pressure is a set of
one-off hacks.)*

### 6.1 The pattern

Every effect or scene class that can plausibly need shedding
registers, at translator start, an **effect descriptor**:

- **Identity and class:** name; class ∈ {second-pass (extra
  scene traversal), first-pass-heavy (draw volume), shader-
  heavy (per-pixel cost), texture-heavy (bandwidth/install
  pressure)}.
- **Profiling, busy vs blocked:** the effect's frame time is
  measured in two parts — *busy* (its own parse/backend work)
  and *blocked* (time its records waited on ring tokens,
  frame-buffer tokens, or the backend queue). The split is
  the whole point: busy says the effect is expensive;
  blocked says the *pipeline* is contended, and degrading the
  effect for a blocked problem makes the picture worse for
  no gain. Both numbers ride the frame census per effect.
- **Area metric:** the effect's output-pixel area for the
  current frame (for a second-pass effect: its sub-picture/
  target area; for first-pass-heavy: the screen area its
  draws cover, accumulated from batch bounds). Area, not
  draw count, is the keying metric — it is what the player
  sees and what fill costs scale with.
- **The rungs:** an ordered list of detail steps, each a
  named, pre-built configuration — never an emergent
  behaviour. The canonical shape, from the dossier's
  reflection ladder: *full → reduced population (no minor
  props/characters) → structural only (no characters) →
  off*. Each effect defines its own rungs in its descriptor;
  a rung that does not exist in code does not exist in the
  ladder.
- **Hysteresis, by construction:** a step change requires the
  area metric to cross the rung threshold and *stay* crossed
  for a minimum number of consecutive passes (design: 6,
  the dossier's number), and a minimum dwell between changes
  applies in both directions. Thresholds for stepping down
  and back up are different values (a band, not a line), so
  an effect sitting exactly at a boundary does not oscillate.

### 6.2 Jak's expected registrations (design-time, to be
confirmed by measurement when the scenes exist)

- **Second-pass effects, general class** — any future
  render-the-scene-again effect (reflections, planar or
  otherwise) registers as second-pass with the full four-rung
  ladder. The clip-w≈0 guard (§2.3) is a precondition of the
  class, not a rung.
- **Shrub/alpha-test density** — first-pass-heavy; rungs shed
  by distance band (far band untextured-stand-in → far band
  off), keyed to covered area; the alpha-test population is
  exactly the foliage class the RGBA5551 rule (§2.5) serves.
- **Sky / background layers** — shader-heavy candidates;
  rungs reduce layer count before touching foreground.
- **Heavy first-pass scenes (citadel-class draw volume)** —
  the governor (§3.3) will usually fire first; the ladder's
  per-effect steps are the finer instrument the governor
  cannot be, and the census keeps both visible so a pacing
  problem can be attributed to global rate vs specific
  effect from the log alone.

### 6.3 Interaction rules

- The ladder never changes *what* is drawn in a way the hash
  gate cannot see: a rung change is a census event, and the
  hash for a frame is computed over the stream **as parsed**
  (§5.1) — degradation happens in the backend's replay, so
  two runs with identical input hash identically even if one
  degraded. (Determinism of the *stream*; honesty about the
  *picture* comes from the census carrying the rung.)
- The ladder and the governor share the clipped-mean cost
  history but decide independently; neither may countermand
  the other's minimum dwell.
- Every rung change is logged with effect, from, to, area,
  busy, blocked. A degradation that cannot be seen in the log
  did not happen, by definition — silent quality loss is the
  failure mode this whole section exists to prevent, in
  degradation exactly as in recognition (§1.5.1).

---

## 7. What B84 lays down NOW vs what waits

The test for "now": cheap before the translator exists,
expensive or impossible to retrofit after it. Everything in
the "now" list is seam, instrumentation or proof — no
translator rendering code ships in B84.

### 7.1 Foundation — NOW (B84)

1. **The sink seam in gs_ps2.c (§1.2).** Event emission at the
   existing seams, the want-mask registry, `gs_frame` demoted
   to the software sink's output. Behaviour with only the
   software sink registered must be B83-identical — proven by
   foundation item 3, not asserted. *Why now:* every later
   consumer otherwise re-opens the parser; this is the
   dossier's "expensive to retrofit after," verbatim.
2. **The hash recorder sink, hash-only form (§5.1, §5.2
   config 1).** Per-frame FNV-1a over the canonical stream,
   plus the census line that carries it. *Why now:* it is the
   instrument that proves item 1 changed nothing, and it must
   exist *before* the threading move so the move has something
   to be proven against. A gate built after the translator
   can only ever prove the translator agrees with itself.
3. **Hostgate graphics configurations 1 and 3 (§5.2).** The
   golden-hash sequence for the recorded test chains, and the
   B83 census regression for the same inputs. *Why now:*
   goldens can only be taken from a tree whose behaviour is
   currently trusted; after the split lands they are the
   split's verdict.
4. **`EV_BATCH` carries its payload hash from birth (§2.6),**
   and `EV_BATCH_UNKNOWN` exists and is counted, even though
   lane 4's recogniser is not yet the producer — the parser
   emits UNKNOWN for every MSCAL today (which is simply the
   truth at B84: all VU1 batches are unrecognised). *Why now:*
   the content-hash cache and the no-silent-loss census both
   key off these fields; adding them later changes the event
   catalogue and re-goldens the gate for no reason.
5. **Per-page generation counters in the VRAM model (§2.5).**
   `gs_vram_gen` stays as the epoch; each 8 KiB page gains a
   generation counter bumped by `vram_mark`'s writers. The
   software cache keeps using the epoch (unchanged behaviour);
   the counter array is the hardware cache's future validation
   substrate. *Why now:* it touches every VRAM writer
   (`xfer_word`, `gs_texture_page_upload`, relocate) — a small,
   mechanical, gate-verifiable change today, and a forensic
   excavation once a hardware cache depends on the model.
6. **Core-3 affinity probe (§4.1).** Extend main.c's boot probe
   to attempt core 3 (raw create, Result logged, exactly the
   B26 shape) and log the granted mask's core-3 bit. No thread
   is placed on core 3 in B84. *Why now:* the entire §4 layout
   rests on core 3 being grantable under our exheader; that is
   a one-line probe today and a programme-level surprise if
   first asked when the backend is written.
7. **Witness waypoint appends 27–32 (§1.5.4)** — PARSE_BEGIN/
   END stamped around `gs_frame_submit`'s walk (which still
   runs on the game thread in B84; the stamps survive the §4.2
   move unchanged), GOVERNOR_STEP reserved. *Why now:*
   waypoint ids are append-only by the client's own contract;
   reserving them before other lanes append theirs prevents
   a numbering collision that cannot be repaired afterwards.
8. **The governor as a pure header + host unit tests (§3.3),
   not wired to any draw path.** Schedule tables for 30/20/
   15/10 with the §3.2 admissibility proof (drawn ticks always
   congruent mod 2 to the anchor; the 20 fps paired schedule
   spelled out), probe-back and the ≥7% gain test implemented
   and tested against synthetic interval histories. *Why now:*
   the parity LAW is only real if the schedule machinery that
   obeys it exists and is tested before the first sub-tick
   draw is ever attempted; wiring it to a draw path waits
   (§7.2), because at B84 there is no hardware draw path to
   govern.
9. **Effect-descriptor registry, empty (§6.1)** — the
   descriptor struct, the busy/blocked census fields, and the
   registration call, with zero effects registered. *Why
   now:* census line formats are a compatibility surface for
   every log-reading tool and habit in the programme; adding
   fields later re-opens them, while an empty registry costs
   one struct today.

### 7.2 What waits (named, with its trigger)

- **The hardware sink's back half and all citro3d replay
  (§2.3)** — waits for lane 4's first recognised class to
  produce `EV_BATCH` worth drawing. Building the backend
  against no real batch shape would bake guesses into the
  record format.
- **The GS-texture cache (§2.5)** — waits for the backend;
  its validation substrate (item 5) and key discipline are
  already fixed by this doc and item 5.
- **The threading move (§4.2, §4.3)** — waits until the sink
  split + hash gate (items 1–3) exist to prove it; then it
  lands as its own build, one variable, with hostgate
  configuration 2 as its gate.
- **Governor wiring (§3.3)** — waits for the backend and for
  real tick/draw cost data from hardware; a governor tuned
  on invented costs is worse than none.
- **The content-hash batch cache (§2.6)** — waits for a
  measurement on real scene streams (byte-stability of
  tfrag/tie payloads across frames, taken with the trace
  sink once it exists); if the payloads are stable it is
  the translator's biggest single CPU lever, and if they
  are not, the measurement saves building it.
- **Degradation rungs for real effects (§6.2)** — wait for
  the effects and scenes themselves; the registry and the
  profiling shape do not.
- **Audio's core-1 occupation (§4.1)** — waits for the audio
  milestone, which follows the dossier §2.11 blueprint with
  reverb budgeted in (dossier §3.1: the wet bus is part of
  the work, not a later nicety). The seat stays reserved
  and otherwise uncommitted until then.
- **Stereo (second eye) presentation** — the target design
  (§2.1) is fixed now; the second `FrameDrawOn` pass waits
  for the mono hardware path to be verdict-clean, one
  variable per build.

### 7.3 The B84 build, in one paragraph

B84 ships no new picture. It ships the seam the translator
will be built through, the hash that will prove the seam
honest, the generation counters the texture cache will
validate against, a core-3 probe answer, six reserved
waypoints, a tested-but-unwired governor, and an empty
effect registry — every one of them cheap this build and
expensive or impossible the build after the translator
starts. The first build that *draws* through this
architecture does so with its determinism gate already
older than it is, which is the only order that works.

---

*Lane 6 — design only. No shipped tree was modified; the
B83 sources above were read, not edited. All section
references to the zero3ds dossier are to
`~/workspace/jak-3ds-port/research/zero3ds-comparison.md`;
techniques are adopted as design in our terms, and no
zero3ds code is copied or proposed for copying.*
