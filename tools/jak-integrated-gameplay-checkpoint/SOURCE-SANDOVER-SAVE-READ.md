# Read the same normal Sandover save from the source rebuild

The legacy source's card info shim marked a card formatted, but did not
describe the existing files or load their data. The scoped read-only
adapter enables itself only inside the real Load Game process. It
reports present slots from verified A/B banks, checks both headers,
generation, magic, payload version and checksum again at load, then
copies the untouched serialized payload to the game's own buffer.
It takes the original card handle (not the query's slot index) and
does not implement write, format, force-stage, or player operations.

The original serializer formats a raw checkpoint-name pointer using
the GOAL `~G` directive. The old formatter emitted a question mark.
The bounded source fix restores that directive without overriding
the checkpoint or touching the bank.

Azahar accepted native inputs, loaded the unmodified copied slot 1
generation 5, and selected the saved Sandover spawn with the normal
target state path. At frame 7116 the target's actual native level was
Village and x/z were -155.9717/187.9860. Y was 19.0136 and subsequently
fell below the terrain, so this rebuild isn't yet the bridge-tested
playable baseline. No Beach handoff was demonstrated and nothing was
installed on hardware.

The synthetic fixture checks the real Load Game guard, valid fallback
when a newer bank is corrupt, slot information, and bounded writes to
the game buffer. Compile its fallback with `-fno-pie -no-pie` and
`JAK_CARD_READ_ROOT` set to a disposable empty fixture directory.
Use the private source-smoke generator and `restore-goal-raw-text-format.py`
to reproduce the separate source changes; never expose the fixture bank.
