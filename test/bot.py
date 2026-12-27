# Automated player: fights every boss, survives ambushes, walks every opening; reports errors and balance numbers
import sys,json;sys.path.insert(0,'/home/claude/ba/test')
from run import T
BOT="""()=>{const b=__ba,S=b.S;b.bot=(sec,o={})=>{let t=0,mode='',jt=0;const dt=1/60;const out={};while(t<sec){t+=dt;const p=S.P;const k={},pr=[];if(S.mode==='relic'||S.mode==='talk'){b.run(1,{},[]);b.I.pressed.any=true;b.step(dt);continue;}if(S.mode!=='play'){out.mode=S.mode;break;}
 const es=S.ents.filter(e=>e.enemy&&!e.dead&&e.hp>0&&!e.noHit);let e=null,bd=1e9;for(const q of es){const d=Math.abs(q.cx-p.cx)+Math.abs(q.cy-p.cy)*.6;if(d<bd){bd=d;e=q;}}
 if(e){const dx=e.cx-p.cx,d=Math.abs(dx)-e.w/2,dir=Math.sign(dx)||1;const threat=(e.tele||/swing|slam|chop|swipe|slash|charge|attack|stomp|hookthrow/.test(e.an))&&d<130;const bul=S.bul.some(q=>q.own==='e'&&Math.hypot(q.x-p.cx,q.y-p.cy)<56);
  const skill=o.skill??.7;if((threat||bul)&&Math.random()<skill*.12&&p.ab.dash&&p.dashCd<=0){k[dir>0?(Math.random()<.5?'left':'right'):(Math.random()<.5?'right':'left')]=1;pr.push('dash');}else if(bul&&p.ground&&Math.random()<.1*skill){pr.push('jump');k.jump=1;}
  else if(p.s.hp<p.s.max*.42&&p.s.vials>0&&d>70&&p.ground&&Math.random()<.2)pr.push('heal');
  else if(d>46){if(e.cy<p.y-30&&d<30){pr.push('jump');k.jump=1;}k[dir>0?'right':'left']=1;if(d<240&&Math.random()<.08)pr.push('shoot');if(p.wall&&p.ground){pr.push('jump');}}else{if(p.dir!==dir)k[dir>0?'right':'left']=1;if(e.fy<p.y-6)k.up=1;if(Math.random()<.16)pr.push('melee');}
  if(p.vy<0)k.jump=1;}
 else if(o.idle)break;b.run(1,k,pr);if(b.M.err){out.err=b.M.err;break;}if(p.st==='dead'){out.died=1;break;}if(o.until&&o.until())break;}
 out.t=+t.toFixed(1);out.hp=S.P.s.hp;out.vials=S.P.s.vials;return out;}}"""
if __name__=='__main__':
    t=T(480,270);t.js(BOT)
    AB={'dolly':{},'sowking':{'dash':1,'shotgun':1},'oldnail':{'dash':1,'shotgun':1,'hook':1,'spurs':1},'mother':{'dash':1,'shotgun':1,'hook':1,'spurs':1,'bell':1},'harvest':{'dash':1,'shotgun':1,'hook':1,'spurs':1,'crowstep':1,'rotgun':1}}
    LV={'dolly':(100,2,0,0),'sowking':(120,3,1,1),'oldnail':(140,3,2,1),'mother':(160,4,2,2),'harvest':(180,4,3,2)};R={'dolly':('g5',6),'sowking':('s5',6),'oldnail':('c4',40),'mother':('h7',38),'harvest':('k6',6)}
    for b in sys.argv[1:] or R:
        w=0;ts=[];hp=[]
        for i in range(5):
            r=t.js("""([id,x,ab,lv,bs])=>{const b=__ba;b.begin({ab,hp:lv[0],max:lv[0],vials:lv[1],vmax:lv[1],edge:lv[2],gun:lv[3],ash:100});b.enter(id,x,14);const o=b.S.room.bossE;b.run(20);b.S.P.x=o.cx-(o.cx>300?150:-150);b.run(200);const r=b.bot(150,{until:()=>o.dead});r.left=o.hp;r.awake=o.awake;return r}""",[R[b][0],R[b][1],AB[b],LV[b],b])
            w+=r['left']<=0;ts.append(r['t']);hp.append(r['left'] if r['left']>0 else r['hp']);err=r.get('err')
            if err or not r['awake']:print(b,r)
        print(b,'wins',w,'/5 time',ts,'hp/bossleft',hp)
    print(set(l for l in t.log if '404' not in l and 'missing' not in l));t.close()
