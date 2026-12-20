# Post-load linear heap evidence

## Exact handheld 64945 log

HEAPGRANT remaining=176119808 heap=100663296 linear=75456512 (pinned to B36's split; libctru 2.7.0's unclamped auto split would have been heap=142565376 linear=33554432)
INITSTEP bootgfx lfree=69646336

These lines are grant/boot measurements. A post-load free-space sample was
not present. Neither the grant nor the post-boot number is Geyser headroom.

## Separate instrumented 64945 Azahar checkpoint, not a handheld result

HEAPGRANT remaining=119742464 heap=86188032 linear=33554432
INITSTEP bootgfx lfree=27744256
SOURCE VIEW stage=1 mesh=390326 tex=121 draws=702
TRAINHEAP first-world-submit linear_free_bytes=7215744

The probe read 7,215,744 bytes (6.88 MiB) free immediately after the first
native Geyser Rock world submission. The emulator's 32 MiB linear grant
does not match the hardware's 75,456,512 bytes. Do not treat this as
physical headroom or as a maximum single allocation. The isolated program
used the baseline flags and only the one-shot measurement patch.
Probe ELF SHA-256:
622da7b701f017ed7f9eae3af8166de59ad6c3d4d23c23f47d1d1d98b7fa540f.
Original menu -> Load Game -> verified disposable File1 -> native Geyser
Rock with Field Journal. All 1,013 game inputs and the copied save were
unchanged after the check. No new installer or physical run.
