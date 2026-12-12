"""Assemble source-only Workshop preview and emit a guarded private patch plan."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from
from subprocess import check_call, check_output
from tempfile import TemporaryDirectory
import json

SOURCE = Path(__file__).resolve().parent
GUEST_BYTE_BASE = 0x100000
BASELINE = "cf1c4046680dc9639b2a5f5e3a7ece4f8278db555dfbf5edaa18a07ce430bfe3"


def build(args, private):
    prefix = args.tools
    def run(tool, *options):
        check_call([prefix + tool, *map(str, options)])
    symbols, sections = {}, {}
    for name, parts in (
        ("keira_live_camera", (".keira_clock", ".keira_pose")),
        ("cast_with_talk_qa", (".text",)),
    ):
        obj, elf = [private / (name + ext) for ext in (".o", ".elf")]
        run("as", "-o", obj, SOURCE / (name + ".S"))
        run("ld", "-T", SOURCE / (name + ".ld"), "-o", elf, obj)
        for row in check_output([prefix + "nm", str(elf)], text=True).splitlines():
            cols = row.split()
            if len(cols) == 3:
                symbols[cols[2]] = int(cols[0], 16)
        for part in parts:
            raw = private / (part + ".bin")
            run("objcopy", "-O", "binary", "-j", part, elf, raw)
            sections[part] = raw.read_bytes()
    return symbols, sections


def make_plan(args, symbols, sections):
    guest = args.program.read_bytes()
    if sha256(guest).hexdigest() != BASELINE:
        raise ValueError("Unexpected exact forward preview baseline")
    def at(addr, n):
        offset = addr - GUEST_BYTE_BASE
        if not 0 <= offset <= len(guest) - n:
            raise ValueError(f"Out of range: {addr:#x}")
        return guest[offset:offset+n]
    def branch(addr, label, kind):
        delta = symbols[label] - addr - 8
        if delta % 4 or not -(1 << 25) <= delta < (1 << 25):
            raise ValueError(label)
        return (kind << 24) | ((delta >> 2) & 0xFFFFFF)
    hooks = []
    def hook(addr, old, new):
        if at(addr, 4) != pack("<I", old):
            raise ValueError(f"Mismatched stock word at {addr:#x}")
        hooks.append([addr, old, new])
    for addr, old, label, kind in (
        (0x4B4704, 0xEBFF8ED4, "new_story_mode", 0xEB),
        (0x4B597C, 0xEBFFA56A, "new_camera_open", 0xEB),
        (0x4B5994, 0xEB00B861, "no_unrelated_qa_fixture", 0xEB),
        (0x4B6180, 0xEBFF882A, "new_workshop_clock", 0xEB),
        (0x4B61A4, 0xE5993FF4, "retain_exact_authored_camera", 0xEB),
        (0x4FDFDC, 0xE3570006, "new_stage_dispatch", 0xEA),
        (0x21D234, 0xEA0B834D, "assistant_exact_gate", 0xEA),
        (0x4B2BD8, 0xEB03CB48, "actor_phase_probe", 0xEB),
        (0x47C364, 0xE3570006, "cast_dispatch", 0xEA),
        (0x47C38C, 0xE5190C04, "stage_beach_window", 0xEB),
        (0x47C464, 0xE59F9138, "pick_cast", 0xEB),
        (0x47C4B0, 0xE59F30F0, "pick_starts", 0xEB),
        (0x47C568, 0xEB012070, "pick_skin", 0xEB),
        (0x47C3F4, 0xEB011F96, "pick_overlay", 0xEB),
    ):
        hook(addr, old, branch(addr, label, kind))
    for addr, old, new in (
        (0x4B470C, 0xE3530005, 0xE3530006),
        (0x49EF48, 0xE3530005, 0xE3530006),
        (0x49F384, 0x005625A4, 0x005A5B80),
        (0x47C468, 0xE2844899, 0xE1A00000),
        (0x47C46C, 0xE2844D7B, 0xE1A00000),
    ):
        hook(addr, old, new)
    actor = next(x for x in json.loads(args.entities.read_text()) if x["aid"] == 15731)
    x, y, z = actor["trans"][:3]
    names = {}
    cast = bytearray(84)
    def string(s):
        if ".j3" in s and "/" not in s:
            s = "sdmc:/jak3ds/" + s
        if s not in names:
            names[s] = 0xAE2A00 + len(cast)
            cast.extend(s.encode("ascii") + b"\0")
        return names[s]
    for i, (role, mesh, render, vertices) in enumerate((
        ("assistant", "assistant-opening", "assistant-opening", 3981),
        ("eichar", "game-merc", "eichar", 3328),
        ("sidekick", "game-merc", "sidekick", 1311),
    )):
        fields = (mesh + ".j3dm", render + ".j3dl", role + "-lod0",
                  role + "-workshop-%u.j3da", role + "-assistant-introduction-blue-eco-switch")
        cast[28*i:28*(i+1)] = pack("<7I", *map(string, fields), vertices, 10)
    if len(cast) > 0x280:
        raise ValueError("Preview cast strings overlap segment array")
    code = [
        (0x5A5840, sections[".keira_clock"], 192),
        (0x5A5B80, at(0x5625A4, 96) + pack("<4I", 1293, 11, 11, 119), 112),
        (0x5A5C00, sections[".text"], 640),
        (0x5A5E80, sections[".keira_pose"], 372),
    ]
    for addr, data, n in code:
        if len(data) != n or any(at(addr, n)):
            raise ValueError(f"Unexpected code span at {addr:#x}")
    ram = [
        (0xAE2A00, cast),
        (0xAE2C80, pack("<12H", 0,118,235,353,470,588,705,823,940,1058,1175,1293)),
        (0xAE2D00, pack("<16f", 1,0,0,x,0,1,0,y,0,0,1,z,0,0,0,1)),
    ]
    def words(rows):
        out = []
        for addr,data in rows:
            raw = bytes(data) + bytes(-len(data)%4)
            out.append([addr, list(unpack_from(f"<{len(raw)//4}I", raw))])
        return out
    return {"baseline_sha256": BASELINE, "hooks": hooks,
            "zero_guard_code": words((a,b) for a,b,_ in code), "zero_guard_ram": words(ram),
            "other_zero_guard": [[0xAE2900, 8], [0xAE2E00, 36]]}


if __name__ == "__main__":
    p = ArgumentParser(description=__doc__)
    p.add_argument("program", type=Path, help="Private readable exact baseline, mapped at 0x100000")
    p.add_argument("entities", type=Path, help="Private village1-actors.json from the user's disc")
    p.add_argument("output", type=Path, help="Private patch manifest (do not commit)")
    p.add_argument("--tools", default="arm-none-eabi-", help="ARM tool executable prefix")
    a = p.parse_args()
    with TemporaryDirectory() as tmp:
        plan = make_plan(a, *build(a, Path(tmp)))
    with a.output.open("x") as f:
        json.dump(plan, f, indent=2)
        f.write("\n")
