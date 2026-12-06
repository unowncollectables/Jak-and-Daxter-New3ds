# TEXPROBE-SELFLOG -- host reference (Build 30)

Generated on the host from the shipped probe.j3dt (md5
19d2ab3c039445c75431f939a1875ee7 -- the file in
builds/sdcard-b30/jak3ds/, byte-identical to a fresh
texprobe_gen run: the generator is deterministic and the
shipped bundle is exactly its output).

How to read a B30 hardware log against this file:

- `TEXPROBE-SELF i=.. expect=` must equal the expect column
  below (it is FNV-1a 32 over the record's payload bytes in
  the bundle -- pure file arithmetic, no device involved).
- `readback=` is the same checksum over the uploaded
  texture's own memory. expect == readback exonerates the
  upload; a mismatch convicts it.
- `TEXPROBE-FB i=.. c=/p1..p4=` must approximately equal
  the RGB columns below (the generator's software decode of
  the same payloads, composited over the magenta backdrop
  exactly as the overlay draws them; ETC1 quantisation is
  already inside these values -- the solids read a few LSB
  off the pure primaries). If expect == readback but the FB
  values are garbled, the convicted layer is sampling/TEV.
- If a panel's bundle bytes were themselves wrong, expect
  would still match this file (same file) -- the converter
  question is settled by the RGB columns: they are what the
  payloads MEAN. Garbage RGB here would reopen the
  converter lane; clean RGB here + garbled FB on hardware
  cannot be the converter.

Sample points per panel (texel coords, panel is 64x32,
drawn 1:1): c=(32,16) p1=(16,8) p2=(48,8) p3=(16,24)
p4=(48,24) -- the same five points probeSampleFramebuffer
logs, in the same order.

| i | panel | fmt | bytes | expect FNV-1a | c | p1 | p2 | p3 | p4 |
|---|-------|-----|-------|----------------|---|----|----|----|----|
| 0 | probe:red:etc1 | ETC1 | 1024 | 4770f5c5 | FD0000 | FD0000 | FD0000 | FD0000 | FD0000 |
| 1 | probe:red:etc1a4 | ETC1A4 | 2048 | cac56dc5 | FD0000 | FD0000 | FD0000 | FD0000 | FD0000 |
| 2 | probe:green:etc1 | ETC1 | 1024 | 683da5c5 | 00FD00 | 00FD00 | 00FD00 | 00FD00 | 00FD00 |
| 3 | probe:green:etc1a4 | ETC1A4 | 2048 | 00812dc5 | 00FD00 | 00FD00 | 00FD00 | 00FD00 | 00FD00 |
| 4 | probe:blue:etc1 | ETC1 | 1024 | 8c36b5c5 | 0000FD | 0000FD | 0000FD | 0000FD | 0000FD |
| 5 | probe:blue:etc1a4 | ETC1A4 | 2048 | 70856dc5 | 0000FD | 0000FD | 0000FD | 0000FD | 0000FD |
| 6 | probe:magenta:etc1 | ETC1 | 1024 | faa386c5 | FF02FF | FF02FF | FF02FF | FF02FF | FF02FF |
| 7 | probe:magenta:etc1a4 | ETC1A4 | 2048 | aa8e6ac5 | FF02FF | FF02FF | FF02FF | FF02FF | FF02FF |
| 8 | probe:hueramp:etc1 | ETC1 | 1024 | e6e8cca5 | 02F0FF | 6EFF08 | 9700FD | 6EFF08 | 9700FD |
| 9 | probe:hueramp:etc1a4 | ETC1A4 | 2048 | 91878925 | 02F0FF | 6EFF08 | 9700FD | 6EFF08 | 9700FD |
| 10 | probe:greyramp:etc1 | ETC1 | 1024 | 778565b5 | 808080 | 404040 | C4C4C4 | 404040 | C4C4C4 |
| 11 | probe:greyramp:etc1a4 | ETC1A4 | 2048 | 65d4a4b5 | 808080 | 404040 | C4C4C4 | 404040 | C4C4C4 |
| 12 | probe:checker:etc1 | ETC1 | 1024 | ed8de9c5 | 000000 | FFFFFF | FFFFFF | FFFFFF | FFFFFF |
| 13 | probe:checker:etc1a4 | ETC1A4 | 2048 | 4dfc43c5 | 000000 | FFFFFF | FFFFFF | FFFFFF | FFFFFF |
| 14 | probe:barsalpha:etc1 | ETC1 | 1024 | 4897f9e5 | FF02FF | 0000FD | FFFFFF | 0000FD | FFFFFF |
| 15 | probe:barsalpha:etc1a4 | ETC1A4 | 2048 | 12372a65 | FF00FF | 4400FD | FF33FF | 4400FD | FF33FF |

Anchors: i=0 red c=FF0000-class, i=3 green ETC1A4,
i=6 magenta ETC1 c=FF00FF-class, i=12 checker ETC1 with
c black by construction ((32/8 + 16/8) even), i=15
barsalpha ETC1A4 sweeping alpha over the magenta backdrop
(p2, the rightmost sample, is the most magenta).
