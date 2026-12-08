# Build 69 integration — DGO linker (apply inside spike2-b69)

**Status: NOT APPLIED.** The returned tree (`returned/`, the local
clone of `proper-handover` @ `dca1492`) failed an execution-risk
check when cloned; per the security notice it was read as plain
text only — nothing in it was run, built, or edited, and no git
commands were run inside it. The implementation therefore lives
next door (`phase1/dgo-linker/gklite_dgo.{c,h}`) and was proven
on the host against a stub of gklite's API surface (see the
report). Applying this integration requires Nate's go-ahead to
work in the cloned tree. Once given, the steps are:

## 1. New tree (house rule: copy the last shipped tree)

```
cp -r phase1/spike2-b68 phase1/spike2-b69     # inside the returned tree
cp <ghost-tree>/phase1/dgo-linker/gklite_dgo.c  phase1/spike2-b69/source/
cp <ghost-tree>/phase1/dgo-linker/gklite_dgo.h  phase1/spike2-b69/source/
```
The Makefile wildcards `source/*.c` — no source-list edit needed.

## 2. BUILD_NUM bumps (three places, per docs/LOCAL-SETUP.md §4)

- `source/main.c`: `#define BUILD_NUM 68` → `69` (and the comment's
  tree name → spike2-b69).
- `Makefile`: `APP_DESCRIPTION := Build 69 (DGO linker: TITLE.DGO load+link)`.
- `build-cia.sh`: `BUILD_NUM=68` → `69`. The script's version
  formula yields CIA ver 63.6.0 automatically.

## 3. gklite.c — register the bridge

Add `#include "gklite_dgo.h"` with the other includes, and in
`gk_init()`, immediately after the `format` registration
(`gk_set_sym_value("format", ...)`), add:

```c
	/* Build 69: the DGO load extern (kernel-defs.gc) */
	gk_dgo_register();
```

## 4. main.c — the boot receipt in gameBoot()

After the `*entity-debug-inspect*` BOOTARM block and before the
final verdict block, insert:

```c
	/* Build 69: first real DGO load. TITLE.DGO is the boot path's
	 * own file (title-obs / title-start live there). The load runs
	 * from C into the level arena; the GOAL bridge (dgo-load) is
	 * registered for the day play calls it. No top-level of any
	 * loaded object is executed: title-obs is MIPS. */
	bottomUiSetHeadline("BOOT", "Loading TITLE.DGO", "dgo-load + link");
	bottomUiSetLoad(0.95f, "STEP", "dgo", "", "", "", "");
	bottomUiSetStatus("DGO-LOAD");
	bottomUiPresent();
	uiPresent(0.95f, 0.0f);
	gk_dgo_arena_init();
	gk_dgo_result dgo_res;
	int dgo_rc = gk_dgo_load_c("TITLE.DGO",
		GK_DGO_FLAG_OUTPUT_LOAD | GK_DGO_FLAG_OUTPUT_LOAD_TRUE, &dgo_res);
	snprintf(buf, sizeof(buf),
		"BOOT dgo TITLE rc=%d linked=%lu partial=%lu code=%lu heap_cur=0x%lx\n",
		dgo_rc, (unsigned long)dgo_res.linked, (unsigned long)dgo_res.partial,
		(unsigned long)dgo_res.code_objs,
		(unsigned long)gk_dgo_arena_heap()->current);
	logLine(buf);
	logFlush();
```

And extend the verdict selection: if `dgo_rc == 0 &&
dgo_res.linked == 13 && dgo_res.partial == 0`, the verdict line
becomes

```
BOOT verdict=DGO-LINKED (TITLE.DGO loaded+linked; play + display-loop linked; neither called)
```

otherwise keep the existing verdict line and add
`BOOT dgo-verdict=FAIL (see DGO lines above)`.

Add `#include "gklite_dgo.h"` at main.c's top (it already includes
gklite.h; the dgo header includes it again safely).

## 5. Gate + ship checks (house rules, unchanged)

- Host gate ALL-PASS (qemu hostgate: 23 W64 + A8 + the new DGO
  receipt lines in the gate log — the gate runs gameBoot, so the
  DGO lines appear there first; a gate DGO failure = missing
  evidence = fail).
- `nm -S` drift check vs Build 68: expect only gklite_dgo.o
  additions.
- CIA parse-back: version 63.6.0, title ID `0004000004A4D000`.
- Deliverable: `builds/JakP0-Build69.cia` + SHA1 +
  `builds/TEST-CARD-BUILD69.md` (card text in the report) +
  `phase1/build69-worklog.md` + a top entry in
  `phase1/phase1-status.md`. CIA only — the SD data is already
  on Nate's card (the 37-file package + VAG add-on).
- Do NOT push or merge. Nate approves.
