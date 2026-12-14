"""Check one run selected both original render banks, in the right order."""
from pathlib import Path
from hashlib import sha256
import re,sys

lane=Path(sys.argv[1])
game=(lane/"home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt").read_text(errors="replace")
original="f50537d0b8d6e0b2470547668a04c04882f44aafd8bb452ac517c4e175c0184a"
assert sha256(Path(sys.argv[2]).read_bytes()).hexdigest()==original
assert (lane/"exit.txt").read_text().strip()=="0 0"
start=game.index("MC native load slot=1 result=1")
later=game.index("GAMEPLAY: enter beach",start)
assert "GAMEPLAY: enter village1" in game[:later]
a=re.findall(r"TFRAG-LIVE .* v=(\d+) tris=(\d+)",game[start:later])
b=re.findall(r"TFRAG-LIVE .* v=(\d+) tris=(\d+)",game[later:])
assert ("57968","48517") in a and ("47584","37022") in b,(a,b)
assert a[-1]==("57968","48517") and b[-1]==("47584","37022"),(a[-1],b[-1])
assert (lane/"home/share/azahar-emu/sdmc/jak3ds/sentinel-beach-live.j3dl").resolve() != (
    lane/"home/share/azahar-emu/sdmc/jak3ds/beach-original-cut.j3dl").resolve()
print(f"Sandover {a[-1]} → Beach {b[-1]}, same boot and executable; the stock Beach save requested the transition.")
