import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
t=T(960,540);ims=[]
def s(): t.shot('/tmp/q.png');ims.append(Image.open('/tmp/q.png').convert('RGB'))
R="([n,k,p])=>{const b=__ba;b.run(n,k||{},p||[])}"
def run(n,k=None,p=None): t.js(R,[n,k,p])
def anyk(): t.js("()=>{const b=__ba;for(const a of b.I.A){b.I.pressed[a]=false}b.I.pressed.any=true;b.step(1/60);b.I.pressed.any=false}")
run(60);s();anyk();run(5);s()
run(1,None,['ok']);run(60);s();run(120);s()
print(t.js("()=>[__ba.S.mode,__ba.S.P.st,__ba.S.room.id]"))
run(26,{'right':1});run(10);s();run(1,None,['up']);run(60);s();run(1,None,['ok']);run(200);run(1,None,['ok']);run(2);run(1,None,['ok']);run(200);run(1,None,['ok']);run(200);run(1,None,['ok']);run(3);run(1,None,['ok']);run(30);s()
print(t.js("()=>[__ba.S.mode,__ba.M.menu&&__ba.M.menu.items.length]"))
run(1,None,['ok']);run(5);print(t.js("()=>__ba.S.mode"))
t.js("()=>{const b=__ba;b.S.P.s.teeth=130;b.enter('g4',16.5,31);b.run(30);}");run(1,None,['up']);run(10);s()
run(1,None,['back']);run(2);run(1,None,['pause']);run(5);s()
t.js("()=>{const b=__ba;b.M.menu.items[0].f();b.S.P.s.hp=4;b.run(2);b.S.P.inv=0;b.S.P.hurt(20,1);b.run(220)}");s();print(t.js("()=>[__ba.S.mode,__ba.S.deadT]"));run(160);run(200);print(t.js("()=>[__ba.S.mode,__ba.S.room.id,__ba.S.P.s.hp,__ba.M.err]"))
t.js("()=>{const b=__ba;b.S.onRelic({a:'shotgun',cx:b.S.P.cx,cy:b.S.P.cy,fid:'zz'});b.run(30)}");s()
t.js("()=>{const b=__ba;b.S.mode='end';b.M.et=12;b.M.stat='Time 41m02   Deaths 3   Killed 88   Map 92%';b.run(240)}");s()
W=2;im=Image.new('RGB',(960*W,540*((len(ims)+1)//2)))
for i,f in enumerate(ims): im.paste(f,((i%W)*960,(i//W)*540))
im.save('/tmp/flow.png');print([l for l in t.log if '404' not in l and 'missing' not in l]);t.close()
