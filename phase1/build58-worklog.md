# Build 58 worklog — method table 32 + early GAME ARM objects

Dec 6, 2026. Tree `phase1/spike2-b58` (copy of b57). Follow-up from
B57 hardware verdict (NEED-PLAY + method-set BADID).

## B57 hardware (archived)

`hw-logs/build57-log.txt`: banner 57, `identity(42)=42 OK`,
`kernel-dispatcher` linked, verdict=NEED-PLAY, EXIT clean.
`GK method-set BADID id=16..26 (table holds 16)`.

## What shipped

1. **Method table 16→32** (`GK_TYPE_NMETHODS`, objsz 144, type region
   0x4000). Clears B57 BADID for kernel method ids.
2. **Early GAME.CGO ARMv6 objects** (192 forms, 1 gap): types-h,
   vu1-macros, gravity-h, bounding-box(-h), euler(-h), transform(-h),
   transformq-h, geometry(-h), gsound-h, timer(-h), vif-h.
   Landmarks: `timer-count`, `transform-matrix-calc!`,
   `vector-flatten!`, `eul->matrix`. Gap: `closest-pt-in-triangle`
   (64-bit IntegerMath).
3. Still **NEED-PLAY** — `play` lives in `level.gc` with the rest of
   GAME still ahead.

## Deliverable

- CIA `builds/JakP0-Build58.cia`
- SHA1 `f38b4104881e349138358c3ec1cf773c530f63d4`
- tmd 58.0.0, TID `0004000004A4D000`, size 367552
- Gate ALL-PASS
- Card `builds/TEST-CARD-BUILD58.md`

## Next

Keep walking GAME.CGO object order toward `level.gc` / `play`, then
call `play` from `gameBoot`.
