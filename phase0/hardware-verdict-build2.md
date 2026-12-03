# JakP0 Build 2 hardware verdict — Nate's log, Dec 3, 2026

Full 90 s run, real village1 tfrag geo0 (102 draws, 64,404 tris, repeat=1):
5,323 frames, total AVG 16.91 ms (~59.1 fps average), total MAX 33.46 ms.
Pattern: clean windows at 59.8 FPS / AVG 16.71 ms alternate with windows
containing exactly one ~33.4 ms frame (one dropped frame, never worse,
never cascading). The entire average overage vs the 16.67 ms budget is
that periodic single hitch.
Verdict: Sandover's terrain layer renders at essentially 60 fps on real
hardware at repeat=1. Remaining open measurements: repeat=3 (full-scene
submission stand-in) and repeat=6 (worst case), plus the hitch's cause.

## repeat=3 run — Nate's log, Dec 3, 2026
3,939 frames / 90 s (~43.8 fps), total AVG 22.85 ms, total MAX 43.10 ms.
Window averages range ~18.9-25.5 ms by viewpoint (53 FPS best windows,
~40-44 typical). Reading: at 3x submission (306 draws, 193,212 tris/frame)
the scene holds well above 30 with margin and below 60. repeat=3 is a
pessimistic tri-count stand-in for the full scene (real culled views were
~114k tris mean in the census) but an optimistic texture/variety stand-in;
the true full-scene number lives between the repeat=1 (~59) and
repeat=3 (~44) results.

## repeat=6 run — Nate's log, Dec 3, 2026
2,024 frames / 90 s (~22.5 fps), total AVG 44.48 ms, total MAX 52.86 ms.
612 draws, 386,424 tris/frame — a deliberate over-load bound, ~2x the
repeat=3 stand-in and beyond any real culled scene. Degrades without
collapsing (no runaway max). Ladder complete: repeat 1 ~59 fps,
repeat 3 ~44 fps, repeat 6 ~22.5 fps.
