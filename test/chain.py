import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
t=T(960,540);ims=[]
for b,room,ab in [('dolly','g5',{}),('harvest','k6',{'dash':1,'crowstep':1})]:
    r=t.js("""([k,room,ab])=>{const b=__ba,S=b.S;b.begin({ab,hp:900,max:900});b.enter(room,8,14);b.run(10);const o=S.room.bossE;S.P.x=o.cx-150;b.run(170);const g1=S.gated,on=S.boss===o;b.hurtEnt(o,99999,1,{});const out=[g1,on,S.mode];for(let i=0;i<420;i++){b.run(1,{});if(S.mode!=='play')break;}out.push(S.gated,S.flags['boss_'+k],S.mode);if(S.mode==='play'){for(let i=0;i<500&&S.mode==='play';i++){const e=S.ents.find(e=>e.k==='relic');b.run(1,e?{[e.cx>S.P.cx?'right':'left']:1}:{});}out.push(S.mode,Object.keys(S.P.ab).join());}return out.concat(b.M.err)}""",[b,room,ab]);print(b,r)
# mid-fight pictures
for id,x,k,keys,n in [('k6',20,'harvest',"b.S.room.bossE.co=null",0)]:
    pass
t.js("""()=>{const b=__ba,S=b.S;b.begin({ab:{dash:1,shotgun:1,rotgun:1,hook:1,crowstep:1},hp:300,max:300,ash:100});b.enter('k6',22,14);b.run(8);S.P.x=S.room.bossE.cx-150;b.run(230);S.P.x=S.room.bossE.cx-S.room.bossE.dir*-88;S.P.y=14*16-44;S.P.dir=Math.sign(S.room.bossE.cx-S.P.cx);S.P.g='s';S.P.gunT=0;S.P.fireCd=0;S.P.inv=0;S.room.bossE.play('roar',1);S.room.bossE.af=7;S.room.bossE.co=(function*(){while(1)yield})();S.card=null;b.run(14,{},['shoot'].slice(0,1))}""");t.js("()=>{const b=__ba;b.S.P.fireCd=0;b.S.P.fire();b.S.stop=0;b.run(1)}");t.shot('/tmp/k1.png')
t.js("""()=>{const b=__ba,S=b.S;b.begin({ab:{dash:1}});b.enter('s1',30,14);S.P.inv=9;b.run(20);const e=S.ents.find(e=>e.k==='thug');const h=S.ents.find(e=>e.k==='butcher');e.x=S.P.cx+30;e.y=14*16-e.h;h.x=S.P.cx+58;h.y=14*16-h.h;S.P.dir=1;S.P.slash('slash3');b.run(13);b.S.stop=0;b.run(3)}""");t.shot('/tmp/k2.png');print([l for l in t.log if '404' not in l]);t.close()
