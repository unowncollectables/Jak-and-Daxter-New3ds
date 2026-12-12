# Geyser Rock native actor runtime checkpoint

The first Orb is an original Training entity (AID 17601). The exact v145
cold test reached 0.032 m XZ from its authored position but found no linked
actor process, so this was not a pickup-radius failure.

The stock engine sends touches, clears touch nodes, and runs actor admission
at the end of its sprite/draw hook. The port initializes that hook as
`nothing`. The staged bridge restores those exact methods for active Training
play while the original visual hook remains absent. It retains the original
visibility, masks, actor budgets, and lifetime rules. It does not spawn
named actors or simulate pickups. Running optional PS2 heap compaction in
this pass reproduced a crash in the stock HUD model's transform. Isolating
the stock compaction toggle let normal cold movement continue, without
changing the user's settings or skipping the original actor update.

The stock ramdisk reported trying `45384.VIS` instead of the original
`TRA.VIS`. The candidate amendment resolves the numeric VIS stem only from
a valid, typed and bounded GOAL symbol-name record. It does not guess the
filename, mark visibility true or alias every request to Training. The exact
source game file is already available to the owner; the file is not here.

Apply the source-only patches and put the named include under source.
Run the portable resolver fixture with the patched gklite_dgo.c. Hardware
QA, original actor pickup on the new candidate and first-area completion
are not established by this checkpoint.
