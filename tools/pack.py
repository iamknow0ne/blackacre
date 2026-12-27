# Builds web/: the game with packed sheets, one sound bank and MP3 music. usage: python3 tools/pack.py (needs ffmpeg, Pillow, numpy)
import json,os,shutil,subprocess,glob
import numpy as np
from PIL import Image
R=os.path.dirname(os.path.abspath(__file__));R=R if os.path.isdir(R+'/game') else os.path.dirname(R);G=R+'/game/';O=R+'/web/';A=G+'assets/'
for d in('src','assets/spr','assets/env','assets/ui','assets/font','assets/mus','assets/sfx'):os.makedirs(O+d,exist_ok=True)
for f in glob.glob(G+'src/*.js'):shutil.copy(f,O+'src/')
open(O+'index.html','w').write(open(G+'index.html').read().replace('<script type="module"','<script>window.__PACK=1</script><script type="module"'))
for f in glob.glob(A+'font/*'):shutil.copy(f,O+'assets/font/')
for f in glob.glob(A+'ui/*.png'):
    if 'card_' not in f and 'bg2' not in f:shutil.copy(f,O+'assets/ui/')
man=json.load(open(A+'env/manifest.json'));P={'man':man,'spr':{}}
for f in glob.glob(A+'spr/*.json'):
    i=os.path.basename(f)[:-5]
    if i=='manifest':continue
    P['spr'][i]=json.load(open(f))
    for s in('','_n'):shutil.copy(A+f'spr/{i}{s}.png',O+'assets/spr/')
for z in('gut','sla','corn','cel','arena','cha'):
    for s in('','_n'):
        its=[]
        for k in man:
            if k.split('_')[0]!=z or 'wallfill' in k:continue
            f=A+f'env/{k}{s}.png'
            if os.path.exists(f):its.append((k+s,Image.open(f).convert('RGBA')))
        its.sort(key=lambda q:(-q[1].height,-q[1].width));W=2048;x=y=rh=0;pos=[]
        for k,im in its:
            if x+im.width>W:x=0;y+=rh;rh=0
            pos.append((k,im,x,y));x+=im.width;rh=max(rh,im.height)
        S=np.zeros((y+rh,W,4),np.uint8);n=f'env/{z}{s}.png'
        for k,im,X,Y in pos:S[Y:Y+im.height,X:X+im.width]=np.array(im);P[k]=[n,X,Y,im.width,im.height]
        Image.fromarray(S).save(O+'assets/'+n);print(n,S.shape)
json.dump(P,open(O+'assets/pack.json','w'),separators=(',',':'))
sr=44100;sm=json.load(open(A+'sfx/manifest.json'));bank=[np.zeros(sr//4,np.float32)];t=len(bank[0])
for k,m in sm.items():
    m['at']={}
    for f in m['files']:
        d=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',A+'sfx/'+f,'-ac','1','-ar',str(sr),'-f','f32le','-'],capture_output=True,check=True).stdout,np.float32)
        m['at'][f]=[round(t/sr,4),round(len(d)/sr,4)];bank+= [d,np.zeros(sr//8,np.float32)];t+=len(d)+sr//8
subprocess.run(['ffmpeg','-v','error','-y','-f','f32le','-ar',str(sr),'-ac','1','-i','-','-c:a','libmp3lame','-b:a','96k',O+'assets/sfx/bank.mp3'],input=np.concatenate(bank).tobytes(),check=True);json.dump(sm,open(O+'assets/sfx/manifest.json','w'))
mm=json.load(open(A+'mus/manifest.json'))
for k,m in mm.items():
    b=m['file'].rsplit('.',1)[0]+'.mp3';subprocess.run(['ffmpeg','-v','error','-y','-i',A+'mus/'+m['file'],'-c:a','libmp3lame','-b:a','128k',O+'assets/mus/'+b],check=True);m['file']=b
json.dump(mm,open(O+'assets/mus/manifest.json','w'))
fs=[os.path.join(r,f) for r,_,q in os.walk(O) for f in q];print(len(fs),'files',round(sum(map(os.path.getsize,fs))/1e6,1),'MB, bank',round(t/sr),'s')
