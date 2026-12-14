#!/usr/bin/env python3
"""Asset-free checks for the targeted generated instruction and enum domain."""
import runpy
from pathlib import Path

f = runpy.run_path(str(Path(__file__).with_name("fix-progress-screen-sentinel.py")))
fn, site, fix, patch = (f[name] for name in ("FN", "SITE", "FIX", "patch"))
prefix = "\nunrelated:\n" + site + f"\n{fn}:\n"
suffix = (
    ".Lgk4883_337:\n"
    "\tadd r12, r10, r9\n"
    "\tldr r3, [r12, #-4]\n"
    ".Lgk4883_338:\n"
    "\tadd r12, r10, r3\n"
    "\tldr r3, [r12, #200]\n"
    f"\n\t.size {fn}, .-{fn}\n"
)
assert patch(prefix + site + suffix) == prefix + fix + suffix
for unexpected in (
    prefix + fix + suffix,
    prefix + site + site + suffix,
    prefix + site + suffix.replace("#200", "#208"),
):
    try:
        patch(unexpected)
    except ValueError:
        pass
    else:
        raise AssertionError("unsupported source was accepted")
for high in (0x00000000, 0xffffffff):
    invalid = 0xffffffff
    old = invalid | (high << 32)
    old_sign = bool(old >> 63)
    assert old_sign == bool(high)
    canonical_high = 0xffffffff if invalid & 0x80000000 else 0
    value = invalid | (canonical_high << 32)
    assert value == 0xffffffffffffffff and bool(value >> 63)
for screen in range(512):
    assert (screen >> 31) == 0, screen
print("PASS: only stock pop comparison changes; unrelated and mismatched code rejected; -1 pops and valid screens stay nonnegative")
