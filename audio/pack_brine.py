import json,subprocess as S
M='../game/assets/mus/';m=json.load(open(M+'manifest.json'))
for n,k in dict(cha=.75,boss3=.85).items():
    S.run(['ffmpeg','-v','error','-y','-i',f'wav/{n}.wav','-c:a','aac','-b:a','136k','-movflags','+faststart',M+n+'.m4a'],check=True);L=float(open(f'wav/{n}.len').read());m[n]=dict(file=n+'.m4a',gain=k,loopStart=.5,loopEnd=round(.5+L,9))
json.dump(m,open(M+'manifest.json','w'),indent=1);print(m['cha'],m['cel'])
X='../game/assets/sfx/';s=json.load(open(X+'manifest.json'))
for l in open('wav/brine.txt'):
    n,k,lp,*fs=l.split();e=dict(files=[f+'.m4a' for f in fs],gain=float(k),loop=lp=='1')
    if lp=='1': L=float(open(f'wav/s_{n}.len').read());e.update(loopStart=.12,loopEnd=round(.12+L,9))
    for f in fs: S.run(['ffmpeg','-v','error','-y','-i',f'wav/s_{f}.wav','-c:a','aac','-b:a','80k',X+f+'.m4a'],check=True)
    s[n]=e
json.dump(s,open(X+'manifest.json','w'),indent=1);print(len(s))
