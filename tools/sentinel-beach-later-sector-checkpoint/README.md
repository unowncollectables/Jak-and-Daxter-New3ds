# Later Sentinel Beach sector (warp-assisted QA)

The first unboxed Precursor Orb is about 146 m from the stock Beach entry.
This disposable Azahar variant changes only the test continue position,
loads the original later sector, and exercises normal walk/jump inputs.
The original collider and later rendered floor agree: 3.4270 m native
ground/contact vs 3.4244 m exported surface. The original Orb was dormant;
a case restricted to the current Beach level and this original actor
reaches normal Money type and state, not the fallback viewer. Neither
collection nor a normal route from the entry has been verified.

Pack the owner's original Beach background via `pack_village_sector.py`
using `--roots beach-tfrag-normal beach-tie-0 beach-shrub-0 --x -139 -88 --y -25 53 --z -232 -143 --texture-cap 64`.
The one-sector preview uses 26 textures, 22,685 vertices, 53,193 indices
and 37 draw groups. Stage it only in the exact isolated renderer's disposable
asset mount. Run `make_beach_orb_preview.py PLAYER_CXI OUT_CXI`; add
`--scoped-admission` for the validated native Orb state. Use the native
birth diagnostic harness with `beach_cold_money.py`, then run
`check_beach_later_sector.py RUN`. No saves, original assets or builds
included. Not yet an installable build or a physical New 3DS result.
