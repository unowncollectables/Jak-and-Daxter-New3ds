# Original title and Load Game from the source rebuild

The reconstructed Build 84 source already included a C hardware pad
reader, but the rebuilt runtime was using a missing `service-cpads`
stub and did not sample or update the original controller state.
This source fallback supplies actual 3DS buttons and Circle Pad data
through the game's own controller objects and rising-edge/history
fields. It preserves any linked original implementation. No change
to a save, player's transform, title state, or level selector.

The host fixture verifies the absent-function guard, genuine held
and rising edge, stick movement, a held button not causing repeated
edges, release, and correct typed memory. The full ARM source build
linked. In Azahar, START was observed with held and rising-edge bit
8, whereas idle had neither. In the extended original UI input test,
the source-built game opened the real progress process on START,
entered the actual title menu (27) and navigated to its Load Game
screen (16) using ordinary buttons. The old source variant did not
do this. The top-screen menu renderer still needs work; this is
native state evidence, not a claim of correct displayed UI.

Load Game activation is not verified save loading or a playable
Sandover-Beach transition. Both source-level callback installs
still succeeded during these boots. An experimental nested progress-call tracer changed the result; it is
not included. The reported menu sequence uses read-only state probes.
To reproduce, first generate the prior private startup main source,
then apply `apply-source-cpad-smoke.py`, link the additional C source,
and for the host object test compile the fixture with the mock 3DS
header, the existing gk-lite header, and `-fno-pie -no-pie -lm`.

This isolated source smoke includes no stage data, compiled program,
installer, or real saves.
