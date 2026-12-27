from proc import *
def slalip():
    r=np.random.RandomState(3);W,H=256,14;c=np.zeros((H,W,3),np.float32);m=np.zeros((H,W),bool);st=np.array([150,156,160.])
    v=np.repeat(r.rand(W//4),4)*.25+.8
    c[0]=st*1.35*v[:,None];c[1]=st*.9*v[:,None];c[2]=st*.35;m[:3]=True
    for x in range(W):
        if x%6<2: c[3:8,x]=st*(.62 if x%6==0 else .4);m[3:8,x]=True
        elif x%6==2 or x%6==5: c[3:8,x]=st*.13;m[3:8,x]=True
        else: c[3:8,x]=(8,8,11);m[3:8,x]=True
    c[8]=st*.8*v[:,None];c[9:12]=st*.42;c[12]=st*.2;m[8:13]=True
    for x in range(W):
        if x%32==4: c[10,x:x+2]=st*.95
        if x%64 in(0,1): c[3:13,x]=st*.6
    n=np.convolve(np.tile(r.rand(W),3),np.ones(17)/17,'same')[W:2*W]
    for x in range(W): # rust and blood
        if n[x]>.53:
            d=int((n[x]-.53)*130)+1;L=min(H,2+d+(r.randint(0,6) if r.rand()<.3 else 0));b=np.array([150,18,22.])
            for y in range(L): c[y,x]=b*(1.25 if y==0 else .85 if y<3 else .55)*(.85+.3*r.rand());m[y,x]=True
        elif n[x]<.46: c[8:12,x]=c[8:12,x]*.5+np.array([92,50,28])*.45
    c=quant(np.clip(c,0,255).astype(np.uint8),20,m);save('sla_lip',c,m,prop_normal(c,m,r=4,k=1),layer='lip',tile='x',parallax=1,anchor='floor')
SC=(92,88,86);OR=((3,28),120,130)
para('sla_sky','sla/sky_2',640,ov=64,H=270,top=0,alpha=False,layer='sky',par=.1,gain=.8,sat=.85,cols=48,crop=(0,60,1024,408+60))
para('sla_sky2','sla/sky_1',640,ov=64,H=270,top=0,alpha=False,layer='sky',par=.1,gain=.8,cols=48,crop=(0,20,1024,400))
wall('sla_wall1','sla/wall1_2',(0,0,1000,562),col=SC,mean=66,sat=.8)
wall('sla_wall2','sla/wall2_1',(0,0,1024,576),col=SC,emit=OR,mean=26,sat=.6,flat=.1)
wall('sla_wall3','sla/wall3_2',(20,10,960,539),col=SC)
wall('sla_wall4','sla/wall1_1',(0,0,1024,576),col=SC,mean=64,sat=.8)
wall('sla_wall5','sla/wall2_2',(0,20,960,560),col=SC,emit=OR,mean=48,sat=.8,flat=.3)
wall('sla_wall6','sla/wall3_1',(0,0,924,520),col=SC,sat=.75)
fill('sla_fill','sla/fill_2',ov=0 or 40);fill('sla_fill2','sla/fill_1',ov=50)
fill('sla_wallfill','sla/wallfill_1',size=256,sat=.6,flat=1.1,mean=48,ov=50)
slalip()
strip('sla_plat','sla/plat_1',96,12,srcy=(116,152),srcx=(440,990),layer='plat',mean=78,sat=.6)
para('sla_fg1','sla/fg1_1',512,ov=60,layer='fg',par=1.35,sil=((2,3,5),(30,27,30)),holes=True,crop=(0,0,760,384),anchor='ceil')
para('sla_fg2','sla/fg2n_2',512,ov=60,layer='fg',par=1.35,sil=((2,3,5),(29,26,29)),holes=True,crop=(0,0,1344,318))
para('sla_far','sla/farn_2',1024,ov=60,layer='far',par=.3,gain=.55,sat=.6,holes=True,holethr=44,emit=((5,30),120,110),crop=(30,0,1310,364))
prop('sla_lamp','sla/lamp_1',h=96,holes=False,anchor='ceil',emit=lambda c:(c.mean(2)>175),trim=(0,0,1,.545))
prop('sla_carcass','sla/carcass_1',h=112,holes=True,anchor='ceil',gain=.8,sat=.85)
prop('sla_carcass2','sla/carcass_2',h=104,holes=True,anchor='ceil',gain=.75,sat=.8,trim=(0,0,1,.97))
prop('sla_pigs','sla/pigs_1',w=124,holes=False,anchor='ceil',gain=.78,sat=.8)
prop('sla_vat','sla/vat_1',h=94,holes=True,trim=(.09,0,.94,.965),gain=.85)
prop('sla_hook','sla/hook_1',h=110,holes=True,anchor='ceil',gain=1.1)
prop('sla_conveyor','sla/conveyor_1',w=128,holes=True)
prop('sla_saw','sla/saw_1',h=84,holes=False)
prop('sla_grinder','sla/grinder_1',h=78,holes=True,trim=(0,0,1,.965))
prop('sla_barrel','sla/barrel_1',h=30,holes=False,trim=(0,0,1,.985),sat=.6,gain=.8)
prop('sla_crate','sla/crate_1',h=32,holes=False,trim=(.05,0,.95,.985))
prop('sla_meatpile','sla/meatpile_1',w=52,holes=False,gain=.85,sat=.85)
prop('sla_table','sla/table_1',w=64,holes=True,trim=(0,0,1,.985))
prop('sla_door','sla/door_1',h=78,holes=False,sat=.55,gain=.8)
prop('sla_chute','sla/chute_1',h=140,holes=False,anchor='ceil',trim=(0,0,.93,1))
prop('sla_cage','sla/cage_1',w=70,holes=True,edge=1,trim=(0,0,1,.97))

def slamid():
    r=np.random.RandomState(7);W,H=1024,236;c=np.zeros((H,W,3),np.uint8);m=np.zeros((H,W),bool)
    def put(n,x,y,k):
        im=Image.open(OUT+n+'.png').convert('RGBA');im=im.resize((max(1,int(im.width*k)),max(1,int(im.height*k))),Image.BOX if k==1 else 0);a=np.array(im.convert('RGBA'))
        for i in range(a.shape[1]):
            X=(x+i)%W;q=a[:,i,3]>127;ys=np.where(q)[0]+y;ok=(ys>=0)&(ys<H);c[ys[ok],X]=a[np.where(q)[0][ok],i,:3];m[ys[ok],X]=True
    for x in range(0,W-20,170): put('sla_vat',x+40+r.randint(60),H-94,1)
    put('sla_grinder',500,H-78,1);put('sla_saw',860,H-84,1);put('sla_conveyor',620,H-46,1);put('sla_conveyor',120,H-46,1)
    for x in range(0,W,170):
        for i in range(9): v=(.5,1,1.3,1,.8,.7,.6,.45,.3)[i];c[:,(x+i)%W]=np.clip(np.array([92,74,64])*v,0,255);m[:,(x+i)%W]=True
    c[8:11]=(120,100,88);c[11:13]=(40,32,30);m[8:13]=True
    x=14
    while x<W-20:
        if x%170<12: x+=14
        n=('sla_carcass','sla_carcass2','sla_carcass')[r.randint(3)];put(n,x,6-r.randint(0,8),1);x+=(26 if n=='sla_carcass' else 42)+r.randint(0,46)
    f=grade(c,.42,1,.75,(1.05,.9,.9));f=quant(f,40,m);save('sla_mid',f,m,layer='mid',parallax=.6,tile='x',anchor='floor')
slamid()
