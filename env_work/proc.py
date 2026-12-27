from lib import *
def emask(rgb,hue=None,v=150,s=70): # glow mask: bright & saturated (or near white when s<=0)
    h=cv2.cvtColor(rgb,cv2.COLOR_RGB2HSV).astype(int);m=(h[...,2]>=v)&(h[...,1]>=s)
    if hue: lo,hi=hue;m&=((h[...,0]>=lo)&(h[...,0]<=hi)) if lo<=hi else ((h[...,0]>=lo)|(h[...,0]<=hi))
    return m
def outline(c,m,k=.35): # crisp dark contour on the silhouette's own edge pixels
    e=m&~nd.binary_erosion(m,border_value=0);o=c.copy();o[e]=(o[e]*k).astype(np.uint8);return o
def cut(src,holes=True,thr=.55,crop=None,minfrac=.002,holethr=60,bot=0,mp=.22):
    a=load(src)
    if crop: a=a[crop[1]:crop[3],crop[0]:crop[2]]
    m,B=key(a,thr,mp);m=nd.binary_closing(m,iterations=1)|m
    bg=~m;l,n=nd.label(bg);ed=np.unique(np.r_[l[0],l[-1],l[:,0],l[:,-1]]);out=np.isin(l,ed[ed>0])
    if holes: out|=bg&(np.linalg.norm(a.astype(float)-B,axis=2)<holethr)
    m=~out;m=biggest(m,minfrac);m=nd.binary_opening(m,iterations=1)
    if bot: m[-bot:]=0
    return a,m,B
def bbox(m): y,x=np.where(m);return x.min(),y.min(),x.max()+1,y.max()+1
def prop(name,src,w=None,h=None,cols=28,gain=1,gamma=1,sat=.9,emit=None,anchor='floor',edge=.45,k=1.2,cov=.45,fix=None,lights=None,trim=None,layer='prop',flip=False,**kw):
    a,m,B=cut(src,**kw)
    if fix: a=fix(a)
    x0,y0,x1,y1=bbox(m)
    if trim: # fractions of the bounding box
        X,Y=x1-x0,y1-y0;x0,y0,x1,y1=[int(v) for v in(x0+X*trim[0],y0+Y*trim[1],x0+X*trim[2],y0+Y*trim[3])]
    a,m=a[y0:y1,x0:x1],m[y0:y1,x0:x1]
    if flip: a,m=a[:,::-1],m[:,::-1]
    if w is None: w=round(h*a.shape[1]/a.shape[0])
    if h is None: h=round(w*a.shape[0]/a.shape[1])
    d=despill(a,B);e=nd.binary_erosion(m,iterations=3);d=np.where(e[...,None],a,d);d=sharp(np.ascontiguousarray(grow(d,m)),.8)
    c,A=down_alpha(d,m,w,h);M=biggest(A>cov,.0,True);em=None
    raw=c.copy()
    if emit: em=(emask(c,*emit) if isinstance(emit,tuple) else emit(c))&M;em=em.astype(np.float32)
    g=grade(c,gain,gamma,sat)
    if em is not None: g=np.where(em[...,None]>0,raw,g)
    g=quant(g,cols,M)
    if edge<1: g=np.where((em is not None and em.max()>0) and (em[...,None]>0) if em is not None else False,g,outline(g,M,edge)).astype(np.uint8)
    n=prop_normal(g,M,k=k);save(name,g,M,n,em,layer=layer,anchor=anchor,lights=lights,parallax=1)
def seam(rgb,col,w=9,kind='pipe',step=48):
    """half a vertical member on each edge so every panel of the zone butts against any other"""
    h,W=rgb.shape[:2];o=rgb.astype(np.float32);col=np.array(col,np.float32)
    if kind is None: return rgb
    r=np.random.RandomState(5);pr=[]
    for i in range(-w,w):
        t=(i+.5)/w;v=(.28+.95*max(0,1-abs(t+.35)*1.15)) if kind=='pipe' else (.78 if abs(t)<.8 else .3)*(1.15 if t<-.6 else 1)
        pr.append(v)
    for i in range(-w-5,w+5):
        x=i%W
        if -w<=i<w:
            v=pr[i+w];n=np.repeat(r.rand(h//3+1),3)[:h]*.22+.89
            if kind!='pipe': n=np.repeat(r.rand(h//2+1),2)[:h]*.35+.8
            colm=col[None]*(v*n)[:,None]
            yy=np.arange(h)%step
            if kind=='pipe': colm[yy<5]*=1.35;colm[yy==5]*=.35;colm[yy==0]*=.4
            elif kind=='brick': colm[(np.arange(h)%8)==0]*=.45
            else: colm[(yy==8)|(yy==20)]*=.55
            o[:,x]=colm
        else: o[:,x]*=.45 if (i>=w and i<w+3) or(i<-w and i>=-w-3) else .7
    return np.clip(o,0,255).astype(np.uint8)
def wall(name,src,crop=None,mean=58,col=(70,66,62),kind='pipe',sat=.85,emit=None,flat=.55,cols=56,tint=None,egain=1.0,k=1.7,sw=9,hi=120):
    a=load(src)
    if crop: a=a[crop[1]:crop[3],crop[0]:crop[2]]
    a=np.ascontiguousarray(a);c=sharp(area(a,512,288),.7);em=None
    if emit: em=nd.binary_opening(emask(c,*emit),iterations=1);em=nd.binary_closing(em,iterations=1)
    f=flatten(c,45,flat);l=f.mean(2);sel=~em if em is not None else np.ones(l.shape,bool);g=mean/max(4,l[sel].mean());g=min(g,3.2);f=grade(f,g,1.0,sat,tint)
    l=f.astype(np.float32).mean(2);kk=np.where(l>hi,(hi+(l-hi)*.3)/np.maximum(l,1),1);f=(f*kk[...,None]).astype(np.uint8)
    if em is not None: f=np.where(em[...,None],grade(c,egain),f)
    f=seam(quant(f,cols),col,sw,kind)
    if em is not None: em=em.astype(np.float32);em[:,:14]=0;em[:,-14:]=0
    save(name,f,None,wall_normal(f,k),em,layer='wall',parallax=1,tile='x')
def para(name,src,W,ov=90,H=None,scale=None,cols=40,gain=1,gamma=1,sat=1,alpha=True,layer='far',par=.3,crop=None,sil=None,emit=None,top=None,anchor='floor',mean=None,cov=.5,nrm=False,holes=True,mode='quilt',tint=None,edge=1,lift=0,**kw):
    if alpha: a,m,B=cut(src,holes=holes,crop=crop,**kw)
    else:
        a=load(src);m=None
        if crop: a=a[crop[1]:crop[3],crop[0]:crop[2]]
        a=np.ascontiguousarray(a)
    ow=ov if mode=='quilt' else 0;tw=W+ow if mode!='mirror' else W//2;s=tw/a.shape[1];th=round(a.shape[0]*s)
    if alpha:
        d=np.where(nd.binary_erosion(m,iterations=3)[...,None],a,despill(a,B));d=sharp(np.ascontiguousarray(grow(d,m)),.6);c,A=down_alpha(d,m,tw,th);M=biggest(A>cov,.00005)
        c=grow(c,M) if M.any() else c
        if mode=='quilt': c,M=quiltx(c,ov,M)
        if mode=='mirror': c,M=np.hstack([c,c[:,::-1]]),np.hstack([M,M[:,::-1]])
        ys=np.where(M.any(1))[0];y0,y1=ys[0],ys[-1]+1
        if anchor=='ceil': y0=0
        else: y1=ys[-1]+1
        c,M=c[y0:y1],M[y0:y1]
        if H and c.shape[0]>H: c,M=(c[:H],M[:H]) if anchor=='ceil' else (c[-H:],M[-H:]) if top is None else (c[top:top+H],M[top:top+H])
    else:
        c=sharp(area(a,tw,th),.5);c=quiltx(c,ov) if mode=='quilt' else c;M=None;t=top or 0
        if H: c=c[t:t+H]
    em=None
    if emit: em=emask(c,*emit).astype(np.float32)
    f=grade(c,gain,gamma,sat,tint,lift)
    if mean: l=f.mean(2);f=grade(f,mean/max(3,(l[M] if M is not None else l).mean()))
    if sil is not None: # near-black silhouette keeping a whisper of form
        l=f.astype(np.float32).mean(2,keepdims=True)/255;f=np.clip(np.array(sil[0])*(1-l)+np.array(sil[1])*l,0,255).astype(np.uint8)
    if emit and em is not None and sil is None: f=np.where(em[...,None]>0,np.clip(c*1.0,0,255),f).astype(np.uint8)
    f=quant(f,cols,M);
    if edge<1: f=outline(f,M,edge)
    n=None
    if nrm: n=prop_normal(f,M,k=1.2) if M is not None else wall_normal(f)
    save(name,f,M,n,em,layer=layer,parallax=par,tile='x',anchor=anchor if alpha else None)
def fill(name,src,ov=70,size=256,mean=46,sat=.8,cols=40,k=2.6,flat=.7,tint=None,crop=None):
    a=load(src)
    if crop: a=np.ascontiguousarray(a[crop[1]:crop[3],crop[0]:crop[2]])
    c=sharp(area(a,size+ov,size+ov),.7);c=flatten(c,50,flat);c=quilty(quiltx(c,ov),ov);c=grade(c,mean/c.mean(),1,sat,tint);c=quant(c,cols);save(name,c,None,wall_normal(c,k),layer='fill',tile='xy',parallax=1)
def strip(name,src,W,H,srcy=None,srcx=None,layer='lip',cols=24,gain=1,sat=.8,mean=None,ov=24,edge=.5,top_hi=1.0,cov=.5,tint=None,holes=True):
    a,m,B=cut(src,holes=holes);x0,y0,x1,y1=bbox(m)
    if srcy: y0,y1=srcy
    if srcx: x0,x1=srcx
    a,m=a[y0:y1,x0:x1],m[y0:y1,x0:x1];s=H/(y1-y0);w=max(W+ov,round((x1-x0)*s));d=sharp(np.ascontiguousarray(grow(despill(a,B),m)),.7);c,A=down_alpha(d,m,w,H);M=A>cov
    i=(w-W-ov)//2;c,M=c[:,i:i+W+ov],M[:,i:i+W+ov];c=grow(c,M);c,M=quiltx(c,ov,M);f=grade(c,gain,1,sat,tint)
    if mean: f=grade(f,mean/max(3,f[M].mean()))
    f=quant(f,cols,M)
    save(name,f,M,prop_normal(f,M,r=4,k=1.0),layer=layer,tile='x',parallax=1,anchor='floor')
def view(names,o,cols=4,sc=2,cw=520,bg=(24,26,34)):
    ims=[]
    for n in names:
        p=OUT+n+'.png';p=p if os.path.exists(p) else UI+n+'.png';im=Image.open(p).convert('RGBA');ims.append((n,im))
    from PIL import ImageDraw as D
    x=y=rh=0;pos=[];Wm=cw*cols
    for n,i in ims:
        w=i.width+6
        if x+w>Wm: x=0;y+=rh+12;rh=0
        pos.append((x,y));x+=w;rh=max(rh,i.height)
    S=Image.new('RGB',(Wm,y+rh+12),bg);d=D.Draw(S)
    for (n,i),(x,y) in zip(ims,pos): S.paste(i,(x,y+10),i);d.text((x,y-1),n,fill=(255,220,90))
    S=S.resize((S.width*sc,S.height*sc),0);S.save(o);print(S.size)
