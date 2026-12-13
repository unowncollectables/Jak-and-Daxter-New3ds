"""Check one normal Blue Eco pickup and real, unrefilled countdown after seven Flies."""
import argparse, re
from pathlib import Path

METER = (r'frame=(\d+) owned=1 active=1 kind=3 level=([0-9.]+) '
         r'clock=(\d+) start=(\d+) timeout=(\d+) full=(\d+) ticks=(\d+)')

def verify(result, emulator):
    start = re.search(r'^Original Blue Eco collected using ordinary pad input after all seven Flies: '
                      r'QA NATIVE ECO TIMER '+METER+r' .* aid=17618 ',result,re.M)
    end = re.search(r'^Native Blue Eco countdown fell without a refill: (\d+) (\d+) '
                    r'QA NATIVE ECO TIMER '+METER,result,re.M)
    if not start or not end:
        raise ValueError("Missing original pickup or clock event")
    f0,_,g0,s0,t0,max0,n0 = map(float,start.groups())
    emitted_before,emitted_after,f1,_,g1,s1,t1,max1,n1 = map(float,end.groups())
    if not (f1>f0 and g1>g0 and s0==s1 and t0==t1 and max0==max1 and
            emitted_before==n0 and emitted_after==n1 and max0>=n0>n1>0 and n0-n1==g1-g0):
        raise ValueError("The second reading does not prove that the original timer drained without a refill")
    if not re.search(r'^QA NATIVE ECO TIMER frame=\d+ owned=1 active=0 kind=0 ',emulator,re.M):
        raise ValueError("No uncharged starting observation")
    if not re.search(rf'^QA RECOVER PLAYER frame={int(f0)} .* cells=2 orbs=13 flies=7$',emulator,re.M):
        raise ValueError("The Blue pickup was not in the same earned run")
    if not re.search(rf'^QA NATIVE ECO TIMER frame={int(f1)} owned=1 active=1 kind=3 .* ticks={int(n1)}$',emulator,re.M):
        raise ValueError("The claimed second clock reading is absent from the native output")
    if not re.search(r'^Native Blue Eco charge / Journal QA CAPTURE frame \d+$',result,re.M):
        raise ValueError("No exact native screen witness")
    return int(n0),int(n1)

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("result",type=Path)
    p.add_argument("native_trace",type=Path)
    a=p.parse_args()
    print(verify(a.result.read_text(),a.native_trace.read_text()))
