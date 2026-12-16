# Opening map read experiment (not part of preview 64869)

All three disposable Azahar replays used the same instrumented binary and controller script, and each exited normally after 27,201 display frames. The guarded coastline cast reuse was present in all three runs. The early title, original Misty coast cue at artist frame 2536, and first Sage scene still worked. No original game files are included.

Measured map-and-cast setup in ms:

| Stage | Stock two opens | One stream, default buffer | One stream, 256 KiB |
| --- | ---: | ---: | ---: |
| Misty B | 3,292 | 3,658 | 3,286 |
| Misty C | 2,657 | 2,582 | 2,531 |
| C coastline | 2,036 | 2,021 | 3,398 |
| D1, unchanged loader (control) | 2,574 | 3,877 | 2,469 |

Host sanitizer tests matched every geometry byte for the three Misty maps; a truncated texture record rolled back. The larger-buffer run had a long coast texture phase that canceled its geometry savings, and the unchanged D1 control also showed substantial run-to-run variability. Neither alternative is qualified as a reliable speedup. Keep the stock map reader, with the separate guarded coast cast reuse available for a future build. Do not apply the diagnostic profile sidecar to an installer. No handheld timing data.
