# Experimental per-vertex fragment outcodes

Not shipped or merged. Code and synthetic fixture only.

The candidate computes six outside-plane bits once per transformed, quantized vertex. The common bits across a triangle preserve the exact old query-bound rejection. Surface filtering, output order, and validation remain unchanged.

- 73,728 synthetic comparisons (valid and invalid fragments, signed strips, instance transforms and narrow/degenerate query ranges) matched return value, emitted count and bytes under ASan/UBSan.
- At -O2, six alternating host fixture trials had median batch times about 188 ms control and 151 ms candidate. That did not translate to comparable in-game work.
- Azahar Geyser Rock Load Game: both programs reached Training, exercised walk, jump, landing and punch, and exited normally. The two 60-frame epochs that matched collision call counts, sampled cameras, draw counts and submitted triangles had mean background dispatch times of 2.390 vs 2.502 ms and 3.355 vs 3.507 ms per frame. Total game logic changed from 9.27 to 9.39 ms and 11.84 to 11.99 ms. Later camera trajectories and workloads differed; those windows cannot establish speedups.
- Synthetic speed benefit alone does not qualify this candidate for integration. No physical New 3DS timing of the experiment.
