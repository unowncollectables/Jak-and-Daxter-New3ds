# Test Card — JakP0 Build 13: Populate the Village (the whole Sandover cast, at their real spots, playing their real clips)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch it tour.

## What this is

**The village is populated.** Every character actor in the retail
game's own entity data now stands **where the game actually puts
them**, playing **the idle clip the game declares for them** — no
hand-placed guesses, no borrowed animations. Two lanes of data work
made it possible:

- **Lane A** proved the game's coordinates are the harness's
  coordinates (identity transform, verified to within 2.4 cm on ten
  ground probes) and extracted every actor's real position and
  facing from the decompiled level data.
- **Lane B** picked each character's clip the same way the heroes
  were picked — the art group's declared default idle — and measured
  each one's frame-matrix treatment individually, because this cast
  contains **two new traps** (below).

**Samos moved.** His Build 11/12 spot was a hand-probed flat patch —
it turns out his real actor position is **285 metres away**, on the
floor of his hut (the one with the warp gate). He stands there now,
and **Jak + Daxter moved with him** (they're player characters, so
they have no actor position of their own — Jak keeps his 1.5 m
beside-Samos spot, now on the hut floor). The camera is a **5-shot
tour** instead of route + one close-up, so you actually get to see
everybody (shot list below).

## Who's standing where (13 characters)

| who | where | clip |
|---|---|---|
| Samos | his hut floor, by the warp gate | breathe (unchanged) |
| Jak | 1.5 m from Samos, same floor | stance loop (unchanged) |
| Daxter | Jak's left shoulder | stance loop (unchanged) |
| **Keira** | the hut's **lower floor**, 12 m below Samos | leaning idle |
| **Evilplant** | the planter ledge beside the hut, 5 m from Samos | its only clip |
| **Explorer** | **inside his house**, across the village | idle (with his cane) |
| **Farmer** | out in the fields | **sitting** cycle — that's his declared default |
| **Yakow ×5** | the fields, scattered like the game scatters them | idle (breathing sway) |
| **Sharkey** | offshore at the surface — its real swim origin | idle (see the catch) |
| Oracle | **not placed — on purpose** | — |

**The oracle:** its "model" in the game data is a 4-vertex dummy
quad — the real statue is baked into the level geometry, so it's
*already standing in the scene* exactly where it should be. Placing
the dummy would add a floating quad, not a statue. Named here so
the absence is a decision, not an oversight.

## The two new traps (both measured, both handled)

1. **The evilplant is a Samos-style trap, ×6.** Its clip carries a
   constant 6× frame matrix with a unit-scale skeleton — apply it
   and the plant renders 6× too big (measured: 3.7–4.1 m instead of
   0.66 m). It runs with the matrices off, like Samos.
2. **The fold itself can be a trap.** Builds 11/12 fold each clip's
   first-frame root transform into the placement — safe for Samos
   and Jak. But Keira's and the explorer's root frames are ~176°
   *flips* (folding would stand them on their heads — Lane B
   measured Keira's head at −0.72 m), and the yakow's is a 104.6°
   pitch (folding would nose-dive every animal). Those three run
   with the fold off, plus a measured feet-centre correction so
   they stand exactly on their actor spots, facing the way the
   game faces them.

## What to watch (the tour)

- **A (0–23 s) village route** — the usual flight, unchanged.
- **B (25–46 s) the fields** — the farmer sitting in his cycle and
  the five yakows idling around the paddock. They're scattered over
  ~70 m, like the game scatters them; not all five will be close-up.
- **C (48–61 s) the explorer's house** — the camera goes *inside*
  his house for a close orbit. He should be standing by his map,
  cane in hand, swaying gently.
- **D (63–76 s) Keira** — close orbit on the hut's lower floor. She
  leans in her idle, feet planted. **Fail state: upside-down or
  head-in-floor** — that's the flip-fold trap; if the fix missed,
  this is where it shows.
- **E (78–90 s) the hut** — Samos, Jak and Daxter at the real hut,
  with the evilplant on its ledge ~5 m away (should read as a small
  ~0.66 m plant — **fail state: a 4 m monster plant**).

General fail states anywhere: anyone exploded/twisted, frozen
stock-still, sunk into the floor, hovering, or missing entirely (a
missing character drops alone — the log names it).

**The sharkey catch, up front:** you won't see him — his swim
origin is 260 m offshore and no camera shot goes out there. He *is*
placed and priced in the log. Also his idle clip doesn't loop
cleanly in the game data itself (a ~9 cm pop every 2.07 s) — it's
his declared idle and the group's only one, so it ships as-is,
flagged rather than silently swapped for his chomp clip.

**Frame rate:** expect a dip — thirteen characters skin every frame
now (Build 12's three cost ~3.2 ms; the log prices each newcomer
individually). This is a **census flight**: the point is the full
cast standing in Sandover with honest per-character costs, not a
shippable frame rate. The log's FINAL lines are the cost curve the
next optimization round works from.

Side ask, still open since Build 8: the **foliage/plant edges** —
smooth and feathery, or blocky 4×4 speckle? One word settles the
ETC1A4 alpha question that's been riding since Build 5.

## Install (2 minutes)

**One zip** — `jakp0-build13-sdcard.zip` — unzip it onto the root
of your 3DS SD card (complete package; everything Build 12 used,
plus the six cast clip files):

```
sdmc:/3ds/JakP0-Build13.3dsx              <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                     <- settings (same as Build 12)
sdmc:/jakp0/village1-full-shrub-geo0.bin   <- the full static scene (23.9 MB)
sdmc:/jakp0/combined.j3dt                  <- village + GAME textures (1,013)
sdmc:/jakp0/village1.j3dt                  <- village textures (fallback)
sdmc:/jakp0/village1-merc.j3dm             <- all 50 village character models
sdmc:/jakp0/game-merc.j3dm                 <- Jak + Daxter models
sdmc:/jakp0/sage-lod0.j3da                 <- Samos skeleton + clips
sdmc:/jakp0/eichar-lod0.j3da               <- Jak skeleton + clips
sdmc:/jakp0/sidekick-lod0.j3da             <- Daxter skeleton + clips
sdmc:/jakp0/assistant-lod0.j3da            <- NEW: Keira
sdmc:/jakp0/explorer-lod0.j3da             <- NEW: explorer
sdmc:/jakp0/farmer-lod0.j3da               <- NEW: farmer
sdmc:/jakp0/yakow-lod0.j3da                <- NEW: yakow (shared by all five)
sdmc:/jakp0/sharkey-lod0.j3da              <- NEW: sharkey
sdmc:/jakp0/evilplant-lod0.j3da            <- NEW: evilplant
```

Then: Homebrew Launcher → **JakP0-Build13** → run it. It auto-exits
after 90 seconds and writes its log; START exits early, log either
way.

## What I need back

The log: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no caption
needed. The lines I'm reading:

- `JakP0-Build 13` as the first line (verified in the compiled
  binary at both banner sites before packaging — the Build 11
  lesson).
- **Thirteen `merc model=` lines**, one per character, each naming
  its clip (`assistant-idle-leaning-right`, `explorer-idle`,
  `farmer-sitting-cycle`, `yakow-idle` ×5, `sharkey-idle`,
  `evilplant-idle` + the heroes). Keira/explorer/yakow lines read
  `fold=OFF`; the evilplant reads `fmtx=ident` (the ×6 trap stayed
  off); Jak still `fmtx=FULL`.
- Per-character `anim_total_avg` / `skin_total_avg` FINAL lines —
  the full-cast cost curve — and the FINAL frame total against
  Build 12's 39.63 ms.

And your eyes: Keira upright on the lower floor? The plant small?
The explorer at home in his house? That's the verdict this build
exists for — Sandover, populated by its own data.
