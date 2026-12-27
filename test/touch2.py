# Real taps on the settings screens, the button editor and the scar cards; plus a fake gamepad
import sys,time;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
t=T(852,393,mobile=True,lang='fr-FR');J=t.js;bad=0
def ck(n,v):
    global bad;bad+=not v;print('ok ' if v else 'BAD',n)
K=393/270
def ev(k,x,y,id=5,ty='touch'): J("([k,x,y,i,ty])=>document.querySelector('#u').dispatchEvent(new PointerEvent(k,{clientX:x,clientY:y,pointerId:i,pointerType:ty,bubbles:true,cancelable:true,buttons:k==='pointerup'?0:1}))",[k,x*K,y*K,id,ty])
def tap(x,y): ev('pointerdown',x,y);ev('pointerup',x,y);time.sleep(.12)
J("()=>{window.__manual=0;const b=__ba;b.begin({teeth:90,ab:{dash:1,hook:1}});}");time.sleep(2);J("()=>{const b=__ba;b.S.P.set('move');b.Mn.openSet('gfx',()=>b.pause(),1)}");time.sleep(.2)
w=J("()=>__ba.UI.vw()");W=min(w-28,430);L=(w-W)/2;R=L+W-10;Y=lambda i:60+i*16+8
tap(R-40,Y(1));print('  res',J("()=>__ba.O.res"));ck('tap changes a value',J("()=>__ba.O.res")!=1)
tap(R-40,Y(3));ck('tap flips a switch',J("()=>__ba.O.shadow===0"))
ev('pointerdown',R-136+48,Y(2));ev('pointermove',R-40,Y(2));ev('pointerup',R-40,Y(2));ck('drag a slider',J("()=>__ba.O.bloom")==1.5)
ev('pointerdown',L+60,200);
for y in range(195,90,-10): ev('pointermove',L+60,y)
ev('pointerup',L+60,95);time.sleep(.1);t.g.screenshot(path='/tmp/t1.png');ck('dragging scrolls, nothing toggled',J("()=>__ba.O.fog===1&&__ba.O.fg===1&&__ba.O.water===1"))
tap(L+W*.7,42);time.sleep(.1);t.g.screenshot(path='/tmp/t2.png')
J("()=>{__ba.O.tl=1;__ba.O.ts=1.2;__ba.applyO();__ba.S.mode='layout'}");time.sleep(.2);b=J("()=>__ba.UI.tbtns(1).find(b=>b.a==='jump')");ev('pointerdown',b['x'],b['y']);ev('pointermove',b['x']+30,b['y']-20);ev('pointerup',b['x']+30,b['y']-20);time.sleep(.1);t.g.screenshot(path='/tmp/t3.png');c=J("()=>__ba.UI.tbtns(1).find(b=>b.a==='jump')");ck('button moved',abs(c['x']-b['x']-30)<2)
tap(w/2-38,102);ck('done returns to settings',J("()=>__ba.S.mode")=='set');tap(L+10,15);time.sleep(.1);ck('back works',J("()=>__ba.S.mode")=='pause')
J("()=>{__ba.M.menu.items[0].f()}");time.sleep(.1);ev('pointerdown',c['x'],c['y']);time.sleep(.12);v=J("()=>__ba.S.P.vy");ev('pointerup',c['x'],c['y']);ck('moved button jumps',v<-20)
ev('pointerdown',w-80,200);ev('pointermove',w-110,200);time.sleep(.3);v=J("()=>__ba.S.P.vx");ev('pointerup',w-110,200);ck('left-handed stick on the right',v<-60)
J("()=>{const b=__ba;b.O.tl=0;b.O.ts=1;b.O.tp={};b.S.P.set('move');b.S.P.inv=0;b.S.P.s.hp=1;b.S.by={k:'dolly'};b.S.P.hurt(9,1);b.S.by=null}");time.sleep(4.5);t.g.screenshot(path='/tmp/t4.png');ck('cards wait',J("()=>__ba.S.mode==='dead'&&__ba.S.save.pend.length===3"))
tap(w/2-128,140);ck('first tap only selects',J("()=>!!__ba.S.save.pend&&__ba.Sc.total(__ba.S.save)===0"));tap(w/2-128,140);time.sleep(4);ck('second tap takes it',J("()=>__ba.Sc.total(__ba.S.save)===1&&__ba.S.mode==='play'"))
# gamepad
J("()=>{const mk=()=>({buttons:Array.from({length:17},()=>({pressed:false,value:0})),axes:[0,0,0,0],connected:true,id:'Xbox Wireless Controller 045e'});window.gp=mk();navigator.getGamepads=()=>[window.gp];__ba.S.P.set('move')}")
def gb(i): J("i=>{gp.buttons[i].pressed=true}",i);time.sleep(.13);J("i=>{gp.buttons[i].pressed=false}",i);time.sleep(.13)
gb(9);ck('pad pauses',J("()=>__ba.S.mode")=='pause');gb(1);ck('pad back',J("()=>__ba.S.mode")=='play');ck('Xbox names',J("()=>__ba.UI.keyName('melee')")=='X')
J("()=>__ba.Mn.openSet('ctl',()=>__ba.pause(),1)");time.sleep(.1)
for i in (13,13,0): gb(i)
gb(0);ck('waiting for a button',J("()=>__ba.I.capturing()"));gb(7);ck('jump on the right trigger, gun loses it',J("()=>__ba.O.gb.jump[0]===7&&!__ba.O.gb.shoot.includes(7)"));gb(5);gb(1);gb(5);ck('shoulder changes tab',J("()=>__ba.S.mode")=='set')
print([l for l in t.log if '404' not in l],J("()=>__ba.M.err"));print('FAILED' if bad else 'ALL OK')
im=Image.new('RGB',(852*2,393*2))
for i in range(4): im.paste(Image.open(f'/tmp/t{i+1}.png').convert('RGB'),(i%2*852,i//2*393))
im.save('/tmp/tt.png');t.close()
