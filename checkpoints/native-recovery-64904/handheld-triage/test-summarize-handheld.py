import importlib.util
from pathlib import Path
import sys

p=Path(__file__).with_name("summarize-handheld.py")
spec=importlib.util.spec_from_file_location("handheld", p)
module=importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)
sample="""Jak and Daxter build 64904
PERF live: phase=6 n=120 mean_ms=37.60 p50_ms=33.34 p95_ms=50.00 max_ms=74.00 gt50=5 gt100=0
PERF live: phase=7 n=120 mean_ms=64.00 p50_ms=50.00 p95_ms=100.00 max_ms=208.00 gt50=27 gt100=5
PERF live: phase=8 n=120 mean_ms=122.00 p50_ms=117.00 p95_ms=150.00 max_ms=180.00 gt50=120 gt100=100
TRAIN PROFILE frame=99 n=60 goal=10.10 touch=1.00 actors=2.00 prep=1.50 acquire=70.00 terrain=5.25 cast=3.36 submit=2.00 drawavg=600.0 triavg=360000.0
TRAIN COLL frame=99 bg=2.500 prim=0.750 sphere=0.300 fg=0.250 calls=60/60/60/60
SFX original bank COMMON available: 3 cues
SFX original bank TRAINING missing
"""
r=module.parse(sample)
assert r["opening_phase_6"]["median_of_window_p50_ms"]==33.34
assert r["opening_phase_7"]["samples_above_100ms"]==5
assert r["training_phase_8"]["median_of_window_p50_ms"]==117.0
w,=r["training_cpu_windows"]
assert w["cpu_ms_excluding_acquire"]==22.21 and w["acquire_wait_ms"]==70.0
assert len(r["paired_diagnostic_windows"])==1
assert r["original_gameplay_bank_receipts"]=={"COMMON":{"cues":3},"TRAINING":{"asset_missing":True}}
assert not r["malformed_measurement_lines"]
try:
    module.parse(sample+sample)
except ValueError:
    pass
else:
    raise AssertionError("duplicate sessions must fail")
for log in sys.argv[1:]:
    rr=module.parse(Path(log).read_text(errors="replace"))
    print(f'{Path(log).parent.name}: build {rr["build"]}, {len(rr["training_cpu_windows"])} CPU windows, {rr["malformed_measurement_lines"]} malformed')
print("Synthetic phase, audio, session identity and CPU attribution checks passed")
