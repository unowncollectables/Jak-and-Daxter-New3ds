"""Read the game-written Training reward and crate records without editing a save."""
import argparse
from pathlib import Path
from runpy import run_path
from struct import unpack_from

def audit(data, records):
    """Return exact original disposition; never normalize or rewrite actor flags."""
    _, n, k, offset = records[301]
    if k != 16 or offset + n*k > len(data):
        raise ValueError("Invalid original entity-perm list")
    rows = {}
    for i in range(n):
        at = offset + i*k
        aid = unpack_from("<I", data, at + 12)[0]
        if aid == 18827 or 17627 <= aid <= 17633:
            if aid in rows:
                raise ValueError(f"Duplicate entity record: {aid}")
            rows[aid] = (*data[at:at+2], unpack_from("<H",data,at+8)[0])
    if rows.get(18827) != (0,0,4):
        raise ValueError("Original first Power Cell was not saved as collected")
    if any(rows.get(i) != (2,1,0x64) for i in range(17627,17633)):
        raise ValueError("One of the first six crates did not finish its lifecycle")
    final = rows.get(17633)
    if final not in ((1,0,0x30), (2,1,0x64)):
        raise ValueError("Final crate is neither recorded broken nor fully collected")
    _, nt, wt, t = records[300]
    if nt<=95 or wt!=16 or data[t+95*wt+1]!=0x7f:
        raise ValueError("The original game did not save all seven Scout Flies")
    completed={i for i in (92,93,94,95) if unpack_from("<H",data,t+i*wt+8)[0]&0x100}
    if completed!={92,95}:
        raise ValueError("The original game did not save exactly the first two earned Cells")
    nums=[]
    for key in (205,206):
        inline,count,width,_=records[key]
        if count or width or inline >> 32:
            raise ValueError("Invalid native inline collectible counter format")
        nums.append(unpack_from("<f",inline.to_bytes(8,"little"))[0])
    if nums!=[7.,2.]:
        raise ValueError("Expected seven earned Flies and two Cells")
    if records[413][:3]!=(2,0,0):
        raise ValueError("Expected this bank to be the second native autosave")
    return final

if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("bank", type=Path)
    p.add_argument("--loader", type=Path, default=Path(__file__).resolve().parents[1] /
                   "verified-native-first-scout-cold-source" / "verify-first-scout-file.py")
    ns=p.parse_args()
    raw=ns.bank.read_bytes()
    generation, entries=run_path(str(ns.loader))["payload"](raw)
    final=audit(raw, entries)
    print(f"Generation {generation}; all Flies and both Cells; final crate state {final[0]}, pickups {final[1]}, flags 0x{final[2]:x}.")
