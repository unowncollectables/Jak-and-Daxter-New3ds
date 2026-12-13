"""Rasterize licensed libre Eczar and DM Sans to sharp native 3DS coverage.
Usage: python make-native-progress-glyphs.py Eczar_700Bold.ttf DMSans_400Regular.ttf native-progress-glyphs.h
"""
from PIL import Image, ImageDraw, ImageFont
from pathlib import Path
import sys
heading, body, output = sys.argv[1:]
lines=['/* Generated native alpha masks; see make-native-progress-glyphs.py and the libre font licenses. */',
       'struct np_glyph { uint32_t offset; int8_t x,y; uint8_t w,h,advance; };']
for name, source, size in [('heading',heading,23),('body',body,15)]:
    font=ImageFont.truetype(source,size)
    pixels=bytearray(); glyphs=[]
    for code in range(32,127):
        char=chr(code);left,top,right,bottom=font.getbbox(char,anchor='ls')
        w,h=right-left,bottom-top; advance=max(1,round(font.getlength(char)))
        glyphs.append((len(pixels),left,top,w,h,advance))
        if w and h:
            im=Image.new('L',(w,h));ImageDraw.Draw(im).text((-left,-top),char,font=font,fill=255,anchor='ls')
            pixels.extend(im.tobytes())
    lines.append(f'static const struct np_glyph np_{name}_glyphs[95]={{')
    lines.extend('  {'+','.join(map(str,t))+'},' for t in glyphs)
    lines.append('};')
    lines.append(f'static const uint8_t np_{name}_masks[]={{{chr(10)}'+
                 '\n'.join('  '+','.join(map(str,pixels[i:i+28]))+',' for i in range(0,len(pixels),28))+'\n};')
Path(output).write_text('\n'.join(lines)+'\n')
