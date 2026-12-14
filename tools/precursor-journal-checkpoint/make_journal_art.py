"""Paint the 320 x 240 journal from original vector shapes and OFL fonts.

No assets or imagery from the original game are read. Output is authored
framebuffer art, native BGR8, with column-major/bottom-first CTR layout.
"""
import argparse
from pathlib import Path
from math import sin,cos,pi,hypot
import random
from PIL import Image,ImageDraw,ImageFont

W,H,S=320,240,4
ARECT=(39,73,240,21)
LOCK=(15,96,290,54)
DW,DH=13,23
ROOT=Path('/usr/share/fonts/truetype/artifacts')
GOLD='#ffde9b'
PAPER='#fff1cc'
INK='#a5c8be'
TEAL='#8ce2cd'
def main(fonts,out):
    out.mkdir(parents=True,exist_ok=True)
    def ft(f,n,size):
        return ImageFont.truetype(str(fonts/f/n),int(size*S))
    title=ft('eczar','Eczar_700Bold.ttf',30)
    place=ft('eczar','Eczar_700Bold.ttf',20)
    label=ft('dm-sans','DMSans_700Bold.ttf',11)
    micro=ft('dm-sans','DMSans_700Bold.ttf',9)
    ctrl=ft('dm-sans','DMSans_400Regular.ttf',11)
    digit=ft('eczar','Eczar_700Bold.ttf',24)
    def xy(seq): return tuple(round(v*S) for v in seq)
    def painting(im):
        d=ImageDraw.Draw(im)
        def line(ps,col,w=1):d.line([xy(p) for p in ps],fill=col,width=max(1,round(w*S)),joint='curve')
        def polygon(ps,fill,stroke=None,w=1):
            P=[xy(p) for p in ps];d.polygon(P,fill=fill)
            if stroke:d.line(P+[P[0]],fill=stroke,width=round(w*S),joint='curve')
        def ell(cx,cy,rx,ry,fill=None,col=None,w=1):
            d.ellipse(xy((cx-rx,cy-ry,cx+rx,cy+ry)),fill=fill,outline=col,width=max(1,round(w*S)))
        def arc(cx,cy,r,a,b,col,w=1):d.arc(xy((cx-r,cy-r,cx+r,cy+r)),a,b,fill=col,width=max(1,round(w*S)))
        def tx(x,y,s,f,c,center=False):
            d.text(xy((x,y)),s,font=f,fill=c,anchor='mt' if center else 'lt')
        def caps(x,y,s,c,space=1.2):
            for ch in s:
                tx(x,y,ch,micro,c)
                x+=d.textlength(ch,font=micro)/S+space
        def diamond(x,y,r,c):
            polygon([(x,y-r),(x+r,y),(x,y+r),(x-r,y)],c)
        def radial(cx,cy,r,n,rot=-pi/2):
            return [(cx+cos(rot+2*pi*i/n)*r,cy+sin(rot+2*pi*i/n)*r) for i in range(n)]
        return line,polygon,ell,arc,tx,caps,diamond,radial
    rng=random.Random(84011)
    bg=Image.new('RGB',(W,H))
    pix=bg.load()
    for y in range(H):
        for x in range(W):
            blend=max(0,1-hypot((x-88)/245,(y-51)/197))
            weave=sin(y*.188+x*.101)*1.1+sin(y*.033+x*.143)*.65
            j=rng.choice((-2,-1,0,0,0,0,1,2))+weave
            edge=max(0,(4-min(x,y,W-1-x,H-1-y))*1.7)
            pix[x,y]=tuple(max(0,round(v+blend*q+j-edge)) for v,q in ((14,23),(25,27),(25,22)))
    im=bg.resize((W*S,H*S),Image.Resampling.BILINEAR)
    line,poly,ell,arc,tx,caps,dia,rad=painting(im)
    # Tapered border, offset copper engraving and bezel grooves.
    for e,col in [(4,'#6e583b'),(6,'#3d5146'),(8,'#172c2a')]:
        f=10
        line([(e,e+f),(e+f,e),(320-e-f,e),(320-e,e+f),(320-e,240-e-f),
              (320-e-f,240-e),(e+f,240-e),(e,240-e-f),(e,e+f)],col,.85)
    for x,v in ((10,1),(310,-1)):
        for y,k in ((10,1),(230,-1)):
            line([(x,y+12*k),(x,y+6*k),(x+6*v,y),(x+18*v,y)],'#b17f4d',1.4)
            line([(x+3*v,y+14*k),(x+3*v,y+8*k),(x+8*v,y+3*k),(x+13*v,y+3*k)],'#624f3a',.9)
            dia(x+14*v,y+5*k,1.4,'#b88d59')
    # Fine embossed coastal contours behind the title seal.
    for n in range(7):
        p=[(184+i,25+n*5+sin(i*.053+n*.53)*8+sin(i*.116+n*.44)*2.8) for i in range(113)]
        line(p,('#485449','#425044','#38483f')[n%3],.55)
    caps(24,18,'THE PRECURSOR','#b6d5ba',1.62)
    tx(23,30,'Field Journal',title,'#16221c')
    tx(22,28,'Field Journal',title,PAPER)
    line([(20,60),(208,60),(219,57),(239,57),(249,61),(299,61)],'#9d7952',.95)
    line([(20,62),(149,62),(155,64),(211,64),(221,61),(240,61),(250,64),(299,64)],'#2e6155',.8)
    for x in (20,298):dia(x,61,1.65,'#e9bc76')
    # Original geometric Precursor-inspired brass seal.
    cx,cy=273,35
    gear=[]
    for i in range(36):
        an=i*pi/18-pi/2;r=24.6 if i%4 in (1,2) else 22.8
        gear.append((cx+r*cos(an),cy+r*sin(an)))
    poly(gear,'#252a23','#7c5c40',1)
    ell(cx,cy,21,21,'#233c35','#c79659',1.2)
    ell(cx,cy,18,18,'#1b302d','#5a734e',1)
    for a,b in ((-165,-40),(16,128)):arc(cx,cy,20,a,b,'#e1b977',1.1)
    pupils=rad(cx,cy+0.4,12.5,3)
    poly(pupils,'#547d65','#e3b56f',1.15)
    poly([(273,26),(280,37),(273,42),(266,37)],'#79c7a7','#caedd5',.9)
    dia(273,34,3.4,'#e3fff0')
    for x,y in rad(cx,cy,14.8,6,pi/6):ell(x,y,1,1,'#c49f67')
    # Location glyph to the left of the real-area strip.
    ell(27,81,8,8,'#203b35','#71896c',1)
    poly([(27,74),(30,81),(27,88),(24,81)],'#9ad2b4','#b5dcad',.65)
    poly([(27,74),(27,81),(24,81)],'#f0d69c')
    line([(39,93),(295,93)],'#5a6d56',.8)
    # One vault rather than three cards.
    poly([(17,107),(28,97),(293,97),(303,107),(303,141),(294,150),(26,150),(17,141)],
         '#172925','#7e6b4d',1)
    line([(21,108),(30,101),(290,101),(299,108)],'#526957',.8)
    line([(27,148),(294,148)],'#303e30',.7)
    for i,x in enumerate((24,119,210)):
        c=('gold','orb','fly')[i]
        ell(x+18,117,16,16,'#0e211f','#5c7059',.9)
        arc(x+18,117,15,187,292,'#9b865d',1.1)
        arc(x+18,117,15,30,109,'#3e5f51',.8)
        if c=='gold':
            pts=rad(x+18,120,11,6)
            poly(pts,'#9b581d','#ffc373',1.05)
            poly([(x+18,109),(x+27,114.6),(x+18,120),(x+9,114.6)],'#f5bd62')
            poly([(x+18,120),(x+27,114.6),(x+27,125.4),(x+18,131)],'#c67830')
            poly(rad(x+18,120,5.2,6),'#ffdc9a','#ffecb3',.7)
        elif c=='orb':
            ell(x+18,120,8,12,'#aa5741','#fbb476',.9)
            ell(x+16.5,116,5.3,6.5,'#e88d61')
            arc(x+18,120,6,122,223,'#ffd5a3',1.05)
            line([(x+11,120),(x+16,124),(x+22,122),(x+24,117)],'#ffd09a',1.1)
            line([(x+18,110),(x+17,115),(x+20,117)],'#ffe1af',.75)
        else:
            ell(x+12.5,116.5,5.8,4,'#9eced6','#d1f6e6',.8)
            ell(x+23.5,116.5,5.8,4,'#80bdb4','#cbf8dd',.8)
            ell(x+18,122,5.8,7.1,'#408a79','#b5e3be',.9)
            ell(x+18,119,4.5,3,'#edefa6')
            line([(x+15,124),(x+21,124)],'#194740',.95)
            line([(x+16,127),(x+20,127)],'#194740',.95)
        tx((66,160,255)[i],137,('Power Cells','Precursor Orbs','Scout Flies')[i],micro,('#f2d6a4','#ffcfab','#b6e5d1')[i],True)
        if i<2:
            dia(x+87.3,124,1.9,'#8b7959')
            line([(x+87.3,109),(x+87.3,119),(x+87.3,130),(x+87.3,141)],'#496052',.85)
    # Direct controls on the cover, not faux touch targets.
    caps(21,161,'TRAIL CONTROLS','#b7d5b7',1.18)
    line([(114,165),(299,165)],'#70684d',.8)
    def mark(x,y,ch,bright,desc):
        ell(x,y,7,7,'#2d4238','#6b8061',1)
        if ch=='○':
            ell(x,y,4.2,4.2,'#a5bc9f','#d5e5c5',.65)
            ell(x,y,1.6,1.6,'#758f79')
        else:tx(x,y-3.7,ch,micro,bright,True)
        tx(x+12,y-4,desc,ctrl,PAPER)
    for args in ((26,182,'○',TEAL,'Move'),(26,201,'Y',GOLD,'Punch'),(109,182,'A',GOLD,'Jump'),
                 (109,201,'X',TEAL,'Look around'),(212,182,'B',TEAL,'Talk / spin')):
        mark(*args)
    line([(21,215),(298,215)],'#736247',.7)
    caps(28,221,'HOME','#f6d9a3',.72)
    tx(65,221,'Return to the system menu',micro,INK)
    dia(284,225,2.4,'#ad8752')
    dia(292,225,1.6,'#6f8365')

    def screen(p):return p.resize((W,H),Image.Resampling.LANCZOS)
    def native(p):
        w,h=p.size
        return bytes(v for x in range(w) for y in range(h-1,-1,-1) for v in p.getpixel((x,y))[::-1])
    def crop(p,rect):
        x,y,w,h=rect
        return p.crop((x,y,x+w,y+h))
    base=screen(im)
    areas=[]
    for line1 in ('On the Trail','Geyser Rock','Sandover Village','Sentinel Beach','The Adventure Begins'):
        i=im.copy();p=painting(i)
        p[4](39,74,line1,place,'#162a22')
        p[4](39,73,line1,place,PAPER)
        areas.append(crop(screen(i),ARECT))
    blank=im.copy();p=painting(blank)
    p[1]([(16,107),(28,96),(293,96),(304,107),(304,142),(293,150),(28,150),(16,142)],'#172925','#796949',1)
    p[4](160,105,'Your adventure awaits',place,PAPER,True)
    p[4](160,130,'Follow the top screen to begin.',label,INK,True)
    nums=[]
    for n in range(10):
        mask=Image.new('L',(DW*S,DH*S))
        d=ImageDraw.Draw(mask)
        d.text((DW*S//2,1*S),str(n),fill=255,font=digit,anchor='mt',stroke_width=0)
        nums.append(mask.resize((DW,DH),Image.Resampling.LANCZOS))
    # For quick local art approval only. A user screenshot comes from the emulator.
    preview=base.copy()
    preview.paste(areas[1],ARECT[:2])
    for x,n,color in zip((64,157,250),(4,0,7),(GOLD,'#ffd0a8',TEAL)):
        preview.paste(color,(x,104,x+DW,104+DH),nums[n])
    preview.save(out/'authored-preview.png')
    title_preview=base.copy()
    title_preview.paste(areas[-1],ARECT[:2]);title_preview.paste(crop(screen(blank),LOCK),LOCK[:2])
    title_preview.save(out/'authored-title.png')
    tiles=b''.join(bytes(m.getpixel((x,y)) for x in range(DW) for y in range(DH-1,-1,-1)) for m in nums)
    a=native(base); stamp=b''.join(native(p) for p in areas); lock=native(crop(screen(blank),LOCK))
    (out/'journal_art.raw').write_bytes(a+stamp+lock+tiles)
    (out/'journal_art_geometry.h').write_text(
        '/* Generated by make_journal_art.py. */\n'+
        f'#define PAGE_BYTES {len(a)}\n#define AREA_BYTES {len(stamp)//len(areas)}\n'
        f'#define AREA_X {ARECT[0]}\n#define AREA_Y {ARECT[1]}\n#define AREA_W {ARECT[2]}\n#define AREA_H {ARECT[3]}\n'
        f'#define LOCK_X {LOCK[0]}\n#define LOCK_Y {LOCK[1]}\n#define LOCK_W {LOCK[2]}\n#define LOCK_H {LOCK[3]}\n'
        f'#define LOCK_BYTES {len(lock)}\n#define DIGIT_W {DW}\n#define DIGIT_H {DH}\n')
    print('Authored journal native data:',len(a+stamp+lock+tiles),'bytes')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('output',type=Path);p.add_argument('--fonts',type=Path,default=ROOT)
    o=p.parse_args();main(o.fonts,o.output)
