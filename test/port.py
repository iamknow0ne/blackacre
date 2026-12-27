import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
t=T(390,844,mobile=True);t.js("()=>{const b=__ba;b.resize();b.begin({ab:{dash:1,hook:1,shotgun:1}});b.enter('c1',58,11);b.S.P.inv=99;b.run(50)}");t.shot('/tmp/p.png')
# tap where the jump button is drawn and check it registers

p=t.js("()=>{const b=__ba,v=b.G.view,q=b.UI.tbtns().find(q=>q.a==='jump'),k=v.scale/v.dpr;window.__j=0;const o=b.I.tset;return [innerWidth-q.y*k,q.x*k]}");t.g.touchscreen.tap(*p);print(p,t.js("()=>{__ba.I.poll();return [__ba.I.pressed.jump,__ba.I.device]}"),[l for l in t.log if '404' not in l]);t.close()
