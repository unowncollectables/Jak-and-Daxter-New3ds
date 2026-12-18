"""Summarize physical New 3DS TRAINPERF receipts; do not use Azahar traces as FPS evidence."""
import argparse, re, statistics
from pathlib import Path

TRACE = re.compile(r'(?m)^TRAINPERF frame=(\d+) n=(\d+) over33=(\d+) '
    r'cadence_us=(\d+) worst_us=(\d+) goal_us=(\d+) audio_us=(\d+) '
    r'world_us=(\d+) acquire_us=(\d+)\s*$')
BUILD = re.compile(r'(?m)^Jak and Daxter 3DS private preview build (\d+)\s*$')

def summarize(raw, build):
    versions = BUILD.findall(raw)
    if versions != [str(build)]:
        raise ValueError(f'Expected a single complete log for build {build}; got {versions!r}')
    rows = [tuple(map(int, m.groups())) for m in TRACE.finditer(raw)]
    if not rows:
        raise ValueError('No TRAINPERF windows; cannot measure cadence from this log')
    prior = 0
    for frame,n,over,mean,worst,goal,audio,world,acquire in rows:
        if frame <= prior or n != 120 or over > n or not 0 < mean <= worst or acquire > world:
            raise ValueError(f'Invalid or conflicting window at frame {frame}')
        prior = frame
    count = sum(r[1] for r in rows)
    misses = sum(r[2] for r in rows)
    print(f'Build {build}: {len(rows)} full Geyser Rock timing windows / {count} render-loop samples')
    print('frame | frame cadence (ms) | worst (ms) | over 33.33 ms | GOAL / audio / world (ms) | acquire inside world')
    for f,n,o,c,w,g,a,r,q in rows:
        print(f'{f} | {c/1000:.2f} | {w/1000:.2f} | {o}/{n} | {g/1000:.2f} / {a/1000:.2f} / {r/1000:.2f} | {q/1000:.2f}')
    centers=[r[3] for r in rows]
    worsts=[r[4] for r in rows]
    worst=max(worsts)
    median=statistics.median(centers)
    big=[r for r in rows if r[4]>=50000]
    print(f'{misses}/{count} intervals crossed the strict 33.33 ms budget; timer and display pacing can cross it by a fraction of a millisecond.')
    print(f'Median window mean {median/1000:.2f} ms; largest sampled interval {worst/1000:.2f} ms.')
    print(f'{len(big)}/{len(rows)} windows contained at least one interval of 50 ms or longer. Window maxima do not reveal the total hitch count.')
    if big:
        print('First long-interval windows (loop index, worst ms): '+
              ', '.join(f'{r[0]}, {r[4]/1000:.1f}' for r in big[:8]))
    g=statistics.median(r[5] for r in rows)/1000
    audio=statistics.median(r[6] for r in rows)/1000
    world_work=statistics.median(r[7]-r[8] for r in rows)/1000
    acquire=statistics.median(r[8] for r in rows)/1000
    print(f'Median window costs: GOAL {g:.2f} ms, audio {audio:.2f} ms, world excluding acquire {world_work:.2f} ms, acquire {acquire:.2f} ms.')
    print('Cadence measures render-loop intervals, not unique displayed frames. Acquire wait is not GPU execution time.')

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('log',type=Path)
    ap.add_argument('--build',type=int,required=True)
    args=ap.parse_args()
    try:
        summarize(args.log.read_bytes().decode('latin1'),args.build)
    except ValueError as e:
        ap.error(str(e))

