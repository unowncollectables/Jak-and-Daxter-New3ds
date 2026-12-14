#!/usr/bin/env python3
"""Read-only acceptance audit for one contiguous integrated Azahar playthrough."""
from argparse import ArgumentParser
from hashlib import file_digest
from pathlib import Path
import json
import re

LANES = (
    ('cold', 'current-cold-stock-iris-admission-qa.txt', (
        'Cold evidence and exact autosave bank digest validated without emulator-state restore',
        'Genuine ordinary route start for same-build continuation:')),
    ('course', 'current-warm-native-ordinary-training-reclaim-route-qa.txt', (
        'Same build, cold-confirmed real save, no forced transition:',
        'Cleared original upper spike strip using authentic roll jump:',
        'Actual native vent contact:', 'Original vent filled Blue meter:')),
    ('door', 'current-warm-native-vent-to-original-iris-qa.txt', (
        'Original iris pose fully open:', 'Walked through the original opened iris under normal controls:')),
    ('cell', 'current-warm-native-post-iris-cell-qa.txt', (
        'Earned original door Power Cell via actual contact:',
        'Normal movement after original door Cell:')),
    ('portal', 'current-warm-native-training-climb-and-portal-qa.txt', (
        'Native authored inland swim state from normal shore entry:',
        'Reached the original shore and regained ordinary grounded controls:',
        'All four original training Cells now earned on this run:',
        'Reached portal lawn on the original lift:',
        'Original return portal regained a settled Sandover player:',
        'Live Sandover renderer frames advanced:',
        'Disposable evidence replay point: actual-real-portal-live-sandover')),
    ('reload', 'current-cold-m3-earned-training-return-qa.txt', (
        'Actual newest earned bank and four original training tasks recovered:',
        'Normal control after exact cold reload:', 'Saved arrival zone:')),
)
NATIVE_PAD = re.compile(r'(?:[0-9a-f]+ [0-9]+ [0-9]+|p -?[0-9]+ -?[0-9]+ [0-9a-f]+ [0-9]+ [0-9]+)')

def digest(p):
    with p.open('rb') as source:
        return file_digest(source,'sha256').hexdigest()

def stages(work, candidate_sha):
    output=[]; previous=None; cut=False; seen_hash={}
    for key,pointer,expect in LANES:
        try:
            lane=Path((work/pointer).read_text().strip()).resolve(strict=True)
            build=Path((lane/'private-game-build').read_text().strip()).resolve(strict=True)
            if build not in seen_hash:
                seen_hash[build]=digest(build)
            if seen_hash[build]!=candidate_sha:
                output.append({'stage':key,'state':'older candidate; not counted'})
                cut=True
                continue
            if cut:
                output.append({'stage':key,'state':'not linked to accepted earlier stages'})
                continue
            if key not in ('cold','reload'):
                if previous is None or not (lane/'load.state').is_symlink() or not (lane/'load.state').samefile(previous/'play.state'):
                    raise ValueError('warm run did not load the preceding same-build replay')
                pad=(lane/'normal-inputs.log').read_text().splitlines()
                if not pad or not all(NATIVE_PAD.fullmatch(c) for c in pad):
                    raise ValueError('missing or non-native play inputs')
            if key=='reload':
                parent=json.loads((previous/'earned-four-cell-native-cold-input.json').read_text())
                source=json.loads((lane/'source-receipt.json').read_text())
                if parent!=source or source['builds_sha']!=candidate_sha or source['cells']!=4:
                    raise ValueError('cold run was not from the earned native bank')
            log=(lane/'result.log').read_text()
            pos=-1; found=[]
            for marker in expect:
                pos=log.find(marker,pos+1)
                if pos<0: break
                found.append(marker.rstrip(':'))
            exit_file=lane/'exit.txt'
            status=exit_file.read_text().split() if exit_file.is_file() else []
            if not status:
                output.append({'stage':key,'state':'running','verified_checks':found})
                cut=True
                continue
            if status!=['0','0'] or len(found)!=len(expect):
                raise ValueError(f'QA or emulator exit {status}; {len(found)}/{len(expect)} proof markers')
            output.append({'stage':key,'state':'verified','checks':found})
            previous=lane
        except FileNotFoundError:
            output.append({'stage':key,'state':'not started'})
            cut=True
        except (ValueError, OSError, KeyError, TypeError) as exc:
            output.append({'stage':key,'state':'not accepted','reason':str(exc)})
            cut=True
    return {'candidate_sha256':candidate_sha,'environment':'Azahar',
            'normal_training_return_and_cold_reload_passed':all(x['state']=='verified' for x in output),
            'physical_new_3ds_tested':False,'stages':output}

if __name__=='__main__':
    cli=ArgumentParser(description=__doc__)
    cli.add_argument('workspace',type=Path)
    cli.add_argument('exact_sha')
    a=cli.parse_args()
    if not re.fullmatch(r'[a-f0-9]{64}',a.exact_sha):
        cli.error('specify the exact candidate SHA-256')
    print(json.dumps(stages(a.workspace,a.exact_sha),indent=2))
