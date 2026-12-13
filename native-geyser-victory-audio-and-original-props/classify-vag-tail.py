#!/usr/bin/env python3
"""Read a privately supplied original VAG; report the end of audible content."""
from pathlib import Path
import argparse
from array import array
import sys,subprocess

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('vag',type=Path)
    p.add_argument('--cursor',type=int,help='sample cursor logged at the native CSND stop')
    p.add_argument('--threshold',type=int,default=128,help='absolute PCM16 amplitude')
    a=p.parse_args()
    if not 0<=a.threshold<=32767:p.error('use a PCM16 amplitude')
    if a.cursor is not None and a.cursor<0:p.error('cursor cannot be negative')
    raw=subprocess.check_output(['ffmpeg','-hide_banner','-loglevel','error','-i',str(a.vag),'-f','s16le','-'])
    pcm=array('h');pcm.frombytes(raw)
    if sys.byteorder=='big':pcm.byteswap()
    last=next((i+1 for i in range(len(pcm)-1,-1,-1) if abs(pcm[i])>a.threshold),0)
    print(f'{len(pcm)} samples, final above-threshold sample ends at {last}')
    if a.cursor is None:return
    left=max((abs(x) for x in pcm[a.cursor:]),default=0)
    print(f'At cursor {a.cursor}, the omitted tail peaks at {left} in PCM16.')
    if a.cursor<last:raise SystemExit(2)

if __name__=='__main__':
    main()
