# Startup CSND fallback regression check

Run with the same host mocks as the NDSP fixture in this directory and the
unchanged 64904 cinema runtime (`gk-cinema-voice.c` SHA-256
`23b204cdd0fb54c36ec576ee4eb7c99b731650e40fb5b9ab4969daf595e5cf3c`):

```sh
cc -O1 -g -fsanitize=address,undefined -Wall -Wextra -Werror \
  -I mock -I /path/to/runtime test-cinema-csnd-ring.c \
  /path/to/runtime/gk-cinema-voice.c -o test-cinema-csnd-ring
./test-cinema-csnd-ring
```

The simulated DMA only sees flushed memory. It reads all 688,660 synthetic
samples byte-for-byte across three ring wraps and a final partial block.
It also checks cancel before the first picture, one reserved channel, stop
ordering, clock continuation, service play error and forced ring drain.
The negative control removing the extra spare-block protection fails.
A forced drain is not recovered by the CSND path: it stops playback and
keeps the animation clock running. That test is intentional, not evidence
of a stall on a real New 3DS. This fixture cannot verify audible hardware
output, real DMA timing, actual SD stalls or real services.
