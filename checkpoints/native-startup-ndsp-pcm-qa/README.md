# Cinema audio queue validation
This uses generated ADPCM with a mocked NDSP channel, not original game audio or physical audio output. No retail assets or runtime changes are included.

Copy the exact `gk-cinema-voice.c`, `gk-cinema-voice.h` and `gk-cinema-vag.h` from the intended runtime into a temporary test directory. Copy the fixture and its `mock/` directory alongside them; keep the real `gklite.h` out of the test directory so the fixture uses its mock.

Run:
```sh
cc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined \
   -I mock gk-cinema-voice.c test-cinema-pcm.c -o test
./test
```

Build 64904's unchanged audio source (SHA-256 `23b204cdd0fb54c36ec576ee4eb7c99b731650e40fb5b9ab4969daf595e5cf3c`) passes 229,908 exact mixed-predictor PCM samples, including recycled buffers and a short tail. A deliberate mock drain underruns, then resumes at the correct next 10,001 samples. An intentional ADPCM predictor reset at buffer boundaries fails the test. This does not verify physical NDSP initialization, audible output, SD stalls, or soundtrack fidelity.
