# Test Card — JakP0 Build 12: Jak & Daxter Arrive (the heroes, real clips, Daxter on the shoulder)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch Phase B.

## What this is

**Build 11's flight, plus the heroes.** Samos still breathes at his
eco rocks. Standing 1.5 m beside him is **Jak**, playing
**`eichar-stance-loop`** — his real stance idle from your disc
(11 frames, ~1.5 s loop) — and **Daxter is riding on Jak's left
shoulder**, playing `sidekick-stance-loop`, legs dangling.

Getting them here took three pieces of new work:

- **Their models were never in the village data.** Jak and Daxter's
  geometry lives in GAME.fr3; Lane A converted it (Jak 3,328 verts /
  3,593 tris, Daxter 1,311 / 1,296, census-reconciled) and merged a
  combined 1,013-texture bundle so both texture sets load at once.
- **Jak nearly shipped at 0.714× size.** His clip carries constant
  1.4× frame matrices that look exactly like Samos's 1.5× trap — but
  Lane B measured his bind skeleton and *his skeleton itself* is
  built at 1.4, so the matrices are real and must be applied. The
  harness now applies them for Jak only (the log line for eichar
  reads `fmtx=FULL`; Samos stays `fmtx=ident`). At the wrong setting
  he'd stand 2.26 m — shorter than Keira. Correct is ~3.2 m
  including the hair spike.
- **Daxter's stance is a perch pose, not a stand.** Lane B's
  evidence: his clip plants *nothing* at ground level (feet hover
  13 cm up in his own space, legs fully extended dangling, a
  constant 39.7° perch lean) — it's authored to sit on Jak. So he
  rides the left-shoulder bone with a measured offset and inherits
  Jak's shoulder motion through the loop. The offset includes an
  estimated 6 cm of shoulder-surface clearance, so his seat could
  sit ±3 cm off perfect — your eyes are the verdict on that.

Also fixed: **the log banner now tells the truth.** Build 11's log
said "Build 10" (the constant never got bumped); this one is
verified in the compiled binary as Build 12 in both the log header
and the console banner.

## What to watch (Phase B, 45–90 s close-up)

The close-up is on Samos; Jak stands right beside him, Daxter on
Jak's shoulder — all three should be in frame.

1. **Jak is recognizably Jak, at the right size** — green hair
   spike, ears, taller than Samos (he's ~3.2 m with the hair,
   Samos ~3.0 m). Fail state: a noticeably *small* Jak (~2.3 m,
   shorter than Samos) means the frame-matrix treatment is wrong.
2. **Jak's stance breathes** — a subtle ~1.5 s sway, feet planted
   on the ground (not sunk, not hovering). It's an idle, not a
   dance: gentle and alive, like Samos's.
3. **Daxter sits on Jak's LEFT shoulder** — perched, legs dangling
   down Jak's chest, leaning with the perch pose. Fail states:
   floating beside the shoulder, buried inside it, sitting on the
   head/hair, or standing on the ground instead.
4. **Samos is unchanged** — staff planted, breathing, bird stirring.
5. **Fail states** (tell me + keep the log): anyone exploded/
   twisted, frozen stock-still for the whole close-up, or missing
   entirely (a missing character drops alone — the log names it).

Phase A (0–45 s) is the usual village route. Three characters now
skin per frame, so fps may dip a little below Build 11's ~27; the
log breaks the cost out per character. Side ask, still open from
Build 8: during Phase A, are the foliage/plant edges clean or
blocky up close? (That's the ETC1A4 alpha question — one word
either way settles it.)

## Install (2 minutes)

**One zip** — `jakp0-build12-sdcard.zip` — unzip it onto the root
of your 3DS SD card (complete package; everything Build 11 used,
plus the heroes' files and the merged texture bundle):

```
sdmc:/3ds/JakP0-Build12.3dsx              <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                     <- settings (same as Build 11)
sdmc:/jakp0/village1-full-shrub-geo0.bin   <- the full static scene (23.9 MB)
sdmc:/jakp0/combined.j3dt                  <- NEW: village + GAME textures (4.3 MB, 1,013 textures)
sdmc:/jakp0/village1.j3dt                  <- village textures (2.6 MB, fallback)
sdmc:/jakp0/village1-merc.j3dm             <- the village character layer (2.9 MB)
sdmc:/jakp0/sage-lod0.j3da                 <- Samos skeleton + clips (200 KB)
sdmc:/jakp0/game-merc.j3dm                 <- NEW: Jak + Daxter models (575 KB)
sdmc:/jakp0/eichar-lod0.j3da               <- NEW: Jak skeleton + clips (6.1 MB)
sdmc:/jakp0/sidekick-lod0.j3da             <- NEW: Daxter skeleton + clips (2.9 MB)
```

Then: Homebrew Launcher → **JakP0-Build12** → run it. It auto-exits
after 90 seconds and writes its log; START exits early, log either
way.

## What I need back

The log: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no caption
needed. The lines I'm reading:

- `JakP0-Build 12` as the first line — banner discipline, fixed.
- The three `merc model=` lines: `anim=eichar-stance-loop` with
  `fmtx=FULL`, `anim=sidekick-stance-loop` with
  `placement=shoulder`, and `tex_bundle_name=combined.j3dt` in the
  config line (if it fell back to village1.j3dt, Jak and Daxter
  wear checker textures — tell me).
- Per-character `anim_total_avg` / `skin_total_avg` — what three
  heroes cost against the frame budget.

And your eyes on Phase B: Jak the right size and recognizably Jak?
Daxter seated on the shoulder like he belongs there? That's the
verdict this build exists for — the full cast, standing in Sandover,
playing their own clips.
