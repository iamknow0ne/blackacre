import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
mob='m' in sys.argv;t=T(852,393,mobile=True) if mob else T(960,540,lang='fr-FR' if 'fr' in sys.argv else 'en-US');ims=[]
def s(): t.shot('/tmp/q.png');ims.append(Image.open('/tmp/q.png').convert('RGB'))
def run(n,k=None,p=None): t.js("([n,k,p])=>{__ba.run(n,k||{},p||[])}",[n,k,p])
def press(*a):
    for k in a: run(1,None,[k]);run(1)
run(30);t.js("()=>__ba.Mn.openSet('gfx',()=>{__ba.S.mode='title'},0)");run(2);s()
t.js("()=>{const b=__ba;b.begin({arms:{c:1},ab:{dash:1,hook:1},teeth:200,sc:{edge:2,jaw:1},max:140,hp:100});b.run(30);b.enter('c1',30,11);b.run(40);b.pause()}");run(2);s()
for tab in ('snd','game','ctl','dbg'): t.js(f"()=>__ba.Mn.openSet('{tab}',()=>__ba.pause(),1)");run(2);press('down','down');s()
for i in range(16): press('down')
s();t.js("()=>__ba.Mn.openSet('ctl',()=>__ba.pause(),1)");run(2);press('down','ok','down','right');s();press('ok');s();t.g.keyboard.press('KeyB');run(2);s();press('back');press('down','ok');s()
t.js("()=>{__ba.S.mode='layout'}");run(1);s();t.js("()=>__ba.Mn.openScars(()=>__ba.pause())");run(2);press('right');s()
t.js("()=>{const b=__ba;b.pause();b.M.menu.items[0].f();b.S.P.s.hp=5;b.S.P.inv=0;const e=b.S.spawn('hound',b.S.P.cx+20,b.S.P.fy);b.S.by=e;b.S.P.hurt(20,1);b.S.by=null}");run(75);s();run(70);s();run(60);s()
print(t.js("()=>[__ba.S.mode,__ba.S.deadT,__ba.S.save.pend,__ba.S.save.grd,__ba.S.save.hard]"));press('ok');run(20);s();run(60);run(90);print(t.js("()=>[__ba.S.mode,__ba.S.save.pend,__ba.S.save.sc,__ba.S.P.s.max,__ba.M.err]"))
w,h=ims[0].size;W=3;im=Image.new('RGB',(w*W,h*(-(-len(ims)//W))))
for i,f in enumerate(ims): im.paste(f,((i%W)*w,(i//W)*h))
im.save('/tmp/mn.png');print(len(ims),[l for l in t.log if '404' not in l]);t.close()
