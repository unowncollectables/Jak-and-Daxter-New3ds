"""Generate an opt-in GOAL bootstrap from the typed original boundary export.

No address, quoted pair, executable dispatch shim, or geometry lives in this
source. The emitted file is private generated data; compile it after the
original load-boundary and load-boundary-crossing-command types are defined.
"""
from argparse import ArgumentParser
from decimal import Decimal
from pathlib import Path
import json
import re

from export_typed_level_boundaries import KINDS, f32

SYMBOL = re.compile(r"[A-Za-z][A-Za-z0-9-]{0,126}\Z")
NATIVE_COMMAND = {number: name for name, number in KINDS.items()}


def value(form, kind):
    if not isinstance(form, dict) or set(form) != {kind}:
        raise ValueError("Invalid native argument type")
    s = form[kind]
    if not isinstance(s, str) or not 0 < len(s) <= 127:
        raise ValueError("Invalid native argument length")
    if kind == "string":
        if any(not 32 <= ord(c) < 127 for c in s):
            raise ValueError("Unsupported native string character")
        return json.dumps(s)
    if s == "#f":
        return s
    if not SYMBOL.fullmatch(s):
        raise ValueError("Unsupported native symbol")
    return "'" + s


def flt(raw):
    if type(raw) not in (int, float):
        raise ValueError("Expected a number")
    s = format(Decimal(format(f32(raw), ".9g")), "f")
    return s if "." in s else s + ".0"


def command(dst, obj):
    if obj is None:
        # The constructor sets the invalid opcode. Initialize arguments too,
        # just as the original absent command tuple used #f for both.
        name, a, b = "invalid", "#f", "#f"
    else:
        if (not isinstance(obj, dict) or set(obj) != {"cmd", "args"}
                or type(obj["cmd"]) is not int or obj["cmd"] not in NATIVE_COMMAND
                or not isinstance(obj["args"], list) or len(obj["args"]) != 2):
            raise ValueError("Invalid native command")
        name = NATIVE_COMMAND[obj["cmd"]]
        a = value(obj["args"][0], "string" if name == "checkpt" else "symbol")
        b = value(obj["args"][1], "symbol")
    return [
        f"    (set! (-> lb {dst} cmd) (load-boundary-cmd {name}))",
        f"    (set! (-> lb {dst} lev0) (the-as basic {a}))",
        f"    (set! (-> lb {dst} lev1) (the-as basic {b}))",
    ]


def record(obj):
    if not isinstance(obj, dict) or set(obj) != {
        "flags", "top", "bottom", "points", "forward", "backward"
    }:
        raise ValueError("Invalid boundary fields")
    flags, points = obj["flags"], obj["points"]
    if type(flags) is not int or flags not in range(4):
        raise ValueError("Invalid boundary flags")
    # Original engine uses uint8 vertex indices and a 4 KiB / 256-vertex
    # scratch area. Preserve concavity and authored height ordering.
    if not isinstance(points, list) or not (3 if flags & 1 else 2) <= len(points) <= 255:
        raise ValueError("Invalid boundary points")
    if obj["forward"] is None and obj["backward"] is None:
        raise ValueError("Missing boundary actions")
    out = [
        f"  (let ((lb (new 'global 'load-boundary {len(points)} #f #t)))",
        f"    (set! (-> lb flags) (the-as load-boundary-flags {flags}))",
        f"    (set! (-> lb top-plane) {flt(obj['top'])})",
        f"    (set! (-> lb bot-plane) {flt(obj['bottom'])})",
    ]
    for i, xy in enumerate(points):
        if not isinstance(xy, list) or len(xy) != 2:
            raise ValueError("Invalid boundary point layout")
        x, z = map(flt, xy)
        out += [f"    (set! (-> lb data {i} x) {x})",
                f"    (set! (-> lb data {i} z) {z})"]
    out += command("cmd-fwd", obj["forward"]) + command("cmd-bwd", obj["backward"])
    return out + ["    (none))"]


def emit(data):
    if (not isinstance(data, dict) or set(data) != {"schema", "record_order", "records"}
            or data["schema"] != "jak-level-boundaries-typed-v1"
            or data["record_order"] != "source" or not isinstance(data["records"], list)
            or not 1 <= len(data["records"]) <= 256):
        raise ValueError("Unsupported boundary export")
    # Original static-lb-list emits its arguments in reverse; the native
    # constructor prepends each boundary. Reversing here keeps exact linked
    # traversal order (and therefore precedence where volumes overlap).
    records = [record(row) for row in reversed(data["records"])]
    output = [";; Generated privately. Include after load-boundary.gc."]
    chunks = []
    for at in range(0, len(records), 8):
        fun = f"n3ds-boundary-bootstrap-{at//8:02d}"
        chunks.append(fun)
        output.append(f"(defun {fun} ()")
        for row in records[at:at+8]:
            output.extend(row)
        output.append("  (none))\n")
    output += ["(defun n3ds-install-native-load-boundaries ()",
               "  (when (not *load-boundary-list*)"]
    output += [f"    ({fun})" for fun in chunks]
    output += ["    (none))", "  (none))"]
    return "\n".join(output) + "\n"


if __name__ == "__main__":
    args = ArgumentParser(description=__doc__)
    args.add_argument("typed_export", type=Path)
    args.add_argument("private_goal_output", type=Path)
    ns = args.parse_args()
    result = emit(json.loads(ns.typed_export.read_text()))
    with ns.private_goal_output.open("x", encoding="ascii") as file:
        file.write(result)
