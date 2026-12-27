#include "cast.hpp"
// ============================================================ THUG
static Char thug(){Char c;c.id="thug";c.b.w=120;c.b.h=92;c.b.ox=56;c.b.oy=10;c.b.yaw=30;
 enum{SACK,HOLE,VEST,SKIN,JEAN,BOOT,STUD,BLOOD,RED,CROW,EYE,ROPE,TAT,DENIM};c.mats.resize(14);auto&m=c.mats;
 m[SACK]=ramp({0x2a1b16,0x4f3a2a,0x7d6144,0xab8a60,0xd3b483,0xf0dcae},0,0,[](V p){return (sinf(p.x*5)*sinf(p.y*5+p.z*3))*.07f+(noise(p*.8f)-.5f)*.25f;});
 m[SACK].alt=BLOOD;m[SACK].altf=[](V p){return p.y<-1.0f&&fbm(p*.7f+V{4,0,1})>.53f;};
 m[HOLE]=ramp({0x0a0508});m[VEST]=ramp({0x0c0b11,0x191821,0x2a2935,0x454455,0x75748a},.35f,0,grime(.6f,.12f));
 m[SKIN]=ramp({0x361a1e,0x673a36,0x9c624f,0xc98f6e,0xecc39a},.1f,0,grime(.5f,.15f));m[TAT]=ramp({0x1a1a2a,0x2a3048,0x44506a});m[SKIN].alt=TAT;m[SKIN].altf=[](V p){return p.y>1.5f&&p.y<6&&fabsf(sinf(p.y*1.9f+p.x*1.3f+noise(p)*2))>.86f;};
 m[JEAN]=ramp({0x10121c,0x1d2436,0x2f3c56,0x4c5f7d,0x7c90a8},0,0,streak(.8f,.5f,.3f));m[BOOT]=BLACKm();m[STUD]=STEELm();m[BLOOD]=BLOODm();m[RED]=ramp({0x3a0a08,0x7a1a10,0xc23a18,0xff7a30});
 m[CROW]=ramp({0x3a0c0c,0x7c1a16,0xb83426,0xe86a48,0xffc0a0},.6f);m[EYE]=ramp({0xff5a2a},0,1);m[ROPE]=ramp({0x3a2a1c,0x6e5436,0xa88858});m[DENIM]=m[JEAN];
 Body B;B.hip=23;B.thigh=11.3f;B.shin=11.5f;B.torso=15;B.shw=5.4f;B.uarm=8.2f;B.farm=8.2f;
 c.base=stand();c.base["lean"]=8;c.base["gx"]=6;c.base["gy"]=-6;c.base["gz"]=1;c.base["ga"]=20;c.base["gw"]=0;c.base["g"]=0;
 c.build=[B](Model&m,Pose&p,Sim&s,float dt,V vel,bool draw){Joints j=solve(B,p);V G=j.Hn;M W;bool gr=p["g"]>.5f;if(gr)W=grip(B,j,p,G,0,false);else W=mm(along(norm(j.Hn-j.En)),rotZ(p["wa"]+(p["dead"]>.5f?60:-14)));
  V tailA=j.Hd-j.HM.x*2.4f-j.HM.y*2.6f;auto&hr=strand(s,0,tailA,5,1.9f,V{-.3f,-1,0},vel,dt,.14f,.14f);auto&rg=strand(s,1,j.P+j.T.y*2+j.T.z*4-j.T.x,4,2.2f,V{0,-1,0},vel,dt);
  if(!draw)return;
  m.bias=-.12f;leg(m,1,j.P-j.R.z*B.hipw,j.Kf,j.Af,j.Ff,3.2f,2.4f,2.1f,JEAN,JEAN,BOOT);arm(m,2,j.Sf,j.Ef,j.Hf,2.6f,2.5f,2.1f,1.5f,SKIN,SKIN,VEST,1.6f);m.bias=0;
  m.grp=3;m.ell(j.P+j.T.y*1,{3.9f,3.2f,4.2f},j.T,JEAN,.8f);m.cone(j.P+j.T.y*2.5f,j.C-j.U.y*4,3.7f,4.4f,SKIN,1,1.15f);
  m.ell(j.C-j.U.y*2.6f,{4.6f,4.2f,6.1f},j.U,VEST,.9f);m.cone(j.P+j.T.y*5,j.C-j.U.y*4,4.0f,4.6f,VEST,.9f,1.2f);
  {auto&q=m.ell(j.P+j.T.y*7.6f+j.T.x*4.6f+j.T.z*.8f,{2.4f,6.2f,1.3f},j.T,SKIN);q.k=0;}
  m.torus(j.P+j.T.y*2.6f,3.9f,.75f,j.T,BOOT);for(int i=0;i<7;i++){float a=(i*24-20)*D2R;m.ell(j.P+j.T.y*2.6f+j.T.x*(cosf(a)*4.5f)+j.T.z*(sinf(a)*4.7f),{.5f,.5f,.5f},M{},STUD);}
  for(int sd=-1;sd<=1;sd+=2){V a=j.C+j.U.z*(5.2f*sd)+j.U.y*.6f;for(int i=0;i<3;i++){V q=a+j.U.x*(i-1)*1.9f;m.cone(q,q+j.U.y*2.1f+j.U.z*(sd*.9f),.75f,.15f,STUD);}}
  for(int i=0;i<4;i++)m.ell(j.C-j.U.y*(2+i*1.7f)+j.U.x*(3.9f-i*.1f)+j.U.z*3.1f,{.45f,.45f,.45f},M{},STUD);
  m.grp=6;tube(m,rg,.45f,.45f,STUD,0);
  // sack head
  V H=j.Hd;M h=j.HM;m.grp=8;{auto&q=m.ell(H+h.y*.3f,{3.5f,4.0f,3.3f},h,SACK,.6f);q.disp=.35f;q.df=.6f;}m.ell(H+h.x*1.1f-h.y*2.1f,{2.3f,1.8f,2.2f},h,SACK,1);
  m.cone(H+h.y*2.6f-h.x*.8f+h.z*1.8f,H+h.y*6.4f-h.x*2.0f+h.z*3.0f,1.5f,.5f,SACK,.9f);m.cone(H+h.y*2.6f-h.x*.6f-h.z*1.6f,H+h.y*6.0f-h.x*1.2f-h.z*3.2f,1.5f,.5f,SACK,.9f);
  m.torus(H-h.y*3.9f+h.x*.1f,2.5f,.6f,h,ROPE);m.ell(H-h.y*4.6f,{3.2f,1.1f,3.0f},h,SACK,.4f);
  m.ell(H+h.x*3.0f+h.y*.8f+h.z*1.5f,{1.0f,1.15f,1.0f},h,HOLE);m.ell(H+h.x*3.0f+h.y*.8f-h.z*1.2f,{1.0f,1.1f,1.0f},h,HOLE);
  if(p["dead"]<.5f)m.ell(H+h.x*3.6f+h.y*.7f+h.z*1.6f,{.62f,.5f,.6f},h,EYE);
  for(int i=0;i<4;i++)m.box(H+h.x*3.0f-h.y*2.2f+h.z*(-1.4f+i*.95f),{.5f,.7f,.12f},h,HOLE,.1f);
  m.grp=9;for(size_t i=0;i+1<hr.size();i++)m.sheet(hr[i],hr[i+1],1.5f,1.5f-(i==3)*1.f,.4f,V{0,0,1},RED,.5f);
  leg(m,12,j.P+j.R.z*B.hipw,j.Kn,j.An,j.Fn,3.2f,2.4f,2.1f,JEAN,JEAN,BOOT);m.grp=12;m.ell(mixv(j.P,j.Kn,1)+j.R.x*1.2f,{1.7f,1.5f,1.6f},M{},SKIN,.3f);
  arm(m,13,j.Sn,j.En,j.Hn,2.6f,2.55f,2.1f,1.5f,SKIN,SKIN,VEST,1.6f);m.grp=13;m.torus(mixv(j.Sn,j.En,.6f),2.2f,.7f,along(j.En-j.Sn),RED);m.torus(mixv(j.En,j.Hn,.8f),1.65f,.55f,along(j.Hn-j.En),STUD);
  m.grp=40;if(p["dead"]>.4f){G={9,1.1f,5};W=rotY(12);}V a=G-W.x*3.5f,b=G+W.x*12;m.cone(a,b,.7f,.7f,CROW);m.cone(b,b+W.x*1.8f+W.y*1.6f,.7f,.7f,CROW,.3f);m.cone(b+W.x*1.8f+W.y*1.6f,b+W.x*1.2f+W.y*3.8f,.75f,.45f,STUD,.3f);m.cone(a,a-W.x*1.4f-W.y*.8f,.7f,.5f,STUD,.3f);};
 float s=.92f;
 c.an("idle",8,8,true,{{0,{{"py",-1.5f},{"lean",9},{"na",16},{"fa",2},{"nfx",-5},{"ffx",5}}},{.5f,{{"py",-2.6f},{"lean",12},{"na",20},{"fa",6}}}});
 c.an("walk",10,11,true,with(walkK(s,12,.7f,.55f,34),{{"nz",16}}),{1.2f,0,0});
 c.an("run",10,16,true,runK(s,22,1,1,.9f,70),{2.4f,0,0});
 c.an("alert",5,12,false,{{0,{{"py",-1},{"lean",-6},{"head",-12},{"na",-10},{"fa",40},{"fe",60}}},{.5f,{{"py",1},{"lean",-12},{"head",-18},{"na",110},{"ne",60},{"wa",-20},{"nfx",-6},{"ffx",5}}},{1,{{"py",-3},{"lean",16},{"head",4},{"na",60},{"ne",80},{"nfx",-7},{"ffx",7}}}});
 c.an("attack",9,15,false,{{0,{{"g",1},{"gx",2},{"gy",3},{"ga",80},{"lean",0},{"py",-1},{"nfx",-5},{"ffx",5}}},{.42f,{{"g",1},{"gx",-4},{"gy",10},{"ga",140},{"lean",-14},{"py",.5f},{"twist",-26},{"nfx",-7},{"ffx",7},{"ffy",6},{"fa",60},{"fe",40}}},{.56f,{{"g",1},{"gx",13},{"gy",1},{"ga",6},{"lean",30},{"py",-5},{"twist",14},{"px",7},{"nfx",-8},{"nfr",40},{"ffx",15},{"ffy",2},{"fa",-30}}},{.78f,{{"g",1},{"gx",11},{"gy",-9},{"ga",-34},{"lean",36},{"py",-6},{"twist",18},{"px",7},{"nfx",-8},{"nfr",40},{"ffx",15},{"fa",-36}}},{1,{{"g",1},{"gx",8},{"gy",-8},{"ga",-10},{"lean",18},{"py",-3},{"px",4},{"nfx",-6},{"nfr",10},{"ffx",9},{"fa",0}}}},{},{{"g",1}});
 c.an("attack2",8,15,false,{{0,{{"g",1},{"gx",-2},{"gy",-4},{"gz",6},{"ga",150},{"lean",8},{"py",-3},{"twist",-30},{"nfx",-6},{"ffx",6}}},{.4f,{{"g",1},{"gx",-7},{"gy",-2},{"gz",6},{"ga",172},{"lean",4},{"py",-5},{"twist",-46},{"nfx",-7},{"ffx",6}}},{.58f,{{"g",1},{"gx",14},{"gy",-3},{"gz",0},{"ga",0},{"lean",22},{"py",-5},{"twist",24},{"px",6},{"nfx",-8},{"nfr",40},{"ffx",14}}},{1,{{"g",1},{"gx",6},{"gy",2},{"gz",-6},{"ga",70},{"lean",18},{"py",-3},{"twist",40},{"px",5},{"nfx",-6},{"nfr",16},{"ffx",11}}}},{},{{"g",1}});
 hurtA(c,s);dieBack(c,23,4.5f);return c;}
// ============================================================ GUNNER
static Char gunner(){Char c;c.id="gunner";c.b.w=120;c.b.h=96;c.b.ox=52;c.b.oy=10;c.b.yaw=30;
 enum{FUR,MASK,INEAR,HOLE,SHIRT,SKIN,PANT,BOOT,GUN,EYE,GOLD,SPOT,BLOOD};c.mats.resize(13);auto&m=c.mats;
 m[FUR]=ramp({0x1c0a1e,0x3d1338,0x6e1f55,0xa53274,0xd95a96,0xff9cc0},0,0,[](V p){return (noise(V{p.x*1.9f,p.y*.8f,p.z*1.9f})-.5f)*.5f;});m[SPOT]=ramp({0x12060f,0x24091c,0x3a0f2c});m[FUR].alt=SPOT;m[FUR].altf=[](V p){return noise(p*.62f+V{9,2,5})>.70f;};
 m[MASK]=ramp({0x2e2a2c,0x5e5852,0x97907f,0xcac3a8,0xf2edd2,0xffffff},.4f,0,grime(.7f,.22f));m[MASK].alt=BLOOD;m[MASK].altf=[](V p){return fbm(p*.6f+V{1,8,2})>.63f;};
 m[INEAR]=ramp({0x4a1c24,0x8a3a44,0xc46a6c});m[HOLE]=ramp({0x08060a});m[SHIRT]=ramp({0x0d0d12,0x1c1c26,0x32323f});m[SKIN]=ramp({0x361a1e,0x673a36,0x9c624f,0xc98f6e});
 m[PANT]=ramp({0x0e0d14,0x1b1a26,0x2f2c3e,0x4b475f},.4f);m[BOOT]=BLACKm();m[GUN]=STEELm();m[EYE]=ramp({0xffe14a},0,1);m[GOLD]=ramp({0x3a2410,0x7a5220,0xc08a34,0xf2c860},.5f);m[BLOOD]=BLOODm();
 Body B;B.hip=24.5f;B.thigh=12;B.shin=12.4f;B.torso=15;B.shw=4.6f;
 c.base=stand();c.base["aim"]=0;c.base["ik"]=0;c.base["kick"]=0;c.base["sw"]=0;
 c.build=[B](Model&m,Pose&p,Sim&s,float dt,V vel,bool draw){Joints j=solve(B,p);M W;bool ai=p["ik"]>.5f;V G;
  if(ai){float a=(p["aim"]+p["kick"]*24)*D2R;V d={cosf(a),sinf(a),0};aimArm(B,j.Sn,j.C-j.U.y*1.4f+d*(15.2f-p["kick"]*3)+V{0,.5f,1.6f},j.En,j.Hn,j.FAn);W=mm(rotZ(p["aim"]+p["kick"]*24),M{});}else W=mm(along(norm(j.Hn-j.En)),rotZ(60));
  G=j.Hn;V waist=j.P+j.T.y*3.5f;M WT=mm(j.R,rotZ(-p["lean"]*.6f));Ring r;r.n=7;r.a0=50;r.a1=310;r.pts=6;r.seg=3.6f;r.rx=3.6f;r.rz=4.8f;r.w0=2.6f;r.w1=3.6f;r.th=.62f;r.mat=FUR;r.k=1.2f;ring(m,s,0,r,waist,WT,vel,dt,legCol(j,3.6f,2.8f),false);
  M h=j.HM;V H=j.Hd;V H0=H;H=H+h.y*.7f;V e1=H+h.y*3.4f-h.x*1.6f+h.z*1.2f,e2=H+h.y*3.5f+h.x*1.2f-h.z*1.0f;(void)H0;auto&E1=strand(s,20,e1,5,2.7f,h.y-h.x*.8f,vel*.35f,dt,-.03f,.12f,1);auto&E2=strand(s,21,e2,5,2.6f,h.y*.6f+h.x*.9f,vel*.35f,dt,.02f,.10f,1);
  if(!draw)return;{V lag=E1[4]-e1;float bk=clampf(lag.x*-.10f,-.6f,1.2f);for(int i=0;i<5;i++){float t=i/4.f;E1[i]=e1+h.y*(11*t-2.2f*t*t)-h.x*(bk*5*t*t+1.6f*t)+h.z*t;E2[i]=e2+h.y*(8.2f*t-6.5f*t*t*t)+h.x*((5.2f-bk*2.5f)*t)-h.z*t;}}
  m.bias=-.12f;leg(m,1,j.P-j.R.z*B.hipw,j.Kf,j.Af,j.Ff,2.5f,1.9f,1.6f,PANT,PANT,BOOT,3.4f);{arm(m,2,j.Sf,j.Ef,j.Hf,3.0f,2.9f,2.6f,2.5f,FUR,FUR,SKIN,1.4f);}m.bias=0;
  m.grp=3;m.ell(j.P+j.T.y,{3.3f,3.0f,3.7f},j.T,PANT,.8f);m.cone(j.P+j.T.y*2.5f,j.C-j.U.y*2.5f,3.4f,4.6f,FUR,1,1.2f).disp=.5f;auto&ch=m.ell(j.C-j.U.y*2.2f,{4.4f,3.7f,5.8f},j.U,FUR,1);ch.disp=.6f;ch.df=.9f;
  m.ell(j.C-j.U.y*5+j.U.x*2.4f+j.U.z*.5f,{2.4f,5.4f,1.9f},j.U,SHIRT);m.ell(j.C-j.U.y*3.2f+j.U.x*4.2f+j.U.z*.7f,{.6f,.8f,.6f},j.U,GOLD);m.box(j.P+j.T.y*3+j.T.x*3.6f+j.T.z*.8f,{.5f,.8f,1.f},j.T,GOLD,.15f);
  m.grp=4;ring(m,s,0,r,waist,WT,V{},0,nullptr,true);
  m.grp=5;for(int i=0;i<9;i++){float a=(i*40+20)*D2R;auto&q=m.ell(j.N-j.U.y*.4f+j.U.x*(cosf(a)*2.9f)+j.U.z*(sinf(a)*3.7f),{2.0f,2.0f,2.0f},j.U,FUR,1);q.disp=.6f;q.df=.8f;}
  m.grp=8;m.ell(H+h.y*.4f,{3.9f,4.1f,3.7f},h,MASK,.4f);m.ell(H+h.x*2.6f-h.y*1.3f,{2.3f,2.0f,2.5f},h,MASK,.8f);m.ell(H+h.x*4.9f-h.y*.6f,{.75f,.6f,.8f},h,INEAR);m.box(H+h.x*4.4f-h.y*3.0f,{.45f,1.1f,.85f},h,MASK,.1f);m.box(H+h.x*3.0f-h.y*2.9f+h.z*.9f,{1.4f,.4f,1.5f},h,HOLE,.1f);
  m.ell(H+h.x*2.7f+h.y*1.5f+h.z*1.9f,{1.4f,1.6f,1.3f},h,HOLE);m.ell(H+h.x*3.0f+h.y*1.5f-h.z*1.7f,{1.2f,1.5f,1.2f},h,HOLE);if(p["dead"]<.5f)m.ell(H+h.x*3.7f+h.y*1.3f+h.z*2.3f,{.85f,.7f,.8f},h,EYE);
  m.grp=9;for(int q=0;q<2;q++){auto&E=q?E2:E1;m.grp=9+q;for(size_t i=0;i+1<E.size();i++){float t=i/4.f;float w=1.1f+1.0f*sinf((t*.8f+.2f)*3.1f);m.sheet(E[i],E[i+1],w,i==3?.7f:1.0f+1.0f*sinf(((i+1)/4.f*.8f+.2f)*3.1f),.45f,h.z*(q?-.5f:.6f)+h.x*.6f,MASK,.4f);}}
  leg(m,12,j.P+j.R.z*B.hipw,j.Kn,j.An,j.Fn,2.5f,1.9f,1.6f,PANT,PANT,BOOT,3.4f);
  arm(m,13,j.Sn,j.En,j.Hn,3.1f,2.9f,2.6f,2.6f,FUR,FUR,SKIN,1.4f);
  m.grp=40;if(p["dead"]>.4f){G={10,1.4f,5};W=rotX(70);}V d=W.x,u=W.y;m.box(G+d*4.6f+u*1.9f,{4.6f,.85f,.65f},W,GUN,.2f);m.box(G+d*4.6f+u*2.7f,{4.4f,.3f,.45f},W,BOOT,.1f);m.box(G+d*.2f-u*.1f,{.9f,1.7f,.6f},W,BOOT,.2f);m.box(G+d*2.4f+u*.4f,{.9f,.25f,.3f},W,GUN,.1f);};
 float s=.98f;
 c.an("idle",8,8,true,{{0,{{"lean",-3},{"head",-2},{"na",18},{"ne",40},{"fa",-20},{"fe",70},{"nfx",-4},{"ffx",5},{"py",-.4f}}},{.5f,{{"lean",-4.5f},{"py",-1.2f},{"na",21}}}});
 c.an("walk",10,10,true,walkK(s,2,.66f,.45f,36),{.7f,0,0});
 Pose A={{"ik",1},{"twist",-18},{"lean",2},{"nfx",-7},{"ffx",7},{"py",-2},{"fa",-16},{"fe",70},{"head",0}};
 {auto a0=A;a0["aim"]=62;a0["lean"]=-4;auto a1=A;a1["aim"]=-4;c.an("aim",6,14,false,{{0,a0},{.45f,a1},{.7f,A},{1,A}},{},{{"ik",1}});}
 {auto a=A;a["kick"]=0;auto k=A;k["kick"]=1;k["px"]=-1.6f;k["lean"]=-6;auto q=A;q["kick"]=.3f;c.an("shoot",5,18,false,{{0,k},{.45f,q},{1,a}},{},{{"ik",1}});}
 hurtA(c,s);dieBack(c,24.5f,4.2f);return c;}
// ============================================================ BUTCHER
static void cleaver(Model&m,V G,M W,int st,int wd,int bl){m.cone(G-W.x*2.4f,G+W.x*2.2f,.85f,.8f,wd);m.box(G+W.x*7-W.y*1.0f,{4.6f,2.5f,.28f},W,st,.15f);m.box(G+W.x*7-W.y*3.2f,{4.4f,.5f,.2f},W,bl,.1f);m.ell(G+W.x*10-W.y*.2f,{.7f,.7f,.8f},W,wd).sub=true;}
static Char butcher(){Char c;c.id="butcher";c.b.w=132;c.b.h=100;c.b.ox=60;c.b.oy=10;c.b.yaw=32;c.b.outline=2.6f;
 enum{SKIN,APRON,BLOOD,SHIRT,PANT,BOOT,GLOVE,STEEL,LENS,LEATH,WOOD,MOUTH,WET,HAIR};c.mats.resize(14);auto&m=c.mats;
 m[SKIN]=ramp({0x3c1a1f,0x743c3c,0xae6c5c,0xd99c80,0xf6caa4,0xffe6c8},.25f,0,grime(.45f,.14f));
 m[APRON]=ramp({0x2b2622,0x5a5046,0x8f8471,0xc3b799,0xebe2c2},0,0,streak(.6f,.2f,.22f));m[BLOOD]=BLOODm();m[APRON].alt=BLOOD;m[APRON].altf=[](V p){return fbm(V{p.x*.34f+3,p.y*.2f,p.z*.34f})>.50f;};
 m[SHIRT]=ramp({0x14161d,0x272c38,0x434c5c,0x6b7687,0x98a4b0},0,0,streak(.7f,.3f,.2f));m[PANT]=ramp({0x101118,0x1e202c,0x343746,0x525768});m[BOOT]=ramp({0x14100a,0x33290f,0x66521a,0xa08428,0xd9bd4c},.5f);m[GLOVE]=ramp({0x1a0507,0x4a0d10,0x8c1c1a,0xcf3c2c,0xff7a58},.6f);m[STEEL]=STEELm();m[LENS]=ramp({0xff9a2e},0,1);m[LEATH]=LEATHm();m[WOOD]=ramp({0x2a1410,0x4e281a,0x7a4528,0xa8693c});m[MOUTH]=ramp({0x1a0508,0x3c0c10});m[WET]=m[BLOOD];m[HAIR]=ramp({0x1c1210,0x3a2620,0x5c4030});
 Body B;B.hip=21;B.thigh=10.6f;B.shin=10.6f;B.torso=18;B.shw=8.2f;B.hipw=4.2f;B.uarm=9.5f;B.farm=9;B.neck=2.2f;
 c.base=stand();for(auto q:{"g","gx","gy","gz","ga","gw","wp"})c.base[q]=0;c.base["wp"]=1;c.base["ne"]=34;c.base["nz"]=22;c.base["fz"]=22;
 c.build=[B](Model&m,Pose&p,Sim&s,float dt,V vel,bool draw){Joints j=solve(B,p);V G;M W;if(p["g"]>.5f)W=grip(B,j,p,G,0,false);else{W=mm(along(norm(j.Hn-j.En)),rotZ(78));G=j.Hn;}
  Ring r;r.n=4;r.a0=-52;r.a1=52;r.rx=8.6f;r.rz=8.4f;r.pts=4;r.seg=4.2f;r.w0=3.4f;r.w1=3.8f;r.th=.4f;r.mat=APRON;r.k=1.2f;V waist=j.P+j.T.y*3.6f;ring(m,s,0,r,waist,j.T,vel,dt,legCol(j,4.6f,3.4f),false);
  if(!draw)return;
  m.bias=-.12f;leg(m,1,j.P-j.R.z*B.hipw,j.Kf,j.Af,j.Ff,4.4f,3.3f,2.9f,PANT,BOOT,BOOT,3.6f);arm(m,2,j.Sf,j.Ef,j.Hf,4.2f,3.9f,3.3f,2.4f,SHIRT,SKIN,GLOVE,2.2f);m.bias=0;
  m.grp=3;m.ell(j.P+j.T.y*1.5f,{6.6f,4.8f,7.0f},j.T,PANT,1.5f);m.ell(j.P+j.T.y*7.0f+j.T.x*2.8f,{9.4f,8.4f,9.2f},j.T,SHIRT,2);m.ell(j.C-j.U.y*3,{6.6f,5.4f,8.6f},j.U,SHIRT,2.4f);
  m.grp=4;m.ell(j.P+j.T.y*6.8f+j.T.x*3.9f,{9.0f,8.2f,8.6f},j.T,APRON,0);m.cone(j.C-j.U.y*5+j.U.x*4.2f,j.C-j.U.y*2+j.U.x*4.0f,4.2f,3.0f,APRON,1.6f,1.3f);ring(m,s,0,r,waist,j.T,V{},0,nullptr,true);
  m.grp=5;m.cone(j.C-j.U.y*1.8f+j.U.x*5+j.U.z*3.2f,j.C+j.U.y*1.6f+j.U.z*4.6f,.7f,.7f,LEATH);m.torus(j.P+j.T.y*4.6f+j.T.x*1.6f,8.1f,.8f,mm(j.T,rotZ(6)),LEATH);for(int i=0;i<3;i++){V q=j.P+j.T.y*2.5f+j.T.x*(4.0f-i*3.4f)+j.T.z*(8.2f);m.cone(q+V{0,1.5f,0},q-V{0,4.5f,0},.35f,.55f,STEEL);}
  M h=j.HM;V H=j.Hd-h.y*.4f;m.grp=8;m.ell(H+h.y*.3f,{4.1f,4.3f,3.9f},h,SKIN,.5f);m.ell(H+h.x*1.0f-h.y*2.6f,{3.9f,2.6f,4.3f},h,SKIN,1.2f);m.ell(H-h.y*4.4f-h.x*.4f,{4.4f,2.6f,5.0f},j.U,SKIN,1.4f);m.ell(H+h.x*4.1f-h.y*.7f,{1.1f,1.0f,1.0f},h,SKIN,.5f);m.ell(H-h.x*.4f-h.y*.2f+h.z*3.9f,{.9f,1.2f,.6f},h,SKIN,.4f);
  m.box(H+h.x*3.9f-h.y*2.5f+h.z*.2f,{.7f,.35f+p["jaw"],1.7f},h,MOUTH,.2f);
  m.grp=9;m.torus(H+h.y*1.1f,4.0f,.75f,mm(h,rotZ(4)),LEATH);for(int q=-1;q<=1;q+=2){V o=norm(h.x*1.0f+h.z*(.75f*q));V L=H+h.y*1.0f+o*3.7f;m.torus(L,1.75f,.6f,along(o),STEEL);m.ell(L+o*.35f,{1.45f,.7f,1.45f},along(o),p["dead"]<.5f?LENS:MOUTH);}
  leg(m,12,j.P+j.R.z*B.hipw,j.Kn,j.An,j.Fn,4.6f,3.4f,3.0f,PANT,BOOT,BOOT,3.6f);
  arm(m,13,j.Sn,j.En,j.Hn,4.4f,4.0f,3.4f,2.5f,SHIRT,SKIN,GLOVE,2.3f);m.grp=13;m.torus(mixv(j.En,j.Hn,.55f),2.6f,.8f,along(j.Hn-j.En),GLOVE);
  if(p["wp"]>.5f){m.grp=40;if(p["dead"]>.4f){G={14,1,8};W=rotX(80);}cleaver(m,G+W.x*.5f,W,STEEL,WOOD,WET);}};
 float s=.84f;c.base["nfx"]=-5;c.base["ffx"]=5;c.base["jaw"]=0;
 c.an("idle",8,7,true,{{0,{{"py",0},{"lean",2},{"na",14},{"fa",4}}},{.5f,{{"py",-1},{"lean",4},{"na",18},{"fa",8},{"head",3}}}});
 {auto k=walkK(s,6,.62f,.4f,36,.7f);int i=0;for(auto&q:k){q.p["nz"]=20;q.p["fz"]=20;q.p["roll"]=0;q.p["pz"]=sinf(i++*2*M_PI/8)*1.2f;}c.an("walk",10,9,true,k,{.9f,0,0});}
 Pose Z={{"g",1}};
 c.an("chop",9,14,false,{{0,{{"gx",4},{"gy",4},{"ga",70},{"lean",2},{"jaw",0}}},{.44f,{{"gx",-5},{"gy",14},{"ga",150},{"lean",-14},{"twist",-22},{"py",1},{"nfx",-6},{"ffx",7},{"ffy",7},{"jaw",1}}},{.58f,{{"gx",15},{"gy",-1},{"ga",-8},{"lean",28},{"twist",14},{"px",8},{"py",-5},{"nfx",-7},{"nfr",36},{"ffx",15},{"ffy",2},{"jaw",1}}},{.8f,{{"gx",13},{"gy",-10},{"ga",-40},{"lean",34},{"px",8},{"py",-6},{"twist",18},{"nfx",-7},{"nfr",36},{"ffx",15}}},{1,{{"gx",8},{"gy",-6},{"ga",10},{"lean",14},{"px",4},{"py",-2},{"nfx",-6},{"nfr",8},{"ffx",9},{"twist",4},{"jaw",0}}}},{},Z);
 c.an("throw",9,14,false,{{0,{{"gx",2},{"gy",2},{"ga",90},{"lean",2},{"wp",1}}},{.42f,{{"gx",-9},{"gy",8},{"ga",176},{"lean",-14},{"twist",-40},{"py",-1},{"nfx",-7},{"ffx",7},{"ffy",6},{"wp",1},{"fa",70},{"fe",10}}},{.54f,{{"gx",10},{"gy",8},{"ga",40},{"lean",14},{"twist",10},{"px",5},{"wp",.4f},{"ffx",13},{"ffy",2}}},{.7f,{{"gx",15},{"gy",-2},{"ga",-10},{"lean",26},{"twist",30},{"px",7},{"py",-3},{"nfx",-7},{"nfr",40},{"ffx",13},{"wp",0},{"fa",-30}}},{1,{{"gx",5},{"gy",-10},{"ga",-20},{"lean",10},{"px",4},{"nfx",-6},{"ffx",9},{"wp",0},{"twist",8}}}},{},Z);
 hurtA(c,s);dieBack(c,21,8.5f,11,13);return c;}
// ============================================================ SCARECROW
static Char scarecrow(){Char c;c.id="scarecrow";c.b.w=150;c.b.h=112;c.b.ox=68;c.b.oy=10;c.b.yaw=30;
 enum{SACK,HOLE,CLOTH,CLOTH2,STRAW,HAT,WOOD,STEEL,EYE,ROPE,THREAD,PATCH};c.mats.resize(12);auto&m=c.mats;
 m[SACK]=ramp({0x2c211b,0x574534,0x8b7352,0xbca073,0xe6cd9a},0,0,[](V p){return sinf(p.x*5)*sinf(p.y*5+p.z*3)*.06f+(noise(p*.8f)-.5f)*.25f;});m[HOLE]=ramp({0x080507});
 m[CLOTH]=ramp({0x1a1b1c,0x34393a,0x5b6458,0x8b9276,0xbfc09a,0xe4dfba},0,0,[](V p){float a=sinf(p.x*2.6f)>.55f,b=sinf(p.y*2.2f)>.55f;return -.10f*(a+b)+(noise(p*.7f)-.5f)*.25f;});m[PATCH]=ramp({0x2a1012,0x5c1f1c,0x923829,0xc05c3c});m[CLOTH].alt=PATCH;m[CLOTH].altf=[](V p){return noise(p*.33f+V{4,1,7})>.74f;};
 m[CLOTH2]=ramp({0x1b1410,0x3a2c20,0x624c32,0x92754d,0xc09f6c},0,0,streak(.9f,.3f,.3f));m[STRAW]=ramp({0x3a2a12,0x7a5c22,0xbf963a,0xf0cf6a,0xfff0b0});m[HAT]=ramp({0x1a130d,0x3a2b1a,0x65502c,0x957a45,0xc4a866},0,0,streak(1.2f,1.2f,.2f));
 m[WOOD]=ramp({0x1e1612,0x3c2d22,0x625040,0x8b7762});m[STEEL]=STEELm();m[EYE]=ramp({0xff7a1e},0,1);m[ROPE]=ramp({0x3a2a1c,0x6e5436,0xa88858});m[THREAD]=ramp({0x120808});
 Body B;B.hip=28;B.thigh=14;B.shin=14;B.torso=16;B.shw=5.2f;B.hipw=2;B.uarm=10;B.farm=10.5f;B.neck=3;
 c.base=stand();for(auto q:{"g","gx","gy","gz","ga","gw","sink"})c.base[q]=0;c.base["g"]=1;c.base["gx"]=4;c.base["gy"]=-8;c.base["ga"]=62;
 c.build=[B](Model&m,Pose&p,Sim&s,float dt,V vel,bool draw){Pose q=p;if(q["sink"]>0){q["py"]-=q["sink"];q["nfy"]-=q["sink"];q["ffy"]-=q["sink"];}Joints j=solve(B,q);V G=j.Hn;M W=M{};bool gr=p["g"]>.5f;if(gr)W=grip(B,j,q,G,9,true);
  Ring r;r.n=8;r.a0=0;r.a1=315;r.rx=2.8f;r.rz=3.8f;r.pts=5;r.seg=3.6f;r.w0=1.9f;r.w1=2.4f;r.th=.3f;r.mat=CLOTH;r.k=.7f;r.jag=.5f;r.floor=p["sink"]>0?-60:1;ring(m,s,0,r,j.P+j.T.y*2.4f,j.T,vel,dt,legCol(j,1.8f,1.4f),false);
  vector<vector<V>*> sl;for(int i=0;i<4;i++){V S=i<2?j.En:j.Ef,E=i<2?j.Hn:j.Hf;sl.push_back(&strand(s,20+i,mixv(S,E,.25f+.45f*(i&1)),3,2.3f,V{0,-1,0},vel,dt,.15f,.15f,-60));}
  if(!draw)return;
  auto straw=[&](V a,V dir,int n,float l,int sd){for(int i=0;i<n;i++){V d=norm(dir)+V{h3(i,sd,1)-.5f,h3(i,sd,2)-.5f,h3(i,sd,3)-.5f}*1.3f;m.cone(a,a+norm(d)*(l*(.6f+.6f*h3(i,sd,4))),.42f,.22f,STRAW);}};
  auto lim=[&](V a,V k,V e,int g,int mt,bool lg){m.grp=g;m.cone(a,k,1.9f,1.6f,mt,.5f);m.cone(k,mixv(k,e,.72f),1.65f,1.9f,mt,.5f);m.cone(mixv(k,e,.6f),e,.8f,.6f,WOOD);straw(mixv(k,e,.72f),e-k,7,3.6f,g*7);m.torus(mixv(k,e,.70f),1.45f,.45f,along(e-k),ROPE);if(lg){m.cone(e,e+V{2.6f,-1.0f,.4f},.6f,.35f,WOOD);m.cone(e,e+V{-1.8f,-1.2f,0},.5f,.35f,WOOD);}};
  m.bias=-.12f;lim(j.P-j.R.z*2,j.Kf,j.Af,1,CLOTH2,true);lim(j.Sf,j.Ef,j.Hf,2,CLOTH,false);m.bias=0;
  m.grp=3;m.ell(j.P+j.T.y,{2.8f,2.6f,3.4f},j.T,CLOTH2,.8f);m.cone(j.P+j.T.y*2.5f,j.C-j.U.y*3,2.6f,3.4f,CLOTH,1,1.3f);m.ell(j.C-j.U.y*2.2f,{3.3f,2.6f,5.6f},j.U,CLOTH,1.2f);
  {auto&u=m.ell(j.C-j.U.y*6.4f+j.U.x*3.4f+j.U.z*.8f,{1.3f,3.3f,1.5f},j.U,HOLE);(void)u;}straw(j.C-j.U.y*8+j.U.x*2.6f+j.U.z*1.2f,j.U.x-j.U.y*.6f,8,3.6f,91);for(int i=0;i<3;i++)m.box(j.C-j.U.y*(4.6f+i*1.9f)+j.U.x*4.3f+j.U.z*1.0f,{.3f,.25f,1.4f},j.U,THREAD,.1f);
  m.torus(j.P+j.T.y*2.8f,3.1f,.6f,j.T,ROPE);ring(m,s,0,r,j.P+j.T.y*2.4f,j.T,V{},0,nullptr,true);straw(j.N-j.U.y*.6f,j.U.y*-.3f+j.U.x,12,3.4f,33);
  M h=j.HM;V H=j.Hd+h.y*.4f;m.grp=8;{auto&q=m.ell(H,{4.1f,4.4f,3.9f},h,SACK,.5f);q.disp=.4f;q.df=.6f;}m.ell(H+h.x*1.0f-h.y*2.6f,{3.0f,2.2f,2.9f},h,SACK,1);m.torus(H-h.y*3.8f,1.9f,.5f,h,ROPE);
  m.ell(H+h.x*3.3f+h.y*.8f+h.z*1.9f,{1.3f,1.5f,1.3f},h,HOLE);m.ell(H+h.x*3.4f+h.y*.8f-h.z*1.5f,{1.2f,1.4f,1.2f},h,HOLE);if(p["dead"]<.5f){m.ell(H+h.x*4.1f+h.y*.6f+h.z*2.1f,{.85f,.7f,.8f},h,EYE);m.ell(H+h.x*4.2f+h.y*.6f-h.z*1.4f,{.6f,.6f,.6f},h,EYE);}
  for(int i=0;i<7;i++){float a=(-60+i*20)*D2R;V q=H+h.x*(1.0f+3.0f*cosf(a))+h.z*(3.4f*sinf(a))-h.y*(2.3f-fabsf(a)*fabsf(a)*1.5f);m.box(q,{.45f,.62f,.16f},h,THREAD,.1f);m.box(q,{.4f,.18f,.55f},h,THREAD,.1f);}
  m.grp=9;V t=H+h.y*3.3f-h.x*.3f;M hm=mm(h,mm(rotZ(8),rotX(10)));{auto&q=m.ell(t,{8.6f,.7f,7.6f},hm,HAT);q.disp=.5f;q.df=.35f;}m.cone(t+hm.y*.2f,t+hm.y*3.2f-hm.x*.4f,2.9f,2.0f,HAT,.5f);m.cone(t+hm.y*3.2f-hm.x*.4f,t+hm.y*5.6f-hm.x*2.0f,1.9f,.8f,HAT,.6f);m.torus(t+hm.y*.9f,2.7f,.5f,hm,PATCH);straw(t-h.y*.8f-h.x*2.6f,h.x*-1-h.y,7,3.2f,12);straw(t-h.y*.8f+h.z*2.8f,h.z*.8f-h.y,5,3,14);
  lim(j.P+j.R.z*2,j.Kn,j.An,12,CLOTH2,true);lim(j.Sn,j.En,j.Hn,13,CLOTH,false);for(int i=0;i<4;i++){m.grp=i<2?13:2;auto&v=*sl[i];for(size_t k=0;k+1<v.size();k++)m.sheet(v[k],v[k+1],1.6f,k?.5f:1.4f,.35f,V{1,0,.2f},CLOTH,.5f);}
  if(gr||p["dead"]>.4f){m.grp=40;if(!gr||p["dead"]>.4f){G={6,1.2f,6};W=rotY(10);}V a=G-W.x*12,b=G+W.x*17;m.cone(a,b,.75f,.65f,WOOD);m.torus(b-W.x*.8f,.9f,.4f,along(W.x),STEEL);vector<V> bl;for(int i=0;i<=7;i++){float t=i/7.f;bl.push_back(b+W.y*(-t*13.5f)+W.x*(sinf(t*2.3f)*4.2f-t*1.5f));}for(int i=0;i<7;i++){float w=1.5f*(1-i/7.6f)+.2f,w1=1.5f*(1-(i+1)/7.6f)+.2f;m.sheet(bl[i],bl[i+1],w,w1,.28f,W.x,STEEL,.2f);}}};
 float s=1.1f;Pose Z={{"g",1}};
 c.an("hidden",4,4,true,{{0,{{"sink",53},{"lean",6},{"head",6}}},{.5f,{{"sink",52},{"head",2}}}},{.3f,0,0},{{"ga",-60}});
 c.an("rise",9,15,false,{{0,{{"sink",53},{"lean",10},{"ga",-60},{"gx",4},{"gy",-12}}},{.55f,{{"sink",-7},{"lean",-14},{"ga",110},{"gx",2},{"gy",8},{"nfy",2},{"ffy",9},{"ffx",7},{"head",-20}}},{.8f,{{"sink",0},{"py",-7},{"lean",18},{"ga",80},{"gx",5},{"gy",-4},{"ffy",2},{"nfx",-7},{"ffx",7},{"head",0}}},{1,{{"sink",0},{"py",-2},{"lean",10},{"ga",62},{"gx",4},{"gy",-8},{"nfx",-5},{"ffx",5}}}},{},Z);
 c.an("idle",8,8,true,{{0,{{"py",-2},{"lean",10},{"head",-4},{"nfx",-5},{"ffx",5}}},{.25f,{{"twist",5}}},{.5f,{{"py",-3},{"lean",13},{"head",8}}},{.75f,{{"twist",-5}}}},{.2f,0,0});
 c.an("walk",10,10,true,strip(walkK(s,14,.7f,.5f,30,1.0f),{"na","ne","fa","fe"}),{1.2f,0,0});
 c.an("slash",9,15,false,{{0,{{"gx",2},{"gy",-2},{"ga",90},{"gw",0},{"lean",6}}},{.44f,{{"gx",-6},{"gy",6},{"ga",150},{"lean",-14},{"twist",-34},{"py",-2},{"nfx",-8},{"ffx",8},{"ffy",7},{"head",-14}}},{.57f,{{"gx",10},{"gy",0},{"ga",8},{"lean",28},{"twist",16},{"px",8},{"py",-7},{"nfx",-9},{"nfr",42},{"ffx",18},{"ffy",2},{"head",0}}},{.75f,{{"gx",6},{"gy",-10},{"ga",-40},{"lean",34},{"twist",36},{"px",9},{"py",-8},{"nfx",-9},{"nfr",42},{"ffx",18}}},{1,{{"gx",4},{"gy",-8},{"ga",30},{"lean",18},{"px",5},{"py",-3},{"twist",10},{"nfx",-6},{"nfr",10},{"ffx",11}}}},{},Z);
 hurtA(c,s,{{"g",1},{"ga",80},{"gx",2},{"gy",-4}});dieBack(c,28,3,11,14,{{"g",0}});c.clip={"hidden","rise"};return c;}
// ============================================================ ROTTER
static Char rotter(){Char c;c.id="rotter";c.b.w=130;c.b.h=96;c.b.ox=60;c.b.oy=10;c.b.yaw=32;c.b.outline=2.4f;
 enum{FLESH,WOUND,BOIL,GLOW,RAG,PANT,BONE,HOLE,HAIR,VEIN};c.mats.resize(10);auto&m=c.mats;
 m[FLESH]=ramp({0x1b1a1e,0x3a3a35,0x646650,0x92946c,0xbfc090,0xe6e6b8},.3f,0,grime(.5f,.3f));m[WOUND]=ramp({0x2a0a10,0x5c1420,0x942430,0xcc4a48},.5f);m[FLESH].alt=WOUND;m[FLESH].altf=[](V p){return fbm(p*.42f+V{3,3,8})>.60f;};
 m[BOIL]=ramp({0x1c3a12,0x3a7a1c,0x6cc22c,0xb4f552,0xf0ffb0},.7f,.35f);m[GLOW]=ramp({0x8dff3c},0,1);m[RAG]=ramp({0x14131a,0x282632,0x433f50,0x686278},0,0,streak(.9f,.3f,.35f));m[PANT]=ramp({0x141210,0x2a2620,0x463f34,0x6b614e},0,0,grime(.6f,.3f));m[BONE]=BONEm();m[HOLE]=ramp({0x0a0608});m[HAIR]=ramp({0x101010,0x25231f,0x46423a});
 Body B;B.hip=20;B.thigh=10;B.shin=10.2f;B.torso=17;B.shw=6.6f;B.hipw=3.6f;B.uarm=10;B.farm=11;B.neck=3;
 c.base=stand();c.base["lean"]=22;c.base["bend"]=20;c.base["head"]=-30;c.base["na"]=34;c.base["fa"]=30;c.base["ne"]=20;c.base["fe"]=16;c.base["swell"]=0;c.base["py"]=-1.5f;c.base["nfx"]=-5;c.base["ffx"]=5;
 c.build=[B](Model&m,Pose&p,Sim&s,float dt,V vel,bool draw){Joints j=solve(B,p);float w=p["swell"];auto&g1=strand(s,0,j.C-j.U.y*8+j.U.x*5,5,1.9f,V{0,-1,0},vel,dt);auto&h1=strand(s,1,j.Hd-j.HM.x*2+j.HM.y*1.5f,4,2,V{0,-1,0},vel,dt);
  if(!draw)return;m.bias=-.12f;leg(m,1,j.P-j.R.z*B.hipw,j.Kf,j.Af,j.Ff,3.4f,2.2f,1.7f,PANT,FLESH,FLESH,3.2f);arm(m,2,j.Sf,j.Ef,j.Hf,3.2f,2.7f,2.2f,1.5f,FLESH,FLESH,FLESH,1.7f);m.bias=0;
  m.grp=3;m.ell(j.P+j.T.y,{4.8f,4.0f,5.2f},j.T,PANT,1.2f);{auto&q=m.ell(j.P+j.T.y*7+j.T.x*(2+w*2),{6.6f+w*4,7.0f+w*3.4f,6.6f+w*3.6f},j.T,FLESH,2);q.disp=.9f;q.df=.35f;}{auto&q=m.ell(j.C-j.U.y*2.6f-j.U.x*1.0f,{6.0f+w*1.6f,5.4f+w,7.6f+w},j.U,FLESH,2);q.disp=.8f;q.df=.35f;}
  m.ell(j.C-j.U.y*2.0f-j.U.x*2.4f,{5.4f,4.6f,7.4f},j.U,RAG,.6f);m.cone(j.C-j.U.y*4-j.U.x*3,j.P+j.T.y*3-j.T.x*3,4.6f,3.6f,RAG,1,1.3f);
  V bo[9]={{5.6f,-6,3},{3.4f,-1.6f,5.6f},{6.8f,-9.5f,1},{-2.6f,2.6f,3.6f},{-4.8f,.6f,.6f},{4.6f,-12,4.6f},{-1,3.4f,-2.6f},{.6f,.8f,6.2f},{7.4f,-6.6f,-2}};
  m.grp=5;for(int i=0;i<9;i++){V l=bo[i];V q=j.C+j.U.x*(l.x*(1+w*.38f)+w*1.0f)+j.U.y*(l.y*(1+w*.1f))+j.U.z*(l.z*(1+w*.3f));float r=(1.25f+h3(i,2,2)*1.1f)*(1+w*.55f);m.ell(q,{r,r,r},M{},BOIL,.4f);if(i%2==0||w>.4f)m.ell(q+norm(q-(j.C-j.U.y*5))*(r*.55f)+V{0,0,.3f},{r*.55f,r*.55f,r*.55f},M{},GLOW);}
  if(w>.25f)for(int i=0;i<11;i++){float u=h3(i,5,1)*2-1,a=h3(i,6,2)*200*D2R-.35f;V d=norm(V{cosf(a)*sqrtf(1-u*u),u,sinf(a)*sqrtf(1-u*u)});V c=j.P+j.T.y*7+j.T.x*(2+w*2);V q=c+j.T.x*(d.x*(6.2f+w*4))+j.T.y*(d.y*(6.6f+w*3.4f))+j.T.z*(d.z*(6.2f+w*3.6f));float rr=(.8f+h3(i,7,7)*1.5f)*w;m.ell(q,{rr,rr,rr},M{},BOIL,.4f);m.ell(q+d*(rr*.5f),{rr*.62f,rr*.62f,rr*.62f},M{},GLOW);}
  m.grp=6;for(int i=0;i<3;i++){float a=(-8+i*3.0f);vector<V> rb;for(int k=0;k<4;k++){float t=(-10+k*26)*D2R;rb.push_back(j.C+j.U.y*(a-.5f*k)+j.U.x*(cosf(t)*(6.2f+w*3)+.6f)+j.U.z*(sinf(t)*(6.2f+w*2.4f)));}if(w<.6f&&i<2)tube(m,rb,.55f,.35f,BONE,.2f);}
  tube(m,g1,.9f,.6f,WOUND,.3f);
  M h=j.HM;V H=j.Hd;m.grp=8;m.cone(j.C-j.U.y*.6f,H-h.y*1.5f,2.6f,2.0f,FLESH,.8f);m.ell(H+h.y*.6f,{3.3f,3.5f,3.0f},h,FLESH,.5f);m.ell(H+h.x*2.0f-h.y*(2.6f+w*1.2f),{2.3f,1.3f,2.0f},mm(h,rotZ(-18-w*16)),FLESH,.5f);m.ell(H+h.x*2.6f-h.y*1.3f,{1.5f,.9f+w*.8f,1.6f},h,HOLE);if(w>.3f)m.ell(H+h.x*2.4f-h.y*1.4f,{1.2f,.9f,1.2f},h,GLOW);
  for(int i=0;i<4;i++)m.cone(H+h.x*3.5f-h.y*.7f+h.z*(-1+i*.7f),H+h.x*3.5f-h.y*1.4f+h.z*(-1+i*.7f),.28f,.2f,BONE);m.ell(H+h.x*2.7f+h.y*1.0f+h.z*1.4f,{.9f,.9f,.9f},h,HOLE);if(p["dead"]<.5f)m.ell(H+h.x*3.1f+h.y*1.0f+h.z*1.5f,{.6f,.55f,.6f},h,GLOW);m.ell(H+h.y*3-h.x*1.2f+h.z*1.6f,{1.6f,1.5f,1.6f},M{},BOIL,.5f);
  m.grp=9;for(int i=0;i<3;i++){V o=h.z*(i*1.3f-1.3f);for(size_t k=0;k+1<h1.size();k++)m.cone(h1[k]+o,h1[k+1]+o*1.2f,.55f,.35f,HAIR);}
  leg(m,12,j.P+j.R.z*B.hipw,j.Kn,j.An,j.Fn,3.6f,2.3f,1.8f,PANT,FLESH,FLESH,3.2f);arm(m,13,j.Sn,j.En,j.Hn,3.4f+w*.8f,2.8f+w*.5f,2.3f,1.6f,FLESH,FLESH,FLESH,1.8f);m.grp=13;V fd=norm(j.Hn-j.En);for(int i=0;i<4;i++)m.cone(j.Hn+fd*.8f+j.U.z*(i*.8f-1.2f),j.Hn+fd*(4.2f-fabsf(i-1.5f)*.5f)+j.U.z*(i*1.0f-1.5f)+j.U.x*.6f,.5f,.25f,BONE);m.ell(mixv(j.Sn,j.En,.5f)+V{0,0,2.4f},{1.5f,1.5f,1.5f},M{},BOIL,.4f);m.ell(mixv(j.En,j.Hn,.45f)+V{-.6f,.6f,1.6f},{1.1f,1.1f,1.1f},M{},GLOW);};
 float s=.8f;
 c.an("idle",8,7,true,{{0,{{"swell",0},{"lean",22}}},{.5f,{{"swell",.16f},{"lean",25},{"head",-24},{"na",30},{"py",-2.3f}}}});
 {auto k=walkK(s,24,.62f,.3f,16,.8f);int i=0;for(auto&q:k){q.p["na"]+=30;q.p["fa"]+=26;q.p["head"]=-30+4*sinf(i++*M_PI/4);}c.an("walk",10,8,true,k,{.7f,0,0});}
 c.an("swell",8,12,false,{{0,{{"swell",.1f}}},{.3f,{{"swell",.65f},{"lean",10},{"bend",6},{"head",-10}}},{.5f,{{"swell",.45f}}},{1,{{"swell",1.25f},{"lean",-6},{"bend",-8},{"head",-20},{"na",60},{"fa",70},{"nz",50},{"fz",50},{"py",1}}}});
 hurtA(c,s,{{"head",0}});dieBack(c,20,7.5f,10,13,{{"bend",4}});return c;}
// ============================================================ PENNY
static Char penny(){Char c;c.id="penny";c.b.w=120;c.b.h=100;c.b.ox=58;c.b.oy=8;c.b.yaw=32;c.b.outline=2.4f;
 enum{ROBE,ROBE2,SKIN,HAT,BAND,BEARD,WOOD,BRASS,FIRE,LEATH,SACK,LENS,KEY,HOLE};c.mats.resize(14);auto&m=c.mats;
 m[ROBE]=ramp({0x14121c,0x272338,0x413a5c,0x635a84,0x9086ad},0,0,streak(.8f,.22f,.35f));m[ROBE2]=ramp({0x20100f,0x47201a,0x753826,0xa25a38,0xcf8a58},0,0,streak(.8f,.3f,.3f));m[SKIN]=ramp({0x34201e,0x66443a,0x9a6f58,0xca9c7a,0xeec8a0},.1f,0,grime(.8f,.2f));m[HAT]=ramp({0x0e0d12,0x1f1d28,0x363243,0x575168,0x857e98},.15f,0,grime(.6f,.2f));m[BAND]=ramp({0x3a0a10,0x7a1820,0xb8302a});m[BEARD]=ramp({0x3a3838,0x6e6a68,0xa8a49a,0xdcd8c8});m[WOOD]=ramp({0x20130e,0x452b1c,0x74502f,0xa67c4a});m[BRASS]=ramp({0x3a2410,0x7a5220,0xc08a34,0xf2c860,0xfff2b0},.5f);m[FIRE]=ramp({0xffb545},0,1);m[LEATH]=LEATHm();m[SACK]=ramp({0x231a16,0x463527,0x725a3e,0xa38557},0,0,grime(.6f,.3f));m[LENS]=ramp({0xd8f0ff},0,.8f);m[KEY]=STEELm();m[HOLE]=ramp({0x0a0808});
 Body B;B.hip=15;B.thigh=7.6f;B.shin=7.8f;B.torso=14;B.shw=4.6f;B.uarm=8;B.farm=8;
 c.base=stand();c.base["lean"]=34;c.base["bend"]=22;c.base["head"]=-34;for(auto q:{"jaw","gx","gy","gz"})c.base[q]=0;c.base["gx"]=13;c.base["gy"]=1;c.base["nfx"]=-3;c.base["ffx"]=4;
 c.build=[B](Model&m,Pose&p,Sim&s,float dt,V vel,bool draw){Joints j=solve(B,p);V st=j.C+V{p["gx"],p["gy"],2.5f};aimArm(B,j.Sf,st,j.Ef,j.Hf,j.FAf);V top={st.x+1.5f,st.y+15,st.z};V hk=top+V{5.0f,-.6f,.4f};auto&ln=strand(s,40,hk,3,1.8f,V{0,-1,0},V{sinf(s.t*6.28f)*.9f,0,0},dt,.12f,.12f);
  Ring r;r.n=9;r.a0=20;r.a1=340;r.rx=4.2f;r.rz=5.2f;r.pts=5;r.seg=3.2f;r.w0=2.4f;r.w1=3.2f;r.th=.45f;r.mat=ROBE;r.k=1;r.jag=.3f;ring(m,s,0,r,j.P+j.T.y*2.6f,rotZ(0),vel,dt,legCol(j,3.4f,3),false);
  vector<vector<V>*> ks;for(int i=0;i<5;i++)ks.push_back(&strand(s,20+i,j.P+V{1.0f+i*1.1f,3.2f,5.4f-i*.3f},3,1.2f+h3(i,1,1)*.8f,V{0,-1,0},vel,dt));
  if(!draw)return;m.bias=-.1f;leg(m,1,j.P-j.R.z*2.6f,j.Kf,j.Af,j.Ff,2.4f,2,1.7f,LEATH,LEATH,LEATH,3);m.bias=0;
  m.grp=20;V bk=j.C-j.U.x*5.5f-j.U.y*3;{auto&q=m.ell(bk,{6.4f,8.0f,7.0f},j.U,SACK,1);q.disp=.9f;q.df=.35f;}m.cone(bk+j.U.y*7+j.U.z*3-j.U.z*8,bk+j.U.y*7+j.U.z*7,1.7f,1.7f,ROBE2,.3f);m.box(bk-j.U.x*4.6f+j.U.y*2+j.U.z*3,{1.4f,3,2.6f},j.U,WOOD,.3f);m.cone(bk-j.U.x*1+j.U.y*4+j.U.z*6.5f,bk-j.U.x*3+j.U.y*13+j.U.z*6,.55f,.7f,WOOD);m.ell(bk-j.U.y*4+j.U.z*7,{2.2f,2.4f,1.0f},j.U,BRASS);m.torus(bk+j.U.z*.5f-j.U.y*1,6.7f,.6f,mm(j.U,rotX(90)),LEATH);
  m.grp=3;m.cone(j.P+j.T.y*1.5f,j.C-j.U.y*2,4.4f,4.8f,ROBE,1,1.15f);m.ell(j.C-j.U.y*1.6f,{4.8f,4.0f,6.0f},j.U,ROBE,1.2f);m.ell(j.C-j.U.y*5+j.U.x*3.0f,{2.4f,4.6f,2.6f},j.U,ROBE2);ring(m,s,0,r,j.P+j.T.y*2.6f,rotZ(0),V{},0,nullptr,true);m.torus(j.P+j.T.y*3,4.9f,.7f,j.T,LEATH);
  m.grp=5;m.torus(j.N-j.U.y*.6f,3.2f,1.5f,mm(j.U,rotZ(-10)),ROBE2,.6f);m.sheet(j.N+j.U.x*2+j.U.z*1.6f,j.N+j.U.x*3.4f-j.U.y*6+j.U.z*2.4f,1.5f,1.9f,.4f,V{0,0,1},ROBE2,.8f);
  M h=j.HM;V H=j.Hd+h.x*.8f;m.grp=8;m.ell(H+h.y*.2f,{2.9f,3.2f,2.7f},h,SKIN,.5f);m.cone(H+h.x*2.5f+h.y*.5f,H+h.x*5.6f-h.y*1.2f,.95f,.55f,SKIN,.5f);m.ell(H+h.x*5.7f-h.y*1.3f,{.75f,.7f,.75f},h,SKIN,.3f);m.ell(H-h.x*.2f+h.z*2.7f,{.8f,1.3f,.5f},h,SKIN,.3f);
  float jw=p["jaw"];m.ell(H+h.x*2.0f-h.y*(2.0f),{1.0f,.5f+jw*.8f,1.1f},h,HOLE);m.cone(H+h.x*1.5f-h.y*(2.8f+jw),H+h.x*3.4f-h.y*(8+jw*1.2f),1.8f,.4f,BEARD,.6f);m.cone(H+h.x*.6f-h.y*(2.4f)+h.z*1.4f,H+h.x*1.4f-h.y*(6.5f+jw)+h.z*1.2f,1.4f,.4f,BEARD,.6f);
  m.torus(H+h.x*2.7f+h.y*1.0f+h.z*1.2f,1.05f,.35f,mm(h,rotZ(90)),BRASS);m.ell(H+h.x*2.8f+h.y*1.0f+h.z*1.2f,{.4f,.85f,.85f},h,LENS);
  m.grp=9;V t=H+h.y*2.9f-h.x*.5f;M hm=mm(h,rotZ(10));m.ell(t,{5.0f,.55f,4.7f},hm,HAT);m.cone(t+hm.y*.4f,t+hm.y*4.6f-hm.x*.6f,2.7f,2.6f,HAT,.4f);m.cone(t+hm.y*4.8f-hm.x*.6f,t+hm.y*7.8f-hm.x*2.8f,2.5f,2.7f,HAT,.5f);m.torus(t+hm.y*1.1f,2.65f,.6f,hm,BAND);m.box(t+hm.y*3+hm.x*2+hm.z*1.8f,{.2f,1.8f,1.0f},mm(hm,rotX(12)),BEARD,.1f);
  m.grp=30;for(int i=0;i<5;i++){auto&k=*ks[i];m.cone(k[0],k[2],.3f,.3f,KEY);m.torus(k[0],.85f,.3f,rotX(90),i&1?BRASS:KEY);m.box(k[2]+V{.6f,.2f,0},{.6f,.5f,.2f},M{},i&1?BRASS:KEY,.1f);}
  leg(m,12,j.P+j.R.z*2.6f,j.Kn,j.An,j.Fn,2.4f,2,1.7f,LEATH,LEATH,LEATH,3);
  m.grp=40;m.cone({st.x-1.2f,1,st.z},top,.75f,.7f,WOOD);tube(m,{top,top+V{1.2f,1.8f,0},top+V{3.6f,1.7f,.2f},hk},.7f,.45f,WOOD,.2f);
  V L=ln[2];m.grp=41;m.cone(hk,L,.25f,.25f,KEY);m.torus(L,1.3f,.4f,rotX(90),BRASS);V cb=L-V{0,7.6f,0};m.ell(L-V{0,1.4f,0},{2.1f,1.0f,2.1f},M{},BRASS,.4f);m.ell(cb,{3.2f,.6f,3.2f},M{},BRASS);for(int i=0;i<8;i++){float a=i*45*D2R;V o={cosf(a)*2.8f,0,sinf(a)*2.8f};tube(m,{cb+o,cb+o*1.05f+V{0,3.6f,0},L+o*.6f-V{0,1.6f,0}},.28f,.28f,BRASS,0);}m.ell(cb+V{0,3,0},{1.5f,2.2f,1.5f},M{},FIRE);
  m.bias=-.08f;arm(m,42,j.Sf,j.Ef,j.Hf,2.4f,2.3f,2.2f,2.4f,ROBE,ROBE,SKIN,1.4f);m.bias=0;arm(m,43,j.Sn,j.En,j.Hn,2.7f,2.5f,2.3f,2.8f,ROBE,ROBE,SKIN,1.5f);};
 c.an("idle",10,7,true,{{0,{{"py",0},{"lean",34},{"na",40},{"ne",30},{"head",-34}}},{.5f,{{"py",-1},{"lean",37},{"na",44},{"head",-30},{"gy",.8f}}}});
 c.an("talk",10,9,true,{{0,{{"jaw",0},{"na",50},{"ne",70},{"head",-34}}},{.2f,{{"jaw",1}}},{.4f,{{"jaw",.1f},{"na",74},{"ne",50},{"head",-44}}},{.6f,{{"jaw",1}}},{.8f,{{"jaw",.4f},{"na",56},{"ne",80},{"head",-30},{"py",-1}}}});return c;}
#ifndef PART
int main(int a,char**v){return runAll(a,v,{thug,gunner,butcher,scarecrow,rotter,penny});}
#endif
