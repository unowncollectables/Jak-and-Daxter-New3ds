# JAK AND DAXTER — Build 44 test

**One install, one menu pick, one photo + one log.**

Install `JakP0-Build44.cia` with FBI (version 44.0.0, replaces 43).
SD files unchanged — `probe.j3dt` and `probe-rgba8.j3dt` stay.

## Run
1. Launch **JakP0**.
2. Pick **PROPER-3: colour side-by-side (Build 44)**.
3. Pick **Sandover Village — WALK** (overlay only shows there).
4. For ~10 s the top screen shows pairs: **left = ETC1, right = RGBA8
   twin of the same image**, four pairs per row. Magenta behind them.
5. **Photo the top screen** while it's up.
6. Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`).

## What settles it
- Left wrong, right right (same row) → ETC1 decode.
- Both wrong → TEV / overlay / sample path.
- Magenta missing in the gaps → overlay never landed (coord bug).
