# JAK AND DAXTER — Build 45 test

**One install, one menu pick, one log.** Photo welcome if the bottom UI looks right.

Install `JakP0-Build45.cia` with FBI (version 45.0.0, replaces 44).
SD unchanged.

## What's new
- **Bottom screen UI** (shared Jak/Sam/JK layout): teal gradient, wordmark,
  status strip, reserved KEYS pill. Replaces the old console dump.
- **Main menu** on the bottom: Sandover Walk is first; PROPER proof is last
  (debug). D-Pad + A to pick, START to exit.
- **Load** shows stage + bar on the bottom.
- **In-game** bottom is quiet (status line only).
- TEXPROBE overlay is **parked** (B44 proved it never presented).

## Run
1. Launch **JakP0**.
2. Bottom screen should show the new menu (not green console text).
3. Pick **Sandover Village Walk** (top of the list).
4. Watch the load bar on the bottom, then walk as usual.
5. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.

Optional: pick PROPER proof once to confirm the ladder still ALL-PASS.
