# Stock Sandover first bridge walk

The original player collision queries selected the bridge group, but the
native mesh methods fell back to the generic 'illegal primitive' methods.
This experimental adapter fills only the missing foreground mesh entries
for the exact known 32 m bridge board. Its vertices are transformed by the
original native mesh routine and copied with their original surface tags.
It uses the normal cache capacities and never writes player position or saves.

The exact ordinary Circle Pad route in Azahar, from an unseeded stock
Sandover save, held Jak across the first bridge. The negative control
fell below y=16.66 m at the entrance and under the deck. The adapter run
held y=21.64 m near z=171.77 m and reached x=-100.58 / y=17.31 / z=146.95 m
at the far end. Five monitored bands, both scripts and the stock original
mesh's world centers passed; earlier fall was rejected by the same checker.
Both emulator process/driver exit statuses were 0. Neither screenshot
alone nor a mocked player coordinate was used as proof. In the final
capture, the camera clipped into terrain; that remains unfinished.

Do not include this fixed-address diagnostic in a user build. The first
bridge is drawn in its original resting pose; this pass does not test
dynamic bridge visuals, both bridges, the full Sandover-Beach transition,
or physical 3DS hardware. Future native integration should bind valid
mesh methods based on loaded types and art, not absolute debug pointers.

To reproduce the exact private test, assemble `ropebridge-native-cache-qa.S`
with ARM GNU as, link with `ropebridge-native-cache-qa.ld`, and extract
`.install`, `.entry`, `.pose`, `.header` and `.faces` individually
with objcopy to `ropebridge-cache-<part>.raw`. Pass the private v85
rest-refresh witness CXI and the raw sections directory to
`build-ropebridge-cache-qa.py`. It validates the exact build, five empty
text ranges, the expected old branch instruction, both container checksums,
and the resulting SHA-256. No original content or cooked outputs included.
