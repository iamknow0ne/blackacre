import subprocess as P,os,wave,numpy as np
def rd(f):
    w=wave.open(f);return (np.frombuffer(w.readframes(-1),dtype='<i2').astype(np.float32)/32768).reshape(-1,w.getnchannels())
for n in('boss2','safe','gut'):
    a=rd(f'wav/{n}.wav')
    for args,ext in(('aac -b:a 128k','m4a'),('aac -b:a 160k','m4a'),('aac -aac_coder fast -b:a 144k','m4a'),('libmp3lame -b:a 128k','mp3'),('libmp3lame -b:a 160k','mp3')):
        f='/tmp/x.'+ext;P.run(f'ffmpeg -v error -y -i wav/{n}.wav -c:a {args} {f}',shell=True,check=True);b=np.frombuffer(P.run(['ffmpeg','-v','error','-i',f,'-f','f32le','-'],capture_output=True).stdout,'<f4').reshape(-1,2)
        o=max(range(-20,2400),key=lambda o:float(np.dot(a[200000:204000,0],b[200000+o:204000+o,0])));L=44100*20;x=a[100000:100000+L];y=b[100000+o:100000+o+L];N=2048
        S=lambda z:np.array([np.abs(np.fft.rfft(z[i:i+N,0]*np.hanning(N)))[2:600] for i in range(0,len(z)-N,N)])
        d=20*np.log10(S(x)+1e-3)-20*np.log10(S(y)+1e-3);print(n,args.ljust(34),'off',o,'SNR %.1f'%(10*np.log10((x**2).sum()/((x-y)**2).sum())),'LSD %.1f'%np.sqrt((d**2).mean()),'peak %.2f'%np.abs(b).max(),os.path.getsize(f)//1024,'KB')
