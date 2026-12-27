import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
ims=[]
def snap(t):
    t.shot('/tmp/q.png');ims.append(Image.open('/tmp/q.png').convert('RGB').resize((960,540)))
t=T(960,540)
AB="{dash:1,shotgun:1,hook:1,spurs:1,crowstep:1,rotgun:1,bell:1}"
t.js("()=>{const b=__ba;b.begin({ab:"+AB+",arms:{c:1,h:1,y:1},ch:{dice:1,rosary:1,veil:1,twine:1,obol:1,clapper:1,thorn:1},ce:['obol','clapper'],teeth:400,flags:{boss_dolly:1,boss_mother:1,ph8:1,ph0:1,name:1},best:{dolly:41.2}});b.enter('h1',40,14);b.S.P.inv=99;b.run(20)}")
K=lambda *p:t.js("(p)=>{const b=__ba;b.run(1,{},p);b.run(3)}",list(p))
K('pause');snap(t);K('down');K('down');K('ok');snap(t);K('right');K('right');K('ok');print('worn',t.js("()=>__ba.S.P.s.ce.join()"),t.js("()=>__ba.S.mode"))
K('back');K('back');K('pause') if t.js("()=>__ba.S.mode")=='pause' else None;print(t.js("()=>__ba.S.mode"))
t.js("()=>{const b=__ba;b.S.mode='play';b.M.menu=null;b.shop();b.run(3)}");snap(t)
t.js("()=>{const b=__ba,i=b.M.menu.items.findIndex(q=>q.s&&/pocket/i.test(q.s()));b.M.menu.items[i].f();b.M.menu.items.find(q=>/Magpie/.test(q.s())).f();b.run(3)}");print(t.js("()=>[__ba.S.P.s.slots,Object.keys(__ba.S.P.s.ch).length,__ba.S.mode,__ba.S.P.s.teeth]"));t.js("()=>{__ba.run(60)}");snap(t)
# phone -> old debts -> rematch
r=t.js("""()=>{const b=__ba,S=b.S,o=[];S.mode='play';b.M.menu=null;b.enter('h1',77,12);b.run(10);S.flags.ph8=1;b.run(1,{},['up']);b.run(4);o.push(S.mode);const L=()=>b.M.menu.items.map(q=>q.s());o.push(L());b.M.menu.items.find(q=>/debts/i.test(q.s())).f();b.run(2);o.push(L());b.render();return o}""");print(r);snap(t)
print('rematch',t.js("""()=>{const b=__ba,S=b.S,o=[];b.M.menu.items.find(q=>/Brine/.test(q.s())).f();b.run(60);o.push(S.room.id,S.flags.boss_mother,!!S.room.bossE);S.P.x=S.room.bossE.cx+150;b.run(170);b.S.P.inv=999;o.push(S.boss?.k,JSON.parse(localStorage.blackacre1).flags.boss_mother);b.hurtEnt(S.boss,99999,1,{});b.run(420);o.push(S.flags.boss_mother,S.rem,S.save.best.mother>0,S.mode,S.room.wat/16);return o}"""));snap(t)
# death during a rematch keeps the boss beaten
print('rem death',t.js("""()=>{const b=__ba,S=b.S;S.mode='play';S.flags.boss_dolly=0;S.rem={k:'dolly',room:'g5',t:0};b.enter('g5',6,14);S.rem={k:'dolly',room:'g5',t:0};b.run(5);S.P.s.ce=[];S.P.inv=0;S.P.hurt(9999,1);b.run(10);return [S.flags.boss_dolly,S.rem,S.P.st]}"""))
# keepsake numbers
print('obol',t.js("""()=>{const b=__ba,S=b.S;b.begin({ab:{dash:1},ch:{obol:1},ce:['obol']});b.enter('g1',12,14);b.run(5);S.P.inv=0;S.P.hurt(500,1);const a=S.P.s.hp;b.run(90);S.P.inv=0;S.P.hurt(500,1);return [a,S.P.st]}"""))
print('candle',t.js("""()=>{const b=__ba,S=b.S;b.begin({hp:40,ch:{candle:1},ce:['candle']});b.enter('g4',12,31);b.run(600);return S.P.s.hp}"""))
print('ngp',t.js("""()=>{const b=__ba,S=b.S;b.begin({ng:1,ab:"""+AB+"""});b.enter('g1',40,14);const e=S.ents.find(e=>e.k==='thug');b.enter('s3',4,14);b.run(5);const g=S.gated;b.run(200,{right:1});return [e.hp,g,S.gated,S.P.cx/16|0]}"""))
t.js("""()=>{const b=__ba,S=b.S;b.begin({flags:{name:1}});b.enter('k6',8,14);S.mode='end';b.M.et=0;b.M.stat='';b.run(500)}""");snap(t);t.js("()=>__ba.run(260)");snap(t)
t.js("""()=>{const b=__ba,S=b.S;b.begin({flags:{},teeth:3});b.enter('h4',22,14);S.ents=S.ents.filter(e=>!e.enemy);b.run(20);b.run(1,{},['up']);b.run(140)}""");snap(t)
print(t.js("()=>__ba.M.err"),set(t.log));t.close()
im=Image.new('RGB',(1920,540*((len(ims)+1)//2)))
for i,f in enumerate(ims): im.paste(f,((i%2)*960,(i//2)*540))
im.save('/tmp/ex.png')
