#!/usr/bin/env python3
"""Select an untouched native QA bank after the real course and portal pass."""
import argparse
from hashlib import sha256
import json, re
from pathlib import Path
from runpy import run_path
from struct import unpack_from

EXACT_CANDIDATES = {
    "22aba49222a559de3c00a00ae6ccdb1cf19857c63c4a74491fb3c8fff0bd9d68": "original live-key swim candidate",
    "90c781498cf7af4181b914a56a4246c54248bafb7a2c1fe7d885981467ca7f42": "stock Training water activation and parent states candidate",
    "aa231bd77bb6e67ae6ce62725f391d957b33ad57c8cf41a5d44112230189c3c1": "stock Training water activation candidate",
    "4396c0c49e0ca3ff01afaf42aebd6655f6d4cadf2bc1837f65b19e989747e249": "stock Blue projectile inheritance candidate",
    "ec1f3d41af0445a502b04a776e24e4217ed91cc96ba9d43c1b2c6f607152fc41": "stock training iris admission candidate",
    "16eeec6378a33c831ef150b4ee281a2376b63a59e186608589980413a42e402b": "stock swim state ordering candidate",
    "42415a5b0295fa5e89bd086706120eb3c0c3e5569a7a77b36e7a1914ebe6a353": "bounded host-stack candidate",
    "154c6f230028fdc0d2388babe7b584bfb00394b194b96b3c423477f9bc679ba2": "stock-winding candidate",
    "e289dfc955d783406d662703e951ab46feedd3e4a99fffd9fe9bc071f5d21218": "M3",
    "c96308b6cccb755821d1ffada26960db9b9df239f05650d460b25455b736815d": "M4",
}
COURSE = "All four original training Cells now earned on this run:"
PORTAL = "Original return portal regained a settled Sandover player:"
PLAYABLE = "Live Sandover renderer frames advanced:"


def bank_ledger(payload, data):
    gen, e = payload(data)
    _, rows, width, table = e[300]
    if rows <= 95 or width != 16:
        raise ValueError("Missing native training task table")
    four = all(unpack_from("<H", data, table + i*width + 8)[0] & 0x100
               for i in (92, 93, 94, 95))
    mask = data[table+95*width+1]
    wallet, lifetime = (unpack_from("<f", e[i][0].to_bytes(8,"little"))[0]
                        for i in (202,203))
    local = e[204]
    if local[2] != 1 or local[1] < 1:
        raise ValueError("No native Geyser Rock Orb counter")
    orbs = data[local[3]]
    if not four or mask != 127 or not (13 <= orbs <= 50):
        raise ValueError("Bank does not contain all earned training cells and flies")
    if not (wallet == lifetime == orbs):
        raise ValueError("Native Orb counters differ")
    return gen, orbs


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("work",type=Path)
    p.add_argument("accepted_lane",type=Path)
    a = p.parse_args()
    w = a.work.resolve()
    lane = a.accepted_lane.resolve()
    if not lane.is_relative_to(w) or not lane.name.startswith("qa-warm-native-training-climb-and-portal-"):
        p.error("Not the exact training-to-portal QA lane")
    if (lane/"exit.txt").read_text().split() != ["0","0"]:
        p.error("Both the sequence and its emulator must pass")
    candidate=sha256(Path((lane/"private-game-build").read_text().strip()).read_bytes()).hexdigest()
    if candidate not in EXACT_CANDIDATES:
        p.error("Unexpected 3DSX")
    log = (lane/"result.log").read_text(errors="strict")
    marks = [log.find(x) for x in (COURSE,PORTAL,PLAYABLE)]
    if not 0 <= marks[0] < marks[1] < marks[2] or not re.search(r"^Disposable evidence replay point: actual-real-portal-live-sandover",log,re.M):
        p.error("No contiguous played course, actual portal, and visible gameplay receipt")
    payload = run_path(str(w/"verified-native-first-scout-cold-source/verify-first-scout-file.py"))["payload"]
    home=(lane/"home").resolve(strict=True)
    if (home.parent not in (lane,Path("/tmp")) or
            not home.name.startswith("jak-native-disposable-sd-home-")):
        p.error("Earned banks must live in this lane's disposable emulator home")
    banks=home/"share/azahar-emu/sdmc/jak3ds/saves3ds"
    if not banks.is_dir() or banks.resolve()!=banks:
        p.error("Earned native bank directory must be private, with no redirected ancestors")
    viable=[]
    for filename in ("slot3.a","slot3.b"):
        bank=banks/filename
        if not bank.is_file() or bank.is_symlink() or bank.resolve()!=bank:
            continue
        data=bank.read_bytes()
        try:
            generation, orbs=bank_ledger(payload,data)
        except (ValueError,KeyError) as exc:
            print(f"Ignoring {filename}: {exc}",flush=True)
            continue
        viable.append((generation,sha256(data).hexdigest(),orbs,filename,bank))
    if not viable:
        raise SystemExit("No genuine four-Cell bank found in this played lane. Use the game's normal save option before a cold test; never edit a bank.")
    latest=max(r[0] for r in viable)
    if len({r[1] for r in viable if r[0]==latest}) != 1:
        raise SystemExit("Conflicting banks with the same latest generation")
    generation,digest,orbs,filename,bank=max(viable)
    saved=lane/"untouched-earned-four-cell-bank"
    saved.mkdir(exist_ok=True)
    duplicate=saved/filename
    if duplicate.is_symlink():
        raise SystemExit("Do not write through a symlink")
    if not duplicate.exists():
        with duplicate.open("xb") as f:f.write(bank.read_bytes())
    if sha256(duplicate.read_bytes()).hexdigest()!=digest:
        raise SystemExit("Cold-input copy differs from the original played bank")
    out=dict(bank=str(duplicate), name=filename, sha256=digest, generation=generation, orbs=orbs,
             cells=4,flies=7, builds_sha=candidate, build_label=EXACT_CANDIDATES[candidate], stage_at_cold_load_not_yet_verified=True)
    (lane/"earned-four-cell-native-cold-input.json").write_text(json.dumps(out,indent=2)+"\n")
    print(json.dumps(out,indent=2))


if __name__=="__main__":
    main()
