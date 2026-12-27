import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
ims=[]
def snap(t): t.shot('/tmp/q.png');ims.append(Image.open('/tmp/q.png').convert('RGB'))
t=T(960,540)
def go(room,x,y,extra="{}",n=60): t.js("([r,x,y,e,n])=>{const b=__ba;b.begin({ab:{dash:1,shotgun:1,hook:1,spurs:1,crowstep:1,rotgun:1,bell:1},arms:{c:1,h:1,y:1,n:1,l:1,f:1,p:1,d:1},hp:160,max:160,ash:100,ch:{dice:1,veil:1,coin:1,clapper:1,candle:1},ce:['clapper','coin'],...e});b.enter(r,x,y);b.S.place=null;b.S.P.inv=99;b.run(n);b.S.place=null}",[room,x,y,{},n])
go('h1',44,14);snap(t)
go('h5',26,19);snap(t);go('h5',38,26,n=20);snap(t)
go('h6',24,9,n=25);snap(t)
go('h7',38,14,n=4);t.js("()=>{const b=__ba,S=b.S;S.P.x-=60;b.run(40)}");snap(t)
def boss(js): 
    go('h7',36,14,n=4);t.js("()=>{const b=__ba,S=b.S;S.P.x=S.room.bossE.cx+150;S.P.s.hp=160;b.run(200);S.card=null;const e=S.boss;e.co=(function*(){while(1)yield})();e.vx=e.vy=0}");t.js(js);snap(t)
A="const b=__ba,S=b.S,e=S.boss;"
boss("()=>{"+A+"const o=Math.random;Math.random=()=>.4;delete e.co;e.co=e.run();e.co.next();Math.random=o;}") if 0 else None
def attack(r,n): 
    go('h7',36,14,n=4);t.js("([r,n])=>{const b=__ba,S=b.S;S.P.x=S.room.bossE.cx+150;b.run(130);S.card=null;const o=Math.random;let c=0;Math.random=()=>(c++===0?r:o());b.run(1);for(let i=0;i<20&&c<1;i++)b.run(1);Math.random=o;S.P.inv=99;b.run(n)}",[r,n]);snap(t)
attack(.1,75);attack(.4,85);attack(.6,118);attack(.9,100)
go('h7',36,14,n=4);t.js("()=>{const b=__ba,S=b.S;S.P.x=S.room.bossE.cx+150;b.run(130);S.P.inv=999;S.boss.hp=S.boss.mhp*.45;b.run(560)}");snap(t)
print(t.js("()=>[__ba.M.err,__ba.S.room.wat,__ba.S.boss?.an,__ba.S.boss?.f2]"),set(t.log));t.close()
im=Image.new('RGB',(1920,540*((len(ims)+1)//2)))
for i,f in enumerate(ims): im.paste(f,((i%2)*960,(i//2)*540))
im.save('/tmp/h2.png')
