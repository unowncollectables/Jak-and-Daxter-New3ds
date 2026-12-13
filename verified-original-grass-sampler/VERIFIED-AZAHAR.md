# Geyser Rock grass-clump A/B

Three cold playthroughs started from the same disposable earned first Power Cell bank and used real console inputs on the same course. Each reopened and collected the original first Scout Fly. The ground texture comparison uses corresponding post-pickup gameplay captures near the first crate.

- v216 baseline uses the old wrap behavior and old texture orientation.
- v217 (SHA-256 `83088f75a3410e67108fc58ef62c3a7c9a5d1b09b1fcd4cea3aa375c7f5dbe5f`) restores the original material wrap flags. This alone leaves the colored streaks visible.
- The same v217 executable with only original grass-clump texture 66 vertically reordered removes the purple/peach streaks and shows the upright grass. The authored rocks, original pixels, geometry, lighting logic, and other textures are not replaced. The rest of the Training J3DL is byte-identical. The corrected private J3DL SHA-256 is `3cde1231a0bf87d92a341f5c5e9076ec31f4213380919aa034197616129f6043`.

A fixed 104×62 pixel screen rectangle around the user's mark counted 342, 346 and 0 pixels of the purple artifact signature, respectively. Small camera differences are expected from ordinary input; the outcome was also confirmed by direct visual inspection. The entire bottom-screen Journal image was byte-for-byte identical in all three frames. The positive run confirmed the exact save hash on load and did not use any warps, temporary renderer swaps, or process injection. Use the corrected sampler and atlas together going forward. This is Azahar validation of Training; it is not physical New 3DS or proof of other levels and audio. Original game data, executable, raw logs, saves and screenshots are not included.
