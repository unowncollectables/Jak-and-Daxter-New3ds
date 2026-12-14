# Original sound-player RPC and SBK tables

These two independent C readers are groundwork for runtime gameplay sound. They are not wired to the port, do not play any sample, and make no changes to the cinematic voice clock. No asset, exact cue bytes, sample, save, executable, or binary test output is included.

The first reader uses the Jak 1 80-byte player records and original 128-record buffer bound. It reads PLAY, pause, stop, continue and ear/camera transforms, while leaving loader requests, unsupported commands and cinematic/spooled audio alone. The second reader accepts the bounded version-one SBK form, resolves exact cue names, and yields the original supported type-one ADPCM envelopes. Unsupported grain scripts and ambiguous names resolve to silence instead of generating a substitute.

To run the asset-free C tests:

```
cc -std=c11 -Wall -Wextra -Wconversion -Werror -fsanitize=undefined gk-native-sound-packet.c test-native-sound-packet.c -o packet-test && ./packet-test
cc -std=c11 -Wall -Wextra -Wconversion -Werror -fsanitize=undefined gk-native-sbk.c test-native-sbk.c -o sbk-test && ./sbk-test
```

Both passed. The privately read original Common and Training banks also matched the independent cue auditor for 442 supported cues, with 25 unsupported or ambiguous cues skipped. Remaining work: observe actual gameplay RPC delivery, route and cache original voices without touching dialogue channels, and verify audible output during normal gameplay. Neither an Azahar audio pass nor a physical handheld result is claimed.
