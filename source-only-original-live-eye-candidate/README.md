# Original live hero eyes
Source-only repair layered on the cumulative Jak port. The generated ARM for
merc-eye-anim loaded both halves of an original eight-byte eye frame but
passed only the low half. Jak and Daxter had live gaze positions and lids in
the native eye array, but all three size values read as zero. The repair
passes the high word at the four original call sites and decodes the signed
positions and unsigned sizes using the original fixed-point scales.

The gameplay renderer validates the live process pointer and activation PID
before it reads a pose. It binds only the original left/right eye draws
identified by the character mesh's material data. Both textures stay under
the original pose; the overlay does not change actors, saves or movement.
The four original color maps are supplied locally by the game owner.
No generated texture or retail art is included here.

Tests:
- 256 assembled ARM fixed-point fixtures matched the expected original
  signed and unsigned values, including every possible byte value.
- The source-only host fixture checked stale handles, duplicated slots,
  malformed float data, pupil blending, lid coverage and tiled upload order.
- In a cold Azahar boot from the stock Load Game UI, both original hero slots
  regained positive iris and lid sizes and all four native mesh draws bound.
  Jak's original idle pupil layer used a positive size; Daxter's in that
  idle clip was zero, which is allowed and still leaves his original iris.
  Detailed motion, lighting and periodic blinking are not claimed yet.

Use only an authorized original texture extraction for
pack-original-live-hero-eyes.py. Its output, live-hero-eyes.j3le, is a
private builder input. To port these changes onto the exact cumulative
source, use apply-original-live-hero-eyes.py path/to/source; it checks the
expected matches and refuses a second application. Hardware unverified.
