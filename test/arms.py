# every weapon against a row of thugs: damage per second, kills, a picture mid-action
import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
t=T(960,540);ims=[]
ALL="{dash:1,shotgun:1,rotgun:1,hook:1,crowstep:1,spurs:1}"
SET="""(k,blade)=>{const b=__ba,S=b.S;b.begin({ab:%s,arms:{c:1,h:1,y:1,n:1,l:1,f:1,p:1,d:1},hp:900,max:900,ash:4000,mash:4000,eq:{g:blade?'r':k,b:blade?k:'m'}});b.enter('%s',%d,14);S.ents=S.ents.filter(e=>!e.enemy);S.place=null;for(let i=0;i<4;i++){const e=S.spawn('thug',S.P.cx+(blade?34:60)+i*30,14*16);e.hp=e.mhp=600;e.update=function(dt){this.flash=Math.max(0,this.flash-dt);this.play('idle');this.vx=0;};}S.P.dir=1;b.run(12);S.toast=null;}"""%(ALL,'s1',8)
def go(k,blade,frames,snap):
    t.js("([k,bl])=>("+SET+")(k,bl)",[k,blade])
    r=t.js("""([bl,n,snap])=>{const b=__ba,S=b.S;const a0=S.P.s.ash;const h0=S.ents.filter(e=>e.enemy).map(e=>e.hp);let i=0;for(;i<snap;i++){b.run(1,bl?{}:{shoot:1},i%%(bl?6:12)===0?[bl?'melee':'shoot']:[]);S.P.x=Math.max(S.P.x,0);}window.__rest=[n-snap,bl,h0,a0]}""".replace('%%','%'),[blade,frames,snap]);t.shot('/tmp/q.png');ims.append(Image.open('/tmp/q.png').convert('RGB').crop((150,150,870,510)))
    r=t.js("""()=>{const b=__ba,S=b.S;const [n,bl,h0,a0]=window.__rest;for(let i=0;i<n;i++)b.run(1,bl?{}:{shoot:1},i%(bl?6:12)===0?[bl?'melee':'shoot']:[]);const d=h0.map((h,i)=>{const e=S.ents.filter(e=>e.enemy)[i];return e?h-e.hp:h});return [d,a0-S.P.s.ash,b.M.err]}""")
    print(k,'dmg per enemy in',frames/60,'s',[round(x) for x in r[0]],'total/s',round(sum(r[0])/frames*60),'ash used',round(r[1]),r[2])
for k,s in [('m',42),('c',56),('h',62),('y',60)]: go(k,True,240,s)
for k,s in [('r',3),('s',4),('n',30),('l',3),('g',30),('f',40),('p',4),('d',92)]: go(k,False,240,s)
W=3;w,h=ims[0].size;im=Image.new('RGB',(w*W,h*((len(ims)+W-1)//W)))
for i,f in enumerate(ims): im.paste(f,((i%W)*w,(i//W)*h))
im.save('/tmp/arms.png');print(set(t.log));t.close()
