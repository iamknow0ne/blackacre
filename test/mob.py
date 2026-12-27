import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
t=T(844,390,mobile=True,lang='fr-FR')
t.js("()=>{const b=__ba;b.begin({ab:{dash:1,shotgun:1,hook:1},teeth:42});b.enter('g3',46,14);b.S.P.inv=99;b.run(40,{right:1});b.run(3,{right:1},['shoot'])}");t.shot('/tmp/m1.png')
t.js("()=>{const b=__ba;b.S.save.pen=1;for(const k in b.rooms)if(k!=='k6')b.S.save.seen[k]=1;b.S.flags.ph0=b.S.flags.ph1=1;b.S.mode='map'}");t.shot('/tmp/m2.png');t.close()
