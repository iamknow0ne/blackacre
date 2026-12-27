import sys,json,time,asyncio,http.server,threading,functools,socketserver
from playwright.sync_api import sync_playwright
class Q(http.server.SimpleHTTPRequestHandler):
    def log_message(s,*a): pass
def serve(d='/home/claude/ba/game'):
    socketserver.TCPServer.allow_reuse_address=True
    s=http.server.ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Q,directory=d));threading.Thread(target=s.serve_forever,daemon=True).start();return s.server_address[1]
class T:
    def __init__(s,w=960,h=540,mobile=False,lang='en-US',d='/home/claude/ba/game'):
        s.port=serve(d);s.p=sync_playwright().start();s.b=s.p.chromium.launch(args=['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist'])
        s.c=s.b.new_context(viewport={'width':w,'height':h},locale=lang,has_touch=mobile,is_mobile=mobile,device_scale_factor=1);s.g=s.c.new_page();s.log=[]
        s.g.on('console',lambda m:s.log.append(m.text) if m.type in('error','warning') and 'GPU stall' not in m.text else None);s.g.on('pageerror',lambda e:s.log.append('PE '+str(e)))
        s.g.add_init_script('window.__manual=1;window.__shot=1');s.g.goto(f'http://127.0.0.1:{s.port}/index.html');
        for i in range(120):
            if s.g.evaluate("window.__ba&&__ba.S.mode=='title'&&__ba.M.prog>=1"):break
            time.sleep(.5)
        s.js("""()=>{const b=__ba;b.K=(o={})=>{for(const a of b.I.A){b.I.held[a]=!!o[a];}b.I.axis.x=(o.right?1:0)-(o.left?1:0);b.I.axis.y=(o.down?1:0)-(o.up?1:0)};
        b.run=(n,keys={},press=[])=>{for(let i=0;i<n;i++){for(const a of b.I.A)b.I.pressed[a]=false;b.I.pressed.any=false;if(i===0)for(const a of press)b.I.pressed[a]=true;b.K(keys);if(i===0)for(const a of press)b.I.held[a]=true;b.step(1/60);}}}""")
    def js(s,c,*a): return s.g.evaluate(c,*a)
    def shot(s,f): s.js('()=>__ba.render()');s.g.screenshot(path=f)
    def close(s): s.b.close();s.p.stop()
