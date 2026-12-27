# Queue jobs on the local ComfyUI (Anima). usage: python3 gen.py jobs.json  -> art/raw/<name>.png ; skips images already made
import json,sys,time,os,subprocess as SP,urllib.request as U,urllib.parse as P
H='http://127.0.0.1:8188';ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));OUT=ROOT+'/art/raw/'
NEG='worst quality, low quality, blurry, jpeg artifacts, artist name, watermark, signature, text, logo, border, frame, 1girl, 1boy, people, chibi, cute, bright daylight'
def post(p,d): return json.load(U.urlopen(U.Request(H+p,json.dumps(d).encode(),{'Content-Type':'application/json'}),timeout=60))
def up(path):
    b='----ba';n='ba_'+os.path.basename(path);d=open(path,'rb').read()
    body=(f'--{b}\r\nContent-Disposition: form-data; name="image"; filename="{n}"\r\nContent-Type: image/png\r\n\r\n').encode()+d+(f'\r\n--{b}\r\nContent-Disposition: form-data; name="overwrite"\r\n\r\ntrue\r\n--{b}--\r\n').encode()
    U.urlopen(U.Request(H+'/upload/image',body,{'Content-Type':'multipart/form-data; boundary='+b}),timeout=60).read();return n
def graph(j):
    turbo=j.get('model','turbo')=='turbo';m='anima-turbo-v1.2' if turbo else 'anima-aesthetic-v1.1'
    g={'m':('UNETLoader',{'unet_name':m+'.safetensors','weight_dtype':'default'}),'c':('CLIPLoader',{'clip_name':'qwen_3_06b_base.safetensors','type':'stable_diffusion','device':'default'}),'v':('VAELoader',{'vae_name':'qwen_image_vae.safetensors'}),
     'p':('CLIPTextEncode',{'text':j['prompt'],'clip':['c',0]}),'n':('CLIPTextEncode',{'text':j.get('neg',NEG)+j.get('xneg',''),'clip':['c',0]})}
    if j.get('image'):
        g['i']=('LoadImage',{'image':up(os.path.join(ROOT,j['image']))});g['l']=('VAEEncode',{'pixels':['i',0],'vae':['v',0]})
    else: g['l']=('EmptyLatentImage',{'width':j.get('w',1024),'height':j.get('h',1024),'batch_size':1})
    g['k']=('KSampler',{'seed':j.get('seed',1),'steps':j.get('steps',10 if turbo else 26),'cfg':j.get('cfg',1.0 if turbo else 4.5),'sampler_name':'euler','scheduler':'simple','denoise':j.get('denoise',1.0),'model':['m',0],'positive':['p',0],'negative':['n',0],'latent_image':['l',0]})
    g['d']=('VAEDecode',{'samples':['k',0],'vae':['v',0]});g['s']=('PreviewImage',{'images':['d',0]})
    return {k:{'class_type':a,'inputs':b} for k,(a,b) in g.items()}
os.makedirs(OUT,exist_ok=True)
def alive():
    try: U.urlopen(H+'/system_stats',timeout=15).read();return True
    except Exception: return False
def ensure():
    if alive(): return
    c=os.path.expanduser('~/ComfyUI');SP.Popen(['.venv/bin/python','main.py','--listen','127.0.0.1','--port','8188','--disable-auto-launch'],cwd=c,start_new_session=True,stdin=SP.DEVNULL,stdout=open(c+'/logs/server.log','a'),stderr=SP.STDOUT)
    for _ in range(90):
        time.sleep(2)
        if alive(): return
for f in sys.argv[1:]:
  for j in json.load(open(f)):
    o=OUT+j['name']+'.png'
    if os.path.exists(o) and not j.get('redo'): continue
    os.makedirs(os.path.dirname(o),exist_ok=True)
    for tr in range(4):
        try:
            ensure();t=time.time();i=post('/prompt',{'prompt':graph(j)})['prompt_id'];h={}
            while i not in h:
                time.sleep(.4);h=json.load(U.urlopen(H+'/history/'+i,timeout=60))
                if time.time()-t>900: raise TimeoutError
            im=[x for q in h[i]['outputs'].values() for x in q.get('images',[])][0]
            open(o,'wb').write(U.urlopen(H+'/view?'+P.urlencode({'filename':im['filename'],'subfolder':im['subfolder'],'type':im['type']}),timeout=60).read())
            print(j['name'],'ok',round(time.time()-t,1),flush=True);break
        except Exception as e: print(j['name'],'RETRY',repr(e)[:300],flush=True);time.sleep(3)
print('FINISHED',flush=True)
