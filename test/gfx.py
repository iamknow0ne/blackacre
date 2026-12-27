# One scene under many graphics settings
import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image,ImageDraw
t=T(960,540);L=[('high',{}),('low',dict(bloom=0,water=0,heat=0,shadow=0,contact=0,fog=0,parts=0,res=.5)),('no shadows',dict(shadow=0)),('no glow',dict(bloom=0)),('old tv',dict(crt=1)),('bright 1.5',dict(bri=1.5)),('contrast 1.4',dict(con=1.4)),('no colour',dict(sat=0)),('gore 2 parts 2',dict(gore=2,parts=2))]
ims=[]
for rm,x,y in (('s4',42,12),('h5',30,19)):
    for n,o in L if rm=='s4' else L[:2]:
        t.js("([o,r,x,y,d])=>{const b=__ba;Object.assign(b.O,b.D0||(b.D0={...b.O}),o);b.applyO();b.begin({ab:{dash:1,bell:1},arms:{c:1}});b.enter(r,x,y);b.run(40);b.S.P.inv=9;const e=b.S.spawn('thug',b.S.P.cx+34,b.S.P.fy);b.hurtEnt(e,500,1,{melee:1,big:1});b.run(14)}",[o,rm,x,y,0]);t.shot('/tmp/q.png');q=Image.open('/tmp/q.png').convert('RGB');ImageDraw.Draw(q).text((8,520),n,fill='white');ims.append(q)
W=3;im=Image.new('RGB',(960*W,540*4))
for i,f in enumerate(ims): im.paste(f,(i%W*960,i//W*540))
im.resize((1920,1440)).save('/tmp/gfx.png');print([l for l in t.log if '404' not in l],t.js("()=>__ba.M.err"));t.close()
