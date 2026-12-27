import sys
from lib import *
def im(n,s=''): return np.array(Image.open(OUT+n+s+'.png').convert('RGBA'))
def mock(z,wall,props,lights,o,W=480,fg=None,open_=None,amb=.16,floor=222,wy=None):
    """quick deferred-light mock: albedo+normal buffers, point lights"""
    A=np.zeros((270,W,3),np.float32);N=np.zeros((270,W,3),np.float32);N[...,2]=1;E=np.zeros((270,W),np.float32)
    def put(n,x,y,unlit=1.0,nr=True,tilex=False,tiley=False):
        a=im(n);nn=im(n,'_n') if MAN[n].get('n') and nr else None
        xs=range(x-(a.shape[1] if x>0 else 0),W,a.shape[1]) if tilex else [x]
        ys=range(y,270,a.shape[0]) if tiley else [y]
        for X in xs:
            for Y in ys:
                x0,y0=max(X,0),max(Y,0);x1,y1=min(X+a.shape[1],W),min(Y+a.shape[0],270)
                if x1<=x0 or y1<=y0: continue
                q=a[y0-Y:y1-Y,x0-X:x1-X];m=q[...,3]>0;A[y0:y1,x0:x1][m]=q[m][:,:3]
                if nn is not None:
                    k=nn[y0-Y:y1-Y,x0-X:x1-X];N[y0:y1,x0:x1][m]=(k[m][:,:3]/127.5-1);E[y0:y1,x0:x1][m]=(255-k[m][:,3])/127.
                else: N[y0:y1,x0:x1][m]=(0,0,1);E[y0:y1,x0:x1][m]=unlit
    put(z+'_sky',0,0,.8,tilex=True)
    if open_ is None or open_: 
        for n,u in((z+'_far',.7),(z+'_mid',.7)):
            if n in MAN: put(n,0,floor-MAN[n]['h']+(20 if 'mid' in n else -10),u,tilex=True)
    if wall:
        wh=MAN[wall]['h'];put(wall,(wy or 0),floor-wh,tilex=False)
    for n,x in props:
        h=MAN[n]['h'];an=MAN[n].get('anchor','floor');put(n,x,floor-h if an=='floor' else 0 if an=='ceil' else 90)
    if z+'_fill' in MAN: put(z+'_fill',0,floor,tilex=True,tiley=True)
    fall=np.ones((270,W));fall[floor:]=np.clip(1-(np.arange(270-floor)/34),.0,1)[:,None]
    A*=fall[...,None]
    put(z+'_lip',0,floor-2,tilex=True)
    H=json.load(open('/home/claude/ba/bake/out/hero.json'));f=H['anims']['aim_r0']['f'][2] if 'aim_r0' in H['anims'] else H['anims']['idle']['f'][0];ha=np.array(Image.open('/home/claude/ba/bake/out/hero.png'));hn=np.array(Image.open('/home/claude/ba/bake/out/hero_n.png'))
    X,Y=230+f[4],floor+f[5];q=ha[f[1]:f[1]+f[3],f[0]:f[0]+f[2]];k=hn[f[1]:f[1]+f[3],f[0]:f[0]+f[2]];m=q[...,3]>0;s=(slice(Y,Y+f[3]),slice(X,X+f[2]));A[s][m]=q[m][:,:3];N[s][m]=k[m][:,:3]/127.5-1;E[s][m]=0
    yy,xx=np.mgrid[0:270,0:W];L=np.zeros((270,W,3),np.float32)+np.array([.9,.95,1.15])*amb
    for lx,ly,c,r,p in lights:
        dx,dy=lx-xx,-(ly-yy);dz=34.;d=np.sqrt(dx*dx+dy*dy);a=np.clip(1-d/r,0,1)**1.6;n=np.sqrt(d*d+dz*dz);nd_=np.clip((N[...,0]*dx+N[...,1]*dy+N[...,2]*dz)/n,0,None);cc=np.array([int(c[i:i+2],16)/255 for i in(1,3,5)]);L+=(a*nd_*p)[...,None]*cc
    o_=A*(L*(1-E[...,None])+E[...,None]*1.15)
    if fg: 
        a=im(fg);t=np.tile(a,(1,2,1))[:,:W];y=270-a.shape[0]+18 if MAN[fg].get('anchor')!='ceil' else 0;hh=min(a.shape[0],270-y);m=t[:hh,:,3]>0;o_[y:y+hh][m]=t[:hh][m][:,:3]
    Image.fromarray(np.clip(o_,0,255).astype(np.uint8)).resize((W*3,810),0).save(o)
