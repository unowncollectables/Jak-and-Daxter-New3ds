# Build 22 — log retention spec (bug-class registry #67, Jak: PRESENT)

Registry: ~/workspace/programme-support/bug-class-registry.md, class 67
("Log rotation / exit classification destroying failure logs").
Origin: Pokémon programme (SoulSilver); origin fix preserves failure
runs as `log_crash.txt` across resets regardless of exit classification.
Sibling of the class 7 flush work (Lane C, build22-flush-spec.md) —
both land in Build 22 so the two evidence classes close together.

## The defect in this harness

`main()` opens the log with `fopen("sdmc:/jakp0-s2-log.txt", "w")`
(spike2-b22/source/main.c:3580) — a single filename, truncated every
launch. A run that ends in a hard hang (Citadel, Builds 20 and 21)
leaves its evidence in that file only until the next launch destroys
it. Nate's uploads are all that one file, re-saved; any hang he does
not upload before relaunching is gone.

## The fix (adopting the origin's remedy)

Two parts, both at the log-open site in `main()`:

1. **Clean-exit marker.** Just before `fclose(logFile)` at the normal
   exit path (main.c:3640-3641), emit one line via logLine + fflush:
   `EXIT clean`. This makes exit classification exact rather than
   inferred from FINAL lines (a selector-only session has no FINAL
   but is clean; a hang after FINALs is not).

2. **Preserve-on-next-launch.** Before the `fopen(..., "w")` at
   main.c:3580: open the existing `sdmc:/jakp0-s2-log.txt` read-only
   and scan it for the `EXIT clean` marker. If the file exists and
   the marker is absent, `rename()` it to
   `sdmc:/jakp0-s2-log-crash.txt` (replacing any older preserved
   crash log — single preserved name, matching the origin remedy)
   before the new log truncates the name. After opening the new log,
   if a preservation happened, note it in the new log's header lines:
   `preserved previous run as jakp0-s2-log-crash.txt (no clean exit)`.

## Notes / interactions

- The scan reads the previous file before any truncation; keep it
  bounded (the marker is the last line of a clean run — scanning the
  final few KB suffices, but a full scan of a ≤1 MB log at boot is
  also acceptable; implementer's choice, state it in the build report).
- With Lane C's load-phase flushing, a hang's log now contains its
  full tail; retention is what keeps that tail alive past the next
  launch. Neither half alone closes the class.
- No behaviour change for clean runs: marker present → normal
  overwrite, no rename, no header note.
- Verification: (a) clean Azahar run → relaunch → no crash file, new
  log has no preservation note; (b) kill -9 mid-load (Lane C protocol)
  → relaunch → jakp0-s2-log-crash.txt exists with the killed run's
  tail intact, new log carries the preservation note.
