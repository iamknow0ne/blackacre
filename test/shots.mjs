// README screenshots, on the Mac's GPU. usage: node test/shots.mjs [outdir]
import {spawn} from 'node:child_process';import {createServer} from 'node:http';import {readFile,writeFile,mkdtemp} from 'node:fs/promises';import path from 'node:path';import os from 'node:os';
const root=path.resolve('game'),T={'.html':'text/html','.js':'text/javascript','.json':'application/json','.png':'image/png','.m4a':'audio/mp4','.woff2':'font/woff2'};
const srv=createServer(async(q,r)=>{const p=path.join(root,decodeURI(q.url.split('?')[0]).replace(/\/$/,'/index.html'));try{const d=await readFile(p);r.writeHead(200,{'content-type':T[path.extname(p)]||'application/octet-stream'});r.end(d)}catch{r.writeHead(404);r.end()}}).listen(0,'127.0.0.1');await new Promise(r=>srv.once('listening',r));
const dir=await mkdtemp(path.join(os.tmpdir(),'ba-'));const c=spawn('/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',['--headless=new','--remote-debugging-port=0','--user-data-dir='+dir,'--no-first-run','--window-size=1920,1080','--autoplay-policy=no-user-gesture-required','--use-angle=metal','about:blank']);
const url=await new Promise(r=>c.stderr.on('data',d=>{const m=String(d).match(/ws:\/\/\S+/);if(m)r(m[0])}));const list=await(await fetch('http://'+new URL(url).host+'/json')).json();const ws=new WebSocket(list.find(t=>t.type==='page').webSocketDebuggerUrl);await new Promise(r=>ws.onopen=r);let id=0;const w=new Map(),logs=[];ws.onmessage=e=>{const m=JSON.parse(e.data);if(m.id)w.get(m.id)?.(m.result||m);if(m.method==='Runtime.exceptionThrown')logs.push(m.params.exceptionDetails.exception?.description)};
const S=(m,p={})=>new Promise(r=>{w.set(++id,r);ws.send(JSON.stringify({id,method:m,params:p}))});const J=async s=>{const r=await S('Runtime.evaluate',{expression:s,awaitPromise:true,returnByValue:true,userGesture:true});return r.result?.value??r};
await S('Runtime.enable');await S('Page.enable');await S('Emulation.setDeviceMetricsOverride',{width:1280,height:720,deviceScaleFactor:1,mobile:false});await S('Page.navigate',{url:`http://127.0.0.1:${srv.address().port}/index.html`});const t0=Date.now();for(let i=0;i<200;i++){if(await J('window.__ba&&__ba.S.mode')==='title')break;await new Promise(r=>setTimeout(r,100))}console.log('load ms',Date.now()-t0,await J("(()=>{const g=document.querySelector('#g').getContext('webgl2');const e=g.getExtension('WEBGL_debug_renderer_info');return g.getParameter(e?e.UNMASKED_RENDERER_WEBGL:g.RENDERER)})()"));

const out=process.argv[2]||'.xfer/shots';const shot=async n=>{const r=await S('Page.captureScreenshot',{format:'png'});await writeFile(`${out}/${n}.png`,Buffer.from(r.data,'base64'))};
await J(`(()=>{const b=__ba;window.__manual=1;b.O.lang='en';b.applyO();b.go=(n,keys={},press=[],safe=1)=>{for(let i=0;i<n;i++){for(const a of b.I.A){b.I.pressed[a]=i===0&&press.includes(a);b.I.held[a]=!!keys[a]||(i===0&&press.includes(a))}b.I.axis.x=(keys.right?1:0)-(keys.left?1:0);b.I.axis.y=(keys.down?1:0)-(keys.up?1:0);if(safe&&b.S.P){b.S.P.inv=0;b.S.hurt=0;b.S.P.s.hp=Math.max(b.S.P.s.hp,b.S.P.s.max*.7)}b.step(1/60)}if(b.S.place)b.S.place=null;b.S.toast=null;b.O.tips=0;b.render()};
b.base={ab:{dash:1,shotgun:1,hook:1,spurs:1,crowstep:1,rotgun:1,bell:1},arms:{h:1,c:1,y:1,n:1,f:1,l:1,d:1,p:1},hp:160,max:180,ash:90,mash:120,vials:3,vmax:3,teeth:214,intro:1,sc:{edge:2,jaw:1,thirst:1,knit:2},hard:7,deaths:7,flags:{}};
b.at=(r,x,y,g='s',bl='c')=>{b.begin(JSON.parse(JSON.stringify(b.base)));b.go(100);b.enter(r,x,y);b.S.P.hurt=()=>false;b.S.P.set('move');b.S.P.equip(g);b.S.P.equip(bl);b.go(70)};1})()`);
const F={
 title:"b.S.mode='title';b.S.P=null;1",
 gutters:"b.at('g3',46,14,'s','c');for(const d of [58,84])b.S.spawn('thug',b.S.P.cx+d,b.S.P.fy);b.S.P.dir=1;b.go(3);b.go(5,{shoot:1},['shoot'])",
 slaughter:"b.at('s4',42,12,'f','m');b.S.spawn('butcher',b.S.P.cx+50,b.S.P.fy);b.S.spawn('thug',b.S.P.cx+80,b.S.P.fy);b.S.P.dir=1;b.go(3);b.go(26,{shoot:1},['shoot'])",
 corn:"b.at('c1',56,11,'l','y');b.S.spawn('scarecrow',b.S.P.cx+40,b.S.P.fy,{aggro:1});b.S.P.dir=1;b.go(20);b.go(13,{},['melee'])",
 crypt:"b.at('h5',30,19,'l','m');b.go(40,{right:1})",
 dolly:"b.at('g5',14,14,'s','h');b.go(300);b.S.P.dir=b.S.boss&&b.S.boss.cx<b.S.P.cx?-1:1;b.go(5,{shoot:1},['shoot'])",
 sow:"b.at('s5',22,14,'s','h');b.go(420)",
 nail:"b.at('c4',28,14,'l','y');b.go(380)",
 mother:"b.at('h7',22,14,'l','y');b.go(260)",
 harvest:"b.at('k6',26,14,'s','y');b.go(460)",
 scars:"b.at('c1',40,11,'s','m');delete b.S.P.hurt;b.S.P.set('move');b.S.P.inv=0;b.S.by={k:'oldnail'};b.S.P.hurt(9999,1);b.S.by=null;b.S.save.pend=['thirst','edge','stub'];b.go(230,{},[],0)",
 settings:"b.at('g3',46,14);b.Mn.openSet('gfx',()=>{},1);b.go(3,{},[],0)"};
for(const n in F){if(process.argv[3]&&!process.argv[3].split(',').includes(n))continue;const r=await J(`(()=>{const b=__ba;try{${n==='title'?'b.S.t=9;b.render();return "ok"':F[n]+';return [b.S.mode,b.S.room?.id,b.S.P?.st,b.S.boss?.k,b.M.err].join(" ")'}}catch(e){return 'ERR '+e.stack.slice(0,200)}})()`);console.log(n,typeof r==='string'?r:JSON.stringify(r).slice(0,200));await new Promise(r=>setTimeout(r,60));await shot(n)}
console.log('errors',logs.slice(0,3));c.kill();srv.close();process.exit(0);
