# Art-Group Census Prediction — Samos (`sage-ag`) + Jak / Daxter identification

**Lane:** census-prediction, Jak 1 New 3DS port, art-group spike.
**Method:** predicted **from the GOAL sources alone** (no binary read), so the lead can
reconcile prediction vs. extracted reality exactly, as was done for tfrag / tie / shrub / merc.
**Source tree (read-only):** `~/workspace/research_notes/jak-deep/downloads/jak-project/goal_src/jak1/`
All citations below are `file:line` relative to that tree unless a full path is given.

---

## 1. `sage-ag` — predicted element table

Source: `engine/data/art-elts.gc:1859-1866` — eight `def-art-elt` lines, indices **0–7, contiguous,
no gaps**. Predicted `art-group.length` = **8**.

Type column is inferred from the element-name suffix, which is how the engine types these
elements everywhere in the sources:

- `-jg` → `art-joint-geo` — `engine/data/art-h.gc:138-140`: `(deftype art-joint-geo (art-element) ((data joint :dynamic)))`
- `-mg` → `merc-ctrl` — `engine/gfx/merc/merc-h.gc:239`: `(deftype merc-ctrl (art-element) …)`
- `-ja` → `art-joint-anim` — `engine/data/art-h.gc:112-123`: `(deftype art-joint-anim (art-element) … (frames joint-anim-compressed-control) (data joint-anim-compressed :dynamic))`

Container types, for what the binary should contain: `art` at `engine/data/art-h.gc:91`,
`art-element` at `engine/data/art-h.gc:102`, `art-group` at `engine/data/art-h.gc:125-131`
(`(data art-element :dynamic :offset 32)` — i.e. the element pointer array starts at byte offset 32).

| Index | Element name | Predicted type |
|---|---|---|
| 0 | `sage-lod0-jg` | `art-joint-geo` |
| 1 | `sage-lod0-mg` | `merc-ctrl` |
| 2 | `sage-shadow-mg` | `merc-ctrl` |
| 3 | `sage-idle-cannon-ja` | `art-joint-anim` |
| 4 | `sage-idle-ecorocks-breathe-ja` | `art-joint-anim` |
| 5 | `sage-idle-ecorocks-peer-ja` | `art-joint-anim` |
| 6 | `sage-idle-levitate-ja` | `art-joint-anim` |
| 7 | `sage-idle-levitate-backward-ja` | `art-joint-anim` |

**Notable absences (predictions, not oversights):**

- **No `sage-lod1-mg`.** Unlike `bluesage-ag`, `redsage-ag`, `yellowsage-ag` and `sagesail-ag`
  (which all list a lod1, some a lod2), `sage-ag` has exactly one mesh LOD plus the shadow mesh.
  An extractor that reports a lod1 for sage has found the wrong group.
- No other `-ja` elements belong to `sage-ag`. The similarly named groups are **separate art
  groups** and must not be merged in: `sage-bluehut-ag` (`art-elts.gc:1867-1872`, 5 elements),
  `sage-village3-ag` (`art-elts.gc:1873-1876`, 4 elements), `sagesail-ag` (`art-elts.gc:1877-1881`).

**Corroboration inside the sources:** `levels/village1/sage.gc:330-334` (`get-art-elem`) indexes
`(-> this draw art-group data N)` with N ∈ {3, 4, 6, 7} — exactly the four non-default `-ja`
slots above (3 = cannon, 4 = ecorocks-breathe default, 6 = levitate, 7 = levitate-backward),
and `sage.gc:369-370` special-cases the breathe → peer (index 5) transition. Consistent.

---

## 2. `sage-lod0-jg` — predicted joint table

Source: `engine/data/joint-nodes.gc` — the `def-joint-node sage-lod0-jg` entries, scattered
through the file in decompiler order (the block runs from line 2759 to line 2832, interleaved /
out of numeric order). Sorted by their explicit number argument they give a **complete,
gap-free 1–74** sequence.

**Predicted joint count: 74.**
**First three:** #1 `align`, #2 `prejoint`, #3 `main`.
**Last:** #74 `belly`.
(In the binary, `joint.number` is expected to be the 0-based form, i.e. source number − 1;
the `joint` type itself is `engine/anim/mspace-h.gc:19-23`:
`((name string) (number int32) (parent joint) (bind-pose matrix :inline))`.)

| joint-nodes # (1-based) | predicted binary `number` (0-based) | name |
|---|---|---|
| 1 | 0 | align |
| 2 | 1 | prejoint |
| 3 | 2 | main |
| 4 | 3 | chest |
| 5 | 4 | head |
| 6 | 5 | headLog |
| 7 | 6 | Llog |
| 8 | 7 | Rlog |
| 9 | 8 | LhairBASE |
| 10 | 9 | Lhair |
| 11 | 10 | LearBASE |
| 12 | 11 | LearMID |
| 13 | 12 | RearBASE |
| 14 | 13 | RearMID |
| 15 | 14 | beard_lip |
| 16 | 15 | beard |
| 17 | 16 | Lshoulder |
| 18 | 17 | Lelbow |
| 19 | 18 | Lhand |
| 20 | 19 | Rshoulder |
| 21 | 20 | Relbow |
| 22 | 21 | Rhand |
| 23 | 22 | RthumbA |
| 24 | 23 | RindexA |
| 25 | 24 | RindexB |
| 26 | 25 | RpinkyA |
| 27 | 26 | RpinkyB |
| 28 | 27 | hips |
| 29 | 28 | Lthigh |
| 30 | 29 | Lknee |
| 31 | 30 | Lankle |
| 32 | 31 | Rthigh |
| 33 | 32 | Rknee |
| 34 | 33 | Rankle |
| 35 | 34 | staffMAIN |
| 36 | 35 | staffUpA |
| 37 | 36 | staffDownA |
| 38 | 37 | staffDownB |
| 39 | 38 | staffBOTTOM |
| 40 | 39 | camera |
| 41 | 40 | cameraB |
| 42 | 41 | BIRDfeet1 |
| 43 | 42 | BIRD1 |
| 44 | 43 | BIRDhead1 |
| 45 | 44 | BIRDR1 |
| 46 | 45 | BIRDL1 |
| 47 | 46 | ponytailBASE |
| 48 | 47 | ponytailMID |
| 49 | 48 | LthumbA |
| 50 | 49 | LthumbB |
| 51 | 50 | LthumbC |
| 52 | 51 | LindexA |
| 53 | 52 | LindexB |
| 54 | 53 | LmiddleA |
| 55 | 54 | LmiddleB |
| 56 | 55 | LringA |
| 57 | 56 | LringB |
| 58 | 57 | LpinkyA |
| 59 | 58 | LpinkyB |
| 60 | 59 | RthumbB |
| 61 | 60 | RthumbC |
| 62 | 61 | RmiddleA |
| 63 | 62 | RmiddleB |
| 64 | 63 | RringA |
| 65 | 64 | RringB |
| 66 | 65 | Lfootball |
| 67 | 66 | Ltoes |
| 68 | 67 | Lbigtoe |
| 69 | 68 | Lball |
| 70 | 69 | Rfootball |
| 71 | 70 | Rtoes |
| 72 | 71 | Rbigtoe |
| 73 | 72 | Rball |
| 74 | 73 | belly |

**Parent-structure caveat (important):** the sources give joint **names and numbers only**.
`def-joint-node` carries no parent information, and no other source file in this tree states
sage's joint parents. **Parents, bind poses, and the tree shape come only from the binary**
(the `parent` pointer and inline `bind-pose` matrix of each `joint` in the extracted
`sage-lod0-jg`). Any parent hierarchy the extractor reports is *new information*, not a
reconciliation failure — but the name/number sequence above must match exactly.

Identical joint name/number sets exist for the sibling skeletons `sage-bluehut-lod0-jg`
(`joint-nodes.gc:453-526` region) and `sage-village3-lod0-jg` (`joint-nodes.gc:23-96` region) —
same 74 names, same numbers. Do not let an extractor keyed by joint names alone confuse the
three; they are distinguished by their art group / jgeo name.

---

## 3. Sage — full predicted anim list

All `-ja` elements of `sage-ag`, from `engine/data/art-elts.gc:1862-1866`. **Count: 5.**

| Index in `sage-ag` | Anim element name | Note |
|---|---|---|
| 3 | `sage-idle-cannon-ja` | |
| 4 | `sage-idle-ecorocks-breathe-ja` | **★ DEFAULT / janim** (see below) |
| 5 | `sage-idle-ecorocks-peer-ja` | played after breathe completes, `sage.gc:369-373` |
| 6 | `sage-idle-levitate-ja` | |
| 7 | `sage-idle-levitate-backward-ja` | |

**Default idle:** `sage-idle-ecorocks-breathe-ja`, per the skeleton group in
`levels/village1/sage.gc:13-19`:

```lisp
(defskelgroup *sage-sg*
  sage                                ;; art-group name  -> "sage-ag"
  sage-lod0-jg                        ;; jgeo
  sage-idle-ecorocks-breathe-ja      ;; janim (default anim)
  ((sage-lod0-mg (meters 999999)))   ;; mgeo LODs: lod0 only
  :bounds (static-spherem 0 0 0 2.5)
  :shadow sage-shadow-mg)
```

(The `defskelgroup` argument order — art-name, joint-geom, joint-anim, lods — is defined by the
macro at `engine/data/art-h.gc:288`. The skeleton-group layout it fills is
`engine/data/art-h.gc:143-158`: `art-group-name`, `jgeo`, `janim`, `bounds`, `mgeo int16 4`,
`max-lod`, `lod-dist`, `shadow`, …)

Sage's cinematic / spool anims (`sage-introduction-*`, `sage-intro-sequence-*`,
`sage-reminder-*` in `sage.gc`) are **not** art-group elements — they are `spool-anim`s loaded
separately and are **not** predicted to appear inside `sage-ag`.

---

## 4. Jak (and Daxter) — identification

### 4.1 Jak is `eichar` — there is no `jak-ag` / `*jak-sg*` for the player

Searching the whole tree for `*jak-sg*`, `jak-ag`, `jak-lod0-jg` finds **nothing for the player
character**. The only `jak-*` art group is `jak-white-ag` (`art-elts.gc:1034-1036`, 3 elements:
`jak-white-lod0-jg`, `jak-white-lod0-mg`, `jak-white-idle-ja`), the final-boss variant defined
by `*jak-white-sg*` at `levels/finalboss/sage-finalboss.gc:18-23` — a different character state,
not the player.

The player's skeleton group uses the legacy/internal name **`eichar`**:

| Fact | Value | Source |
|---|---|---|
| Skeleton group | `*jchar-sg*` | `engine/target/target-util.gc:12` |
| Art group name | **`eichar-ag`** (art-name argument `eichar`) | `engine/target/target-util.gc:13` + `defskelgroup` macro, `engine/data/art-h.gc:288,303` |
| jgeo (jg) name | `eichar-lod0-jg` — element index 0 | `engine/target/target-util.gc:14`; `art-elts.gc:586` |
| Default anim (janim) | **none — `-1`** (no default janim in the skeleton group) | `engine/target/target-util.gc:15` |
| mgeo | `eichar-lod0-mg` (index 1), `(meters 999999)` | `engine/target/target-util.gc:16`; `art-elts.gc:587` |
| Shadow | `eichar-shadow-mg` (index 2) | `engine/target/target-util.gc:19`; `art-elts.gc:588` |
| Art-group size | **156 named elements** in `art-elts.gc`, with sparse indices spanning **0–211** (156 unique indices, no duplicates — so the binary group is expected to be sized to max-index+1 = 212 slots with unnamed gaps, unlike sage's dense 0–7) | `engine/data/art-elts.gc:586-741` (first–last `eichar-ag` lines in file order) |
| Joint count (context) | 83 `def-joint-node eichar-lod0-jg` entries | `engine/data/joint-nodes.gc` |
| **Carrying bundle** | **`GAME.CGO`** — `"eichar-ag.go"` is listed in the GAME bundle manifest | `dgos/game.gd:326` (bundle header `("GAME.CGO" …` at `dgos/game.gd:1`) |
| Build/object tags (corroboration) | `["eichar-ag", "eichar", 4, ["GAME", "ART"], "levels/common"]` | `build/all_objs.json` |
| Defining file's own bundles | `(bundles "ENGINE.CGO" "GAME.CGO")` — this is the *code* file's bundle declaration, **not** the art carrier; the art carrier verdict rests on `dgos/game.gd` | `engine/target/target-util.gc:3` |

So: **to extract Jak, open `GAME.CGO` and look for `eichar-ag`** — not any file named "jak".

### 4.2 Daxter is a separate group: `sidekick-ag`

Daxter's art group **is separate** from Jak's:

| Fact | Value | Source |
|---|---|---|
| Skeleton group | `*sidekick-sg*` | `engine/target/sidekick.gc:145` |
| Art group name | **`sidekick-ag`** (art-name argument `sidekick`) | `engine/target/sidekick.gc:146` |
| jgeo (jg) name | `sidekick-lod0-jg` — element index 0 | `engine/target/sidekick.gc:147`; `art-elts.gc:1952` |
| Default anim (janim) | **none — `-1`** | `engine/target/sidekick.gc:148` |
| mgeo | `sidekick-lod0-mg` (index 1), `(meters 999999)` | `engine/target/sidekick.gc:149`; `art-elts.gc:1953` |
| Shadow | `sidekick-shadow-mg` (index 2) | `engine/target/sidekick.gc:152`; `art-elts.gc:1954` |
| Joint count (context) | 49 `def-joint-node sidekick-lod0-jg` entries | `engine/data/joint-nodes.gc` |
| **Carrying bundle** | **`GAME.CGO`** — `"sidekick-ag.go"` immediately follows `eichar-ag.go` | `dgos/game.gd:327` |
| Build/object tags (corroboration) | `["sidekick-ag", "sidekick", 4, ["GAME", "ART"], "levels/common"]` | `build/all_objs.json` |
| Defining file's own bundles | `(bundles "ENGINE.CGO" "GAME.CGO")` | `engine/target/sidekick.gc:3` |

### 4.3 Sage's carrier (for completeness)

| Fact | Value | Source |
|---|---|---|
| Art group name | `sage-ag` | `levels/village1/sage.gc:13-15` (art-name `sage`, jgeo `sage-lod0-jg`) |
| **Carrying bundle** | **`VI1.DGO`** | `levels/village1/sage.gc:3` `(bundles "VI1.DGO")`; corroborated by `dgos/vi1.gd:44` (`"sage-ag.go"` in the `VI1.DGO` manifest, header `dgos/vi1.gd:1`) and `build/all_objs.json`: `["sage-ag", "sage", 4, ["VI1"], "levels/village1"]` |

---

## 5. Reconciliation checklist

### MUST match the binary exactly (source-predicted — a mismatch is an extractor bug or a wrong file)

- [ ] Art group name string: `sage-ag`
- [ ] Element count: **8** (`art-group.length` == 8)
- [ ] Element names **and order**: indices 0–7 exactly as in §1
  (`sage-lod0-jg`, `sage-lod0-mg`, `sage-shadow-mg`, `sage-idle-cannon-ja`,
  `sage-idle-ecorocks-breathe-ja`, `sage-idle-ecorocks-peer-ja`, `sage-idle-levitate-ja`,
  `sage-idle-levitate-backward-ja`)
- [ ] Element types: index 0 = `art-joint-geo`; indices 1–2 = `merc-ctrl`; indices 3–7 = `art-joint-anim`
- [ ] **No** `sage-lod1-mg` element anywhere in the group
- [ ] Joint count in `sage-lod0-jg`: **74**
- [ ] Joint names **and numbers**: the full 1–74 sequence in §2, first three
  `align` / `prejoint` / `main`, last `belly` (binary `number` expected 0-based: 0–73)
- [ ] Anim name set: exactly the 5 names in §3, at group indices 3–7
- [ ] Carrier: `sage-ag` is found in **VI1.DGO**; `eichar-ag` and `sidekick-ag` are found in **GAME.CGO**

### Sources CANNOT predict (binary-only — these are new information, not checkable against sources)

- Frame counts / frame data of any `art-joint-anim` (`joint-anim-compressed` payloads)
- QWC sizes, byte sizes, and file offsets of any element or of the group as a whole
- Joint **parent** links and the joint tree shape (see caveat in §2)
- Joint **bind-pose** matrices
- Merc geometry payloads: vertex/index counts, strip data, texture page indices inside the two `merc-ctrl`s
- Eye-anim / blerc data inside the `-ja` elements (`art-joint-anim` fields at `art-h.gc:112-123`)
- The binary's exact type-tag values / vtable identities used to distinguish element types on disk
  (sources predict the *class* per element, not the numeric tag encoding)

### Gaps / honest "not in sources"

- **Jak has no named default janim in the sources** — `*jchar-sg*` literally passes `-1`
  (`target-util.gc:15`). Which anim the player starts in is decided by target state code at
  runtime, not by the skeleton group. Not guessable from these sources.
- Same for Daxter: `*sidekick-sg*` janim is `-1` (`sidekick.gc:148`).
- No source in this tree states sage's joint parents (see §2 caveat).
