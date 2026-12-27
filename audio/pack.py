import json,subprocess as S,os,glob
M='../game/assets/mus/';X='../game/assets/sfx/'
for f in glob.glob(M+'*')+glob.glob(X+'*'): os.remove(f)
g=dict(title=.8,gut=.62,sla=.66,corn=.75,cel=.75,boss1=.85,boss2=.9,safe=.6,stinger_ability=.9,stinger_death=.85,stinger_bosskill=1)
m={}
for n,k in g.items():
    S.run(['ffmpeg','-v','error','-y','-i',f'wav/{n}.wav','-c:a','aac','-b:a','128k' if n in('corn','cel') else '144k','-movflags','+faststart',M+n+'.m4a'],check=True);e=dict(file=n+'.m4a',gain=k)
    L=float(open(f'wav/{n}.len').read()) if os.path.exists(f'wav/{n}.len') else None
    e.update(loopStart=.5 if L else None,loopEnd=round(.5+L,9) if L else None);m[n]=e
json.dump(m,open(M+'manifest.json','w'),indent=1)
s={}
for l in open('wav/sfx.txt'):
    n,k,lp,*fs=l.split();e=dict(files=[f+'.m4a' for f in fs],gain=float(k),loop=lp=='1')
    if lp=='1': L=float(open(f'wav/s_{n}.len').read());e.update(loopStart=.12,loopEnd=round(.12+L,9))
    for f in fs: S.run(['ffmpeg','-v','error','-y','-i',f'wav/s_{f}.wav','-c:a','aac','-b:a','80k',X+f+'.m4a'],check=True)
    s[n]=e
json.dump(s,open(X+'manifest.json','w'),indent=1)
