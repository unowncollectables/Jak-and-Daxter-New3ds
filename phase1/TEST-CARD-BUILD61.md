# Test card: Build 61

**Install:** `JakP0-Build61.cia` only (FBI). Nothing changes on the SD card.

**Run:** Launch it. The game boot runs by itself, then the menu shows.
That's all you need. (If you press A on "Start game" it runs again. That's
fine, and the log now says `run=2 trigger=menu-start-game`.) Press START
to exit, then send the log.

**Look for in the log:**
- `BOOT run=1 trigger=auto-launch`
- `GK init ... funcs=652 syms=852` (B60 was 632/814)
- `BOOTARM have execute-process-tree func=<non-zero>`. This was
  `func=0` in B60, now fixed.
- `BOOTARM call identity(42)=42 expect=42 OK`
- `LOGWRITER ... dropped=0` and a clean EXIT
- Expected misses, not bugs yet: `lookup-level-info`,
  `level-update-after-load`, `play`, `display-loop`, `on`, `title-start`
  (title-start lives in TITLE, not GAME)
- `BOOT verdict=NEED-PLAY` is still expected.

**Bad signs:** any `GK method-set BADTYPE`, a crash or freeze during
`gk_init`, `funcs=` not 652, or `dropped=` above 0.
