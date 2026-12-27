import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
t=T();print(t.log[:12])
t.js('()=>{__ba.fd.v=1;__ba.run(60)}');t.shot('/tmp/s0.png')
t.js('()=>{__ba.begin();__ba.run(30)}');t.shot('/tmp/s1.png')
t.js("()=>{__ba.enter('g3',38,14);__ba.run(40,{right:1})}");t.shot('/tmp/s2.png')
t.js("()=>{__ba.run(3,{},['shoot'])}");t.shot('/tmp/s3.png');print(t.js('()=>[__ba.M.err,__ba.G.stats.draws,__ba.S.P.cx,__ba.S.P.fy,__ba.S.ents.length]'),t.log[-6:]);t.close()
