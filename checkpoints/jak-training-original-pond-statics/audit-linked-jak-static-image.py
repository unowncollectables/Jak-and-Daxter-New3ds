#!/usr/bin/env python3
"""Fail a local Jak build if its static relocations lie outside its ARM ELF image."""
from argparse import ArgumentParser
import json,re,struct,sys
from pathlib import Path

def get(blob,fmt,off):
    size=struct.calcsize(fmt)
    if off<0 or off+size>len(blob):
        raise ValueError("Truncated linked executable.")
    return struct.unpack_from(fmt,blob,off)

def open_static_image(p):
    b=p.read_bytes()
    if b[:7]!=b"\x7fELF\x01\x01\x01" or get(b,"<H",18)[0]!=40:
        raise ValueError("Expected a linked 32-bit ARM executable.")
    sect=get(b,"<I",32)[0]
    ent,n,strings=get(b,"<HHH",46)
    if ent!=40 or not 2<n<8192 or not 0<strings<n or sect+ent*n>len(b):
        raise ValueError("Invalid linked executable section table.")
    sections=[get(b,"<10I",sect+40*i) for i in range(n)]
    def span(i):
        if not 0<=i<n:raise ValueError("Invalid section number.")
        row=sections[i]
        off,sz=row[4:6]
        if off+sz>len(b):raise ValueError("Invalid executable section bounds.")
        return b[off:off+sz]
    found={}
    for i,sec in enumerate(sections):
        if sec[1]!=2:continue   # SHT_SYMTAB
        if sec[9]!=16:raise ValueError("Unexpected symbol record format.")
        table=span(i)
        if len(table)%16:raise ValueError("Malformed linked symbol table.")
        st=span(sec[6])
        for j in range(0,len(table),16):
            name,addr,sz,info,other,idx=get(table,"<IIIBBH",j)
            null=st.find(b'\0',name)
            if null<0:raise ValueError("Invalid linked symbol name.")
            key=st[name:null]
            if key in (b'gk_static_image',b'gk_static_image_end'):
                if key in found:raise ValueError("Duplicated linked static image marker.")
                found[key]=addr,idx
    if len(found)!=2:raise ValueError("Cannot locate both linked static image marks.")
    (low,section),(high,last)=found[b'gk_static_image'],found[b'gk_static_image_end']
    if section!=last or high<low or not 0<section<n or low<sections[section][3]:
        raise ValueError("Static image spans incompatible sections.")
    offset=low-sections[section][3]; data=span(section)
    if offset+high-low>len(data):
        raise ValueError("Static marks are not inside their executable section.")
    return data[offset:offset+high-low]

def check(image,manifest):
    m=re.search(r'#define GK_FIXUP_COUNT\s+(\d+)',manifest)
    if not m:raise ValueError("The matching port fixup manifest is missing.")
    a=re.search(r'gk_fixups\[GK_FIXUP_COUNT\]\s*=\s*\{(.*?)^\};',manifest,re.M|re.S)
    if not a:raise ValueError("The matching port fixup table is missing.")
    entry=re.findall(r'^[ \t]*\{\s*(\d+)\s*,\s*(\d+)\s*,\s*"([^\n]+?)"\s*\}\s*,?',a[1],re.M)
    if len(entry)!=int(m[1]):raise ValueError("Could not read every generated fixup entry.")
    invalid=[(int(w),name) for w,kind,name in entry if 4*int(w)+4>len(image)]
    if invalid:
        raise ValueError("Static relocation lies beyond the linked image: "+", ".join(f"{n} (word {w})" for w,n in invalid[:8]))
    loc=0xf4c24-0xc000  # original linked Training pond symbol, first field after basic tag
    count,converted,tick,normal=get(image,"<IIIf",loc)
    amplitudes=tuple(get(image,"<f",loc+16+28*i)[0] for i in range(3))
    if (count,converted,tick,normal,amplitudes)!=(3,0xffffffff,0,1.0,(40.0,40.0,20.0)):
        raise ValueError("The current authored three-wave Training object is not linked at its pinned address.")
    return {"static_bytes":len(image),"validated_relocations":len(entry),
            "training_wave_ptr":"0xf4c24","waves":count,"normal_scale":normal,
            "pair_pool_start":hex(0xc000+((len(image)+15)&~15))}
def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("arm_elf",type=Path)
    p.add_argument("gkmanifest",type=Path)
    a=p.parse_args()
    try: print(json.dumps(check(open_static_image(a.arm_elf),a.gkmanifest.read_text()),indent=2))
    except (ValueError,OSError,struct.error) as e:
        print(f"Jak build audit: {e}",file=sys.stderr)
        return 1
    return 0
if __name__=="__main__":
    raise SystemExit(main())
