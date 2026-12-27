# Packs the scar card art (art/raw/ui/sc_*.png or thumbnails of them) into game/assets/ui/scars.png. usage: python3 tools/scars.py <dir> <prefix>
import sys
from PIL import Image,ImageEnhance
d,p=sys.argv[1],sys.argv[2];K='knit edge lead thick quick feet thirst ember flask spite stub jaw'.split()
V=dict(lead=(2,.45,.80),spite=(1,.42,1),feet=(1,.60,.92),stub=(1,.42,1),thirst=(1,.45,1),jaw=(1,.5,1),flask=(1,.5,.94),thick=(1,.36,.92),knit=(1,.42,.94),quick=(1,.42,.9))
W,H=168,192;S=Image.new('RGB',(W*7,H*2))
for i,k in enumerate(K+['back']):
    v,cy,z=V.get(k,(1,.48,.96));q=Image.open(f'{d}/{p}sc_{k}_{v}.png').convert('RGB');w,h=q.size;cw=w*z;ch=cw*H/W
    if k=='back':cw,ch=w*.76,h*.89
    x=(w-cw)/2;y=min(max(h*cy-ch/2,0),h-ch);q=q.crop((int(x),int(y),int(x+cw),int(y+ch))).resize((W,H),Image.LANCZOS)
    if k in('quick','feet','lead'):q=ImageEnhance.Brightness(q).enhance(1.35)
    c=i if i<6 else i-6 if i<12 else 6;S.paste(q,(c*W,0 if i<6 or i==12 else H))
S.quantize(255,method=Image.Quantize.MAXCOVERAGE,dither=0).save('game/assets/ui/scars.png')
