#include "human.hpp"
enum{COAT,LIN,HAT,SKIN,VEST,PANT,BOOT,SCARF,STEEL,LEATH,EYE,WOOD,HAIR,BLADE,ROT,BRASS,DARKM,VIAL};
static vector<Mat> mats(){vector<Mat> m(18);m[VIAL].ramp={0xd01c24,0xff5a48};m[VIAL].emit=.8f;
 m[COAT].ramp={0x15131a,0x2b2529,0x463b38,0x67564a,0x8b7760,0xb09a7c,0xd4c29f};m[COAT].tex=[](V p){return (noise(p*.55f)-.5f)*.22f+(noise(V{p.x*1.6f,p.y*.25f,p.z*1.6f})-.5f)*.16f;};
 m[LIN].ramp={0x120c12,0x24141a,0x3a1c20,0x522526};
 m[HAT].ramp={0x0b0b10,0x15151c,0x23232c,0x363640,0x52525c};
 m[SKIN].ramp={0x2c1a1c,0x5a3a34,0x8a6050,0xb58a70,0xd8b394};
 m[VEST].ramp={0x0e0f16,0x1a1c26,0x292d3a,0x3e4454};
 m[PANT].ramp={0x0d0e14,0x181a23,0x262a35,0x383d4a,0x505563};
 m[BOOT].ramp={0x0e0a0a,0x1e1413,0x35231d,0x523729,0x7a553c};
 m[SCARF].ramp={0x2a0710,0x550d18,0x8c1720,0xc22a2a,0xec5a40};
 m[STEEL].ramp={0x14161d,0x2c313c,0x515966,0x858e9a,0xc3ccd2,0xf3f7f4};m[STEEL].gloss=.6f;
 m[LEATH].ramp={0x150d0b,0x2c1a14,0x4b2d1e,0x744a2d};
 m[EYE].ramp={0xffb03a};m[EYE].emit=1;m[WOOD].ramp={0x2a1410,0x4e281a,0x7a4528,0xa8693c};
 m[HAIR].ramp={0x17171c,0x2e2e36,0x54545e,0x8a8a92};
 m[BLADE].ramp={0x1e222b,0x454c58,0x7f8894,0xbfc8cc,0xffffff};m[BLADE].gloss=.8f;
 m[ROT].ramp={0x4dff5a};m[ROT].emit=1;m[BRASS].ramp={0x3a2410,0x7a5220,0xc08a34,0xf2c860};m[BRASS].gloss=.5f;
 m[DARKM].ramp={0x0c0d12,0x1a1d25,0x2e333d,0x4c535f,0x7c8590};m[DARKM].gloss=.5f;return m;}
static Body B0;
struct Cloth{vector<Chain> tails;Chain s1,s2;bool init=false;};
static const int NT=6;static const float TA[NT]={62,105,150,195,240,290};// angle around waist from +x toward viewer
static void weapon(Model&m,int w,V h,M F){ // F.x = muzzle dir, F.y = up
 m.grp=40;V d=F.x,u=F.y;auto at=[&](float a,float b,float c=0){return h+d*a+u*b+F.z*c;};
 if(w==1){m.box(at(6.2f,2.1f),{5.2f,.55f,.5f},F,STEEL,.2f);m.box(at(5.8f,1.1f),{3.6f,.3f,.35f},F,DARKM,.2f);m.box(at(1.8f,1.5f),{1.7f,1.15f,.9f},F,DARKM,.3f);m.box(at(-.6f,.9f),{1.1f,.8f,.6f},F,STEEL,.2f);m.cone(at(-1,.4f),at(-1.9f,-2.1f),.85f,1.05f,WOOD);m.box(at(10.9f,2.9f),{.4f,.35f,.2f},F,STEEL,.1f);}
 if(w==2){m.box(at(9,2.0f),{8.2f,.6f,.95f},F,DARKM,.35f);m.box(at(9,1.0f),{4.4f,.75f,.8f},F,WOOD,.3f);m.box(at(1.2f,1.4f),{2.2f,1.1f,.9f},F,STEEL,.3f);m.cone(at(-1,.8f),at(-7.2f,-1.6f),1.0f,1.6f,WOOD,0,.7f);m.box(at(17.2f,2.f),{.35f,.95f,1.05f},F,STEEL,.2f);}
 if(w==3){m.box(at(4,1.6f),{5.4f,1.6f,1.3f},F,DARKM,.5f);m.cone(at(8.5f,1.6f),at(13,1.6f),1.2f,2.0f,DARKM);m.torus(at(13.2f,1.6f),1.7f,.55f,mm(F,rotZ(90)),BRASS);m.cone(at(1.5f,3.6f),at(6.2f,3.6f),1.35f,1.35f,ROT);m.torus(at(1.4f,3.6f),1.1f,.45f,mm(F,rotZ(90)),BRASS);m.torus(at(6.4f,3.6f),1.1f,.45f,mm(F,rotZ(90)),BRASS);m.cone(at(-1,.2f),at(-2,-2.6f),.95f,1.1f,WOOD);m.cone(at(-1.5f,1.6f),at(-6,.4f),1.1f,1.4f,DARKM);}
 if(w==4){m.cone(at(-2.2f,0),at(2.2f,0),.8f,.75f,WOOD);m.box(at(2.8f,0),{.4f,1.3f,.8f},F,BRASS,.2f);m.box(at(8.6f,.35f),{5.8f,1.15f,.22f},F,BLADE,.15f);m.box(at(15,.9f),{1.6f,1.2f,.2f},mm(F,rotZ(24)),BLADE,.15f);}
}
struct Ctx{Cloth c;};
static void build(Model&m,Pose p,Cloth&cl,float dt,V vel,bool draw){
 Body b=B0;Joints j=solve(b,p);int w=(int)(p["weap"]+.5f);float aim=p["aim"];
 M WF;bool aiming=w>0&&w<4;
 if(aiming){float a=aim+p["kick"]*14;WF=mm(rotZ(a),M{});float ca=cosf(a*D2R),sa=sinf(a*D2R);V d={ca,sa,0};float reach=(w==1?15.2f:w==2?9.5f:10.5f)-p["kick"]*3;V S=j.C-j.U.y*1.6f;V h=S+d*reach+V{0,w==1?.8f:-1.2f,w==1?1.5f:1.2f};
  if(w==1){aimArm(b,j.Sn,h,j.En,j.Hn,j.FAn);if(p["two"]>.5f)aimArm(b,j.Sf,h+V{-.3f,-.6f,-1},j.Ef,j.Hf,j.FAf);}
  else{h=S+d*(w==2?4.5f:5.5f)+V{0,-2.6f,2.2f}-d*(p["kick"]*2.5f);aimArm(b,j.Sn,h,j.En,j.Hn,j.FAn);V h2=h+WF.x*(w==2?8.5f:7)+WF.y*.4f;aimArm(b,j.Sf,h2,j.Ef,j.Hf,j.FAf);}}
 // cloth sim
 M WT=mm(j.R,rotZ(-p["lean"]*.6f));V waist=j.P+j.T.y*3.4f;
 auto anchor=[&](int i){float a=TA[i]*D2R;return waist+WT.x*(cosf(a)*3.5f-.3f)+WT.z*(sinf(a)*4.4f);};
 V sa=j.N-j.U.x*2.6f+j.U.y*.6f+j.U.z*1.2f;
 if(!cl.init){for(int i=0;i<NT;i++)cl.tails.push_back(Chain(anchor(i),5,4.3f));cl.s1=Chain(sa,7,2.5f,V{-1,-.3f,0});cl.s2=Chain(sa,5,2.5f,V{-1,-.6f,0});cl.init=true;}
 int sub=4;float ts=dt*60/sub;for(int k=0;k<sub;k++){for(int i=0;i<NT;i++){float a=TA[i]*D2R;V an=anchor(i);V out={cosf(a)*.05f,0,sinf(a)*.06f};V Pp=j.P;
   auto col=[&](int n,V&q){ // keep cloth off the legs
     for(int s=0;s<2;s++){V A=s?j.Kf:j.Kn,B=s?j.Af:j.An,H=j.P;for(int t=0;t<2;t++){V o=t?A:H,e=t?B:A;V d=e-o;float u=clampf(dot(q-o,d)/dot(d,d),0,1);V c=o+d*u;V r=q-c;float l=len(r);float R=t?2.6f:3.4f;if(l<R)q=c+(l>.01f?r*(1/l):V{-1,0,0})*R;}}};
   cl.tails[i].step(an,(vel*-1+V{0,vel.y*0,0})*(.16f*ts)+out,.17f*ts,.90f,1.2f,1,col);}
  cl.s1.step(sa,vel*(-.20f*ts)+V{0,.0f,.01f},.10f*ts,.90f,1);cl.s2.step(sa-j.U.y*.8f,vel*(-.17f*ts)+V{0,0,.03f},.13f*ts,.90f,1);}
 if(!draw)return;
 // ---- far limbs ----
 auto legd=[&](V H,V K,V A,M F,int g){m.grp=g;m.cone(H,K,2.9f,2.15f,PANT,.8f);m.cone(K,A,2.1f,1.5f,PANT,.6f);V kn=mixv(K,A,.38f);m.cone(kn,A,2.15f,1.75f,BOOT,.3f);m.torus(kn,1.75f,.5f,along(A-K),LEATH);V t=A+F.x*3.1f-F.y*.7f;m.cone(A-F.y*.5f-F.x*.4f,t,1.55f,1.15f,BOOT,.6f);m.box(A+F.x*1.3f-F.y*1.75f,{2.7f,.28f,1.1f},F,DARKM,.15f);m.ell(A-F.x*2.0f-F.y*.2f,{.55f,.55f,.3f},F,BRASS);};
 auto armd=[&](V S,V E,V W,int g){m.grp=g;m.ell(S,{2.6f,2.5f,2.5f},M{},COAT,.8f);m.cone(S,E,2.45f,2.05f,COAT,.8f);m.cone(E,W-norm(W-E)*1.4f,2.05f,2.15f,COAT,.6f);V c=W-norm(W-E)*1.5f;m.torus(c,1.75f,.55f,along(W-E),LEATH);m.ell(W,{1.35f,1.5f,1.2f},along(W-E),LEATH);};
 V hz=j.R.z*b.hipw;legd(j.P-hz,j.Kf,j.Af,j.Ff,1);
 armd(j.Sf,j.Ef,j.Hf,2);
 // ---- body ----
 m.grp=3;m.ell(j.P+j.T.y*1,{3.7f,3.2f,4.1f},j.T,PANT,.8f);
 V mid=j.P+j.T.y*(b.torso*.45f);m.cone(j.P+j.T.y*2.5f,mid,3.4f,3.9f,COAT,1.2f,1.15f);m.cone(mid,j.C-j.U.y*2.2f,3.9f,4.5f,COAT,1.2f,1.2f);m.ell(j.C-j.U.y*2.0f,{4.2f,3.3f,5.6f},j.U,COAT,1.2f);
 // open front: vest, shirt strap, belt
 m.ell(j.C-j.U.y*4.4f+j.U.x*2.0f+j.U.z*.6f,{2.75f,5.2f,2.2f},j.U,VEST,.0f);m.ell(mid+j.T.x*1.6f+j.T.z*.6f,{2.7f,4.4f,2.1f},j.T,VEST);
 m.torus(j.P+j.T.y*3.1f,3.65f,.75f,mm(j.T,rotZ(5)),LEATH);m.box(j.P+j.T.y*3.1f+j.T.x*3.9f+j.T.z*1.0f,{.45f,.8f,.9f},j.T,BRASS,.15f);
 for(int i=0;i<4;i++){float a=(30+i*24)*D2R;m.ell(j.P+j.T.y*3.2f+j.T.x*(cosf(a)*4.2f)+j.T.z*(sinf(a)*4.2f),{.45f,.75f,.45f},j.T,BRASS);}
 {V s0=j.C-j.U.y*.6f+j.U.x*2.4f-j.U.z*3.6f,s1=j.P+j.T.y*4.5f+j.T.x*3.2f+j.T.z*3.0f;m.cone(s0,s1,.75f,.75f,LEATH);}
 // coat tails: one cloth group
 m.grp=4;for(int i=0;i<NT;i++){auto&c=cl.tails[i].p;float a=TA[i]*D2R;V side=WT.x*-sinf(a)+WT.z*cosf(a);for(size_t k=0;k+1<c.size();k++){float w0=2.5f+k*.34f,w1=2.5f+(k+1)*.34f;m.sheet(c[k],c[k+1],w0,w1,.34f,side,COAT,k==0?1.0f:.9f);}}
 // shoulder cape
 m.grp=5;{V c=j.C-j.U.y*.6f;for(int i=0;i<8;i++){float a=(i*45+22)*D2R;V o=j.U.x*(cosf(a)*3.9f)+j.U.z*(sinf(a)*5.5f);V side=j.U.x*-sinf(a)+j.U.z*cosf(a);if(cosf(a)>.7f)continue;m.sheet(c+o*.35f+j.U.y*.8f,c+o*1.12f-j.U.y*(4.6f),1.8f,2.5f,.4f,side,COAT,1.0f);}}
 // collar + scarf
 m.grp=6;m.torus(j.N-j.U.y*.6f,2.4f,1.15f,mm(j.U,rotZ(-10)),SCARF,.4f);m.ell(j.N+j.U.x*1.4f-j.U.y*.9f,{1.9f,1.5f,2.1f},j.U,SCARF,.6f);
 for(int s=0;s<2;s++){auto&c=(s?cl.s2:cl.s1).p;for(size_t k=0;k+1<c.size();k++){float t0=(float)k/c.size(),t1=(k+1.f)/c.size();m.sheet(c[k],c[k+1],mixf(1.25f,1.75f,t0),mixf(1.25f,k+2==c.size()?.7f:1.75f,t1),.4f,V{0,1,.35f},SCARF,.5f);}}
 m.grp=7;for(int i=0;i<5;i++){float a=(100+i*40)*D2R;V o=j.U.x*(cosf(a)*2.7f)+j.U.z*(sinf(a)*3.0f);m.sheet(j.N+o-j.U.y*1.2f,j.N+o*1.25f+j.U.y*2.0f,1.5f,1.3f,.35f,j.U.x*-sinf(a)+j.U.z*cosf(a),COAT,.7f);}
 // head
 m.grp=8;V H=j.Hd;M h=j.HM;m.ell(H+h.y*.4f,{2.75f,3.1f,2.45f},h,SKIN,.4f);m.ell(H+h.x*1.0f-h.y*1.9f,{1.7f,1.4f,1.6f},h,SKIN,.8f);m.cone(H+h.x*2.5f+h.y*.7f,H+h.x*3.2f-h.y*.5f,.4f,.6f,SKIN,.4f);
 m.ell(H-h.x*.9f-h.y*.6f,{2.5f,3.1f,2.7f},h,HAIR,.3f);m.ell(H+h.x*1.3f-h.y*2.5f,{1.6f,1.0f,1.7f},h,HAIR,.4f);// beard
 if(p["dead"]<.5f){m.ell(H+h.x*2.35f+h.y*.75f+h.z*1.1f,{.55f,.5f,.6f},h,EYE);}
 // hat
 if(p["nohat"]<.5f){m.grp=9;V t=H+h.y*2.5f-h.x*.2f;M hm=mm(h,rotZ(4));m.ell(t,{6.1f,.62f,5.6f},hm,HAT);m.torus(t+hm.y*.35f,5.2f,.45f,hm,HAT,.5f);m.cone(t+hm.y*.4f,t+hm.y*3.6f,3.0f,2.5f,HAT,.5f);m.torus(t+hm.y*1.0f,2.75f,.5f,hm,SCARF);auto&q=m.ell(t+hm.y*4.9f+hm.x*.3f,{2.0f,1.1f,.9f},hm,HAT,.8f);q.sub=true;}
 // back weapon (machete slung) when not swinging
 if(w!=4){m.grp=10;V a=j.C-j.U.x*4.6f+j.U.y*3.4f+j.U.z*3.4f,q=j.P-j.T.x*4.6f+j.T.y*5-j.T.z*3.2f;M F=along(q-a);M G={F.y,F.x,F.z};m.cone(a,a+F.y*3.4f,.75f,.75f,WOOD);m.box(a+F.y*4,{1.2f,.4f,.7f},F,BRASS,.2f);}
 // near limbs
 legd(j.P+hz,j.Kn,j.An,j.Fn,12);armd(j.Sn,j.En,j.Hn,13);
 if(aiming)weapon(m,w,j.Hn+WF.x*.6f,WF);
 if(w==4){V f=norm(j.Hn-j.En);M G=mm(along(f),rotZ(90+p["wa"]));weapon(m,4,j.Hn,G);}
 if(w==5){m.grp=40;V f=norm(j.Hf-j.Ef);m.cone(j.Hf,j.Hf+V{.4f,2.6f,0},1.1f,1.1f,VIAL);m.cone(j.Hf+V{.4f,2.6f,0},j.Hf+V{.6f,4.2f,0},.6f,.5f,BRASS);}
 if(w==6){m.grp=40;V d=norm(V{cosf(aim*D2R),sinf(aim*D2R),0});m.cone(j.Hn,j.Hn+d*3,.6f,.6f,DARKM);}
}
static vector<Anim> A;
static Anim& an(string n,int f,float fps,bool loop,vector<Key> k,Pose extra={}){Anim a;a.name=n;a.frames=f;a.fps=fps;a.loop=loop;a.keys=k;a.base=stand();for(auto&e:extra)a.base[e.first]=e.second;A.push_back(a);return A.back();}
static map<string,V> VEL;
static vector<Key> runKeys(float lean){ // full cycle, contact-down-pass-up x2
 vector<Key> k;const int N=8;float fx[N]={9.5f,5.5f,-1,-7.5f,-11.5f,-10,-1.5f,6.5f},fy[N]={2.6f,2,2,2.6f,6.5f,11.5f,10.5f,6.5f},fr[N]={-22,0,0,28,62,70,30,-12},py[N]={-1.4f,-2.8f,-1.2f,.6f,-1.4f,-2.8f,-1.2f,.6f};
 for(int i=0;i<N;i++){int o=(i+4)%N;float ph=i*2*M_PI/N;k.push_back({(float)i/N,{{"nfx",fx[i]},{"nfy",fy[i]},{"nfr",fr[i]},{"ffx",fx[o]},{"ffy",fy[o]},{"ffr",fr[o]},{"py",py[i]},{"lean",lean},{"twist",-cosf(ph)*12},{"na",8-cosf(ph)*48},{"ne",62-cosf(ph)*18},{"fa",8+cosf(ph)*48},{"fe",62+cosf(ph)*18},{"head",-4}}});}
 return k;}
static void anims(){
 an("idle",8,8,true,{{0,{{"py",0},{"lean",4},{"na",10},{"head",0}}},{.5f,{{"py",-.8f},{"lean",5.5f},{"na",13},{"head",2}}}});VEL["idle"]={.35f,0,0};
 an("run",10,16,true,runKeys(17));VEL["run"]={2.6f,0,0};
 an("walk",10,10,true,[]{auto k=runKeys(6);for(auto&q:k){q.p["nfx"]*=.7f;q.p["ffx"]*=.7f;q.p["nfy"]=2+(q.p["nfy"]-2)*.45f;q.p["ffy"]=2+(q.p["ffy"]-2)*.45f;q.p["py"]*=.5f;q.p["na"]*=.45f;q.p["fa"]*=.45f;q.p["ne"]=24;q.p["fe"]=24;}return k;}());VEL["walk"]={1.0f,0,0};
 Pose up={{"nfx",-5},{"nfy",7},{"nfr",38},{"ffx",5},{"ffy",12},{"ffr",18},{"lean",10},{"na",-30},{"ne",46},{"fa",62},{"fe",58},{"head",-8}};
 Pose fall={{"nfx",-6},{"nfy",9},{"nfr",30},{"ffx",6},{"ffy",7},{"ffr",10},{"lean",4},{"na",-42},{"ne",55},{"nz",34},{"fa",78},{"fe",42},{"fz",30},{"head",10}};
 an("jump",3,14,false,{{0,{{"py",-3},{"nfx",-4},{"ffx",4}}},{.5f,up},{1,up}});VEL["jump"]={1.2f,2.6f,0};
 an("apex",2,10,false,{{0,up},{1,fall}});VEL["apex"]={1.2f,.2f,0};
 an("fall",4,10,true,{{0,fall},{.5f,{{"na",-50},{"fa",84}}}},fall);VEL["fall"]={.9f,-2.8f,0};
 an("land",4,18,false,{{0,{{"py",-8},{"lean",22},{"nfx",-5},{"ffx",6},{"na",-20},{"fa",40}}},{.4f,{{"py",-6.5f},{"lean",20},{"nfx",-5},{"ffx",6}}},{1,{{"py",-1},{"lean",6},{"nfx",-3.5f},{"ffx",3.5f}}}});
 an("flip",8,20,false,{{0,{{"roll",0},{"py",-2},{"lean",30},{"bend",20},{"nfy",12},{"ffy",14},{"nfx",3},{"ffx",6},{"na",60},{"ne",80},{"fa",70},{"fe",80}}},{1,{{"roll",360},{"py",-2},{"lean",26},{"bend",16},{"nfy",11},{"ffy",13},{"nfx",3},{"ffx",6},{"na",50},{"ne",80},{"fa",60},{"fe",80}}}});VEL["flip"]={1,1.2f,0};
 an("dash",6,20,false,{{0,{{"py",-9},{"lean",34},{"nfx",-9},{"nfy",2},{"nfr",40},{"ffx",11},{"ffy",2.4f},{"ffr",-16},{"na",-50},{"ne",30},{"fa",40},{"fe",70}}},{.4f,{{"py",-13},{"lean",-28},{"nfx",4},{"nfy",2.2f},{"nfr",0},{"ffx",17},{"ffy",3},{"ffr",-28},{"na",-58},{"ne",12},{"fa",52},{"fe",40},{"head",-26}}},{1,{{"py",-12.5f},{"lean",-26},{"nfx",4},{"nfy",2.2f},{"nfr",0},{"ffx",17},{"ffy",3},{"ffr",-28},{"na",-54},{"ne",14},{"fa",50},{"fe",40},{"head",-24}}}});VEL["dash"]={4.6f,0,0};
 an("crouch",2,12,false,{{0,{{"py",-6},{"lean",14},{"nfx",-5},{"ffx",5}}},{1,{{"py",-11},{"lean",18},{"nfx",-6},{"nfr",24},{"nfy",3},{"ffx",6},{"na",30},{"ne",50},{"fa",30},{"fe",60}}}});
 an("wall",3,8,true,{{0,{{"py",0},{"lean",-8},{"nfx",7},{"nfy",7},{"nfr",-60},{"ffx",7},{"ffy",15},{"ffr",-62},{"na",128},{"ne",22},{"fa",60},{"fe",40},{"head",14}}},{.5f,{{"py",-.6f}}}});VEL["wall"]={0,-2.2f,0};
 an("hang",3,8,true,{{0,{{"nfx",-4},{"nfy",6},{"nfr",40},{"ffx",3},{"ffy",5},{"ffr",30},{"na",176},{"ne",4},{"fa",20},{"fe",30},{"head",-14},{"weap",6},{"aim",90}}},{.5f,{{"nfx",-5.5f},{"ffx",1.5f}}}},{{"weap",6},{"aim",90}});VEL["hang"]={2.4f,0,0};
 // machete chain
 Pose W4={{"weap",4}};
 an("slash1",7,22,false,{{0,{{"na",-60},{"ne",70},{"twist",-38},{"lean",-2},{"wa",-30},{"nfx",-6},{"ffx",6},{"fa",40},{"fe",60}}},{.25f,{{"na",-75},{"ne",60},{"twist",-46},{"lean",-4},{"wa",-40}}},{.45f,{{"na",92},{"ne",6},{"twist",-26},{"lean",22},{"wa",2},{"px",4},{"nfx",-8},{"nfr",30},{"ffx",11},{"py",-3},{"fa",-30},{"fe",40}}},{.7f,{{"na",58},{"ne",8},{"twist",-14},{"lean",26},{"wa",-6},{"px",4.5f},{"nfx",-8},{"nfr",30},{"ffx",11},{"py",-3.4f}}},{1,{{"na",34},{"ne",20},{"twist",-8},{"lean",16},{"wa",0},{"px",3},{"nfx",-6},{"nfr",14},{"ffx",9},{"py",-2}}}},W4);
 an("slash2",7,22,false,{{0,{{"na",26},{"ne",20},{"twist",-6},{"lean",20},{"wa",0},{"nfx",-7},{"ffx",9},{"py",-3},{"px",3}}},{.22f,{{"na",6},{"ne",24},{"twist",0},{"lean",24},{"wa",-10},{"py",-4},{"px",3}}},{.45f,{{"na",112},{"ne",6},{"twist",-28},{"lean",10},{"wa",6},{"px",6},{"ffx",12},{"nfx",-7},{"nfr",34},{"py",-1},{"fa",-20}}},{.7f,{{"na",160},{"ne",10},{"twist",-36},{"lean",-4},{"wa",-30},{"px",6},{"ffx",12},{"nfx",-7},{"nfr",34}}},{1,{{"na",150},{"ne",60},{"twist",-24},{"lean",0},{"wa",-20},{"px",4},{"ffx",9},{"nfx",-6}}}},W4);
 an("slash3",9,22,false,{{0,{{"na",170},{"ne",60},{"fa",160},{"fe",60},{"twist",-20},{"lean",-10},{"wa",-40},{"px",3},{"ffx",7},{"py",0}}},{.3f,{{"na",196},{"ne",70},{"fa",186},{"fe",70},{"twist",-10},{"lean",-18},{"wa",-50},{"px",2},{"py",1.5f},{"ffx",9},{"ffy",6}}},{.5f,{{"na",84},{"ne",4},{"fa",74},{"fe",8},{"twist",-24},{"lean",34},{"bend",10},{"wa",0},{"px",9},{"ffx",17},{"ffy",2},{"nfx",-8},{"nfr",46},{"py",-7}}},{.75f,{{"na",66},{"ne",4},{"fa",58},{"fe",8},{"twist",-22},{"lean",38},{"bend",12},{"wa",-4},{"px",9},{"ffx",17},{"ffy",2},{"nfx",-8},{"nfr",46},{"py",-8}}},{1,{{"na",40},{"ne",30},{"fa",30},{"fe",30},{"lean",24},{"bend",4},{"wa",10},{"px",6},{"ffx",12},{"nfx",-5},{"nfr",20},{"py",-4}}}},W4);
 an("airslash",6,22,false,{{0,{{"na",150},{"ne",70},{"twist",-36},{"lean",0},{"wa",-40},{"nfx",-5},{"nfy",9},{"nfr",40},{"ffx",7},{"ffy",12}}},{.4f,{{"na",86},{"ne",4},{"twist",-26},{"lean",24},{"wa",2},{"nfx",-9},{"nfy",11},{"nfr",60},{"ffx",7},{"ffy",10}}},{1,{{"na",36},{"ne",10},{"twist",-14},{"lean",24},{"wa",-4},{"nfx",-8},{"nfy",10},{"nfr",50},{"ffx",6},{"ffy",9}}}},W4);VEL["airslash"]={1.4f,-.5f,0};
 an("plunge",2,10,true,{{0,{{"na",40},{"ne",20},{"fa",44},{"fe",20},{"lean",14},{"wa",58},{"nfx",-4},{"nfy",13},{"nfr",60},{"ffx",4},{"ffy",15},{"ffr",40}}}},W4);VEL["plunge"]={0,-4,0};
 an("upslash",6,22,false,{{0,{{"na",30},{"ne",40},{"lean",14},{"py",-4},{"wa",40}}},{.4f,{{"na",172},{"ne",4},{"lean",-6},{"py",0},{"wa",0},{"twist",-14},{"head",-20}}},{1,{{"na",210},{"ne",20},{"lean",-8},{"wa",-20},{"twist",-24},{"head",-20}}}},W4);
 an("hurt",3,12,false,{{0,{{"lean",-22},{"bend",-8},{"na",-20},{"fa",40},{"head",24},{"nfx",-7},{"ffx",4},{"py",-2},{"nz",40},{"fz",40}}},{1,{{"lean",-12},{"na",-6},{"fa",26},{"head",12},{"nfx",-6},{"ffx",4},{"py",-1}}}});VEL["hurt"]={-2,0,0};
 an("die",12,13,false,{{0,{{"lean",-20},{"head",24}}},{.25f,{{"py",-9},{"lean",6},{"nfx",-6},{"nfy",4},{"nfr",60},{"ffx",4},{"na",0},{"fa",10},{"head",30}}},{.45f,{{"py",-13.5f},{"lean",12},{"nfx",-10},{"nfy",2.5f},{"nfr",84},{"ffx",-6},{"ffy",2.5f},{"ffr",84},{"head",34}}},{.8f,{{"py",-20.5f},{"lean",84},{"nfx",-22},{"nfy",2},{"nfr",88},{"ffx",-20},{"ffy",2},{"ffr",88},{"head",10},{"na",150},{"ne",20},{"fa",30},{"dead",1},{"px",0}}},{1,{{"py",-21.5f},{"lean",90},{"nfx",-23},{"nfy",2},{"nfr",88},{"ffx",-21},{"ffy",2},{"ffr",88},{"head",6},{"na",150},{"ne",20},{"fa",30},{"dead",1}}}});
 {Anim r=A.back();r.name="rise";r.fps=9;r.frames=14;vector<Key> k;for(int i=(int)r.keys.size()-1;i>=0;i--)k.push_back({1-r.keys[i].t,r.keys[i].p});k.back().p=Pose{{"lean",4},{"head",0},{"py",0},{"na",12},{"fa",4},{"nfx",-3.5f},{"nfy",2},{"nfr",0},{"ffx",3.5f},{"ffy",2},{"ffr",0},{"ne",22},{"dead",0}};r.keys=k;A.push_back(r);}
 an("heal",9,13,false,{{0,{{"fa",30},{"fe",80}}},{.35f,{{"fa",62},{"fe",128},{"head",-22},{"lean",-6}}},{.75f,{{"fa",66},{"fe",130},{"head",-24},{"lean",-8}}},{1,{{"fa",20},{"fe",60},{"head",0},{"lean",4}}}},{{"weap",5}});
 an("phone",6,7,true,{{0,{{"na",70},{"ne",138},{"nz",20},{"head",10},{"lean",2},{"fa",-6},{"fe",40}}},{.5f,{{"py",-.6f},{"head",13}}}});
 an("knock",2,10,false,{{0,{{"lean",-30},{"head",20},{"nfy",8},{"ffy",11},{"nfx",3},{"ffx",9},{"na",60},{"fa",80},{"py",-2}}}});VEL["knock"]={-3,0,0};
 // guns: every stance x aim angle
 const char*wn[4]={"","r","s","g"};struct D{const char*n;float a;};D dirs[4]={{"0",0},{"4",45},{"9",90},{"v",-90}};
 for(int w=1;w<=3;w++)for(auto&d:dirs){Pose e={{"weap",(float)w},{"aim",d.a},{"head",d.a<0?24:-d.a*.34f},{"two",0}};string s=string(wn[w])+d.n;float tw=w==1?-22:-14;float ln=d.a==90?-6:d.a==45?0:5;
  if(d.a>=0){Pose f=e;f["twist"]=tw;f["lean"]=ln;f["nfx"]=-7;f["ffx"]=7;f["py"]=-2;f["fa"]=-14;f["fe"]=50;
   an("aim_"+s,3,14,false,{{0,{{"kick",1},{"px",-1.4f}}},{.6f,{{"kick",.3f},{"px",-.5f}}},{1,{{"kick",0},{"px",0}}}},f);
   auto rk=runKeys(d.a==90?6:12);for(auto&q:rk){q.p.erase("twist");q.p.erase("head");}Pose g=e;g["twist"]=tw;an("rgun_"+s,10,16,true,rk,g);VEL["rgun_"+s]={2.6f,0,0};}
  Pose h=fall;for(auto&q:e)h[q.first]=q.second;h["twist"]=tw;if(d.a<0){h["lean"]=20;h["bend"]=10;h["nfy"]=12;h["ffy"]=15;h["nfx"]=-7;h["ffx"]=2;}
  an("agun_"+s,3,14,false,{{0,{{"kick",1}}},{.6f,{{"kick",.3f}}},{1,{{"kick",0}}}},h);VEL["agun_"+s]={.9f,-1.2f,0};}
 for(int w=1;w<=3;w++)an(string("cgun_")+wn[w]+"0",3,14,false,{{0,{{"kick",1}}},{.6f,{{"kick",.3f}}},{1,{{"kick",0}}}},{{"weap",(float)w},{"aim",0},{"py",-11},{"lean",10},{"nfx",-7},{"nfr",40},{"nfy",3.5f},{"ffx",7},{"twist",-18},{"fa",10},{"fe",80}});
}
int main(int c,char**v){string dir=c>1?v[1]:".";string only=c>2?v[2]:"";anims();auto M_=mats();Sheet s;s.id="hero";s.b.w=112;s.b.h=88;s.b.ox=52;s.b.oy=12;s.b.yaw=30;
 struct J{int a,f;Model m;};vector<J> jobs;
 for(auto&a:A){if(only.size()&&a.name.find(only)!=0)continue;Out o{a.name,a.fps,a.loop,{}};o.fr.resize(a.frames);s.an.push_back(o);int ai=s.an.size()-1;Cloth cl;V ve=VEL.count(a.name)?VEL[a.name]:V{};
  auto tm=[&](int f){return a.loop?(float)f/a.frames:a.frames>1?(float)f/(a.frames-1):0;};
  int warm=a.loop?3*a.frames:16;for(int k=0;k<warm;k++){Model d;build(d,sample(a,a.loop?tm(k%a.frames):0),cl,1/a.fps,ve,false);}
  for(int f=0;f<a.frames;f++){J j;j.a=ai;j.f=f;build(j.m,sample(a,tm(f)),cl,1/a.fps,ve,true);jobs.push_back(j);}}
 parallel(jobs.size(),[&](int i){s.an[jobs[i].a].fr[jobs[i].f]=render(jobs[i].m,M_,s.b);});writeSheet(s,dir);}
