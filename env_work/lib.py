import numpy as np, cv2, json, os
from PIL import Image
from scipy import ndimage as nd
RAW='/mnt/user-data/uploads/BlackAcre/art/raw/'
OUT='/home/claude/ba/game/assets/env/';UI='/home/claude/ba/game/assets/ui/'
def load(n): return cv2.cvtColor(cv2.imread(RAW+n+'.png'),cv2.COLOR_BGR2RGB)
def area(a,w,h): return cv2.resize(a,(w,h),interpolation=cv2.INTER_AREA if w<a.shape[1] else cv2.INTER_LINEAR)
def sharp(a,k=.55):
    b=cv2.GaussianBlur(a,(0,0),1.0);return cv2.addWeighted(a,1+k,b,-k,0)
def quant(rgb,n=48,mask=None):
    px=rgb if mask is None else rgb[mask]
    if mask is not None:
        if len(px)==0: return rgb
        pal=Image.fromarray(px.reshape(1,-1,3)).quantize(n,method=0,kmeans=3,dither=0)
    else: pal=Image.fromarray(rgb).quantize(n,method=0,kmeans=3,dither=0)
    return np.array(Image.fromarray(rgb).quantize(palette=pal,dither=0).convert('RGB'))
def despeckle(a): # replace isolated single pixels by their neighbourhood median
    m=cv2.medianBlur(a,3);d=np.abs(a.astype(int)-m).sum(2);o=a.copy();s=d>150;o[s]=m[s];return o
def key(a,thr=.55,mp=.22):
    """alpha from a flat backdrop: any brightness of the backdrop's chroma counts as backdrop"""
    f=a.astype(np.float32);h,w=f.shape[:2]
    b=np.concatenate([f[:6].reshape(-1,3),f[-6:].reshape(-1,3),f[:,:6].reshape(-1,3),f[:,-6:].reshape(-1,3)])
    mx=b.max(1)-b.min(1);b=b[mx>np.percentile(mx,60)] if len(b) else b
    B=np.median(b,0);Bn=B-B.mean();Bl=np.linalg.norm(Bn)
    c=f-f.mean(2,keepdims=True);proj=(c@Bn)/Bl;perp=np.linalg.norm(c-(proj/Bl)[...,None]*Bn,axis=2)
    bg=(proj>Bl*mp)&(perp<proj*thr+4)
    near=np.linalg.norm(f-B,axis=2)<46
    return ~(bg|near),B
def despill(a,B):
    """push backdrop chroma out of edge pixels"""
    f=a.astype(np.float32);Bn=B-B.mean();Bn/=np.linalg.norm(Bn);c=f-f.mean(2,keepdims=True);p=np.maximum(c@Bn,0)
    return np.clip(f-p[...,None]*Bn,0,255).astype(np.uint8)
def biggest(m,minfrac=.002,keepall=True):
    l,n=nd.label(m,np.ones((3,3)));
    if n==0: return m
    s=nd.sum(m,l,range(1,n+1));k=np.where(s>=(m.size*minfrac if keepall else s.max()))[0]+1;return np.isin(l,k)
def down_alpha(a,m,w,h):
    """premultiplied area downscale, 1-bit alpha"""
    mf=m.astype(np.float32);p=a.astype(np.float32)*mf[...,None]
    A=cv2.resize(mf,(w,h),interpolation=cv2.INTER_AREA);R=cv2.resize(p,(w,h),interpolation=cv2.INTER_AREA)
    c=np.clip(R/np.maximum(A,1e-3)[...,None],0,255).astype(np.uint8);return c,A
def grow(c,m,it=3): # bleed colours outwards so filtering never sees the backdrop
    c=c.copy();m=m.copy()
    for _ in range(it):
        idx=nd.distance_transform_edt(~m,return_distances=False,return_indices=True);return c[idx[0],idx[1]]
    return c
def quiltx(a,ov,m=None):
    """x-seamless via minimal-error cut over an overlap; result is ov px narrower"""
    f=a.astype(np.float32);W=a.shape[1];L=f[:,:ov];R=f[:,W-ov:]
    e=((L-R)**2).sum(2)
    if m is not None: e=e+((m[:,:ov]!=m[:,W-ov:])*40000.)
    e[:,0]+=1e6;e[:,-1]+=1e6
    c=e.copy()
    for y in range(1,len(c)):
        p=c[y-1];c[y]+=np.minimum(p,np.minimum(np.r_[1e18,p[:-1]],np.r_[p[1:],1e18]))
    x=int(c[-1].argmin());cut=np.zeros(len(c),int)
    for y in range(len(c)-1,-1,-1):
        cut[y]=x
        if y: lo=max(0,x-1);x=lo+int(c[y-1,lo:min(ov,x+2)].argmin())
    o=a[:,:W-ov].copy();mo=None if m is None else m[:,:W-ov].copy()
    for y in range(len(c)): # near x=0: take the image's right end until the cut, then its own left side
        o[y,:cut[y]]=a[y,W-ov:W-ov+cut[y]]
        if m is not None: mo[y,:cut[y]]=m[y,W-ov:W-ov+cut[y]]
    return o if m is None else (o,mo)
def quilty(a,ov): return quiltx(a.transpose(1,0,2),ov).transpose(1,0,2)
def flatten(a,s=60,amt=.8,target=None):
    """remove broad vignettes / hot spots: divide by blurred luma"""
    f=a.astype(np.float32);l=f.mean(2);b=cv2.GaussianBlur(l,(0,0),s);t=target or np.median(b);g=(t+6)/(b+6);g=np.clip(g,.35,3.2)**amt;return np.clip(f*g[...,None],0,255).astype(np.uint8)
def grade(a,gain=1,gamma=1,sat=1,tint=None,lift=0):
    f=(a.astype(np.float32)/255)**gamma*gain;l=f.mean(2,keepdims=True);f=l+(f-l)*sat
    if tint is not None: f=f*np.array(tint,np.float32)
    return np.clip(f*255+lift,0,255).astype(np.uint8)
def wall_normal(rgb,k=2.2,wrap=True):
    l=rgb.astype(np.float32).mean(2);p=np.pad(l,4,mode='wrap' if wrap else 'edge');p=.6*cv2.GaussianBlur(p,(0,0),.7)+.8*cv2.GaussianBlur(p,(0,0),2)
    gx=(np.roll(p,-1,1)-np.roll(p,1,1))[4:-4,4:-4];gy=(np.roll(p,-1,0)-np.roll(p,1,0))[4:-4,4:-4]
    s=k/max(12,l.std()*2.2);n=np.dstack([-gx*s,gy*s,np.ones_like(l)*2.2]);return pack(n)
def pack(n): n=n/np.linalg.norm(n,axis=2,keepdims=True);return ((n*.5+.5)*255).astype(np.uint8)
def prop_normal(rgb,m,r=None,k=1.4):
    d=nd.distance_transform_edt(np.pad(m,1))[1:-1,1:-1];r=r or max(4,min(14,d.max()));t=np.clip(d/r,0,1);H=np.sqrt(1-(1-t)**2)*r
    H=cv2.GaussianBlur(H.astype(np.float32),(0,0),1.1);l=rgb.astype(np.float32).mean(2)*m;l=cv2.GaussianBlur(l,(0,0),.7);H=H+l/60*k
    gx=np.gradient(H,axis=1);gy=np.gradient(H,axis=0);return pack(np.dstack([-gx,gy,np.ones_like(H)*1.1]))
def wr_pal(p,rgb,m):
    c=rgb.reshape(-1,3).astype(np.int64);k=c[:,0]<<16|c[:,1]<<8|c[:,2]
    if m is not None: k=np.where(m.reshape(-1),k,-1)
    u,i=np.unique(k,return_inverse=True)
    if len(u)>256: return Image.fromarray(np.dstack([rgb,(np.ones(rgb.shape[:2]) if m is None else m)*np.uint8(255)]).astype(np.uint8)).save(p)
    im=Image.fromarray(i.reshape(rgb.shape[:2]).astype(np.uint8),'P');v=np.maximum(u,0);im.putpalette(np.stack([v>>16,v>>8&255,v&255],1).astype(np.uint8).tobytes())
    if m is not None and u[0]==-1: im.save(p,transparency=0)
    else: im.save(p)
def wr_rgba(p,n):
    k=n.reshape(-1,4).astype(np.int64);k=k[:,0]<<24|k[:,1]<<16|k[:,2]<<8|k[:,3];u,i=np.unique(k,return_inverse=True)
    if len(u)<=256:
        im=Image.fromarray(i.reshape(n.shape[:2]).astype(np.uint8),'P');im.putpalette(np.stack([u>>24&255,u>>16&255,u>>8&255],1).astype(np.uint8).tobytes());im.save(p,transparency=bytes((u&255).astype(np.uint8)))
    else:
        if n[...,3].min()==255: Image.fromarray(n[...,:3]).save(p)
        else: Image.fromarray(n).save(p)
MAN={};MP=OUT+'manifest.json'
if os.path.exists(MP): MAN=json.load(open(MP))
def save(name,rgb,m=None,nrm=None,emit=None,ui=False,**meta):
    d=UI if ui else OUT;h,w=rgb.shape[:2]
    wr_pal(d+name+'.png',rgb,m)
    if nrm is not None:
        a=np.full((h,w),255,np.uint8)
        if emit is not None: a=(255-np.clip(emit,0,1)*127).astype(np.uint8)
        n=np.dstack([nrm,a])
        if m is not None: n[~m]=(128,128,255,255)
        q=n.copy();q[...,:3]=np.clip(np.round((n[...,:3].astype(int)-128)/10.)*10+128,0,255);wr_rgba(d+name+'_n.png',q)
    if not ui:
        e=dict(w=w,h=h);e.update({k:v for k,v in meta.items() if v is not None});e['n']=nrm is not None
        if emit is not None and emit.max()>.2:
            e['emit']=True
            if not e.get('lights') and meta.get('layer') in('prop','wall'):
                E=emit>.2;L=[]
                if meta['layer']=='prop':
                    y,x=np.where(E);blobs=[(E,len(x))]
                else:
                    l,k=nd.label(nd.binary_dilation(E,iterations=5));blobs=sorted([((l==i)&E,int(((l==i)&E).sum())) for i in range(1,k+1)],key=lambda b:-b[1])[:6];blobs=[b for b in blobs if b[1]>=50]
                for b,ar in blobs:
                    y,x=np.where(b);c=rgb[b].astype(float);v=c.mean(1);c=c[v>=np.percentile(v,40)].mean(0);c=c/c.max()*255;L.append([int(x.mean()),int(y.mean()),'#%02x%02x%02x'%tuple(int(q) for q in c),int(np.clip(ar**.5*(15 if meta['layer']=='prop' else 3.2),50,230))])
                e['lights']=L
        MAN[name]=e;json.dump(MAN,open(MP,'w'),indent=0)
def sheet(files,o,cw=512,cols=4,bg=(60,60,70)):
    ims=[Image.open(f).convert('RGBA') for f in files];hs=[int(i.height*cw/i.width) if i.width>cw else i.height for i in ims]
    rows=[ims[i:i+cols] for i in range(0,len(ims),cols)];H=[max(int(i.height*min(1,cw/i.width)) for i in r) for r in rows]
    S=Image.new('RGB',(cw*cols,sum(H)),bg);y=0;from PIL import ImageDraw as D;d=D.Draw(S);k=0
    for r,hh in zip(rows,H):
        for x,i in enumerate(r):
            i=i.resize((int(i.width*min(1,cw/i.width)),int(i.height*min(1,cw/i.width))));S.paste(i,(x*cw,y),i);d.text((x*cw+3,y+2),os.path.basename(files[k])[:-4],fill=(255,255,0));k+=1
        y+=hh
    S.save(o,quality=88);print(S.size)
