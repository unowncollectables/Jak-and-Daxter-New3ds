# Index immutable native manifest names
Apply after the integrated pose and Geyser visibility checkpoint. Copy the
header into source/ and apply the patch with patch -p1.

The manifest has 4,964 symbols, 5,082 primary functions, and 572 types.
Repeated frame-path requests used to walk those tables with strcmp. The
one-time index retains first-match precedence, the current symbol value
and EE base, and the original behavior before initialization. A bad
registry shape falls back to the original linear search. No graphics,
simulation, camera, effects, or asset policy change is involved.

The host check compares every manifest entry with linear lookup, includes
duplicate/case tests and thousands of misses for each table, and passes
ASan/UBSan. The optional benchmark is per lookup, not a frame-rate claim.

The ARM build passed. A/B in Azahar used the same disposable Geyser Rock
save and matching idle batches (7,860 rejected draws and 2,308,380
rejected triangles in each 60-frame window). The median native-update
cost was 29.67 ms before versus approximately 11.7 ms after. Stable frame
time improved from about 50 ms to 33 ms in this emulator run, with normal
Circle Pad movement and original walk clips on both. This is not a
physical New 3DS benchmark. No executable, saves, or retail assets are
included.
