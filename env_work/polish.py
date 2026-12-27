# second pass: block faces, new skies, farmhouse horizon
from proc import *
import numpy as np, cv2
para('gut_sky3','v2/gut_sky_13',640,ov=64,H=270,top=0,alpha=False,layer='sky',par=.1,gain=.8,sat=.85,cols=56,crop=(0,0,1024,470))
para('gut_sky4','v2/gut_sky_11',640,ov=64,H=270,top=0,alpha=False,layer='sky',par=.1,gain=.7,sat=.8,cols=56,crop=(0,0,1024,470))
para('corn_sky3','v2/corn_sky_12',640,ov=64,H=270,top=0,alpha=False,layer='sky',par=.1,gain=1.0,sat=.6,cols=48,crop=(0,0,1024,400))
para('corn_sky4','v2/corn_sky_13',640,ov=64,H=270,top=0,alpha=False,layer='sky',par=.1,gain=1.0,sat=.6,cols=48,crop=(0,0,1024,330))
fill('corn_bark','v2/bark_22',mean=60,sat=.7,cols=36,k=3,flat=.5)
fill('gut_face','t/wall_brick',ov=36,size=128,mean=62,sat=.42,cols=32,k=2.2,flat=.8,tint=(.98,.94,1.0))
fill('cel_face1','v2/cel_face2_13',mean=54,sat=.55,cols=40,k=3,flat=.6)
# horizontal bands: keep the vertical order of the layers, tile only in x
def band(name,src,crop,W,H,mean,sat,ov=48,cols=36,tint=None):
    a=load(src);a=np.ascontiguousarray(a[crop[1]:crop[3],crop[0]:crop[2]]);c=sharp(area(a,W+ov,H),.6);c=quiltx(c,ov);c=grade(c,mean/c.mean(),1,sat,tint);c=quant(c,cols);save(name,c,None,wall_normal(c,2.6),layer='fill',tile='x',parallax=1)
band('corn_face','v2/corn_face_12',(0,150,768,768),384,300,52,.55)
band('sla_face','v2/sla_face_12',(0,84,768,384),320,128,66,.6)
# horizon: dark shapes lifted out of a pale sky by brightness
a=load('v2/corn_far_13').astype(np.float32);l=a.mean(2);W=1024;a=a[60:470];l=l[60:470]
c=area(a.astype(np.uint8),720+80,round(a.shape[0]*800/1024));l=c.astype(np.float32).mean(2);bg=np.median(l[:40]);M=l<bg-26
import scipy.ndimage as nd
lab,k=nd.label(M);sz=nd.sum(M,lab,range(1,k+1));M=lab==1+int(np.argmax(sz))
ys=np.where(M.any(1))[0];c,M=c[ys[0]:],M[ys[0]:];c,M=quiltx(np.ascontiguousarray(c),80,M)
f=grade(c,.95,1,.3,(1,1,.98),26);f=quant(f,12,M);save('corn_far3',f,M,None,None,layer='far',parallax=.3,tile='x',anchor='floor');print(f.shape,M.mean())
view(['gut_sky3','gut_sky4','corn_sky3','corn_sky4','corn_far3','gut_face','sla_face','corn_face','cel_face1'],'/tmp/pol.png',cols=3,sc=1,cw=660)
