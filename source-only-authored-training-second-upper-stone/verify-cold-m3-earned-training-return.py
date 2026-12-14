#!/usr/bin/env python3
"""Test earned training progress via a true cold title load without state restore."""
from hashlib import sha256
import json, math, os, re, sys, time
from pathlib import Path

l=Path(sys.argv[1])
log=l/"emulator.log"; fifo=l/"control"
stage=l/"home/share/azahar-emu/sdmc/jak3ds"
game=stage/"jakp0-s2-log.txt"
receipt=json.loads((l/"source-receipt.json").read_text())
bank=stage/"saves3ds"/receipt["name"]

def read(p):
    return p.read_text(errors="replace").rpartition("\n")[0]+"\n" if p.is_file() else ""

def tx(value):
    f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
    try: os.write(f,(value+"\n").encode())
    finally: os.close(f)

def await_new(pattern, old):
    stop=time.monotonic()+240
    while time.monotonic()<stop:
        t=read(log)
        rows=re.findall(pattern,t,re.M)
        if len(rows)>old:return rows[-1]
        if "Exception Type: Undefined Instruction" in t or "QA END" in t:break
        time.sleep(.15)
    raise RuntimeError(f"Timed out on expected stock observer receipt: {pattern}")

def command(value, pattern=r"^QA READY frame (\d+)$"):
    before=len(re.findall(pattern,read(log),re.M))
    tx(value)
    return await_new(pattern,before)

def select_menu():
    row=command("y",r"^QA RECOVER MENU .+$")
    print(row,flush=True)
    match=re.search(r" screens=([a-f0-9]+),([a-f0-9]+) option=(\d+)",row)
    if match and match.groups()[:2]==("10","10"):return int(match[3])
    return None

def pose():
    row=command("b",r"^QA BEACH .+$")
    m=re.search(r" state=([a-f0-9]+) .* name=([a-f0-9]+) xyz=([-0-9.,]+)",row)
    assert m,row
    return m[1],m[2],tuple(map(float,m[3].split(","))),row

try:
    await_new(r"^QA READY frame (\d+)$",0)
    assert not (l/"load.state").exists()
    assert not re.search(r"^QA RESTORE 1\b",read(log),re.M)
    assert sha256(bank.read_bytes()).hexdigest()==receipt["sha256"]
    for _ in range(3):
        if "LIVE title presented" in read(game):break
        command("0 375 0")
    else: raise RuntimeError("Original title never presented from cold boot")
    for value in ("8 18 52","20 18 52","100 28 150"):
        command(value)
    for _ in range(7):
        pos=select_menu()
        if pos is not None:break
        command("0 125 0")
    else: raise RuntimeError("Original file selector did not appear")
    for _ in range((2-pos)%4):command("20 18 70")
    assert select_menu()==2
    command("100 24 550")
    expected=rf"SOURCE native bank copied slot=3 generation={receipt['generation']}\b"
    for _ in range(12):
        if re.search(expected,read(game)):break
        command("0 125 0")
    else: raise RuntimeError("The game did not cold-load the newest earned bank")
    for _ in range(20):
        command("0 105 0")
        if not re.search(r"^QA RECOVER PLAYER .* (?:level=2af8|level=2d98) ",read(log),re.M):
            continue
        cur=pose()
        if cur[0]=="ba174" and cur[1] in ("2af8","2d98"):break
    else: raise RuntimeError("Original arrival did not settle into playable Geyser Rock or Sandover")
    saved=command("m",r"^QA ORIGINAL TRAINING LEDGER .+$")
    assert f" cells=4 orbs={receipt['orbs']} flies=7 " in saved,saved
    command("z",r"^QA STOCK GATE DONE .+$")
    tasks=re.findall(r"^QA STOCK GATE TASK frame=\d+ originalId=(\d+) status=[a-f0-9]+ complete=(\d+)$",
                     read(log),re.M)[-4:]
    assert tasks==[("92","1"),("93","1"),("94","1"),("95","1")],tasks
    print("Actual newest earned bank and four original training tasks recovered:",saved,cur[3],flush=True)
    for pulse in ("p 0 -16700 0 60 25","p 0 17000 0 78 22","p 17000 0 58 25"):
        command(pulse)
        after=pose()
        if after[1]==cur[1] and math.dist(cur[2],after[2])>.40:break
    else: raise RuntimeError(("No ordinary control after cold start",cur,after))
    if after[1]=="2d98":
        command("L",r"^QA LV FLAGS DONE .+$")
        witness=re.findall(r"^QA LV EXACT RENDER frame=\d+ stage=(\d+) world-frames=(\d+) mesh-verts=(\d+) mesh-draws=(\d+)$",
                           read(log),re.M)
        assert witness and witness[-1][0]=="2" and min(map(int,witness[-1][1:]))>0,witness
    assert sha256(bank.read_bytes()).hexdigest()==receipt["sha256"]
    print("Normal control after exact cold reload:",after[3],command("j",r"^QA CAPTURE frame \d+$"),flush=True)
    print("Saved arrival zone:",{"2af8":"Geyser Rock","2d98":"Sandover"}[after[1]],flush=True)
finally:
    try:tx("q")
    except OSError:pass
