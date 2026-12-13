# Azahar: original gameplay audio test passed

The cumulative one-shot candidate recovered the original Common and
Training banks, played the original title voice streams, and entered
Geyser Rock from the ordinary title and first native save slot. No warp,
forced sound call, or native save edit was used. The exact ARM candidate
was 90d5ed3900cff87339302dacfe88aa3c4aecc355ab631a20fbbcd86b1493580a.
A distinct sample observer confirmed 499,245 additional nonzero sample
frames after the idle reference across ordinary movement, two hops,
landing, an attempted punch and settle windows, without added clipping.
Original grass footstep, landing, breath and shore water cues were
queued through the guest's CSND output. The run exited 0/0 and the
test bank remained unchanged during the tested load. This demonstrates
gameplay output, not isolated per-cue volume, complete audio parity,
streamed game music, looping ambient behavior or physical hardware.

The basic effect data also had a useful read-only finding. The original
Blue Eco group entries were available in the engine's particle tables;
the first Geyser-specific emitter group was absent. Native effect
authoring is still open; this result does not treat an unseen particle
as an absent Blue Eco actor or as a failed pickup.
