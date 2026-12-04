"""Convert native UI renders to RGB565 covers and indexed BGRA palettes for LVGL."""
from pathlib import Path
import json,sys
from PIL import Image
import numpy as np
src,out=map(Path,sys.argv[1:3])
rows=[]
with (out/'screens.bin').open('wb') as f:
 for name in json.loads((src/'order.json').read_text()):
  im=Image.open(src/(name+'.png')).convert('RGB')
  r,g,b=np.asarray(im,dtype=np.uint16).transpose(2,0,1)
  rows.append((name,f.tell(),*im.size))
  if name.startswith('HOME'):
   f.write(((r>>3)<<11 | (g>>2)<<5 | b>>3).astype('<u2').tobytes())
  else:
   indexed=im.quantize(colors=256,method=Image.Quantize.MEDIANCUT)
   pal=bytes(indexed.getpalette()).ljust(768,b'\0')
   for i in range(0,768,3):
    f.write(bytes([pal[i+2],pal[i+1],pal[i],255]))
   f.write(indexed.tobytes())
(out/'screens.h').write_text('#pragma once\nenum {'+','.join(x[0] for x in rows)+',N_IMAGES};\nstatic const struct {int offset,w,h;} frames[]={\n'+''.join(' {%d,%d,%d},\n'%x[1:] for x in rows)+'};\n')
