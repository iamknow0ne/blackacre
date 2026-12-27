# every room: bot fights whatever is there, then wanders; collects errors
import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from bot import BOT
t=T(480,270);t.js(BOT)
ids=sys.argv[1:] or t.js('()=>Object.keys(__ba.rooms)');bad=0
for id in ids:
    r=t.js("""([id])=>{const b=__ba,S=b.S;const R=b.rooms[id];let fx=3,fy=14;outer:for(let x=3;x<R.w-3;x++)for(let y=3;y<R.h;y++)if([1,2].includes(R.t[y*R.w+x])&&R.t[(y-1)*R.w+x]===0&&R.t[(y-2)*R.w+x]===0&&R.t[(y-3)*R.w+x]===0){fx=x;fy=y;break outer;}
    b.begin({ab:{dash:1,shotgun:1,hook:1,spurs:1,crowstep:1,rotgun:1,bell:1},hp:400,max:400,mash:200,ash:200,edge:2,gun:2,flags:{boss_dolly:1,boss_sowking:1,boss_oldnail:1,boss_harvest:1}});b.enter(id,fx,fy);const n=S.ents.filter(e=>e.enemy).length;const res=b.bot(25,{idle:1});
    let gun=0;for(let i=0;i<300&&S.mode==='play';i++){const a=['left','right','up','down','jump','lock'];const k={};for(const q of a)if(Math.random()<.4)k[q]=1;const pr=Math.random()<.35?[['jump','melee','shoot','dash','hook','swap','heal'][Math.random()*7|0]]:[];b.run(4,k,pr);}
    b.render();return [id,n,S.ents.filter(e=>e.enemy).length,res,S.room.id,S.mode,b.M.err]}""",[id]);
    if r[6]: bad+=1
    print(*r[:3],{k:v for k,v in r[3].items()},*r[4:])
print('errors',bad,set(l for l in t.log if '404' not in l and 'missing' not in l));t.close()
