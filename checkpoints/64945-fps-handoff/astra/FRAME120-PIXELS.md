# Exact-view File1 comparison, Training world frame 120

## Result

One matched Azahar checkpoint passed. The unmasked native top screen had zero differing pixels out of 96,000. The published bottom Field Journal had zero differing pixels out of 76,800. All 384,000 RGBA8 bytes and all 384,000 D24S8 bytes matched on each comparison. Each stock return reproduced the entire finalized command list byte for byte.

| Frozen submission | Terrain triangles | Changed draws | Changed command words | Top differences | Bottom differences |
|---|---:|---:|---:|---:|---:|
| Original stock | 316,912 | 0 | 0 | reference | reference |
| Repeated stock | 316,912 | 0 | 0 | 0 | 0 |
| Endpoint | 303,683 | 31 | 46 | 0 | 0 |
| Stock rollback | 316,912 | 0 | 0 | 0 | 0 |
| Refined endpoint | 293,939 | 35 | 58 | 0 | 0 |
| Stock rollback | 316,912 | 0 | 0 | 0 | 0 |

All six had 512 terrain submissions, 630 total draw triggers, 36,620 pre-finalization words and 146,512 submitted bytes. No additional draw calls or command words. Only the original index offset and element count operands changed. The 66-extra-call interior variant was excluded. Keep both endpoint variants private and off by default. Endpoint uses existing batch bounds. Refined endpoint inspected another 2,039 indexed triangles on the CPU, with a 512-triangle limit per eligible draw. Its extra 9,744 removed triangles over endpoint do not establish a net benefit on handheld.

## What was held fixed

The isolated pixel program was linked from the verified cumulative control using the same D24S8, sparse shaders and original geometry. Its SHA256 was 9a225eb48510e21558e88425e50337a0ecb8935296183138e63f7f75ec6761da. The 113 inputs matched the pinned reconstruction, six differing only in line endings. The private marker exists only in the disposable test profile. The scissor preflight runs on a scratch copy. Every submitted list retained the original disabled scissor. The prior queue observer was not running in this image.

At world 120 the File1, camera, native view, visibility, matrix bits, mask and 512 ordered terrain ranges matched the held witness. Both candidate plans ran in the actual terrain loop. The SDK encoded each proposed replacement immediately after its stock draw in unused command space. The program checked the exact 30-word block and rolled the write offset back before submitting stock. Only replacements with identical state and exactly the planned index address and count were permitted. After stock submission, the harness held simulation and buffer ownership at that same frame. It reused the list with the same native clear and display transfer. The second stock output had to match before any candidate could run. It restored stock after each candidate. This tests the precise render edits, without testing continuous play or resource transitions.

All six phase records matched. Both heroes were present. The native and renderer clip names matched eichar-jump-land and sidekick-jump-land. Both phase words were 0x410d5fba and renderer override times were 0x3f1dddc6. Native cloud scroll pairs were 16848/33696 and 43423/44226. Sky and pond VBO fingerprints, ripple phases, pond clock 300120, underlying game submission counter, eye and target were unchanged. The pond draw stayed present. Distance-dependent pond displacement was inactive here. Active ripples, subsequent animation frames, other views and physical panel timing remain untested.

Each pass used the original combined clear, one list and a full-size mono display transfer. The transfer destination matched the newly published alternating top slot with no pending publication. Bottom publication serial 8 remained the active Field Journal, so the comparison checks the same held bottom image, not six independent redraws. All top BGR triples matched the tiled RGBA8 target after independent Morton decoding. After the final rollback both restored buffers also matched the native regions of the host's 400 by 480 composite, with no scaling or tolerance. There was no per-pass host screenshot timing assumption.

## Rejected attempts and controls

Three disposable File1 launches were used for one complete comparison. The first two stopped in the repeated-stock check before any trim. The first reported a queue-shape failure. Extra logging in the second identified a 146,496-byte list in place of 146,512. The SDK normally adds three two-word render-finalization writes in C3Di_SplitFrame when a real draw dirties the context. Reusing a list did not set that flag. The final harness verifies all eight tail words from stock, copies the six render-finalization words and lets GPUCMD_Split append its normal terminator. Full byte equality was then required. No mismatch rule was relaxed.

The original stocks from the two rejected launches differed from the successful stock by 966 and 2,142 top pixels respectively, zero bottom pixels. They had different cloud offsets. Independent launches therefore did not synchronize all effects even at the exact same camera and actor phase. Neither comparison is treated as a trim result. The paused harness did not advance gameplay past the sampled frame. The host loop can continue presenting the held output to its finite limit. Every run checked the original File1 seed and 1,013 staged inputs again after exit. The cumulative checkout, user files and delivered package were untouched. The generated executables, private pixel buffers, commands, screenshots and disposable profiles were removed.

## Shortest handheld discriminator

Use the previously validated queue observer, not this paused visual harness. First split one accepted normal A receipt by generation. Compare command-list return to P3D and PSC0 to P3D with P3D to PPF, PPF to swap return, and any remaining time before the next acquisition returns. Use the decoder's clipped partition of the following Begin to see which intervals actually held the CPU. Do not add overlapping queue and acquire numbers or join to current geometry.

To test pixel pressure, use a matched full, 16 by 16, full sequence in the same private observer build, trims off. Retain the unmodified decoder and guard frames. Require matching camera, draw stream, targets, queue, clear, slot sequence, transfer shape and the same dynamic render inputs. The prior command fingerprint alone misses cloud and other mutable vertex contents. Record or hold the same pose, sky and pond phase fingerprints before interpreting the contrast. If those differ, mark the comparison unpaired. Keep all diagnostic masks out of gameplay.

A repeatable decrease before P3D beyond the full-control spread with a stable post-P3D tail implicates pixel work. A large stable P3D-to-PPF gap warrants transfer or relay investigation. Little mask response with a long pre-P3D interval leaves vertex, setup, clipping and queue work plausible. The GPU transfer is already queued before P3D. The post-P3D gap includes relay scheduling and cannot isolate pure copy time. The observer cannot exclude an already pending indistinguishable event. No handheld speed measurement was made.

## Files

* pixel-receipt.json contains per-pass hashes, phase bits, changed ranges, mismatch counts and command-word positions. Its SHA256 is da1417c5c2b0eda97c4d5b8cb9896e8cb99753ebaef50f9a5fe2d12a10610208.
* pixel-check.txt, pixel-negative.txt and pixel-attempts.txt record comparisons, injected faults and rejected preflights. The view-1 through view-3 transcripts record the visual load gates and exits.
* pixels.py, px-observe.inc, px-capture.inc and pixelrun.py implement the private test. pixelcheck.py and pixelnegative.py check raw samples while present. Running pixelcheck.py without arguments checks the retained results and reprojects each omitted triangle from the pinned inputs. Repeating raw byte comparisons requires new private captures.
