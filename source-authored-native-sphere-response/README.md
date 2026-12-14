# Original primitive-sphere collision response, staged candidate

The cumulative build could start a new game, play original scenes A–D2, load the
original Geyser Rock BSP, and draw the starting area. One regression remained:
the first jump got an actor contact and a false melt event. The exact same ARM
binary loaded from a Training test save used background ground contact instead,
walked 3.913 m, and jumped 1.282 m above the standing mark. The original Geyser
Rock background has no authored melt collision surfaces.

The original engine resolves foreground spheres using method 10 of
`collide-cache-prim`. This port had the method 9 triangle adapter, but no
method 10 adapter. The candidate adds the missing moving-sphere response based
on the [OpenGOAL Jak 1 method 10 reference](https://github.com/open-goal/jak-project/blob/v0.3.6/game/mips2c/jak1_functions/collide_cache.cpp#L2518-L2708)
and the original bounded ray/sphere operation. It does not remove or mask
hazards, despawn actors, bypass the intro, or change the saved start.

The C fixture verifies far contacts miss without writing output, bounding the
move to one step, nearest-hit rejection, overlap, tangent and vertical cases,
one-sided surfaces, and preserving the supplied material/event bit word.
Address/undefined-behavior checks passed with leak detection disabled for
this memory-allocation-free test in the sandbox.

Exact private ARM candidate SHA-256:
`35dd077ca86be11cc884000c72fb4265ed549b935d385d3942fb64905561ec7a`.
Fresh-beginning Azahar run is pending at this checkpoint. No hardware
qualification, no first-area completion claim, and no bundled game data.

To reproduce the portable tests:
```sh
cc -std=c11 -O2 -Wall -Wextra -Werror -ffp-contract=off \
  sphere-primitive-response.c test-sphere-primitive-response.c -lm -o /tmp/jak-sphere-response-test
/tmp/jak-sphere-response-test
```
