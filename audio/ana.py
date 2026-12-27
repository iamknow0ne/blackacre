import sys,wave,numpy as np
from numpy.fft import rfft
def rd(f):
    w=wave.open(f);d=np.frombuffer(w.readframes(-1),dtype='<i2').astype(np.float32)/32768;return d.reshape(-1,w.getnchannels())
B=[(20,60),(60,120),(120,250),(250,500),(500,1000),(1000,2000),(2000,4000),(4000,8000),(8000,16000)]
for n in sys.argv[1:]:
    d=rd(f'wav/{n}.wav');m=d.mean(1);N=8192;h=np.hanning(N)
    S=np.array([np.abs(rfft(m[i:i+N]*h))**2 for i in range(0,len(m)-N,N)]);f=np.fft.rfftfreq(N,1/44100)
    b=[10*np.log10(S[:,(f>=a)&(f<z)].sum(1).mean()+1e-9) for a,z in B];t=10*np.log10(S.sum(1).mean())
    side=np.sqrt(((d[:,0]-d[:,-1])**2).mean())/np.sqrt(((d[:,0]+d[:,-1])**2).mean()+1e-9)
    print(n.ljust(15),' '.join('%5.1f'%(x-t) for x in b),'side %.2f'%side,'crest %.1f'%(20*np.log10(np.abs(m).max()/np.sqrt((m**2).mean()))))
    K=16;q=np.array_split(m,K);print('   rms',' '.join('%5.1f'%(20*np.log10(np.sqrt((x**2).mean())+1e-6)) for x in q))
