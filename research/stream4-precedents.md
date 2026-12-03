# Stream 4 — Precedents & Neighbours: Jak-class games on weak hardware

**Question this stream answers:** what has *actually happened*, historically, when a Jak-class
game (seamless-streaming 3D platformer / PS2-era 3D action game) was put on hardware weaker
than or comparable to its home console — and specifically on hardware in the New 3DS class?
Target for comparison throughout: **New 3DS — quad ARM11 (ARMv6K) @ 804 MHz, no NEON (VFPv2
only), PICA200 GPU @ 268 MHz, 256 MB FCRAM (124 MB default / 176 MB max to the app), 6 MB VRAM,
400×240 mono / 400×240×2 stereo.** Nate's gate: **60 fps mono** (the PS2 original is a 60 fps game).

**Method / labelling.** Every load-bearing claim is tagged:

- **VERIFIED** — measured by a third party with capture tools (Digital Foundry), stated in an
  official/publisher source, stated in the project's own README/docs, or corroborated by
  multiple independent contemporary reviews agreeing on the same number.
- **CLAIMED** — self-reported by a project, a single reviewer's eyeball estimate, forum/user
  reports, or marketing. Treated as a ceiling, not a measurement.
- **INFERENCE** — my arithmetic / cross-axis comparison, labelled as such.

All sources read 2026-12-03. This stream *extends* §4 of
`~/workspace/research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md`; where it repeats
a fact from there it says so and adds the new depth around it.

---

## 1. The Vita Jak and Daxter Collection (Mass Media, June 2013) — the single most important precedent

This is the only time in history a professional studio, with Naughty Dog's cooperation, Sony's
funding, the PS3 port already done, and hardware **stronger than a PS2**, ported Jak 1 to a
handheld. It is the precedent the whole dossier should be anchored on.

### 1.1 Frame rate — what was actually delivered

| Source | Finding | Tag |
|---|---|---|
| Wikipedia, *Jak and Daxter Collection* (summarising reviews) | Vita version runs with an **unlocked framerate of around 30**; PS3 version is a fixed 60 fps (30 in stereo 3D mode) | VERIFIED (secondary summary) — https://en.wikipedia.org/wiki/Jak_and_Daxter_Collection |
| Destructoid review (Vita, reviewed) | Jak 1 "suffers a severe drop in framerate from the PS3 version, and has input lag to boot… the Vita version never pushes 60 frames per second… and approaches a rate consistently closer to 30 (or lower)"; Jak II "steps it up a bit and provides a better framerate and no input lag" | VERIFIED (contemporary review) — https://www.destructoid.com/reviews/review-jak-and-daxter-collection-vita/ |
| Pocket Gamer review | "Where the PlayStation 3 version runs at a silky 60fps, the Vita outing has serious frame-rate issues. The second game runs fine and holds steady, the third occasionally dips, but **the first is all over the place** as the Vita struggles to render everything on-screen" | VERIFIED (contemporary review) — https://www.pocketgamer.com/the-jak-and-daxter-trilogy/review/ |
| DigitalChumps review | PS3 collection held 60 fps "100% of the time"; the Vita version "seems content to stick with thirty"; Jak's spin attack "looked like it was missing animation", the stars-after-rolling-into-a-wall effect "conspicuously absent" (i.e. effects/anim frames cut) | VERIFIED (contemporary review) — https://digitalchumps.com/2013/06/18/jak-and-daxter-collection-2/ |
| Jak Speedruns wiki, *Version Check* (community version bible, maintained by runners who frame-count for a living) | "The PSVita version of the games run terribly when compared to previous and later versions. With an **average frame rate of 20 FPS** combined with stiff and delayed inputs, the games are borderline unplayable." Per-game: "**Inputs get eaten due to poor frame rate**" (all three games) | VERIFIED (community measurement culture; the harshest and most specific source) — https://wiki.jakspeedruns.com/index.php?title=Version_Check&diff=prev&oldid=761 |
| VGChartz review | Worst-case anecdote: rotating the camera in Sandover Village made it "look like it's being played through a rotoscope with what I imagine is **6–8 frames per second**" | CLAIMED (single reviewer eyeball, worst-case spot) — https://www.vgchartz.com/article/255828/jak-and-daxter-collection-psv/ |
| Metacritic user reviews (aggregated sentiment) | Repeated independent reports of "rarely beat 20" (Jak 2/3), "feel the FPS drop below 20", and that **homebrew overclocking the Vita only gets it "close to 25 fps"** | CLAIMED (user reports, mutually consistent) — https://www.metacritic.com/game/jak-and-daxter-collection/user-reviews/?platform=playstation-vita&dist=positive |
| ResetEra commenter summary | "There is a native Vita port, officially released. It's not that great. **Runs at 30FPS and sub-native res even if you overclock the Vita as far as it can go**" | CLAIMED (user report, consistent with the above) — https://www.resetera.com/threads/it-seems-like-jak-and-daxter-ps2-has-been-decompiled-and-has-now-a-pc-port.596601/page-2 |

**Reconciled picture (INFERENCE):** unlocked framerate, nominally "~30", in practice
**averaging ~20–30 fps in Jak 1 with dips well below 20**, Jak 1 the *worst* of the three
games despite being the oldest — reviewers and the speedrun wiki both attribute this to
Jak 1's seamless open world (Jak II/3 are more segmented). Even a homebrew overclock to the
Vita's maximum clocks does not lift it to a locked 30, let alone 60. No Digital Foundry
frame-time graph for the Vita collection was found (see *Could not verify*) — the record is
review consensus + the speedrun community, which is unusually consistent: **nobody, anywhere,
reports the Vita port at 60, and nobody reports it locked at 30.**

### 1.2 Input lag — a second, independent failure mode

- Destructoid: Jak 1 Vita has input lag, *specifically on the double jump* — "The first jump
  is responsive, but the second lags… This issue is specific to the Vita version."
  Digital Trends independently reports the same double-jump lag. Sources:
  https://www.destructoid.com/reviews/review-jak-and-daxter-collection-vita/ and
  https://www.digitaltrends.com/gaming/jak-and-daxter-collection-for-ps-vita-review/
- Jak Speedruns wiki: "stiff and delayed inputs", "inputs get eaten due to poor frame rate",
  L2/R2 mapped to the rear touch pad "inconsistently register inputs". Same URL as §1.1.
- **Why this matters for the 3DS question (INFERENCE):** at ~20 fps a frame is 50 ms; input
  sampled per-frame plus a buffered render queue easily adds 100 ms+ of perceived lag, and
  *eaten* inputs are what a platformer cannot survive. The Vita port's reputation was destroyed
  as much by feel as by the fps number — directly relevant to Nate's "it's not 30 feeling yet"
  standard from the B2W2 work: a Jak port that hits a number but eats double-jumps fails the gate
  in spirit.

### 1.3 What was cut / changed vs PS2 (and vs PS3)

- **Resolution: sub-native on Vita** (Vita native is 960×544). Multiple contemporary forum/review
  reports describe a "blurry", sub-native image; the PS3 version itself was reportedly sub-720p.
  Tag: CLAIMED-to-VERIFIED (widely reported, no pixel-count measurement found). Sources:
  https://www.neogaf.com/threads/jak-daxter-trilogy-ps-vita-june-2013-29-99-%C2%8029-99.543117/page-3
  and https://www.neogaf.com/threads/jak-and-daxter-ps2-trilogy-and-jak-x-coming-to-ps4-via-ps2-classics.1357626/page-3
- **Effects/animation detail cut in Jak 1:** missing spin-attack animation frames and the
  "stars" dizzy effect removed (DigitalChumps, above).
- **Aspect ratio bug in Jak 3:** "a poorly optimized aspect ratio cuts content off at the sides
  and top of the screen" (Digital Trends, above).
- **Controls remapped, badly:** L2/R2 → rear touch pad (all sources agree this was a major
  complaint); touchscreen used for mini-games; **no cross-save** with PS3 (Destructoid).
- **Content:** otherwise identical to the PS3 collection — same three games, same trophies,
  no new content, no Vita-specific bonuses (Destructoid). The cuts were presentational and
  performance-driven, not content-driven — i.e. Mass Media cut *frames and pixels*, not game,
  and it still wasn't enough.

### 1.4 What the port team themselves said about WHY it was hard

This is thinner than anyone would like — **no Mass Media postmortem, GDC talk, or engineering
interview about the Jak ports was found** (see *Could not verify*). What exists, verbatim-ish:

1. **Mass Media's own company blurb** (their self-description, syndicated in company
   directories): "We dug deep into **LISP/GOAL (of all things)** to re-program the three
   Jak & Daxter games (while adding stereoscopic 3D support) for the PS3 **from the one known
   existing copy of running code on a dusty Naughty Dog PC**." Two load-bearing facts in their
   own words: (a) they had to work *in GOAL itself*, not a clean C++ codebase; (b) the source
   situation was dire — one surviving copy of the running code. Source (company-directory
   syndication of Mass Media's own text): https://canadianarcadian.neocities.org/Game%20Companies%20-%20M%20PAGE%20-
2. **The behind-the-scenes video** bundled with/promoting the collection is repeatedly cited
   in contemporary discussion for two specifics: "The coding was very specific to the PS2,
   making it hard to port. It's all explained in a behind the scenes video", and the detail
   that **Jak 1 on PS2 used the PS2's embedded PS1 chip (the IOP) for all sound processing**,
   so the PS3 port was "simultaneously acting as a PS2 and as a PS1 *inside* a PS2" — i.e.
   the audio architecture was a second emulated machine, not a library call. Sources:
   https://www.neogaf.com/threads/jak-daxter-trilogy-ps-vita-june-2013-29-99-%C2%8029-99.543117/page-3
   and https://www.neogaf.com/threads/jak-and-daxter-ps2-trilogy-and-jak-x-coming-to-ps4-via-ps2-classics.1357626/page-3
   (The video itself was not transcribed in this run — see *Could not verify*.)
3. **Andy Gavin (Naughty Dog co-founder, GOAL's author), on the original engineering:**
   "I made the audacious choice to write the entire game in a programming language of my own
   design called GOAL, creating a brand new compiler and debugger from scratch… to realize the
   ambitious graphical goals we invented a roster of brand new technologies: several different
   level of detail systems, **perhaps 10 rendering engines, seamless loading from DVD**,
   advanced runtime physics… it took us about **20 months just on the engineering side** before
   the engine was able to produce the kind of levels we wanted." And on streaming specifically:
   "with Jak & Daxter, we had this early mandate to eliminate loading entirely. It was hard."
   Source: https://all-things-andy-gavin.com/tag/jak/
4. **GOAL's design is the porting problem, structurally** (Wikipedia, *Game Oriented Assembly
   Lisp*): GOAL "does not run in an interpreter, but instead is **compiled directly into
   PlayStation 2 machine code**", with "extensive support for inlined assembly language code"
   mixed freely into high-level code, and a live listener/dynamic-linking system that "was used
   to implement code and to enable level streaming". GOAL was used for the whole series
   *excluding Daxter and The Lost Frontier* — a fact that matters in §4 below.
   Source: https://en.wikipedia.org/wiki/Game_Oriented_Assembly_Lisp

**Synthesis of the "why" (INFERENCE):** every layer of Jak is PS2-shaped — GOAL compiles to
EE/MIPS code with inline assembly; the renderers are ~10 bespoke VU1-microcode pipelines;
streaming is woven into the language runtime's dynamic linker; audio ran on a separate
processor (the IOP/PS1 chip). There is no "engine layer" to retarget — which is exactly why
OpenGOAL had to *recreate the compiler*, and why Mass Media, working from the original code
with the original studio's help, still produced a Vita port that runs at ~20–30 fps.

### 1.5 Vita vs New 3DS — how much stronger is the Vita, per axis?

The Vita is not "a bit" stronger. It is stronger on **every axis simultaneously**, and on the
two axes that bind Jak (GPU throughput, SIMD CPU) it is stronger by multiples. All figures
VERIFIED from the cited hardware sources unless marked INFERENCE.

| Axis | PS Vita (as games actually run it) | New 3DS | Ratio / note |
|---|---|---|---|
| CPU architecture | Quad Cortex-A9, **out-of-order**, ARMv7, **NEON 128-bit SIMD** | Quad ARM11, in-order, ARMv6K, VFPv2 (narrow, no NEON) | A9 ≈ 2–2.5 DMIPS/MHz/core vs ARM11 ≈ 1.25 (INFERENCE from ARM's published DMIPS/MHz class figures) — per-clock the A9 is roughly **1.6–2×** the ARM11 before SIMD; with NEON vs VFP on vector math the gap widens to **~4–8×** on VU-style workloads (INFERENCE) |
| CPU clock (games) | 333 MHz default, **444 MHz** in high-clock mode (homebrew to ~494–500) | **804 MHz** (app flag) | New 3DS clock is 1.8× the Vita's max game clock — the *only* axis where the 3DS number is bigger, and it does not close the IPC+SIMD gap |
| Usable CPU cores | 3 of 4 for games (1 reserved for OS) | ~1 main + ~30% of syscore + 1 extra New-3DS core | Comparable count; Vita cores are each far stronger |
| GPU | PowerVR SGX543MP4+ (4 shader cores, unified shaders, tile-based deferred) @ 111–222 MHz; **7.2 GFLOPS/core @200 MHz ⇒ ~28.8 GFLOPS @200, ~32 @222**; ~1.0–1.1 GPixel/s @200 MHz class; vendor polygon figure **133M polys/s** commonly cited | PICA200 @ 268 MHz, fixed-function-ish, vertex-shader-only programmability; DMP figures @200 MHz: **15.3M tri/s, 800M pix/s** ⇒ ~20.5M tri/s, ~1.07 GPixel/s scaled to 268 MHz (estimate, per prior report) | GPU compute: **Vita ~6–10×** (INFERENCE; PICA200 has no comparable published GFLOPS, its shader capacity is a small fraction of SGX543MP4+). Triangle rate: **~6.5×** on vendor peaks. Fill: roughly par on paper — but the SGX is a **tiler** (on-chip tile memory, hidden-surface removal) so its *effective* bandwidth need per pixel is far lower |
| RAM | **512 MB** LPDDR2 system + **128 MB** dedicated VRAM (CDRAM, 64-bit, ~3.2 GB/s for the GPU pool alone) | **256 MB** FCRAM total, 124/176 MB to the app, **6 MB** VRAM, all GPU traffic over the shared **6.4 GB/s** FCRAM bus | Capacity: Vita **2×** system, **~21×** dedicated VRAM. The Vita GPU has a private memory pool; the 3DS GPU shares one bus with the CPU |
| Display load | 960×544 native = 522k pixels — and the Jak port ran **sub-native**, so ≤ ~400k | 400×240 mono = 96k pixels; stereo = 192k | The one axis favouring the 3DS: a mono 3DS frame is **~20% of the Vita's native pixel count**. This is the 3DS port's single biggest compensating lever (see §5) |
| Storage/streaming | Game card / memory card, fast random access | SD card | Both fine; not a binding axis for either |

Sources: Vita specs — https://en.wikipedia.org/wiki/PlayStation_Vita (512 MB + 128 MB VRAM,
quad A9 + SGX543MP4+); Vita GPU detail (7.2 GFLOPS/core @200 MHz, fill/triangle figures,
tiling/HSR description) — https://www.psdevwiki.com/vita/GPU ; Vita game clocks 333/444 MHz
CPU, 111/222 MHz GPU — https://socialcompare.com/en/review/ps-vita-2000 and homebrew
corroboration https://www.gamebrew.org/wiki/LSD_Revamped_Vita ("runs the CPU at 444 MHz and
the GPU at 222 MHz"); Vita-vs-3DS polygon figures (133M vs 15.3M) —
https://mygaming.co.za/news/hardware/29516-nintendo-3ds-versus-sony-ps-vita and
https://newatlas.com/playstation-vita-nintendo-ds-buyers-guide/22545/ ; New 3DS figures —
prior report §2–§4 (3dbrew/Copetti, verified there).

**The sentence that matters:** a professional team, on hardware ~2× the RAM, ~6–10× the GPU
compute, ~2× the per-clock CPU (plus NEON the 3DS doesn't have), rendering *one* ~400–500k-pixel
image, got Jak 1 to **~20–30 fps unlocked**. The New 3DS's only counters are a 1.8× CPU clock
(on a much weaker core) and a 5× smaller framebuffer in mono.

---

## 2. PS2 → 3DS official ports, deep

The complete-ish set of PS2(-era) 3D games commercially ported to 3DS, with what professional
teams — full source, Nintendo support, retail budgets — actually shipped. **Headline pattern:
no PS2 3D action game on 3DS exceeds 30 fps; the only 60→30 and 60→20 collapses are in the
action genres; every 30 fps success is a turn-based/menu-paced RPG or a 2.5D platformer.**

### 2.1 Metal Gear Solid: Snake Eater 3D (Konami, 2012, original 3DS)

- **The cap is in code, not in the hardware budget:** Digital Foundry's final tech analysis
  (quoted in full in contemporary discussion): "the performance level of the 3DS game is
  pretty awful, **operating at a baseline 20 frames per second, and often dipping below that**
  during gameplay… we can also confirm that **nothing seems to change when switching to 2D
  mode**" — captured on Nintendo's own partner capture hardware. VERIFIED —
  https://www.neogaf.com/threads/metal-gear-solid-snake-eater-3d-yes-or-no.1090713/page-2
  (quoting the DF analysis) and DF's own comparison piece
  https://www.digitalfoundry.net/articles/digitalfoundry-mgs3-3ds-vs-playstation2
  (note: the DF page at that URL is the 2011 pre-release trailer analysis; the 20 fps baseline
  finding is from DF's release analysis as quoted — see *Could not verify*).
- **Dips:** community/retrospective reports of drops "into the low teens and even single
  digits" in later areas, foliage draw distance cut to ~8–10 feet with pop-in, fewer character
  polygons, lower-res textures/filtering; bloom dialled back, motion blur and depth of field
  removed (DF, above; corroborated by https://eshopperreviews.com/2023/07/26/metal-gear-solid-snake-eater-3d-for-nintendo-3ds-review/ — "maximum of 20FPS but at times dropping to 15FPS").
  Partially offset: PICA200-specific specular/normal maps *added*, some higher-res textures —
  Konami spent effort; the frame rate is not a laziness artefact.
- **New 3DS / clock-unlock verdict — VERIFIED, and it is the cleanest data point in this whole
  stream:** the game is **hard-capped at 20 fps in code**. HANS/NTR clock unlocks on New 3DS
  (804 MHz) make the 20 fps *steadier* but cannot raise it: "From what i know it does help,
  but it caps the framerate at a solid 20fps. **The game is coded to run 20fps**" —
  https://gbatemp.net/threads/hans-game-compatibility-thread.400903/page-14 ; "I tested it
  through HANS, **the overclock only provides a steadier 20fps, no increase to 30**" and "when
  I run it at 804Mhz via NTR, the framerate doesn't seem to improve" (beyond steadiness) —
  https://gbatemp.net/threads/question-snake-eater-3d-framerate-unlock.413235/latest .
  One forum analysis adds that New 3DS's GPU received **no clock bump** (true — PICA200 is
  268 MHz on both) and cutscenes "still constantly drop into the mid teens" even unlocked.
- **2026 homebrew postscript (CLAIMED, single-author patch, no independent verification):**
  a 2026 GBAtemp patch claims to *remove* the 20 fps lock entirely, yielding variable frame
  rate "up to 60 fps in light scenes", smoothest with 3D off, with later versions fixing
  frame-rate-dependent action sync bugs — i.e. fourteen years later, with the cap hacked out,
  the game on New-3DS-class hardware runs **variably, scene-dependent, nowhere near a locked
  60**. https://gbatemp.net/threads/i-have-created-a-patch-for-metal-gear-solid-3d-that-improves-performance-and-adds-convenience-features.685151/
  Treat the "60 in light scenes" as a best-case ceiling claim, not a benchmark.
- **Genre note:** MGS3 is a *slow* stealth game — small arenas, few simultaneous actors,
  camera mostly static — and it still landed at 20. It is a *less* demanding per-frame profile
  than Jak 1's streaming vistas, in a genre that tolerates 20 fps far better.

### 2.2 Tales of the Abyss (Bandai Namco, 2011, original 3DS)

- **60 → 30:** PS2 original ran 60 fps in battle; the 3DS version runs **30 fps** throughout.
  VERIFIED (multiple sources agree): "the PS2 version is better (60 fps opposed to the 3DS'
  30 fps)" — https://www.vintageisthenewold.com/faq/what-framerate-is-tales-of-the-abyss-3ds ;
  Korean wiki summary: "The 3DS limit has lower resolutions and the frame is 30 frames, but…
  loading shorter than the original" — https://en.namu.wiki/w/%ED%85%8C%EC%9D%BC%EC%A6%88%20%EC%98%A4%EB%B8%8C%20%EB%94%94%20%EC%96%B4%EB%B9%84%EC%8A%A4
- **What was traded:** character models **rebuilt/simplified** — "It was confirmed by the dev
  team that character models had to be simplified a bit in order to keep framerate stable" —
  https://www.neogaf.com/threads/tales-of-the-abyss-3ds-jp-play-impressions.435502/page-3 ;
  pre-release dev comments tout "every part of the game… redone in 3D", improved load times
  and a steadier frame rate (the PS2 original stuttered badly on the world map) —
  https://nintendoeverything.com/tales-of-the-abyss-3ds-details-rebuilt-character-models-improved-load-timesframe-rate-sequel-talk-more/
- **Net:** a *steadier* game than PS2 in exchange for half the frame rate and simpler models —
  and this is a turn-based-ish action-RPG whose battles are small enclosed arenas. 30 fps was
  the *achievement*, not the compromise floor.

### 2.3 Dragon Quest VIII (Square Enix, 2015/2017, original 3DS — a remake, not a port)

- **It is a ground-up remake** on a new engine, which is precisely why it works: content was
  *redesigned* around the hardware rather than dragged across. Changes vs PS2 (VERIFIED,
  multiple reviews): **random encounters removed → visible on-field enemies** (a streaming/
  entity-budget redesign, not just QoL); no stereoscopic 3D support at all — Nintendo Life
  noted the omission and assumed it was "to ensure the game runs at an acceptable frame rate";
  new playable characters (Red, Morrie), new dungeons/endings, photo mode, 2× battle speed,
  instant alchemy; graphics "inferior to the PlayStation 2 version in almost every conceivable
  way — fine details and entire objects removed, draw distances worse" (RPGFan); orchestrated
  soundtrack dropped in the West; ~5-second black-screen battle transitions (TheSixthAxis).
  Sources: https://www.rpgsite.net/review/5253-dragon-quest-viii-3ds-review ,
  https://www.rpgfan.com/review/dragon-quest-viii-journey-of-the-cursed-king-2/ ,
  https://www.nintendolife.com/news/2015/05/dragon_quest_viii_wont_support_the_3ds_consoles_autostereoscopic_display ,
  https://www.thesixthaxis.com/2017/01/10/dragon-quest-viii-journey-of-the-cursed-king-review/
- **Frame rate:** ~**30 fps**, with pop-in on the world map; RPG Site, testing on New 3DS XL:
  "I rarely had framerate or load time issues… although I did often see 'pop-in' on the world
  map." VERIFIED as review consensus; no DF graph found.
- **Lesson (INFERENCE):** the most successful PS2→3DS conversion is the one that *stopped
  being a port* — new engine, redesigned encounter/streaming model, stereo deleted, detail
  deleted — and it targets 30 fps in a turn-based game. Jak 1's identity *is* its streaming
  model; DQ VIII shows the price of redesigning one, and the frame rate you get for paying it.

### 2.4 The wider bench — Wii→3DS and New-3DS-exclusive calibrations

- **Donkey Kong Country Returns 3D (Monster Games, 2013, original 3DS):** the closest
  *platformer* precedent. Nintendo's own Iwata Asks, via Kensuke Tanabe/Retro: "although the
  **frame rate had to be dropped from the Wii version's 60 frames per second to 30 frames per
  second**, almost all other aspects of the game were ported to the 3DS brilliantly" — and
  Retro was "impressed with Monster's technical ability". VERIFIED (Nintendo interview) —
  https://nintendoeverything.com/how-dkcr3d-came-to-be-retro-was-impressed-with-monsters-tech-abilities/
  Note what this is: a **2.5D side-scroller** — one screen of geometry at a time, no free
  camera, no streaming open world, stereo 3D *on* — ported by a specialist studio with the
  original studio supervising, and the *sanctioned, praised* outcome was **halving to 30**.
  The same studio (Monster Games) then did Xenoblade 3D.
- **Xenoblade Chronicles 3D (Monster Games, 2015, New 3DS-only):** Wii original is a 30 fps
  game; the New-3DS-exclusive port holds **~30 fps** ("frame rate seemed a stable 30fps" —
  Nintendo Life hands-on; Eurogamer preview via NeoGAF: "the frame-rate holding steady while
  the draw distance… hasn't diminished", "no need to halve the frame-rate" this time) at
  visibly reduced detail, Japanese voice track cut for cartridge space. VERIFIED —
  https://www.nintendolife.com/news/2015/01/first_impressions_were_really_feeling_it_with_xenoblade_chronicles_3d
  and https://www.neogaf.com/threads/no-jp-voice-track-in-xenoblade-chronicles-3d.998477/
  **This is the ceiling case:** the most ambitious seamless-world port on New 3DS, by the
  platform's best port studio, New-3DS-exclusive so it could use 804 MHz + all the RAM —
  and its triumph was *matching* a 30 fps original, not doubling anything.
- **Native 3DS 60 fps games exist but are a different species:** Super Mario 3D Land,
  Mario Kart 7, A Link Between Worlds, Smash Bros. (fighters 60, assist trophies rendered
  at 30) — all built *for* the PICA200 from scratch, with small controlled scenes. They prove
  the display/CPU can present 60; they say nothing about porting a PS2 streaming engine.
  (Smash detail: https://www.vintageisthenewold.com/faq/what-framerate-is-tales-of-the-abyss-3ds )

### 2.5 Genre table — what commercial teams actually shipped on 3DS

| Game | Source → target | Genre | Original fps | 3DS fps | Stereo? |
|---|---|---|---|---|---|
| MGS: Snake Eater 3D | PS2 → old 3DS | Stealth action (small arenas) | 30 (PS2, unstable) | **20 cap, dips to ~15 and below** | Yes |
| Tales of the Abyss | PS2 → old 3DS | Action RPG (arena battles) | 60 (battle) | **30** | Yes |
| Dragon Quest VIII | PS2 → old 3DS (remake) | Turn-based RPG | 30 | **~30**, pop-in | **No** |
| DK Country Returns 3D | Wii → old 3DS | 2.5D platformer | 60 | **30** | Yes |
| Xenoblade Chronicles 3D | Wii → **New 3DS only** | Action RPG, seamless world | 30 | **~30** | Yes |

**Pattern (INFERENCE):** on 3DS-family hardware, professional ports of console 3D games land
at **20–30 fps, full stop**. The two 60 fps originals in the set both halved (Tales, DKCR).
The one game that tried to keep a PS2 action game's presentation closest to intact (MGS3)
landed at 20. There is **no counterexample** — no commercial PS2/Wii-era 3D game ported to
any 3DS model runs at 60 fps.

---

## 3. OpenGOAL on the weakest hardware anyone has run it — finding the floor

Upstream OpenGOAL is x86-64-only, so the "floor" has to be assembled from (a) upstream's own
minimums, (b) the three 2026 ARM forks (Precursor/Android, Ottsel + Citadel/Apple), (c) the
Winlator/Box64 translation route, and (d) the *absence* of results below a certain tier —
which is itself evidence.

### 3.1 Upstream (VERIFIED, project's own docs)

- Minimum: x86-64 CPU **with AVX**, GPU with **OpenGL 4.3** (4.1 macOS), **2 GiB RAM**
  recommended; "OpenGOAL has a very small CPU footprint, so most modern CPUs will run the game
  fine." On ARM: "This is not something we have committed to… the current OpenGOAL compiler…
  only supports x86-64." Sources: https://www.opengoal.dev/docs/faq/ and
  https://opengoal.dev/docs/usage/installation/
- **Steam Deck is the weakest *officially supported* x86 target** and is treated by the project
  as a first-class install path (dedicated setup section). Steam Deck = Zen 2 4c/8t @
  2.4–3.5 GHz + RDNA2 GPU (~1.6 TFLOPS) + 16 GB RAM. It runs Jak 1 at 60 fps comfortably
  (project-supported; performance CLAIMED by broad community consensus, no DF-style capture
  found). Calibration value: the *supported* floor is a machine with roughly an **order of
  magnitude** more CPU and GPU than a New 3DS on every axis. (INFERENCE for the multiple.)
- No weaker x86 floor is documented: there are **no published results** for Jak 1/OpenGOAL on
  pre-AVX CPUs (impossible — AVX is a hard requirement), Atom/Celeron-class chips, or Intel
  HD-era integrated graphics in any source found. The FAQ's "most modern CPUs will run the game
  fine" is a statement about *CPUs*; the binding constraint it names is the **GPU API level**
  (OpenGL 4.3), which already excludes every GPU of the PICA200's class and era.

### 3.2 Precursor (Android, native ARM64 fork) — the real floor probe

- Requirements as published: 64-bit ARMv8, Android 9+, **full OpenGL ES 3.2**, with
  **Snapdragon 865 / 8 Gen 2 / 8 Gen 3 "recommended"** — and the aggregator's own tiering
  lists "Snapdragon 865 / 8 Gen 2 **or newer**" as the requirement line, not a stretch goal.
  VERIFIED (project via aggregator): https://droidports.com/games/jak-and-daxter/ and
  https://droidports.com/port-types/decompilation/
- Performance CLAIMED: Jak 1 "boots through the title screen, opening cutscene, Geyser Rock,
  and Sandover Village at **around 60 FPS on modern Snapdragon hardware**, with working audio
  and controls, though graphical shader bugs and mid-campaign crashes can still occur"
  (alpha, v0.2.1-beta). Jak II: crashes, unfinished renderer passes. Jak 3: hangs after the
  opening cutscene. Same source. **Scepticism, as instructed:** this is a single aggregator
  paraphrasing an alpha project's self-report; "around 60 in Sandover" on an 865-class-or-better
  chip, in the game's lightest areas, with crashes later, is a *best-area* claim. No
  independent frame-time capture, no full-playthrough verification, and the sister catalogue
  (Recomp) states plainly: "all three boot but **none is verified end to end**" —
  https://recompsoftware.com/p/precursor-android/
- **The floor this establishes:** Snapdragon 865 = Cortex-A77-class cores @ up to 2.84 GHz,
  ARMv8.2 + NEON, Adreno 650 (~1.2 TFLOPS-class), LPDDR5. That is the *weakest* silicon on
  which anyone publicly claims native OpenGOAL Jak 1 at ~60 — and even there, only early-game,
  alpha-quality. **No results were found on Snapdragon 6xx/7xx (e.g. 778G, 720G), Dimensity
  mid-range, or any ARMv7/32-bit device** — Precursor cannot run on 32-bit at all (ARM64 code
  generator). The absence is structural, not an oversight: the fork's floor is set by its
  GLES 3.2 renderer and NEON-dependent VU translation ("translating custom PS2 VU1
  microprograms… to ARM64 NEON SIMD instructions is an ongoing engineering effort" —
  DroidPorts, above).

### 3.3 Winlator / Box64 (x86 OpenGOAL translated to ARM) — the control experiment

This route is scientifically useful: it runs the *unmodified* x86-64 OpenGOAL through Box64
dynamic recompilation on phone silicon, isolating what raw horsepower alone buys you.

- Stock Winlator on (unspecified, high-end) Android handheld hardware: OpenGOAL "ran
  completely stable, just slowly (**around 25–31 fps**)".
- The tuned fork (Box64 0.4.5 + "Extreme" dynarec preset): Jak II "went from roughly 25–31fps
  to a **stable 60fps on a Snapdragon 8 Gen 2** device" — i.e. it took a **2023 flagship**
  (Cortex-X3-class, Adreno 740) *plus* aggressive dynarec settings to get translated OpenGOAL
  to 60. All three games shown at "stable ~60fps on a Snapdragon 8 Gen 2".
  VERIFIED as the fork author's own report (CLAIMED for the fps figures — author-measured,
  no third-party capture): https://github.com/raekwon1603/winlator_opengoal/blob/HEAD/README.md
  and https://github.com/Raekwon1603/winlator_OpenGOAL/releases/tag/v1.2-opengoal
- **Reading (INFERENCE):** even with translation overhead removed from the comparison (native
  Precursor), the 60 fps line sits at Snapdragon 865 (native) / 8 Gen 2 (translated). Nothing
  in the entire OpenGOAL ecosystem — native, translated, or desktop — demonstrates 60 fps on
  anything remotely like an ARM11-class CPU or a GLES 1.1/2.0-class GPU. The gap from
  "Snapdragon 865 native" to "ARM11 @ 804 MHz, no NEON" is not a percentage; it is roughly
  **5–10× single-core CPU** (A77 @2.84 GHz OoO vs ARM11 @0.8 GHz in-order) and **>20× GPU**,
  plus two missing hardware features (NEON, GLES 3.2) that the existing codebases *require*.

### 3.4 Ottsel & Citadel (Apple) — the high floor, honestly labelled

- **Ottsel:** AOT-compiled signed ARM64, no JIT. Its *only* hardware-verified data point is an
  **iPad Pro 12.9″ (M2)** at full resolution and 60 fps; "**It has not run on a physical iPhone
  yet**" (developer's own words). Build host must be an Apple Silicon Mac. VERIFIED (project
  README): https://github.com/chrissotraidis/ottsel — M2 is a laptop-class chip (~3.5 GHz
  performance cores, ~3.6 TFLOPS GPU); as a floor probe this establishes nothing below
  "very fast tablet".
- **Citadel:** AOT ARM64 + Metal renderer, full game "playable from start to finish, 100%
  completion tested", 60 **and 120 fps** modes; requires **iOS/iPadOS 17+** (which itself
  floors devices at iPhone XR/XS = A12, 2018) and an Apple Silicon Mac + ~17 GB disk to build.
  VERIFIED (project README): https://github.com/soreySr/Citadel — No per-device performance
  table is published; the A12 floor is an *OS-support artefact*, not a tested minimum. **No
  source found reports Citadel's frame rate on an A12/A13 device** — the honest statement is
  "60/120 fps modes exist; the weakest device anyone has *reported* running it well is
  unspecified, and the buildable-device floor (A12) is ~6× the New 3DS's CPU class with NEON
  and a unified-shader Metal GPU" (last clause INFERENCE).

### 3.5 Raspberry Pi / SBCs — the dog that didn't bark

- **No verified report of OpenGOAL running on any Raspberry Pi (4 or 5) was found.** Upstream
  cannot run there at all (x86-64 + AVX + OpenGL 4.3; the Pi is ARM and its VideoCore GPU does
  not expose desktop OpenGL 4.3 in the required form). One secondary article *speculates* that
  upstream's in-progress ARM64 work (v0.3.5 converting load/store instructions toward ARM64)
  means "devices like the Odin 2 or Raspberry Pi 5" benefit — that is forward-looking
  commentary about a compiler milestone, **not a Pi result**: https://pantspantsrevolution.com/the-jak-and-daxter-pc-port-just-hit-a-major-arm64-milestone/
  Tag: CLAIMED/speculative, and explicitly *not* evidence of a Pi run.
- This matters because the Pi 5 (quad Cortex-A76 @ 2.4 GHz, NEON, ~2–3× a Snapdragon 865's
  per-core class is wrong — A76 ≈ A77-class at lower clock; roughly 865-class CPU) is the
  kind of board the homebrew community *would* have benchmarked loudly if it worked. Silence
  here = the ARM64 forks are phone-forks (Android/iOS packaging, GLES 3.2/Metal renderers),
  and nobody has yet done the "boring Linux ARM64 desktop" port. **Floor status: untested
  below flagship-phone tier; not "runs badly" — "does not run".**

### 3.6 The floor, summarised

| Target frame rate | Weakest hardware with a *public claim* of hitting it (Jak 1, OpenGOAL-derived) | Evidence quality |
|---|---|---|
| 60 fps | Snapdragon 865, native (Precursor, early areas only, alpha) | CLAIMED (project/aggregator self-report) |
| 60 fps | Snapdragon 8 Gen 2, via Box64 translation (Winlator fork) | CLAIMED (author-measured) |
| 60 fps | iPad Pro M2 (Ottsel); unspecified iOS devices w/ 60 fps mode (Citadel) | VERIFIED existence (README), fps CLAIMED |
| 60 fps | Steam Deck (upstream, officially supported) | VERIFIED support; fps by consensus |
| 30 fps | Snapdragon-class via stock Winlator translation: 25–31 fps on high-end handheld | CLAIMED (fork author) |
| 30 fps | **Nothing weaker than the above, in any form, was found.** No 6xx/7xx Snapdragon, no Pi, no pre-2018 phone, no 32-bit ARM result exists in the public record located. | Absence, searched |

---

## 4. Other GOAL / Naughty-Dog-engine games on weak hardware

### 4.1 Daxter (Ready at Dawn, PSP, 2006) — the franchise's handheld success, and why it doesn't transfer

- **Not a port and not GOAL:** Daxter was built from scratch for the PSP by Ready at Dawn
  (ex-Naughty Dog/Blizzard staff); Wikipedia's GOAL article explicitly lists Daxter among the
  games *excluding* GOAL. Sources: https://en.wikipedia.org/wiki/Daxter_(video_game) and
  https://en.wikipedia.org/wiki/Game_Oriented_Assembly_Lisp
- **Performance:** **30 fps** (contemporary reporting: "The only thing is, it's 30FPS rather
  than 60, but then again it's also in progressive scan, whereas first J&D was interlaced") —
  with a seamless, no-load-screen world, achieved on a **333 MHz MIPS CPU, 32 MB RAM** PSP by
  *designing for it*: linear, forward-driving levels, elevator/hallway streaming masks.
  Sources: https://www.neogaf.com/threads/daxter-1-more-day-gamespy-review.90268/ (GameSpy
  review discussion), https://www.gamespot.com/articles/daxter-e3-2005-hands-on/1100-6125733/
  ("not that far behind the PS2 games… aside from the expected detail reductions like texture
  resolution"), https://www.pushsquare.com/reviews/psp/daxter
- **Lesson (INFERENCE):** the Jak *franchise* demonstrably works on handheld hardware weaker
  than a New 3DS — when the game is authored natively for that hardware, at 30 fps, with its
  world geometry and streaming built around the constraint. Daxter is evidence for "a Jak-like
  game can be *made* for this class", and simultaneously evidence *against* "Jak 1 itself can
  be *ported* to this class at 60": Ready at Dawn, with Naughty Dog collaborating, chose a
  new game at 30 over any attempt to move the PS2 engine.

### 4.2 Jak and Daxter: The Lost Frontier (High Impact Games, PSP + PS2, 2009)

- Also **not GOAL** (per the GOAL article's exclusion list, above) and not a port — a new,
  PSP-first game (the PS2 version is the port, and was the worse for it: "primarily a PSP
  game… the PS2 port… looked muddy, the frame rate chugged").
- PSP performance: reviews describe it as "usually runs at a steady clip even with rain,
  lasers, tons of enemies" with "some slowdown in especially heated confrontations"; **no
  hard fps figure (30 or otherwise) was verified** — see *Could not verify*. The design
  concessions are the tell: the seamless open world is **gone** ("The world wasn't a seamless
  open map anymore"), replaced by segmented platforming areas + separate flight segments.
  Sources: https://www.superphillipcentral.com/2010/04/jak-and-daxter-lost-frontier-psp-review.html?m=1 ,
  https://diffsense.com/why-jak-and-daxter-the-lost-frontier-is-better-than-you-remember-hb5 ,
  https://www.engadget.com/2009-10-07-hands-on-jak-and-daxter-the-lost-frontier.html
- **Lesson (INFERENCE):** the second data point with the same shape as Daxter — on
  handheld-class hardware, the franchise survived by *deleting the seamless world and the
  GOAL engine*, the two things that define Jak 1 technically.

### 4.3 The rest of the GOAL family

- Jak II, Jak 3, Jak X are all GOAL/PS2 and have exactly one handheld outing: the same Vita
  collection in §1 (Jak II reportedly the *best*-running of the three on Vita; Jak X never
  ported to Vita). The PS4/PS5 "ports" are **emulation**, not ports — and even on PS4 the
  emulated versions shipped with input lag, inconsistent frame rate and lag spikes (Jak
  Speedruns wiki, §1 source) — a useful calibration: Sony's own PS2 emulator on a 1.6 GHz
  x86 Jaguar + GCN console still couldn't present these games flawlessly.
- No other Naughty-Dog-engine (Kinetica/GOAL-lineage) game has ever shipped on hardware in
  the 3DS class. The Crash Bandicoot lineage (GOOL, GOAL's predecessor) reached handhelds
  only as separate, purpose-built games — same pattern as Daxter.

---

## 5. Synthesis — the realistic band, and the most honest comparator

### 5.1 What the precedent record says, in one table

| Precedent | Hardware vs New 3DS | Result for a Jak-class / PS2-class 3D game |
|---|---|---|
| Vita Jak Collection (2013) | Stronger on every axis (~2× RAM, ~6–10× GPU, OoO+NEON CPU) | **~20–30 fps unlocked, input lag, sub-native res, effects cut** |
| MGS Snake Eater 3D (2012) | Old 3DS (weaker CPU than New) | **20 fps hard cap, dips to ~15↓; New 3DS clock unlock only stabilises the 20** |
| Tales of the Abyss 3DS | Old 3DS | 60 → **30**, models simplified |
| DQ VIII 3DS | Old 3DS | **~30** — via full remake, stereo deleted, detail deleted |
| DKCR 3D | Old 3DS | 60 → **30** (2.5D, Nintendo-praised outcome) |
| Xenoblade 3D | New 3DS exclusive | **30** held — the platform's ceiling case |
| Daxter (native PSP game) | Weaker than New 3DS | **30** locked, by designing a new game around the hardware |
| OpenGOAL forks (2026) | Phones ≥ Snapdragon 865 / A12 / M2 | 60 claimed, early areas, alpha — **nothing weaker runs it at all** |

### 5.2 The realistic band for Jak 1 on New 3DS (INFERENCE, argued from the table)

- **60 fps mono (Nate's gate): no precedent supports it, and two precedents directly
  contradict it.** The Vita — stronger everywhere — managed roughly *half to a third* of 60
  with a professional team working from source. Every 60 fps original ever ported to the 3DS
  family halved to 30. There is no recorded case, commercial or homebrew, official or
  fan-made, of a PS2-class 3D game running at 60 fps on 3DS-family hardware. A 60 fps Jak 1
  on New 3DS would not be an optimisation achievement; it would be a *first in the history
  of the platform class*, achieved against the grain of the strongest available comparator.
- **The defensible planning band is 20–30 fps mono**, i.e. exactly where the entire precedent
  record clusters: ~30 fps in light areas (Sandover-class) decaying toward ~20 in heavy
  streaming/vista areas, at 400×240 mono, with Vita-style cuts (sub-original draw distance,
  reduced effects, halved textures) — and with the Vita port's *input-feel* failure as the
  specific trap to design against (fixed-timestep logic decoupled from render rate, input
  sampled at logic rate, no frame-queued double-jump). Stereo, per the prior report and the
  DQ VIII precedent (stereo deleted entirely by a commercial team), should be assumed off.
- **The one genuine counterweight** — and it should be stated fairly: the New 3DS renders
  ~96k pixels mono vs the Vita port's ~400–500k, a ~5× fill saving, and Jak 1's own LOD/VIS
  system gives a bespoke port knobs the Vita port (a PS3-port derivative on a deadline)
  may not have turned as hard. That buys back real ground on the GPU axis. It buys back
  nothing on the CPU axis (GOAL logic + VU-style vector math on an in-order ARM11 with VFP
  instead of NEON), which is the axis the OpenGOAL floor data (§3) identifies as binding:
  the weakest silicon claiming 60 *anywhere* is ~5–10× the New 3DS's CPU class.

### 5.3 The most honest comparator — argued

**The Vita Jak and Daxter Collection is the most honest comparator, and it isn't close.**
It is the *same game*, the *same engine*, ported by a *professional studio with the
original code and the original developer's cooperation*, to a *handheld*, targeting the
*same player's expectations*. Every other candidate comparator differs from the 3DS project
in a way that flatters the project: MGS3 is a different engine in a slower genre on the
*old* 3DS; Xenoblade/DKCR are different engines with Nintendo's best port studio; Daxter and
Lost Frontier aren't ports at all; the OpenGOAL phone forks run on hardware so much stronger
that they measure a different problem. The Vita port is the only precedent that answers the
actual question — "what happens when professionals port *this engine* to a handheld?" —
and its answer is: **~20–30 fps, unlocked, with input lag, on hardware stronger than the
target on every axis.** Anyone arguing for a higher band for the New 3DS port has to argue
that a homebrew team will out-execute Mass Media + Naughty Dog + Sony by enough to overcome
a multi-times hardware deficit — possible in principle (the pixel-count lever in §5.2 is
real, and Mass Media's port was a derivative of a derivative), but the burden of proof sits
there, and the precedent record gives it no support.

**Runner-up comparator (for the *floor*, not the target): MGS Snake Eater 3D with the New
3DS clock unlock** — because it is the only precedent measured on (nearly) the actual target
hardware, and its lesson is brutal and specific: when a PS2 action port is CPU/GPU-bound on
3DS, tripling the CPU clock via homebrew changed *steadiness, not tier* — 20 stayed 20.
Clock headroom does not rescue a bound engine; only redesign (DQ VIII) or a new game
(Daxter) ever changed the tier, and both of those roads lead to 30, not 60.

---

## What I could not verify

- **Any Digital Foundry frame-time analysis of the Vita Jak Collection.** DF covered the PS3
  collection and MGS3 3DS; no DF Vita-Jak piece was found. All Vita fps figures rest on
  review consensus + the speedrun wiki, not capture-tool measurement. (The DF URL for MGS3
  in the prior report — digitalfoundry.net/articles/digitalfoundry-mgs3-3ds-vs-playstation2 —
  is DF's 2011 *pre-release trailer* comparison; the "baseline 20 fps, dips below, 2D mode
  changes nothing" findings come from DF's release-period tech analysis as quoted verbatim
  in contemporary forums. The quote is multiply corroborated; the original article text was
  not retrieved directly.)
- **Any Mass Media postmortem, interview, or engineering comment on the Vita port
  specifically.** The studio's own GOAL/"dusty Naughty Dog PC" quote (§1.4) is from their
  company self-description and concerns the PS3 work; the behind-the-scenes video's contents
  are known here only through two contemporary secondhand summaries (PS2-specific coding;
  the IOP/PS1-chip audio detail). No transcript was obtained.
- **The Vita collection's exact internal resolution.** "Sub-native" is reported everywhere
  and nowhere pixel-counted in a source found; no number (e.g. 720×408) is asserted here
  because none was verified.
- **Whether the Vita port's poor performance was budget/schedule rather than hardware.**
  Multiple reviewers *allege* under-optimisation ("The port would have [deserved] better
  attention to reduce textures, view distance…"), and the PS3 version's own sub-720p
  rendering hints at a constrained programme. If Mass Media was simply rushed, the Vita
  precedent overstates the hardware's verdict — this genuinely cuts both ways and could not
  be resolved from public sources. It is the strongest available counter-argument to §5.3
  and is recorded here rather than buried.
- **Precursor performance on any specific named device, and any Snapdragon 6xx/7xx result.**
  The "~60 fps" claim has no device model, no area beyond Sandover/Geyser Rock, and no
  third-party capture attached to it in any source found.
- **Citadel/Ottsel frame rates on their weakest supported devices** (A12-class iPhones;
  any iPhone at all for Ottsel — untested on physical iPhone hardware per its own README).
- **Any OpenGOAL run on Raspberry Pi 4/5** — none found; §3.5 records the absence and the
  one speculative article, not a result.
- **A hard fps figure for The Lost Frontier (PSP)** — reviews describe steadiness/slowdown
  qualitatively only; no 30/60 figure is asserted for it in this file.
- **DQ VIII 3DS's exact frame-rate cap** — "~30" is review consensus; no measurement-grade
  source was found, and the game has no stereoscopic mode to compare against.
- **Vita-vs-New-3DS per-clock CPU multiple** — the 1.6–2× (scalar) and 4–8× (vector) figures
  in §1.5 are INFERENCE from architecture class (OoO A9 + NEON vs in-order ARM11 + VFP),
  not a benchmark of these two SoCs on a Jak-like workload; no such benchmark exists.

## Sources (all read 2026-12-03)

**Vita Jak:** Wikipedia collection summary https://en.wikipedia.org/wiki/Jak_and_Daxter_Collection ·
Destructoid https://www.destructoid.com/reviews/review-jak-and-daxter-collection-vita/ ·
Pocket Gamer https://www.pocketgamer.com/the-jak-and-daxter-trilogy/review/ ·
DigitalChumps https://digitalchumps.com/2013/06/18/jak-and-daxter-collection-2/ ·
Digital Trends https://www.digitaltrends.com/gaming/jak-and-daxter-collection-for-ps-vita-review/ ·
VGChartz https://www.vgchartz.com/article/255828/jak-and-daxter-collection-psv/ ·
Jak Speedruns wiki https://wiki.jakspeedruns.com/index.php?title=Version_Check&diff=prev&oldid=761 ·
Metacritic user reviews https://www.metacritic.com/game/jak-and-daxter-collection/user-reviews/?platform=playstation-vita&dist=positive ·
NeoGAF Vita thread https://www.neogaf.com/threads/jak-daxter-trilogy-ps-vita-june-2013-29-99-%C2%8029-99.543117/page-3 ·
Mass Media self-description https://canadianarcadian.neocities.org/Game%20Companies%20-%20M%20PAGE%20- ·
Andy Gavin interviews https://all-things-andy-gavin.com/tag/jak/ ·
GOAL https://en.wikipedia.org/wiki/Game_Oriented_Assembly_Lisp

**Vita hardware:** https://en.wikipedia.org/wiki/PlayStation_Vita ·
https://www.psdevwiki.com/vita/GPU · https://socialcompare.com/en/review/ps-vita-2000 ·
https://mygaming.co.za/news/hardware/29516-nintendo-3ds-versus-sony-ps-vita ·
https://newatlas.com/playstation-vita-nintendo-ds-buyers-guide/22545/

**PS2/Wii → 3DS:** DF MGS3 https://www.digitalfoundry.net/articles/digitalfoundry-mgs3-3ds-vs-playstation2 ·
DF 20 fps quote via https://www.neogaf.com/threads/metal-gear-solid-snake-eater-3d-yes-or-no.1090713/page-2 ·
eShopperReviews MGS3 https://eshopperreviews.com/2023/07/26/metal-gear-solid-snake-eater-3d-for-nintendo-3ds-review/ ·
HANS clock test https://gbatemp.net/threads/hans-game-compatibility-thread.400903/page-14 ·
NTR/HANS unlock test https://gbatemp.net/threads/question-snake-eater-3d-framerate-unlock.413235/latest ·
2026 MGS3D unlock patch (CLAIMED) https://gbatemp.net/threads/i-have-created-a-patch-for-metal-gear-solid-3d-that-improves-performance-and-adds-convenience-features.685151/ ·
Tales fps https://www.vintageisthenewold.com/faq/what-framerate-is-tales-of-the-abyss-3ds ·
Tales models/loads https://www.neogaf.com/threads/tales-of-the-abyss-3ds-jp-play-impressions.435502/page-3 and https://nintendoeverything.com/tales-of-the-abyss-3ds-details-rebuilt-character-models-improved-load-timesframe-rate-sequel-talk-more/ ·
DQ VIII https://www.rpgsite.net/review/5253-dragon-quest-viii-3ds-review , https://www.rpgfan.com/review/dragon-quest-viii-journey-of-the-cursed-king-2/ , https://www.nintendolife.com/news/2015/05/dragon_quest_viii_wont_support_the_3ds_consoles_autostereoscopic_display , https://www.thesixthaxis.com/2017/01/10/dragon-quest-viii-journey-of-the-cursed-king-review/ ·
DKCR 3D https://nintendoeverything.com/how-dkcr3d-came-to-be-retro-was-impressed-with-monsters-tech-abilities/ ·
Xenoblade 3D https://www.nintendolife.com/news/2015/01/first_impressions_were_really_feeling_it_with_xenoblade_chronicles_3d and https://www.neogaf.com/threads/no-jp-voice-track-in-xenoblade-chronicles-3d.998477/

**OpenGOAL floor:** FAQ https://www.opengoal.dev/docs/faq/ · Install/minimums
https://opengoal.dev/docs/usage/installation/ · Precursor
https://droidports.com/games/jak-and-daxter/ and https://droidports.com/port-types/decompilation/ ·
Precursor status scepticism https://recompsoftware.com/p/precursor-android/ · Winlator fork
https://github.com/raekwon1603/winlator_opengoal/blob/HEAD/README.md and
https://github.com/Raekwon1603/winlator_OpenGOAL/releases/tag/v1.2-opengoal · Ottsel
https://github.com/chrissotraidis/ottsel · Citadel https://github.com/soreySr/Citadel ·
Pi speculation (not a result) https://pantspantsrevolution.com/the-jak-and-daxter-pc-port-just-hit-a-major-arm64-milestone/

**Neighbours:** Daxter https://en.wikipedia.org/wiki/Daxter_(video_game) ,
https://www.neogaf.com/threads/daxter-1-more-day-gamespy-review.90268/ ,
https://www.gamespot.com/articles/daxter-e3-2005-hands-on/1100-6125733/ ,
https://www.pushsquare.com/reviews/psp/daxter · Lost Frontier
https://www.superphillipcentral.com/2010/04/jak-and-daxter-lost-frontier-psp-review.html?m=1 ,
https://diffsense.com/why-jak-and-daxter-the-lost-frontier-is-better-than-you-remember-hb5 ,
https://www.engadget.com/2009-10-07-hands-on-jak-and-daxter-the-lost-frontier.html
