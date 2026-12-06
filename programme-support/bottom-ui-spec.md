# Bottom-Screen UI — Shared Design Spec (Sam / Jedi Knight / Jak)

**Status:** design spec, Dec 4, 2026. Nate's steer: the bottom screens get a
*"clean little bottom screen UI"* — not dead weight, not a console. This
refines the quiet-screens rule (no on-screen verbose; full logs live in the
SD files only) into a designed surface.

**The parity rule** (mirrors Nate's Pokémon menu-parity rule): ONE layout,
ONE feel, across all three ports. Only colours differ. Any port that needs a
region another port doesn't have *reserves the slot* instead of omitting
it, so the three screens always read as siblings.

Mocks (loading state, one per game, rendered with the icon pass's route —
PIL + system DejaVu, code-built, no game art):
`bottom-ui/mock-sam-loading.png`, `bottom-ui/mock-jk-loading.png`,
`bottom-ui/mock-jak-loading.png`. Generator: `build_bottom_ui_mocks.py`.

---

## 1. The grid (320×240 native, renderer-agnostic)

All coordinates in panel pixels. Every port implements these regions with
its own renderer (Sam: its bottom-target draw path; JK: the GL layer; Jak:
the harness's bottom surface when it lands — see §6).

```
 0        16                                    304       320
  +--------------------------------------------------------+
  | HEADER (y 8..38)                                       |  y=0
  |  WORDMARK (left, accent)          build tag (right,dim)|
  | RULE (y 40..42, accent, full content width)            |
  +--------------------------------------------------------+  y=48
  | STATE BLOCK (y 48..208)                                |
  |  kicker (small caps label, dim)                        |
  |  headline (large, ink)                                 |
  |  subline (regular, dim)                                |
  |  ... state-specific content (§3) ...                   |
  |                                                        |
  |  QUIET ZONE: in menu/idle and in-game states this      |
  |  block is EMPTY except where a state table says so.    |
  +--------------------------------------------------------+  y=208
  | STATUS STRIP (y 216..240, black band, full bleed)      |
  |  ● status text (left)              [ TOGGLE ] (right)  |
  +--------------------------------------------------------+  y=240
```

- Content margin: 16 px left/right everywhere. Nothing touches the panel
  edge except the background gradient and the status strip.
- The status strip is the ONLY always-on element. It is present in every
  state of every port, with the same height (24 px), same black, same
  dot + text on the left, same toggle slot on the right.

## 2. Tokens

### Type (weights/sizes are the contract; the face is each renderer's
nearest bold/regular sans — DejaVu Sans is the reference rendering)
| Role | Weight | Size | Tracking | Used for |
|---|---|---|---|---|
| Wordmark | Bold | 15 px | +0.5 px | game name, header |
| Headline | Bold | 17 px | 0 | stage / activity headline |
| Percent | Bold | 13 px | 0 | bar percentage |
| Counter value | Bold | 13 px | 0 | counts row values |
| Body / status | Regular | 10 px | 0 | subline, status strip text |
| Kicker / counter label | Bold | 8–9 px | +1 px, UPPERCASE | "LOADING", counter labels |
| Build tag | Regular | 9 px | 0 | header right |

### Colour (per game — the ONLY thing that changes)
Background is a vertical gradient, wordmark/pips in the accent gradient,
exactly as the approved HOME icons.

| Token | Serious Sam | Jedi Knight | Jak and Daxter |
|---|---|---|---|
| bg top | `#100F12` | `#040610` | `#042829` |
| bg bottom | `#220E0A` | `#09102C` | `#065442` |
| accent (primary) | gold `#FFD02E` | saber blue `#57B6FF` | eco orange `#FF8A2A` |
| accent 2 | orange `#FF8C14` | silver `#9FB4D8` | gold `#FFD23E` |
| ink (primary text) | `#F5EEE4` | `#F0F4FA` | `#EEF8F4` |
| dim (secondary text) | `#A8948A` | `#8C98AF` | `#96B9AC` |
| bar track | bg-bottom lightened ~15% | same rule | same rule |
| status strip | `#000000` (all three) | `#000000` | `#000000` |

Accent gradient for the wordmark: accent → accent 2, top to bottom
(Sam: gold→orange; JK: white→silver with blue reserved for the rule/bar;
Jak: gold→orange over the teal field) — as rendered in the icon sources
(`icons/build_icons.py` is the colour authority if this table and the
icons ever disagree).

## 3. State tables

### 3.0 Shared states (all three ports, identical composition)

| State | Header | State block | Status strip |
|---|---|---|---|
| **Boot** | wordmark + build tag | kicker `STARTING`; headline = port name; subline = data check result ("Data found: The First & Second Encounters" / "No data found — see top screen") | ● `Starting…` |
| **Loading** | wordmark + build tag | kicker `LOADING`; headline = current stage in plain words; subline = what's loading (level/map name); **progress bar** (§3.1); **counts row** (§3.2) | ● `Loading <thing>` |
| **Menu / idle** | wordmark + build tag | EMPTY (quiet zone) | ● one live status line = current activity ("Main menu", "Paused", "In the last episode") |
| **In-game** | — (header retires) | EMPTY | ● status line only (current activity/place). **Argued minimal:** the bottom screen's job in game is to *not compete* with the top screen. No header, no counters, no clocks during play — a single quiet line that changes when the activity changes. Anything richer belongs to pause/menu states, where the same layout returns. |
| **Paused** | wordmark + build tag | kicker `PAUSED`; headline = place/level name; subline = session fact (time in level, if truthful) | ● `Paused` |

Rule for every state: **no scrolling text, no log lines, no numbers that
aren't in the state table.** If a number isn't truthful (no real counter
behind it), it doesn't render — an honest stage line beats a fake percent.

### 3.1 Progress bar
- Geometry: x 16..272, y 128, height 10, fully rounded ends; percentage
  right-aligned at x 304, vertically centred on the bar.
- Fill = accent (solid). Track = lightened bg (token above).
- The bar is **monotonic within a stage** and driven by the same counters
  the port's load-timing logs use. Where a stage has no countable work,
  show the stage headline + an indeterminate *pulse* on the status dot —
  never an invented percentage.
- Stage changes reset the bar; the headline names the new stage in the
  same frame (no frame shows a new stage with the old stage's full bar).

### 3.2 Counts row
- Up to three counters, columns at x 16 / 116 / 216: kicker label above,
  value below (`n / total`, `DONE`, or a size/time where that's the
  truthful unit). Same slots in every port; a port with fewer counters
  leaves trailing slots empty — never reflows the ones it has.

### 3.3 Per-port state inventory

**Serious Sam (combined title)**
| State | Headline / content |
|---|---|
| Boot | as shared; subline reports which data roots were found (TFE / TSE / both) |
| Selector-adjacent transition | kicker `LOADING`; headline = chosen game ("The Second Encounter"); bar driven by engine init + first load — this closes the dead gap Nate hit after picking a game in B20 |
| Loading (in-game loads) | stage line + counts from the load pipeline: ENTITIES `n / 1,585`-style, TEXTURES, TIME (elapsed, from LOADTIMER's counters) |
| In-game | status line only |
| **Touch surface (TOGGLE)** | §4 — Sam is the port where the swapped surface exists first |

**Jedi Knight (M5 line)**
| State | Headline / content |
|---|---|
| Boot | as shared |
| Menu | status line `Main menu` — this REPLACES the live console wholesale |
| Map load | kicker `LOADING`; headline `Loading map`; subline = map name; counts: BSP (`DONE`/—), ENTITIES `n / total`, ZONE (MB, from the zone accounting) — the three facts the M5 rungs already log |
| In-game | status line = current map/area name |
| Toggle slot | reserved (§4); swapped surface arrives later |

**Jak (harness)**
| State | Headline / content |
|---|---|
| Boot | as shared |
| Level load | kicker `LOADING`; headline `Loading level`; subline = level + phase ("geometry window", "cast"); counts: TILES `n / total`, TEXTURES, CAST `n / n` — the counters B22–B26 already print |
| Probe | the TEXPROBE panel labels live in the state block as a static legend (panel number → what it should look like) while the probe shows on top; labels are functional UI, not verbose |
| In-game / flight | status line = level name; during bench flights the status line may carry the bench stage (that's the harness's current activity, so it's the honest line) |
| Reserved | the state block is the reserved region for the "extra good" flat-mode bottom use (map / status pages) — reserved in layout now, designed when the GOAL camera lands; nothing ships there before then |
| Toggle slot | reserved (§4) |

## 4. The toggle affordance (shared slot, per-game function)

Nate's refinement (Dec 4, 2026): Sam's touch keyboard/mouse is not a
separate mode bolted on — it is a **toggle on this UI** that swaps the
whole bottom surface, and the same toggle swaps back.

- **Placement:** the right end of the status strip, in EVERY state,
  every port. Slot: x 240..304, y 219..237 (the strip's right cell).
  It never moves, never resizes, and is drawn in every state — a user
  who learns it in one game finds it in all three.
- **Appearance:** a pill outline in accent (1 px stroke, radius 7),
  label `KEYS` in Bold 9 px accent, centred in the pill. In the OFF
  state the pill is outline-only; in the ON state (surface swapped) the
  pill fills with accent and its label turns bg-dark, and the label
  reads `BACK`. Same slot, same pill — state is readable at a glance.
- **Behaviour (Sam):** tapping the pill swaps the entire bottom surface
  to the keyboard+mouse surface (built by the touch-controls crew) and
  back. The swapped surface keeps THIS spec's frame: same background
  gradient, same status strip at the bottom with the pill in the ON
  state — the keyboard lives in the state block's rectangle
  (y 8..208, full content width) so the swap reads as the same screen
  changing its page, not a different app. A pad-combo equivalent may
  exist for convenience but the visible affordance is the contract.
- **JK / Jak:** the slot is RESERVED — drawn as the same pill, dim
  (dim token, no fill) and inert, until their swapped surfaces are
  designed. Parity of layout, per-game function: the affordance is
  visibly *there* in the same place in all three, live only where the
  surface behind it exists. When JK/Jak get theirs, the pill goes
  accent-bright with no layout change anywhere.

## 5. Redraw discipline (performance is a design requirement)

Nate's suspicion — the old consoles likely cost frame rate and RAM — is
treated as a requirement, not a worry:

1. **Static elements are rendered once** into a cached surface per state
   (background gradient, header, rule, labels). A state change rebuilds
   the cache; a frame never re-renders text that didn't change.
2. **Redraw on change only.** The dynamic set is exactly: status text,
   stage headline, bar fill width, percentage, counter values, the
   status dot. A frame in which none changed draws NOTHING to the
   bottom target — no present, no transfer.
3. **Coalescing:** during loads, dynamic updates coalesce to at most
   ~10 Hz (bar/counters) regardless of how often the counters tick;
   the status line changes on activity change only.
4. **In-game:** the bottom surface is one cached image + the status
   line. Expected cost after the first frame: zero draws in the steady
   state. If a port's renderer can't skip the transfer, it transfers
   the cached surface only — it never re-executes layout.
5. **No per-frame string formatting** anywhere in this UI: counters
   format on change, into fixed buffers.
6. The UI owns no allocations in its steady state; its total footprint
   is the cached surface(s) + the dynamic glyphs — budget: one
   320×240 surface per state, states cached lazily, at most two alive.

## 6. Per-port integration notes

- **Sam — Build 21 owns load presentation now.** Adopt immediately:
  the loading composition (§3.1/§3.2 with ENTITIES/TEXTURES/TIME), the
  selector-transition loading state (already a B21 fold-in — this spec
  is its visual target), the status strip with the toggle slot drawn
  live (the touch surface integrates into §4's frame when the
  touch-controls crew lands it). The in-game minimal state and the
  cached-redraw discipline ride the same work; nothing in B21 should
  ship a bottom surface that redraws per frame.
- **JK — M5 rung 1** replaces the live console with the status-line
  variant: header + quiet zone + status strip, toggle slot drawn
  reserved/dim. The map-load composition (§3.3) lands with the rung
  that first loads a map through the client's own path (rung 1's card
  already reads its status from the log; the bottom UI shows the same
  three counters). DEMOTECHK/CENSUS-class data stays in the log file —
  none of it ever renders here.
- **Jak — rides the next UI-facing build** (the audit's unlock #9
  lane): the harness's `consoleInit` bottom text is replaced by this
  composition — load stages become the loading state, the probe legend
  takes the state block during TEXPROBE, and the status strip + 
  reserved toggle ship in the same pass. Until then the current
  text bottom is grandfathered, not extended: no new on-screen text
  gets added to it.

## 7. Non-goals
- No game art, no extracted assets — wordmark typography only, same
  rule as the icons.
- No settings/options screens in this surface (the Pokémon ports'
  L+R+Y menu is a different programme's pattern; these three keep
  their own conventions).
- No notifications, toasts, or popups over the state block. If it
  isn't in a state table, it doesn't appear.
