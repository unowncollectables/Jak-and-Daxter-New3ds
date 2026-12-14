"""Generate original, antialiased interface art; reads no game files."""
import argparse
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
from math import sin, cos, hypot
import numpy as np

TITLES = ["Power Cells", "Precursor Orbs", "Scout Flies", "Options", "Load Game", "Save Game",
          "Loading…", "Saving…", "Load Failed", "Save Failed", "Replace Save?", "Return to Title?"]
ROWS = ["Game Options", "Graphics", "Sound", "Load Game", "Save Game", "Return to Title", "Back",
        "Slot 1", "Slot 2", "Slot 3", "Slot 4", "Saved", "Empty", "Checking…",
        "B   Options     START   Resume", "D-Pad   Navigate     A   Select", "Do not power off the system.",
        "A   OK", "Area totals are on your Field Journal.", "No", "Yes",
        "This slot already contains a save.", "Unsaved progress will be lost."]
S=4
def rot(im):
    return np.asarray(im,dtype=np.uint8)[::-1,:,::-1].transpose(1,0,2).copy().tobytes()

def generate(fonts):
    ink='#fff0cc'
    body0='#172725'
    body1='#344737'
    pale='#bdd4bf'
    gold='#e6b878'
    small=ImageFont.truetype(str(fonts/'dm-sans/DMSans_700Bold.ttf'),12*S)
    title=ImageFont.truetype(str(fonts/'eczar/Eczar_700Bold.ttf'),27*S)
    row=ImageFont.truetype(str(fonts/'dm-sans/DMSans_700Bold.ttf'),15*S)
    x0,y0=326,222
    bg=Image.new('RGB',(x0,y0));px=bg.load()
    for y in range(y0):
        for x in range(x0):
            light=max(0,1-hypot((x-106)/244,(y-44)/210))
            ripple=.65*sin(x/2.3+y/6.8)+.85*cos(y/4.9-x/5)
            px[x,y]=tuple(int(v+light*u+ripple) for v,u in ((16,18),(28,19),(27,16)))
    hi=bg.resize((x0*S,y0*S),Image.Resampling.BILINEAR)
    d=ImageDraw.Draw(hi)
    def line(pts,fill,w=.8):
        d.line([(round(x*S),round(y*S)) for x,y in pts],fill=fill,width=max(1,round(w*S)),joint='curve')
    for m,shade in [(2,'#bc945f'),(5,'#544a35'),(8,'#4c6150')]:
        w,h=x0-m-1,y0-m-1;n=11
        line([(m+n,m),(w-n,m),(w,m+n),(w,h-n),(w-n,h),(m+n,h),(m,h-n),(m,m+n),(m+n,m)],shade)
    line([(20,59),(131,59),(140,56),(241,56),(252,59),(306,59)],'#ab875c')
    line([(20,191),(306,191)],'#8c7456')
    for i in range(4):
        line([(233+j,20+5*i+4*sin(j/19+i*.6)) for j in range(74)],'#657262',.6)
    d.text((23*S,11*S),'P A U S E   /   F I E L D   J O U R N A L',font=small,fill=pale,anchor='lt')
    blobs=[rot(hi.resize((x0,y0),Image.Resampling.LANCZOS))]
    for label in TITLES:
        im=Image.new('RGB',(282*S,31*S), '#263b33')
        box=hi.crop((22*S,25*S,(22+282)*S,(25+31)*S))
        im.paste(box,(0,0))
        ImageDraw.Draw(im).text((0,1*S),label,font=title,fill=ink,anchor='lt')
        blobs.append(rot(im.resize((282,31),Image.Resampling.LANCZOS)))
    for label in ROWS:
        for active in (False,True):
            colour=gold if active else pale
            im=Image.new('RGB',(258*S,17*S),body1 if active else body0)
            t=ImageDraw.Draw(im)
            if active and label not in ("Saved", "Empty", "Checking…"):
                t.polygon([(1*S,8*S),(5*S,4*S),(9*S,8*S),(5*S,12*S)],fill=gold)
                t.line([(14*S,16*S),(252*S,16*S)],fill='#9a8255',width=2)
            t.text((15*S,2*S),label,font=row if label in ROWS[:14] else small,
                   fill=ink if active else colour,anchor='lt')
            blobs.append(rot(im.resize((258,17),Image.Resampling.LANCZOS)))
    return b''.join(blobs)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('output',type=Path)
    p.add_argument('--fonts',type=Path,default=Path('/usr/share/fonts/truetype/artifacts'))
    a=p.parse_args();a.output.write_bytes(generate(a.fonts))
