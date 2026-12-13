"""Derive a read-only gate compiler probe from the repository's title probe."""
from argparse import ArgumentParser
from pathlib import Path

def derive(src):
    edits={
        'HERE = os.path.dirname(os.path.abspath(__file__))':
            'HERE = os.environ["ORIGINAL_RUNG_TOOLS"]',
        "('levels/demo/static-screen.gc', 'levels/title/title-obs.gc')":
            "('levels/village_common/villagep-obs.gc', 'levels/training/training-part.gc')",
        'b84-title-try':'original-training-gate-compile-try',
        "SEED = f'{ROOT}/tools/opengoal/seed-symbols-b35.txt'":
            "SEED = os.environ.get('ORIGINAL_GATE_SYMBOL_SEED', f'{ROOT}/tools/opengoal/seed-symbols-b35.txt')",
    }
    for before,after in edits.items():
        if src.count(before)!=1:
            raise ValueError(f"unexpected original compiler-probe source: {before}")
        src=src.replace(before,after)
    return src

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('original_title_probe',type=Path)
    p.add_argument('separate_outside_repo_probe',type=Path)
    a=p.parse_args()
    with a.separate_outside_repo_probe.open('x') as f:
        f.write(derive(a.original_title_probe.read_text()))
