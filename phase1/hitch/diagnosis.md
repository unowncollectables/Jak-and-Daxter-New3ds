# Spike 2 periodic hitch — diagnosis (HITCH-DIAGNOSIS lane)

Source data: Nate's hardware log of JakP0 Build 2, repeat=1 run
(`jakp0-s2-log.txt`: real village1 tfrag geo0, 102 draws, 64,404 tris,
bench_seconds=90). Code: `phase0/spike2/source/main.c` (Build 2, unmodified).

## Verdict up front

**Cause identified.** The hitch is the SD log write. `logLine()` does
`fputs` + `fflush` on every STAT window (main.c:265–272), `printStats`
runs *after* the frame-timing snapshot (main.c:498–507), so the flush
cost is charged to the **first frame of the next window**. Most flushes
are absorbed by FatFs's 512-byte sector buffer and cost nothing
measurable; every flush whose bytes push the file across a **512-byte
sector boundary** forces a physical SD write on the render thread.
Clean frames already run at 16.71 ms against a 16.67 ms vblank budget —
zero headroom — so that one write pushes the frame past the vblank
deadline under `C3D_FRAME_SYNCDRAW`, and the frame quantizes to exactly
33.4 ms (two vblanks). One write, one dropped frame, no cascade.

The byte-boundary model predicts the Build 2 log **exactly** in steady
state (see §2): 50 of 50 hitch windows predicted, 0 false positives,
0 missed, over windows 15–177. Fix in `fix.patch` (this directory).

## 1. The pattern as measured (my own counts from the raw log)

The handoff description ("clean windows alternating with hitch windows,
one hitch in every other window") is **not** what the log shows. The
real pattern is more specific, and the correction matters because it is
what identifies the cause:

- Line accounting for the 180-line log file: line 1 is the build
  header, line 2 the config line, lines 3–179 are the 177 STAT windows,
  and line 180 is the FINAL line. Frame accounting matches: 177 STAT
  windows of 30 frames + the FINAL window's 13 = 5,323 frames.
- Window 1 is warmup: AVG 16.23, MAX 16.75 (clean, and faster than the
  steady clean rate).
- **Windows 2–14: all 13 windows hitch** (MAX 33.42–33.45, AVG 17.27).
- **Windows 15–177 (steady state): 50 hitch windows, 113 clean.** Hitch
  windows recur every **3 windows (36×) or 4 windows (13×)** — i.e. one
  dropped frame every ~90–120 frames (~1.5–2.0 s), not every 60 frames.
- Totals: 63 hitch windows, 114 clean windows.
- Every hitch window contains **exactly one** bad frame: its AVG is
  always exactly 17.27 = (29 × 16.71 + ~33.5) / 30, its MAX is
  33.30–33.46, and no window in the run is ever worse (no window has
  AVG > 17.27 or MAX > 33.46). Never two bad frames in a window, never
  a cascade.
- Clean windows are metronomic: AVG 16.71 (16.72 twice), MAX 16.72–16.94.
- Cross-check on the totals: 63 hitches × ~16.7 ms excess ≈ 1,052 ms;
  the run's total overage vs the clean rate is 5,323 × (16.91 − 16.71)
  ≈ 1,065 ms. **The hitches are the entire gap** between the measured
  16.91 ms average and locked 60 fps — consistent with the Build 2
  verdict note.

## 2. The discriminating test: file byte offset predicts the hitches

STAT lines are 154–156 bytes; the two header lines end at byte 128 of
the log file. Hypothesis: a flush hurts only when the bytes it pushes
(the previous end-of-file offset → new offset) cross a multiple of
**512** — the sector size FatFs buffers per open file in libctru's sdmc
stack: `f_write` accumulates into the file's 512-byte sector window and
only a sector change (or close/sync) reaches the card physically.
`fflush` pushes stdio → FatFs every line, but FatFs → SD only on a
sector crossing. Because `printStats` is called after the timing
snapshot, the cost lands in the **following** window, so the prediction
is offset by one window. Results over the full run:

| Model | Steady state (windows 15–177) |
|---|---|
| 512 B boundary, +1 window offset | **50 predicted, 50 actual — 0 false positives, 0 missed** |
| 512 B boundary, no offset (flush hurts its own window) | 4 matches, 50 false positives — dead |
| 256 B boundary, +1 offset | 100 predicted, 50 false positives — dead |
| 1024 B boundary, +1 offset | 27 predicted, all real, 23 missed — strict subset of the 512 model |

512 is the exact quantum: halving it over-predicts 2:1, doubling it
under-predicts, and removing the +1 offset destroys the fit — which
also confirms the causal direction in the code (flush at end of
window *k* → dropped frame in window *k+1*), matching main.c:498–507.

The 3-or-4-window cadence falls straight out of the arithmetic:
512 / ~155 bytes per STAT line ≈ 3.3 windows per sector crossing.

**Residue — the startup run (windows 2–14).** The sector model explains
4 of the first 13 hitches (windows 4, 7, 11, 14 — the crossing windows);
the other 9 (2, 3, 5, 6, 8, 9, 10, 12, 13) are a startup transient the
model doesn't cover: for roughly the first ~2 KB / ~7 s, *every* flush
appears to cost a frame. Plausible mechanism (not proven): the log file
is created fresh with `fopen(..., "w")` (main.c:447), and the young
file's flushes coincide with first-cluster/FAT/directory metadata work
in the sdmc stack before the write path settles into pure sector-window
behaviour. Nothing else in the code distinguishes frames 31–450 — the
scene, draw count, and camera math are identical all run. This residue
does not weaken the verdict: it is flush-correlated by position (starts
at the first STAT print, gone by window 15), and the fix removes all
in-loop flushes, so it removes the transient too, whatever it is.

## 3. Ranked candidate causes, with code evidence

1. **SD log flush — `logLine` fflush (main.c:265–272), called from
   `printStats` (main.c:309), triggered at main.c:506–507. IDENTIFIED.**
   Only candidate whose cost varies per window in a way that correlates
   with anything, and the correlation is exact (§2). Also explains why
   exactly one frame is hit (one write per crossing; the next frame
   starts with an empty sector window) and why the bad frame is exactly
   2× vblank (deadline miss under sync-draw, candidate 3's contribution).
2. **Console `printf` block in `printStats` (main.c:277–296). Ruled out
   as the variable cause.** It runs every window with constant cost; if
   it alone broke the deadline, all 177 windows would hitch. Its cost is
   already inside the 16.71 ms clean baseline. (It is not free, and in a
   future build it is worth timing separately — but it cannot produce a
   3–4-window cadence.)
3. **C3D / present cadence — `C3D_FrameBegin(C3D_FRAME_SYNCDRAW)`
   (main.c:490), `C3D_FrameEnd(0)` (main.c:494). Contributing mechanism,
   not root cause.** Sync-draw + vsync explains the *quantization* (any
   deadline miss costs a whole extra 16.7 ms, never a partial amount —
   which is why the flush only needs to cost a fraction of a millisecond
   of margin, not 16 ms). But a present-side fault on its own would
   track the camera route (75 s loop) or be uniform; it cannot track the
   log file's byte offset.
4. **Linear-memory / VBO upload per frame. Ruled out — there is none.**
   Geometry is allocated and filled once at load (`loadRealData`,
   main.c:177–220: `linearAlloc` + `fread` before the loop). Per frame,
   real mode only re-binds the buffer info and issues `C3D_DrawElements`
   (main.c:404–417); the texture is created once in `sceneInit`. No
   per-frame uploads, no per-frame allocation in the loop at all.
5. **Bench / timing loop — `aptMainLoop`, bench cutoff (main.c:482,
   510–512), `hidScanInput`. Ruled out.** One comparison and one input
   scan per frame, constant cost, no 3–4-window periodicity anywhere;
   the bench check explains only the run's end at 90 s.

## 4. The fix

`fix.patch` (this directory, verified to apply cleanly with `patch -p1`
against Build 2's `phase0/spike2/source/main.c`):

- `logLine`: the per-line `fflush` is removed.
- `main`: `setvbuf(logFile, NULL, _IOFBF, 32768)` immediately after
  `fopen` — a 32 KB stdio buffer, larger than an entire 90 s bench log
  (this run: 28,039 bytes), so **no SD write occurs inside the timed
  loop**; `fclose` at exit (main.c:516, unchanged) flushes.
- Header comment updated to match.

Deliberate trade-off, stated in the patch comments: the old
flush-per-line house rule existed so a crashed run still leaves a log.
With the fix, a hard crash loses the SD log (live stats remain on the
bottom-screen console). For a frame-time *measurement* harness that is
the right trade — the flush was corrupting the quantity being measured.
Lane B: bump `BUILD_NUM` as usual when applying; the patch deliberately
does not touch it. For runs much longer than 90 s the buffer will
eventually fill and stdio will write mid-run — expect at most one hitch
in the window after each ~32 KB boundary (~every 210 windows), which is
itself a checkable signature.

## 5. What to look for in the Build 4 log

Run the same config (repeat=1, bench_seconds=90, same data file):

- **Confirmation signature:** every STAT window reads FPS 59.8 /
  AVG 16.71 / MAX ≤ ~16.9x; `total_AVG` ≈ 16.71; `total_MAX` < 20 ms;
  total frames ≈ 5,390 (90 s at the clean rate, ~65 more frames than
  Build 2's 5,323 — the recovered hitches). The FINAL line and a
  complete log must still be present — 180 lines at this bench length
  (header + config + 177 STAT + FINAL), the regression check that the
  exit flush works.
- **Kill signature:** recurring MAX ≈ 33.4 windows at a 3–4-window
  cadence *with the fix applied* would kill this diagnosis and promote
  candidate 3 (present cadence) — but given the 50/50 byte-offset fit,
  that outcome would be very surprising.
- **Partial signature:** hitches only in the first ~14 windows would
  mean the startup transient (§2) is *not* flush-related after all —
  report it as its own (much smaller) phenomenon; it would cost ~0.2 s
  per run, not the steady 1 dropped frame per ~1.7 s.
- If Lane B keeps any periodic flush in the loop for crash resilience,
  expect exactly one 33.4 MAX in the window immediately following each
  flush — and no others.
