#!/usr/bin/env python3
"""Exercise the actual native Sequence C recovery function against host fixtures."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

p=argparse.ArgumentParser(description=__doc__)
p.add_argument("patched_gklite",type=Path)
p.add_argument("--cc",default="cc")
a=p.parse_args()
native=a.patched_gklite.read_text()
start=native.index("void gk_source_sequence_c_release_pending_link(")
end=native.index("void gk_source_sequence_c_native_play_trace(",start)
fixture=Path(__file__).with_name("test-sequence-c-sidekick.c")
with tempfile.TemporaryDirectory(prefix="jak-sequence-c-check-") as path:
    work=Path(path)
    (work/"guard-actual.inc").write_text(native[start:end])
    shutil.copyfile(fixture,work/fixture.name)
    exe=work/"test-sequence-c"
    subprocess.run([a.cc,"-std=c11","-fsanitize=address,undefined","-g","-O1",
                    "-Wall","-Wno-misleading-indentation",str(work/fixture.name),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],env=dict(os.environ,ASAN_OPTIONS="detect_leaks=0"),check=True)
