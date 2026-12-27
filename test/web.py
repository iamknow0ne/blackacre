import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
t=T(960,540,d='/home/claude/ba/web')
t.js("()=>{const b=__ba;b.begin({ab:{dash:1}});b.enter('k2',33,11);b.S.P.inv=99;b.run(60)}");t.shot('/tmp/w.png')
print(t.js("async()=>{const a=await import('./src/audio.js');a.unlock();await new Promise(r=>setTimeout(r,2500));const s=a.sfx('revolver');a.loop('rain',.5);return [!!s,s&&s.buffer.duration,a.ready()]}"),t.js("()=>__ba.M.err"),t.log);t.close()
