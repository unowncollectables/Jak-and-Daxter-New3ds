#!/usr/bin/env python3
"""Author a sharp native 3DS card for the game's real first-autosave notice."""
from pathlib import Path
import argparse
from PIL import Image,ImageDraw,ImageFont
S,W,H=4,272,134
def main(out,fonts,saving):
    bg=Image.new('RGB',(W*S,H*S),'#172c29')
    d=ImageDraw.Draw(bg)
    q=lambda x: tuple(int(i*S) for i in x)
    def poly(p,fill):d.polygon([q(a) for a in p],fill=fill)
    def line(p,ink,width=1):d.line([q(a) for a in p],fill=ink,width=width*S,joint='curve')
    def text(y,msg,face,sz,ink):
        f=ImageFont.truetype(str(fonts/face),sz*S)
        assert d.textlength(msg,font=f)<(W-20)*S,msg
        d.text(q((W/2,y)),msg,font=f,fill=ink,anchor='mt')
    pts=[(1,11),(11,1),(261,1),(271,11),(271,123),(261,133),(11,133),(1,123)]
    poly(pts,'#203a32')
    line(pts+[pts[0]],'#bb915f')
    line([(10,11),(262,11)],'#577265')
    line([(15,44),(107,44),(115,42),(157,42),(165,44),(257,44)],'#99704e')
    for x in (22,250):
        poly([(x,16),(x+3,19),(x,22),(x-3,19)],'#d9a96d')
    text(15,'Saving to your New 3DS' if saving else 'Saved to your New 3DS','eczar/Eczar_700Bold.ttf',20,'#fff1cc')
    if saving:
        text(56,'Please wait.','dm-sans/DMSans_700Bold.ttf',15,'#e7e5c8')
        text(82,'Keep the SD card inserted.','dm-sans/DMSans_400Regular.ttf',12,'#a5c8be')
    else:
        text(56,'Your progress has been saved.','dm-sans/DMSans_400Regular.ttf',13,'#e7e5c8')
        text(75,'Auto-save is enabled.','dm-sans/DMSans_400Regular.ttf',12,'#a5c8be')
        d.rounded_rectangle(q((84,96,188,121)),radius=4*S,fill='#223e35',outline='#a77b52',width=S)
        text(101,'A   Continue','dm-sans/DMSans_700Bold.ttf',13,'#ffde9b')
    im=bg.resize((W,H),Image.Resampling.LANCZOS)
    if out.suffix=='.png':
        im.save(out)
    else:
        pix=im.load()
        out.write_bytes(bytes(c for x in range(W) for y in range(H-1,-1,-1) for c in pix[x,y][::-1]))
if __name__=='__main__':
    a=argparse.ArgumentParser(description=__doc__)
    a.add_argument('out',type=Path)
    a.add_argument('--fonts',type=Path,default=Path('/usr/share/fonts/truetype/artifacts'))
    a.add_argument("--saving",action="store_true")
    x=a.parse_args();main(x.out,x.fonts,x.saving)
