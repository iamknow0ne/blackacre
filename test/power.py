# Settings, cheats, scars, grudges, rebinding, old saves: checks what each one does
import sys,json;sys.path.insert(0,'/home/claude/ba/test')
from run import T
t=T();bad=0
def ck(n,v):
    global bad;bad+=not v;print('ok ' if v else 'BAD',n)
J=t.js;run=lambda n,k=None,p=None:J("([n,k,p])=>{__ba.run(n,k||{},p||[])}",[n,k,p])
# an old save and old options, from before this version
J("""()=>{localStorage.setItem('blackacre_opt',JSON.stringify({m:.4,s:.6,shake:0,gore:1,lang:'fr',easy:1}));const s={hp:80,max:120,ash:60,mash:100,vials:2,vmax:2,ab:{dash:1},edge:1,gun:0,haste:0,teeth:40,seen:{g1:1},flags:{},room:'g1',px:7,py:14,phone:null,time:500,deaths:4,kills:9,pen:0,bought:{},intro:0};localStorage.setItem('blackacre1',JSON.stringify(s))}""")
t.g.reload();import time
for i in range(60):
    if J("window.__ba&&__ba.S.mode=='title'&&__ba.M.prog>=1"):break
    time.sleep(.5)
J("""()=>{const b=__ba;b.K=(o={})=>{for(const a of b.I.A){b.I.held[a]=!!o[a];}b.I.axis.x=(o.right?1:0)-(o.left?1:0);b.I.axis.y=(o.down?1:0)-(o.up?1:0)};b.run=(n,keys={},press=[])=>{for(let i=0;i<n;i++){for(const a of b.I.A)b.I.pressed[a]=false;b.I.pressed.any=false;if(i===0)for(const a of press)b.I.pressed[a]=true;b.K(keys);if(i===0)for(const a of press)b.I.held[a]=true;b.step(1/60);}}}""")
ck('old options kept',J("()=>{const o=__ba.O;return o.m===.4&&o.s===.6&&o.shake===0&&o.lang==='fr'&&o.diff===0&&o.bloom===1}"))
run(3);run(1,None,['ok']);run(1,None,['ok']);run(200)
ck('old save loads, past deaths count',J("()=>__ba.S.mode==='play'&&__ba.S.save.hard===4&&__ba.S.P.s.max===120"))
J("()=>{const b=__ba;b.O.lang='en';b.O.diff=1;b.O.shake=1;b.applyO();b.begin({ab:{dash:1}});b.run(60);b.enter('g3',20,14);b.run(5);b.S.ents=b.S.ents.filter(e=>!e.enemy)}")
D="(()=>{const b=__ba,e=b.S.spawn('butcher',b.S.P.cx+60,b.S.P.fy);e.hp=e.mhp=1e6;let s=0;for(let i=0;i<40;i++){const h=e.hp;e.stagT=0;e.poise=1e6;b.hurtEnt(e,100,1,%s);s+=h-e.hp}e.gone=true;return s/40})()"
base=J('()=>'+D%'{melee:1}');J("()=>{const s=__ba.S.P.s;__ba.Sc.add(s,'edge',5);__ba.Sc.harden(s,10);s.grd.butcher=4}");m=J('()=>'+D%'{melee:1}');g=J('()=>'+D%'{gun:1}')
print('  damage',round(base),round(m),round(g),'expected 100, 288, 192');ck('blade scar, hardening and grudge add up',abs(m-288)<12 and abs(g-192)<8)
ck('hardening adds health',J("()=>__ba.S.P.s.max===120"));J("()=>__ba.Sc.wipe(__ba.S.P.s)");ck('forgetting scars undoes them',J("()=>__ba.S.P.s.max===100&&!__ba.S.P.s.sc.edge"))
H="()=>{const b=__ba,p=b.S.P;p.inv=0;p.set('move');p.s.hp=p.s.max;p.hurt(20,1);const d=p.s.max-p.s.hp;p.inv=0;p.set('move');p.s.hp=p.s.max;return d}"
a=J(H);J("()=>{__ba.O.diff=0}");e=J(H);J("()=>{__ba.O.diff=2}");h=J(H);J("()=>{__ba.O.diff=1;__ba.Sc.add(__ba.S.P.s,'thick',5)}");k=J(H);print('  taken',a,e,h,k);ck('difficulty and thick hide',(a,e,h)==(20,12,28) and k==14)
J("()=>{const b=__ba,s=b.S.P.s;b.Sc.add(s,'stub',2);b.S.P.stub=0;b.S.P.inv=0;s.hp=5;b.S.P.hurt(50,1)}");ck('stubborn survives once',J("()=>__ba.S.P.s.hp===30&&__ba.S.P.st!=='dead'"))
J("()=>{const b=__ba;b.Sc.add(b.S.P.s,'ember',5);b.S.P.set('move');b.S.P.inv=9;b.S.slow=1;b.S.P.s.ash=0}");run(120);ck('embers refill ash',J("()=>Math.abs(__ba.S.P.s.ash-10)<1.5"))
J("()=>{const b=__ba,s=b.S.P.s;b.Sc.wipe(s);b.Sc.add(s,'thirst',5);s.hp=20;s.grd.thug=2;const e=b.S.spawn('thug',b.S.P.cx+40,b.S.P.fy);b.hurtEnt(e,500,1,{melee:1})}");ck('kills heal and settle the grudge',J("()=>__ba.S.P.s.hp===20+10+24&&!__ba.S.save.grd.thug"))
v=J("()=>{__ba.Sc.wipe(__ba.S.P.s);return 0}")
for i in range(1): pass
sp="()=>{const b=__ba;b.S.P.x=200;b.S.P.vx=0;b.S.P.inv=9;b.run(40,{right:1});return b.S.P.vx}";v0=J(sp);J("()=>__ba.Sc.add(__ba.S.P.s,'feet',5)");v1=J(sp);print('  run',v0,v1);ck('grave legs run faster',abs(v1/v0-1.2)<.02)
# cheats
C=lambda **k:J("k=>{Object.assign(__ba.Ch,k)}",k)
C(inv=1);ck('invincible',J(H)==0);C(inv=0,god=1);J("()=>{const b=__ba;b.S.P.s.ash=0;b.S.P.s.vials=0;b.S.P.s.hp=5}");run(2);ck('god refills',J("()=>{const s=__ba.S.P.s;return s.hp===s.max&&s.ash===s.mash&&s.vials===s.vmax}"))
J("()=>{const b=__ba;b.e=b.S.spawn('butcher',b.S.P.cx+60,b.S.P.fy);b.hurtEnt(b.e,1,1,{})}");ck('god kills in one hit',J("()=>__ba.e.dead"));C(god=0,arms=1,skills=1,charms=1)
ck('all weapons and skills, save untouched',J("()=>{const p=__ba.S.P;return p.guns().length===8&&p.blades().length===4&&p.ab.bell&&!p.s.ab.bell&&!p.s.arms.h}"));C(arms=0,skills=0,charms=0);ck('switching off puts them back',J("()=>__ba.S.P.guns().length===1&&!__ba.S.P.ab.hook"))
C(ammo=1);J("()=>{const b=__ba;b.S.P.s.arms.l=1;b.S.P.equip('l')}");run(60,{'shoot':1});ck('endless ash',J("()=>__ba.S.P.s.ash===__ba.S.P.s.mash"));C(ammo=0)
C(air=1);J("()=>{__ba.S.P.set('move')}");y0=J("()=>__ba.S.P.fy")
for i in range(6): run(12,{'jump':1},['jump'])
ck('endless jumps',J("()=>__ba.S.P.fy")<y0-90);C(air=0)
C(fly=1);J("()=>{const b=__ba;b.enter('g3',20,14)}");run(60,{'down':1});y=J("()=>[__ba.S.P.fy,__ba.S.room.h*16,__ba.S.room.id]");print('  fly',y);run(260,{'right':1,'dash':1});print('  flew to',J("()=>[__ba.S.room.id,__ba.S.P.cx|0,__ba.S.P.fy|0,__ba.S.mode]"));C(fly=0)
C(speed=.25);J("()=>{const b=__ba;b.enter('g3',20,14);b.S.P.x=200;b.S.P.vx=0;b.S.P.vy=0}");run(1);a=J("()=>{const b=__ba,x=b.S.P.cx;b.run(30,{right:1});return b.S.P.cx-x}");C(speed=2);J("()=>{const b=__ba;b.S.P.x=200;b.S.P.vx=0;b.S.P.vy=0}");run(1);d=J("()=>{const b=__ba,x=b.S.P.cx;b.run(30,{right:1});return b.S.P.cx-x}");C(speed=1);print('  speed',a,d);ck('game speed',d>a*4)
C(freeze=1);J("()=>{const b=__ba;b.e=b.S.spawn('thug',b.S.P.cx+60,b.S.P.fy,{aggro:1});b.x0=b.e.x}");run(60);ck('frozen enemies',J("()=>__ba.e.x===__ba.x0"));C(freeze=0)
# every room by teleport: must land on free ground
ids=J("()=>Object.keys(__ba.rooms)");no=[]
for r in ids:
    J("r=>{const b=__ba;b.S.rem=null;b.goto(r);b.run(40);b.S.P.inv=9}",r);run(20);q=J("()=>{const b=__ba,p=b.S.P,r=b.S.room;const T=(x,y)=>r.t[(y>>4)*r.w+(x>>4)];return [r.id,p.ground||p.wet>0,T(p.cx,p.fy-20),b.S.mode]}")
    if q[0]!=r or not q[1] or q[2]==1 or q[3]!='play': no.append((r,q))
ck('teleport to all %d rooms %s'%(len(ids),no),not no)
for k in J("()=>['dolly','sowking','oldnail','mother','harvest']"):
    J("k=>{const b=__ba;b.S.rem=null;b.S.flags['boss_'+k]=1;b.Mn.openSet('dbg',()=>{},1);b.run(2);b.S.flags['boss_'+k]=0}",k)
# menus with the real keyboard and rebinding
J("()=>{window.__manual=0;__ba.begin({});}");time.sleep(1.5);J("()=>{const b=__ba;b.S.P.set('move');b.Mn.openSet('ctl',()=>b.pause(),1)}");kbd=t.g.keyboard
def tap(k): kbd.down(k);time.sleep(.09);kbd.up(k);time.sleep(.09)
for k in ('ArrowDown','Enter','ArrowDown','ArrowDown','ArrowDown','ArrowDown','Enter'): tap(k)
ck('capturing a key',J("()=>__ba.I.capturing()"));tap('KeyP');time.sleep(.1);print('  jump =',J("()=>__ba.O.kb"));ck('rebound jump to P',J("()=>__ba.O.kb.jump&&__ba.O.kb.jump[0]==='KeyP'"));tap('Enter');tap('KeyX');ck('taken key moves',J("()=>__ba.O.kb.jump[0]==='KeyX'&&!__ba.O.kb.melee.includes('KeyX')"))
ck('prompt follows',J("()=>__ba.UI.keyName('jump')")=='X');tap('Escape');tap('Escape');tap('Escape');time.sleep(.3);ck('back in the game',J("()=>__ba.S.mode")=='play');J("()=>{const p=__ba.S.P;p.set('move')}");time.sleep(.2);kbd.down('KeyX');time.sleep(.12);v=J("()=>__ba.S.P.vy");kbd.up('KeyX');ck('X jumps',v<-20)
J("()=>{__ba.O.kb={};__ba.applyO()}")
# death, choice and come back, with the choice surviving a reload
J("()=>{window.__manual=1;const b=__ba;b.begin({teeth:100});b.run(100);b.enter('g3',20,14);b.run(5);b.S.P.set('move');const e=b.S.spawn('gunner',b.S.P.cx+80,b.S.P.fy);b.S.bul.push({own:'e',by:'gunner',k:'slug',x:b.S.P.cx,y:b.S.P.cy,vx:1,vy:0,dmg:500,life:3,r:3,t:0});b.S.P.inv=0;b.run(1)}");run(200)
ck('bullet names its owner',J("()=>__ba.S.save.grd.gunner===1"));L=J("()=>__ba.S.save.pend");sv=J("()=>JSON.parse(localStorage.getItem('blackacre1'))");ck('choice is saved, with full health',sv['pend']==L and sv['hp']==sv['max']==102)
J("()=>{const b=__ba;b.begin(JSON.parse(localStorage.getItem('blackacre1')))}");run(90);ck('choice waits after a restart',J("()=>__ba.S.mode==='dead'&&__ba.S.save.pend.length===3"));run(1,None,['down']);run(1,None,['ok']);ck('dealt again for 30',J("()=>__ba.S.save.teeth===70"));run(80);run(1,None,['up']);run(1,None,['ok']);run(200);ck('back with a scar',J("()=>__ba.S.mode==='play'&&__ba.Sc.total(__ba.S.save)===1&&!__ba.S.save.pend"))
print('page errors',[l for l in t.log if '404' not in l],J("()=>__ba.M.err"));print('FAILED' if bad else 'ALL OK',bad);t.close()
