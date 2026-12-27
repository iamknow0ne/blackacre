import sys,json
from PIL import Image,ImageDraw
import numpy as np
def main(i,names,o,sc=3,cols=12,light=1):
    J=json.load(open(f'outc/{i}.json'));A=Image.open(f'outc/{i}.png').convert('RGBA');N=Image.open(f'outc/{i}_n.png').convert('RGBA')
    names=[n for n in J['anims'] if any(n==x or(x.endswith('*') and n.startswith(x[:-1])) for x in names)] or list(J['anims'])
    al=[f for n in names for f in J['anims'][n]['f']];l=min(f[4] for f in al);t=min(f[5] for f in al);r=max(f[4]+f[2] for f in al);b=max(f[5]+f[3] for f in al)
    W,H=r-l+4,b-t+4;cells=[]
    for n in names:
        fr=J['anims'][n]['f'];st=max(1,-(-len(fr)//cols));cells.append((n,fr[::st]))
    im=Image.new('RGB',(W*cols,H*len(cells)),(38,34,44));d=ImageDraw.Draw(im)
    for y,(n,fr) in enumerate(cells):
        for x,f in enumerate(fr):
            bx=(f[0],f[1],f[0]+f[2],f[1]+f[3]);s=A.crop(bx);im.paste(s,(x*W+2+f[4]-l,y*H+2+f[5]-t),s)
    im=im.resize((im.width*sc,im.height*sc),Image.NEAREST);d=ImageDraw.Draw(im)
    for y,(n,_) in enumerate(cells): d.text((3,y*H*sc+2),n,fill=(255,230,120))
    im.save(o);print(im.size,names)
if __name__=='__main__': main(sys.argv[1],sys.argv[2].split(','),sys.argv[3],int(sys.argv[4]) if len(sys.argv)>4 else 3,int(sys.argv[5]) if len(sys.argv)>5 else 10)
