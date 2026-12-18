"""Fail-closed visual pilot for the stock Load Game menu in disposable Jak QA."""
from pathlib import Path
from hashlib import sha256

DIM=(400,480)
INACTIVE=bytes((33,31,26))
HIGHLIGHT=bytes((51,53,46))
def ppm(path):
    fields=path.read_bytes().split(b'\n',3)
    if len(fields)!=4 or fields[:3]!=[b'P6',b'400 480',b'255'] or len(fields[3])!=400*480*3:
        raise ValueError('not a complete native QA PPM')
    return fields[3]
def region(data,x0,x1,y0,y1):
    return b''.join(data[(y*400+x0)*3:(y*400+x1)*3] for y in range(y0,y1))
def title_plate(data):
    # Cropped above the first selection row; these bytes cannot come from
    # the stock file picker or another progress screen accidentally.
    return sha256(region(data,64,336,293,327)).digest()
def selected_main_row(data,sig):
    if title_plate(data)!=sig:return None
    colors=[]
    for y in (341,365,389,413):
        pixels={region(data,x,x+1,q,q+1) for x in (275,280,300) for q in range(y-2,y+3)}
        if pixels=={INACTIVE}:colors.append(False)
        elif pixels=={HIGHLIGHT}:colors.append(True)
        else:return None
    return colors.index(True) if colors.count(True)==1 else None
def load_slot_key(data):
    return sha256(region(data,72,330,284,430)).digest()
