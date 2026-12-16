# Recovery preview 64896

This source-only checkpoint applies after the exact [64888 incremental source patch](../native-recovery-64888/build-64888-source.patch). It keeps the original art and audio inputs. The owner-local builder reuses all 616 exact SD files from 64888 and creates a single new CIA + SD ZIP. No ROM, original media, save data, executable, or ready-to-install ZIP is stored here.

## Startup

- The original 7.48 MB Sandover level-read request can run without pausing the renderer. The original DGO reply is published only after the worker completes; the old synchronous read remains available if the worker cannot run or read.
- The coastline bundle is read ahead late in the first intro. Both existing parsers consume the same bytes, with unchanged parsing, textures and geometry. The temporary file buffer is released before the remaining scene assets are built. Resource failures keep the original ordinary load path.
- In matched Azahar experiments the isolated early freeze was removed (first intro sampled peak 1,420.67 ms to 133.78 ms in the guarded experiment; the final installer still had a 367.69 ms peak in that window). The later setup transition fell from about 2.45 seconds to about 0.67 seconds. Both readers produced the same seven coastline chunks and 105 textures, including every loaded vertex, index, draw record and texture byte. These are emulator startup readings, not a physical gameplay FPS claim.

## Exact installer checks

Application title ID `0004000004A4D000`, raw version `64896`. SHA-256 of the exact program content: `7c5dc09ec26d9797937328e3e2a6a6b48f1afd7b84cdbea953c4ef795aa7a3ab`. Cold Azahar replay displayed the original title, reused its coast setup, and both synthetic test cues ran from the first picture through completion. A separate exact-program replay loaded Geyser Rock through the original Load Game screen and exercised movement, jump, landing and punch recovery. That replay did not use the owner's private audio files. Handheld audio, FPS and floor behavior still need a fresh device log.

To read a local physical log, run `python -B summarize-handheld.py jakp0-s2-log.txt --expect-build 64896`. Keep the log from one boot. The summary reports actual timing windows and never infers proof of audible playback from queue receipts.
