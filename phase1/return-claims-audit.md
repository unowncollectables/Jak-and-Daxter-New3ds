# Jak return — claims audit (2026-12-07)

**Scope:** the arrival sequence of `RETURN-PACKAGE.md` §1/§8 steps 1–2
+ 4, executed against Grok's handover
(`~/workspace/user/files/JAK-HANDOVER-2026-12-07.md`) and the live
GitHub state of `unowncollectables/Jak-and-Daxter-New3ds`, branch
`proper-handover`. Paper only: nothing was built, pushed, or merged.
Evidence tiers follow the return package: **hardware-proven** (Nate
log/eyes on file) > **gate-proven** (host/qemu record) > **asserted**
(prose only). A claim marked VERIFIED below names its tier.

---

## 1. PROVENANCE — GitHub state, independently read

Verified 2026-12-07 via the GitHub connector (account
`unowncollectables`), not from the handover's own text:

| Handover claim | Independent read | Verdict |
|---|---|---|
| Branch `proper-handover` pushed | Branch exists; 61 commits readable head-to-root | VERIFIED |
| Head `dca1492` = Build 68 | Head is `dca1492da686c07535e22999f56b4fbfc571f772`, message "Build 68: ARMv6 8-arg call staging (A8 gate), ladder through all of game.gd (CIA 63.5.0)", authored 2026-12-07T18:36:35Z | VERIFIED |
| PR #1 open, not merged | PR #1 open, `merged: false`, head `proper-handover` @ `dca1492`, base `main` @ `9c593aa0`, updated 2026-12-07T18:38:07Z | VERIFIED |
| (context) PR is "the" handover PR | PR title/body date from Dec 6: "PROPER handover: Build 39/40 sources, ARMv6 goalc patch, local (Windows+WSL) setup, AGENTS.md … Don't merge without Nate's go-ahead." The branch kept growing under the same PR to B68 | VERIFIED, with note: the PR's own text describes B39/40; it now carries B41–B68 as well |

**No mismatch** between the handover's provenance claims and the
repo state. One framing note: the Dec 5 handover-verified head
`9c593aa0` is now simply `main`'s head and the PR's base — the
branch descends from it directly (§3).

Per-build records exist on the branch per the handover's own rules:
worklogs for B37, B38_1, B40–B47, B54, B57–B68 and test cards for
B40, B61–B68 were all present in the `phase1/` listing, and
`phase1/phase1-status.md` carries a top entry per build, B68 first.
(Worklogs for B48–B53/B55/B56 were not visible in the directory
listing as returned; the listing may be truncated, so this is
recorded as **not seen**, not as absent.)

---

## 2. CLAIMS INVENTORY

### B65 — 64-bit math, `main` linked
Commit `08160109`/`23a2a62a`/`72c5f8f2` (wide-mode milestones 1–2 +
ship) and `build65-worklog.md`; status entry: "64-bit register pairs
+ ladder to gd 281 … main-cheats is linked … 23 W64 bit-exact gate
checks pass." **VERIFIED (gate tier)** — in-repo record consistent
across commit messages, worklog, and status file.

### B66 — OpenGOAL data imports; statics 464 KiB, 32-bit fixups
Commit `e1d6b16e`: "engine/data imports (texture ids, art elts, part
groups) from goal_src at compile time; ladder gd 282-286 + retry of
16 objects (+573 forms); statics region 464 KiB (u32 fixups)."
Status file agrees (+573 forms → 4,387; syms=3734 funcs=3275).
**VERIFIED (gate tier).** BYO-ISO note: the status file records the
design decision — imports are names/index numbers from `goal_src`,
"nothing is committed and no pixels are involved" — consistent with
the handover's rule and with Nate's approval recorded there.

### B67 — deferred defines, `DEFER_DENY` ×5, statics 0x94000, types 0xA0000
Commit `a84a0407`: "deferred static/global defines, unless-alloced
unwrap, ladder to gd 291 (CIA 63.4.0)." Status file: 4,841 forms,
statics 471 KiB, types moved to 0xA0000, 5 globals denied as
"gdb-traced crashes." **VERIFIED (gate tier)** — the handover's
0x94000 figure is the B68 worklog's statement of the region the
B68 statics fit into (0x94000 = 606,208 B); the two records agree.

### B68 — 8-arg calls; ladder covers all of game.gd
`build68-worklog.md` read in full. It corroborates the handover
line for line:
- Fix shape: function value staged in a stack slot (`IR_StoreStackSlot`,
  `set_func_stack_slot`), call via `ldr r12, [sp, #off]; add r12, r10, r12; blx r12`.
- Gate: `tools/rung3/a8-tests.gc` (present in `tools/rung3/` listing),
  "A8 summary 8-arg-calls=1 PASS" against the C reference.
- Totals: **all 327 objects, 5,590 forms (+749 over B67), 1,523
  defuns, 311 gaps** — identical in handover, worklog, and status file.
- Record: `gklite/ladder-b68-stop326.json`; "replay is byte-identical"
  (worklog assertion — gate tier; the record file itself was not
  located at repo root: `gklite/` is not a root directory, so the
  path is relative to the build tree; its exact location is
  **UNVERIFIED**, its totals are corroborated by three records).
- Compiler frozen as `goalc-frozen-b68`; ladder ran on that copy.
**VERIFIED (gate tier)**, path caveat as noted.

### GK init numbers
`GK init syms=4570 funcs=3999 types=509 statics=563004 fixups=11496`
— identical in the handover and in `build68-worklog.md` ("Gate"
section), and the status file's B68 entry repeats syms/funcs/statics.
**VERIFIED (gate tier)** — this is qemu hostgate output, not a
hardware line. No hardware GK init exists yet (§5).

### CIA SHA1 `3a53bd1bedf99fa848202b4ff83d9678cecbe652`
Identical in handover, `build68-worklog.md` (with size 1,524,672 B),
and the status file's B68 entry. **VERIFIED as record-consistent.**
The CIA binary itself was not fetched or re-hashed in this audit,
so the hash is not independently recomputed — three in-repo records
agree, and the artifact-tie the return package asks for (worklog +
version + hash) is present in form.

### Qemu gate ALL-PASS shape ("23 W64 checks + A8 8-arg check")
Status file B65 entry: "23 W64 bit-exact gate checks pass"; B68
worklog: "hostgate ALL-PASS: W64 PASS, A8 PASS, and the whole
game.gd top-level runs in qemu." **VERIFIED (gate tier)** as the
gate's recorded shape for B68. Standing caveat from the return
package, unchanged: the qemu gate earned trust on the kernel line
(PROPER-1 matched hardware value-for-value); it models neither
3DS memory limits nor residency — the handover itself says so.

### Version scheme — major caps at 63, B68 = 63.5.0
Status file records the sequence in the open: B61 tmd 61.0.0,
B62 62.0.0, B63 63.0.0, B64 "CIA ver 63.1.0 (major cap)" with the
cap explained, B65 63.2.0, B66 63.3.0, B67 63.4.0, B68 63.5.0 —
exactly the handover's `63.(n−63).0` mapping. **VERIFIED.**
Consequence, stated plainly: the frozen-identity rule "build
number rides the CIA major field" is **broken by construction
from B64 on** — the major field no longer equals the build
number, and the handover's "pick a new scheme before Build 127"
is a real deadline, not a nicety. (UniqueId/title are untouched:
the status file's B51 entry re-reads TID `0004000004A4D000`.)

### Handover rules vs practice
- "Each build gets a worklog, a test card, and a top status
  entry" — held for the builds visible in the listing (§1);
  B48–B53/B55/B56 worklogs not seen (listing caveat).
- "Only send Nate builds worth hardware-testing; gate everything
  else in qemu" — B61–B68 are explicitly "batch, qemu-gated" in
  the status file; consistent.
- "Nate approves pushes/merges" — PR #1 is open and unmerged,
  its body says "Don't merge without Nate's go-ahead." Held.

---

## 3. LINEAGE — continued, not forked, not replaced

The branch's 61 commits read as one continuous history:

1. **Ghost's full history is the branch's base.** Every Ghost-era
   commit is present, from the initial commit through
   `9c593aa0` "Build 36: stale-LOD shadow swaps…" (2026-12-06),
   including `b79c0025` (Build 35 / PROPER-1) and `c1ddd674`
   (Build 33 / PROPER-0). PR #1's base is `main` @ `9c593aa0` —
   the Dec 5 handover-verified head itself.
2. **Grok's work sits directly on top**, in three bulk commits
   by "Grok Bot" — `14c67a3f` "PROPER handover: Build 39
   (PROPER-2) + Build 40 (PROPER-3 rung 3) trees, ARMv6 goalc
   patch @ acf0c39…" (Dec 6), `9e579082` "Ship Builds 41–44…",
   `81eff9b7` "Ship Builds 45–60…" (Dec 7) — followed by
   per-build commits B61–B68 (author "platinum3ds").
3. **Ghost's partial Build 37 tree survives — and was finished.**
   `phase1/spike2-b37` is on the branch, and the status file
   states it outright: Build 39 was "**developed as Build 37 in
   the tree `spike2-b37` and renamed to 39 because 38.1 is
   installed**." Its gate — the one owed at Ghost's pause —
   is recorded as run: "host gate under qemu-arm 7.2 is
   ALL-PASS 36/36: PROPER-1 regression bit-exact plus rec2,
   format-tilde, catch-form and the 3-wave soak." A Build 38.1
   (`build38_1-worklog.md`) accounts for the renumbering.
4. **What of Ghost's work survives:** all of it that was pushed.
   The harness line (B8–B36) is intact in history and, per the
   status file, kept shipping in Grok's hands (B45–B54 are
   harness builds: bottom UI, DiskBoot path). The proper line
   continued from PROPER-1 exactly where Ghost left it:
   PROPER-2 (B39, ex-b37) → PROPER-3 rung 3 (B40/B41) → the
   ladder programme (B61–B68). Tree naming (`spike2-bNN`) and
   the worklog/card/status discipline are Ghost's, continued.
   What does **not** survive is anything Ghost never pushed —
   by construction there is nothing to check it against; the
   Dec 5 local tree and the branch's `9c593aa0` base are the
   same record.

**Lineage verdict: CONTINUED.** One honest wrinkle: B41–B60
arrived in two bulk "Ship Builds" commits rather than per-build
commits, so per-build provenance inside those ranges rests on
the in-tree worklogs, not on commit granularity.

---

## 4. PROVENANCE GAPS — the uncommitted ladder edit

The handover's "Pending" section, in its own words: a gap-retry
run was interrupted, and "only an uncommitted 14-line edit to
`tools/rung3/game_ladder.py` survived (on Grok Bot's computer
only, not on GitHub)."

What this means, plainly:

- `tools/rung3/game_ladder.py` **is** committed on the branch
  (confirmed in the `tools/rung3/` listing) — in its pre-edit
  state. The B68 ladder record (`ladder-b68-stop326.json`,
  5,590/1,523/311) was produced by the committed tooling plus
  the frozen b68 goalc, and the worklog's "replay is
  byte-identical" claim is about replaying that record, which
  does not need the edit.
- The edit belonged to the **interrupted retry run**, not to
  the B68 record. So the B68 numbers are reproducible from
  what's on GitHub (modulo the frozen goalc copy living in a
  toolchain path, `$JAK_TOOLCHAIN/goalc-frozen/b68` — itself
  not in the repo; the patch that produces the compiler,
  `tools/opengoal/armv6-goalc-target.patch`, **is** committed,
  confirmed in the listing).
- What is **not** reproducible: whatever the retry run would
  have produced. Any future gap-count improvement claimed from
  that run has no artifact, no record, and no tooling state to
  audit. Until the edit is committed (or rewritten from
  description), the retry is a rumour, and the next ladder run
  starts from the committed `game_ladder.py`.
- This is the single material provenance gap in the handover,
  and the handover discloses it itself. Recommended first
  housekeeping item on return: obtain the 14-line edit (or a
  description of it) and commit it before any new ladder run,
  so the tooling state and the next record share one history.

A second, smaller gap of the same kind: `goalc-frozen-b68`
(the exact compiler binary the B68 ladder ran on) lives outside
the repo by design. The patch + `UPSTREAM_COMMIT` are committed,
so the compiler is rebuildable in principle; "rebuildable" is
weaker than "the frozen copy," and any future ladder dispute
will have to re-derive it.

---

## 5. STATE OF PLAY

### The 311 gaps, by bucket (handover §"Remaining blockers",
corroborated by `build68-worklog.md` §"Remaining blockers")

| Bucket | Count | Nature |
|---|---|---|
| Legacy gaps, stale B61-era errors | 255 | Retry with the current compiler — errors predate B65–B68's fixes; the worklog expects a `RETRY=1` sweep to recover an unknown share. Cheapest bucket, unquantified. |
| progress-pc options (`game-option` lacks `option-disabled-func`) | 8 | Corpus mismatch: base corpus uses the non-PC `progress-h`. A data/corpus decision, not a compiler gap. |
| PC-only globals never defined (`*atx*`, `*ATX-settings*`) | 11 | PC-port symbols with no definition in the PS2 corpus; defining them is a porting decision. |
| Unsupported IR — Int128Math3Asm | 6 | Compiler work (note: Ghost's exit record left "2 stubbed Int128 IR ops" in the harness-era compiler; Grok's B41 closed Int128 for the rung-3 set — these 6 are a distinct asm form). |
| Unsupported IR — 64-bit shifts ≥ 32 | 2 | Compiler work, narrow. |
| Denied globals (`*texture-pool*`, `*sp-particle-system-2d*`, `*sp-particle-system-3d*`, `*matrix-engine*`, `*backup-load-state*`) | (forms within the above totals) | Blocked on their methods compiling first — a dependency order, not five separate bugs. |
| **Total** | **311** | (5,590 forms compiled of 5,901 walked; 1,523 defuns) |

Plus the standing width caveat, in the handover's words:
"64-bit function args and returns are still 32-bit" — the
compiled corpus is not yet ABI-complete even where it compiles.

### The B68 hardware boot test — the pending first receipt

No Grok-era build past B58 has a hardware verdict in the record
(B57 "ARM KERNEL PASS on hardware" and B58 "Hardware PASS" are
filed in the status file; B61–B68 are qemu-gated batches). The
B68 boot test is therefore the first hardware receipt for the
entire ladder programme. The handover's own good/bad lines,
quoted:

> Good = `BOOT verdict=DISPLAY-LOOP-LINKED`, `dropped=0`, clean
> EXIT, statics != 0. Bad = `GK BAD statics image`, freeze or
> crash.

And its own risk note: "first full-GAME image, ~45% bigger;
qemu doesn't model 3DS memory limits." Until this runs, every
B61–B68 claim — including the GK init line — is gate-tier.

### Roadmap distance to visible output

The handover's roadmap, in its own batch estimates: finish GAME
gaps (1–2 batches) → level loading from the user's DGOs (5–10)
→ call play/display-loop (2–4; "first build that's really worth
testing") → renderer bridge to citro3d (5–10). Honest reading:
**no visible game output exists yet on the proper line** — the
display loop is *linked* (B64) but, in the status file's B64
words, "nothing called." The distance from B68 to a first
visible proper-line frame is the roadmap's steps 2–3 at
minimum (roughly 7–14 of Grok's ~1-hour batches), with step 1's
255-gap retry sweep an unknown multiplier on everything after
it, and the renderer bridge (step 4) beyond that. The harness
line remains the only Jak surface that has ever shown the game
on hardware.

---

## 6. REGISTRY SWEEP — what the gk-lite/goalc architecture touches

Against `RETURN-PACKAGE.md` §5's map (Ghost-era cells) and the
surfaces Grok's line actually added:

- **Acquitted / untouched by construction:** the proper line is
  a single-threaded kernel + compiled GOAL under one process —
  no parallel load workers (class 85's shape has no surface),
  no Witness client (classes 81–84 remain pre-answered by the
  adoption spec, still unimplemented), no combined title
  (class 79's audit stays conditional), no audio or save system
  in B39–B68's scope (classes 49/52/58 family gain no surface —
  the denied `*backup-load-state*` global is a name in the
  corpus, not a save implementation).
- **Touched — class 1 / ABI family (transpiled-GOAL linking):**
  this is the proper line's entire substance, and Grok extended
  it (8-arg staging, 64-bit wide mode). The return package named
  this surface as a re-open trigger; the B68 worklog's own
  caveat (64-bit args/returns still 32-bit) is the live edge.
  Any future "it links" claim needs the §1.2 standard.
- **Touched — class 42 (colour):** Grok ran a dedicated colour
  lane (B42–B44) *on the harness line*. Its filed verdict
  (status file, Dec 6): the framebuffer leg "convicted base-
  level ETC1 decode" for the known-answer panels (ETC1 ~52%
  clear vs RGBA8 twins 8.8% at 1:1), mip acquitted both ways —
  and the eyes leg is still owed ("Awaiting one photo", "no
  photo came"). Two cautions: (a) this convicts a *panel/probe*
  mechanism; it does not address Ghost's Dec 6 bake conviction
  (hue/brightness of the world), which stands untouched — the
  two results are about different slices and neither closes
  class 42; (b) per §1.2 the FB-leg number is stronger than
  CPU-side SELF numbers but the class does not close without
  Nate's eyes. Registry cell 42 was already flagged stale; it
  now needs both corrections recorded, from verdicts, when the
  colour build runs.
- **Touched — class 80 (bottom-UI frame-open):** the
  ABSENT-by-structure cell expired in Grok's tenure. B45
  "replaces the bottom console with the shared UI
  composition"; B46 records B45's bottom-only
  `gfxScreenSwapBuffers` desyncing GSP from C3D (the class's
  failure shape, on file); B51's recorded end state draws the
  bottom menu "on a bottom C3D target in the same frame as the
  top. No bottom GSP swap." The §1.4 re-audit is owed against
  the current tree before this cell is re-graded.
- **Touched — class 44 (exit teardown):** B68's pending boot
  test names "clean EXIT" as a good line; B40/B41 hardware
  verdicts record clean EXITs on the proper line. The parked
  (HOME) branch remains untested, as at Ghost's exit.
- **Touched — class 16 (silent load failure):** the gk-lite
  boot path names its failures (`GK BAD statics image` is a
  designed bad line, `BOOT verdict=` a designed good one) —
  the named-failure discipline PROPER-1 introduced is carried
  through the ladder line, on the record.
- **Class 67 (failure-log retention):** the status file files
  hardware logs per build (`hw-logs/buildNN-log.txt` for B40,
  B41, B43, B57…), consistent with retention working; the
  registry cell conflict noted in the return package is
  resolvable in retention's favour once the returned code is
  read — this audit did not read it.

Everything else in Jak's column stands as the return package
left it until the §1.4 sweep reads the returned code.

---

## Bottom line

The handover is an honest document. Its provenance claims check
out exactly (head, PR, base), its B65–B68 numbers are consistent
across handover, worklogs, commits, and the status file, and its
one material gap — the uncommitted ladder edit — is disclosed
in its own text. What Grok shipped is a **continuation** of
Ghost's programme that finished PROPER-2, closed rung 3 on
hardware (B40/B41 verdicts), and then ran a compiler/ladder
programme whose entire output is, so far, **gate-tier**: the
B68 hardware boot test is the receipt everything since B58 is
waiting on. Nothing in the record contradicts the handover;
nothing in the record yet promotes B61–B68 above qemu.

*Audit prepared Dec 7, 2026. Paper only — no builds run, no
code changed, nothing pushed or merged.*
