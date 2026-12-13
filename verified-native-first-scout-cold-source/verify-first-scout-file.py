#!/usr/bin/env python3
"""Verify the original, game-written first Scout Fly checkpoint without altering it."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack, unpack_from
import re

HEADER = 0x400
FOOTER = 0x10400


def payload(data):
    if len(data) != 0x10800 or data[:HEADER] != data[-HEADER:]:
        raise ValueError("Not a native bank with both matching headers")
    generation, expected, magic = unpack_from("<III", data)
    token = 0
    for raw, in iter_unpack("<I", data[HEADER:FOOTER]):
        token = (((token << 1) & 0xffffffff) ^
                 (0xffffffff if token & 0x80000000 else 0) ^ raw ^ 0x12345678)
    if generation == 0 or magic != 0x12345678 or expected != (token ^ 0xedd1e666):
        raise ValueError("Native bank checksum or generation is invalid")
    p = 0x450
    entries = {}
    while p+16 <= FOOTER:
        inline, count, width, key = unpack_from("<QIHH", data, p)
        if not key:
            break
        end = p+16+count*width
        if key in entries or end > FOOTER or (not width and count):
            raise ValueError("Invalid record layout")
        entries[key] = (inline, count, width, p+16)
        p = (end+15)&~15
    return generation, entries


def verify(data):
    generation, entries = payload(data)
    try:
        _, n, w, task = entries[300]
        wallet, lifetime, local = entries[202], entries[203], entries[204]
    except KeyError as error:
        raise ValueError("Missing original task table or Orb count") from error
    if n <= 95 or w != 16:
        raise ValueError("Original task table has no room for Geyser Rock")
    expected_cells = tuple(bool(unpack_from("<H",data,task+idx*w+8)[0]&0x100)
                           for idx in (92,93,94,95))
    task_stage, mask = data[task+95*w:task+95*w+2]
    # user-uint8[0] is a task stage, not a Fly count. get-reminder(0)
    # reads user-uint8[1], the mask used by the original buzzer-count.
    if expected_cells != (True,False,False,False) or task_stage != 2 or mask != 1:
        raise ValueError("Expected only the first Cell and original Scout Fly index zero")
    wallet_value, lifetime_value = (unpack_from("<f", e.to_bytes(8,"little"))[0]
                                    for e in (wallet[0],lifetime[0]))
    if local[2] != 1 or local[1] < 1 or (wallet_value,lifetime_value,data[local[3]]) != (13,13,13):
        raise ValueError("Expected the earned 13 Orbs in all three native counters")
    return generation, mask.bit_count(), sha256(data).hexdigest()


def verify_cold(data, exact_copied_bank, result):
    check = verify(data)
    if exact_copied_bank != data:
        raise ValueError("A cold test used a different or modified native bank")
    if not re.search(r"^Verified all 13 native counters immediately on the actual cold load:",result,re.M):
        raise ValueError("No native title load of the 13 Orbs")
    if not re.search(r"^First earned Cell and Scout Fly persisted; original actors stayed collected:.*cells=1 orbs=13 flies=1(?:\s|$)",result,re.M):
        raise ValueError("No native readback of the full 1/13/1 ledger")
    line = next((s for s in result.splitlines() if s.startswith(
                 "First earned Cell and Scout Fly persisted; original actors stayed collected:")),"")
    for aid in (18827,17627):
        p = re.search(rf"aid={aid}\s(?:(?!aid=).)*?\bperm=([a-f0-9]+)",line)
        if not p or not (int(p[1],16)&4):
            raise ValueError(f"Original actor {aid} was not verified collected")
    if not re.search(r"^Exact first Scout Fly, first Cell and 13 earned Orbs survived a full cold restart; normal control returned\.",result,re.M):
        raise ValueError("No ordinary movement was confirmed after cold restart")
    return check


def main():
    parser=ArgumentParser(description=__doc__)
    parser.add_argument("original_saved_bank",type=Path)
    parser.add_argument("--cold-bank",type=Path)
    parser.add_argument("--cold-result",type=Path)
    a=parser.parse_args()
    data=a.original_saved_bank.read_bytes()
    if bool(a.cold_bank) != bool(a.cold_result):
        parser.error("pass both cold-load evidence paths, or neither")
    if a.cold_bank:
        if a.cold_bank.resolve()==a.original_saved_bank.resolve():
            parser.error("cold evidence must be a distinct test copy")
        result=verify_cold(data,a.cold_bank.read_bytes(),a.cold_result.read_text(errors="replace"))
    else:
        result=verify(data)
    gen,count,digest=result
    print(f"Native bank verified: generation {gen}, first Cell, 13 Orbs, {count} original Scout Fly, SHA-256 {digest}.")


if __name__=="__main__":
    main()
