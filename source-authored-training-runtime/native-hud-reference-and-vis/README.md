# Native HUD reference and original fresh visibility trace

The original first Orb reached both HUD coordinate lookups in Azahar.
The first coordinate used the validated native HUD pointer. The second
still read the old register, which contained a different payload from the
state change. The one-line ARM fix retains the same validated process for
both original lookups. No ledger is incremented directly by the port; the
original HUD event remains responsible. The exact candidate is
`0b034abc05dc169955af796572b0558b9924606d6b78bbced2f6a47a0c0849f8` and
was built but its normal pickup run remains open.

Fresh New Game on the previous exact candidate no longer crashed in the
original opening or Geyser Rock entrance, but the native target-continue
state did not hand player control back. The independent host observer
reads the original level, visibility readiness and selected leaf to tell
where the original handoff is waiting. It does not use a save override, a
teleport, synthetic visibility, or guest memory writes.

The standalone effect math fixture ports the authored 300-tick bird bob,
signed 16-bit seagull phase and strict lake-surface callback threshold.
These helpers are not yet connected to a live particle simulation.
The original native launch/simulation code and its own render results
remain separate requirements.

Source only; no disc data, logs, or emulator files included.
