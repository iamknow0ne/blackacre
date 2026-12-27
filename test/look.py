import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
ims=[]
def snap(t,f='/tmp/q.png'): t.shot(f);ims.append(Image.open(f).convert('RGB'))
AB="{dash:1,shotgun:1,rotgun:1,hook:1,crowstep:1,spurs:1}"
def start(t,room,x,y=14,eq="{g:'f',b:'y'}"): t.js("([r,x,y])=>{const b=__ba;b.begin({ab:"+AB+",arms:{c:1,h:1,y:1,n:1,l:1,f:1,p:1,d:1},hp:140,max:140,ash:90,teeth:180,eq:"+eq+"});b.enter(r,x,y);b.S.place=null;b.S.P.inv=0;b.run(20)}",[room,x,y])
t=T(960,540)
start(t,'g4',14,31);t.js("()=>{const b=__ba;b.run(1,{swap:1},['swap']);b.run(24,{swap:1});b.run(1,{swap:1,right:1},['right']);b.run(5,{swap:1})}");snap(t)
print('wheel',t.js("()=>{const b=__ba;const w=JSON.stringify(b.S.wheel.i);b.run(2,{});return [w,b.S.P.g,b.S.P.b,b.S.wheel]}"),t.js("()=>{const b=__ba;b.run(1,{swap:1},['swap']);b.run(2,{});b.run(2,{});return b.S.P.g}"))
start(t,'c1',58,11);t.js("()=>{const b=__ba,S=b.S;S.P.dir=1;const e=S.spawn('scarecrow',S.P.cx+70,11*16,{aggro:1});e.up=1;e.noHit=0;const f=S.spawn('scarecrow',S.P.cx+100,11*16,{aggro:1});f.up=1;f.noHit=0;b.run(46,{shoot:1},['shoot'])}");snap(t)
start(t,'c2',19,30);snap(t)
start(t,'g3',46,14,"{g:'d',b:'h'}");t.js("()=>{const b=__ba,S=b.S;S.P.dir=1;S.ents=S.ents.filter(e=>!e.enemy);for(let i=0;i<3;i++)S.spawn('thug',S.P.cx+90+i*26,14*16,{aggro:1});b.run(14,{shoot:1},['shoot']);for(let i=0;i<120;i++){b.run(1);if(S.waves.length){b.run(3);break;}}}");snap(t)
start(t,'g5',18,14,"{g:'p',b:'h'}");t.js("()=>{const b=__ba,S=b.S;b.run(170);S.card=null;S.boss&&(S.boss.co=(function*(){while(1)yield})());const o=S.room.bossE;o.x=S.P.cx+36;S.P.dir=1;S.P.slash('maul2');b.run(28);S.stop=0;b.run(2)}");snap(t)
start(t,'k6',22,14,"{g:'p',b:'y'}");t.js("()=>{const b=__ba,S=b.S;b.run(4);S.P.x=S.room.bossE.cx-150;b.run(230);const o=S.room.bossE;o.co=(function*(){while(1)yield})();o.vx=0;o.x=S.P.cx+60;S.P.dir=1;o.play('roar',1);o.af=6;S.P.gunT=0;S.P.fireCd=0;S.P.set('move');S.P.fire();b.run(2)}");snap(t)
print(t.js('()=>__ba.M.err'),set(t.log));t.close()
t=T(844,390,mobile=True,lang='fr-FR');start(t,'s7',20,48);t.js("()=>{const b=__ba;b.I.tset('swap',1);b.run(1,{swap:1},['swap']);b.run(24,{swap:1})}");t.shot('/tmp/mw.png');t.close()
W=2;im=Image.new('RGB',(1920,1620))
for i,f in enumerate(ims): im.paste(f,((i%2)*960,(i//2)*540))
im.save('/tmp/look.png')
