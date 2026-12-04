"""Render indexed LVGL overlays using Pillow and Yozai Medium."""
import sys
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
font=sys.argv[1]
ink='#204c65'
blue='#459eb9'
cream='#fffaf0'
def text(x,y,s,size):
    f=ImageFont.truetype(font,size*2)
    for ch in s.replace(' ',''):
        assert bytes(f.getmask(ch))!=bytes(f.getmask(chr(0x10ffff))),ch
    d.text((x*2,y*2),s,font=f,fill=ink,anchor='mm')
def box(a,b,c,e,r,color):
    d.rounded_rectangle(tuple(int(x*2) for x in (a,b,c,e)),2*r,color)
def speaker(x,y,mute):
    box(x-10,y-4,x-5,y+4,2,ink)
    d.polygon([(2*(x+a),2*(y+b)) for a,b in [(-7,-3),(-1,-8),(-1,8),(-7,3)]],ink)
    if mute:
        for v in [-1,1]:
            d.line(((x+3)*2,(y-3*v)*2,(x+10)*2,(y+3*v)*2),'#bd5566',4)
    else:
        for r in [6,10]:
            d.arc(((x-r-1)*2,(y-r)*2,(x+r-1)*2,(y+r)*2),-47,47,ink,4)
data=bytearray()
for i in range(12):
    w,h=(32,28) if i==11 else (196,130)
    im=Image.new('RGBA',(2*w,2*h))
    d=ImageDraw.Draw(im)
    box(0,0,w-.5,h-.5,14,'#709eb6')
    box(1,1,w-1.5,h-1.5,13,'#d4eff9')
    if i==11:
        speaker(16,14,True)
    else:
        box(5,5,190,124,11,cream)
        for x,y,r in [(74,28,10),(88,24,15),(104,27,12),(117,30,8)]:
            d.ellipse(((x-r)*2,(y-r)*2,(x+r)*2,(y+r)*2),'#bce4f3')
        box(67,26,125,38,6,'#bce4f3')
        speaker(97,25,i==0)
        text(98,56,'安静一下吧' if not i else f'声音大小  {10*i}%',21)
        for j in range(10):
            x=24+15*j
            box(x,76,x+11,87,6,blue if j<i else '#d4e2e6')
        text(98,106,'确定恢复声音' if not i else '上下调节    确定静音',16)
    im=im.resize((w,h),Image.Resampling.LANCZOS).quantize(256,method=Image.Quantize.FASTOCTREE)
    im.save('/tmp/volume%d.png'%i)
    palette=im.getpalette('RGBA')
    for j in range(256):
        r,g,b,a=palette[4*j:4*j+4]
        data.extend([b,g,r,a])
    data.extend(im.tobytes())
Path('main/volume.bin').write_bytes(data)
