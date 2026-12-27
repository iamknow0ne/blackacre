// Shared helpers for enemies, bosses and items.
#pragma once
#include "casthuman.hpp"
#include <set>
struct Sim{vector<Chain> c;float t=0;int frame=0;};
typedef std::function<void(Model&,Pose&,Sim&,float,V,bool)> BuildF;
struct Char{string id;Bake b;vector<Mat> mats;vector<Anim> A;map<string,V> vel;BuildF build;std::set<string> clip;Pose base;
 Anim& an(string n,int f,float fps,bool loop,vector<Key> k,V v={},Pose extra={}){Anim a;a.name=n;a.frames=f;a.fps=fps;a.loop=loop;a.keys=k;a.base=base;for(auto&e:extra)a.base[e.first]=e.second;if(!loop&&a.keys.size()>1)for(auto&q:a.keys)for(auto&x:q.p)if(!a.keys[0].p.count(x.first))a.keys[0].p[x.first]=a.base[x.first];A.push_back(a);vel[n]=v;return A.back();}};
static void bake(Char&c,const string&dir,const string&only){
 Sheet s;s.id=c.id;s.b=c.b;struct J{int a,f;Model m;};vector<J> jobs;
 for(auto&a:c.A){if(only.size()&&a.name.find(only)!=0)continue;Out o{a.name,a.fps,a.loop,{}};o.fr.resize(a.frames);s.an.push_back(o);int ai=s.an.size()-1;Sim cl;V ve=c.vel[a.name];
  auto tm=[&](int f){return a.loop?(float)f/a.frames:a.frames>1?(float)f/(a.frames-1):0;};
  int warm=a.loop?std::max(3*a.frames,16):16;for(int k=0;k<warm;k++){Model d;Pose p=sample(a,a.loop?tm(k%a.frames):0);cl.frame=a.loop?k%a.frames:0;cl.t=a.loop?tm(k%a.frames):0;c.build(d,p,cl,1/a.fps,ve,false);}
  for(int f=0;f<a.frames;f++){J j;j.a=ai;j.f=f;Pose p=sample(a,tm(f));cl.frame=f;cl.t=tm(f);c.build(j.m,p,cl,1/a.fps,ve,true);jobs.push_back(j);}}
 parallel(jobs.size(),[&](int i){Frame f=render(jobs[i].m,c.mats,s.b);if(c.clip.count(s.an[jobs[i].a].name)){int g=s.b.h-(int)s.b.oy+1;for(int y=g;y<f.h;y++)for(int x=0;x<f.w;x++){f.alb[(y*f.w+x)*4+3]=0;}}
  int g=0;for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++)if(f.alb[(y*f.w+x)*4+3]&&(x==0||y==0||x==f.w-1))g++;if(g>2)printf("  CLIPPED %s/%s f%d (%d px)\n",c.id.c_str(),s.an[jobs[i].a].name.c_str(),jobs[i].f,g);
  s.an[jobs[i].a].fr[jobs[i].f]=f;});writeSheet(s,dir);}
static Mat ramp(vector<uint32_t> r,float gloss=0,float emit=0,std::function<float(V)> tex=nullptr){Mat m;m.ramp=r;m.gloss=gloss;m.emit=emit;m.tex=tex;return m;}
static std::function<float(V)> grime(float f,float a){return [=](V p){return (fbm(p*f+V{7,3,9})-.5f)*a;};}
static std::function<float(V)> streak(float fx,float fy,float a){return [=](V p){return (noise(V{p.x*fx+3,p.y*fy,p.z*fx})-.5f)*a;};}
// common ramps
static Mat STEELm(){return ramp({0x14161d,0x2c313c,0x515966,0x858e9a,0xc3ccd2,0xf3f7f4},.6f);}
static Mat RUSTm(){return ramp({0x160e0e,0x2f1b17,0x55301f,0x86502c,0xb98049,0xe6bd84},.35f,0,grime(.9f,.35f));}
static Mat BLOODm(){return ramp({0x25050b,0x4e0910,0x7f1016,0xb71f1f,0xe8483a},.5f);}
static Mat LEATHm(){return ramp({0x150d0b,0x2c1a14,0x4b2d1e,0x744a2d,0xa06c42});}
static Mat BLACKm(){return ramp({0x0b0b10,0x16161d,0x262630,0x3d3d49,0x5f5f6d,0x8d8d9b},.25f);}
static Mat BONEm(){return ramp({0x2a2220,0x55463c,0x8a765f,0xbba987,0xe2d6b4,0xfaf3dc},.1f,0,grime(.6f,.2f));}
// ---- cloth helpers ----
static vector<V>& strand(Sim&s,int id,V a,int n,float seg,V dir,V vel,float dt,float grav=.17f,float wk=.16f,float floor=1,std::function<void(int,V&)> col=nullptr,float damp=.9f){
 while((int)s.c.size()<=id)s.c.push_back(Chain());Chain&c=s.c[id];if(c.p.empty())c=Chain(a,n,seg,norm(dir));float ts=dt*60/4;for(int k=0;k<4;k++)c.step(a,vel*(-wk*ts),grav*ts,damp,floor,1,col);return c.p;}
struct Ring{int n=6;float a0=60,a1=300;float rx=3.5f,rz=4.4f;int pts=5;float seg=4.3f;float w0=2.5f,w1=3.9f,th=.34f;int mat=0;float k=.9f;float grav=.17f,wk=.16f;float flare=.05f;float floor=1.2f;float jag=0;};
static std::function<void(int,V&)> legCol(const Joints&j,float rt,float rs){return [=](int,V&q){for(int s=0;s<2;s++){V A=s?j.Kf:j.Kn,B=s?j.Af:j.An,H=j.P;for(int t=0;t<2;t++){V o=t?A:H,e=t?B:A,d=e-o;float dd=dot(d,d);float u=clampf(dot(q-o,d)/std::max(dd,.01f),0,1);V c=o+d*u,r=q-c;float l=len(r),R=t?rs:rt;if(l<R)q=c+(l>.01f?r*(1/l):V{-1,0,0})*R;}}};}
static void ring(Model&m,Sim&s,int id,const Ring&r,V c,M F,V vel,float dt,std::function<void(int,V&)> col,bool draw){for(int i=0;i<r.n;i++){float a=(r.a0+(r.a1-r.a0)*i/std::max(1,r.n-1))*D2R;V an=c+F.x*(cosf(a)*r.rx)+F.z*(sinf(a)*r.rz);V out=F.x*(cosf(a)*r.flare)+F.z*(sinf(a)*r.flare*1.2f);
   while((int)s.c.size()<=id+i)s.c.push_back(Chain());Chain&q=s.c[id+i];int np=r.pts-(r.jag>0?(h3(i,id,3)<r.jag):0);if(q.p.empty())q=Chain(an,np,r.seg);float ts=dt*60/4;for(int k=0;k<4;k++)q.step(an,vel*(-r.wk*ts)+out,r.grav*ts,.9f,r.floor,1,col);
   if(!draw)continue;V side=F.x*-sinf(a)+F.z*cosf(a);auto&p=q.p;for(size_t k=0;k+1<p.size();k++){float t0=(float)k/(r.pts-1),t1=(k+1.f)/(r.pts-1);float e=k+2==p.size()&&r.jag>0?.45f:1;m.sheet(p[k],p[k+1],mixf(r.w0,r.w1,t0),mixf(r.w0,r.w1,t1)*e,r.th,side,r.mat,r.k);}}}
// chain links along a polyline
static void links(Model&m,const vector<V>&p,float R,float r,int mat,V hint={0,0,1}){float acc=0;int n=0;float step=R*1.55f;for(size_t i=0;i+1<p.size();i++){V d=p[i+1]-p[i];float l=len(d);V u=norm(d);while(acc<l){V c=p[i]+u*acc;M F=along(u,hint);M G=n&1?mm(F,rotZ(90)):mm(F,mm(rotY(90),rotZ(90)));m.torus(c,R,r,G,mat);n++;acc+=step;}acc-=l;}}
static vector<V> lineP(V a,V b,int n,float sag=0){vector<V> o;for(int i=0;i<=n;i++){float t=(float)i/n;o.push_back(mixv(a,b,t)-V{0,sag*4*t*(1-t),0});}return o;}
// bent horn / root / rope through points with taper
static void tube(Model&m,const vector<V>&p,float r0,float r1,int mat,float k=.5f,float disp=0,float df=.5f){for(size_t i=0;i+1<p.size();i++){float a=(float)i/(p.size()-1),b=(i+1.f)/(p.size()-1);auto&q=m.cone(p[i],p[i+1],mixf(r0,r1,a),mixf(r0,r1,b),mat,k);q.disp=disp;q.df=df;}}
// ---- limbs ----
static void leg(Model&m,int g,V H,V K,V A,M F,float r1,float r2,float r3,int mt,int ms,int mb,float foot=3.1f,float k=.7f){m.grp=g;m.cone(H,K,r1,r2,mt,k);m.cone(K,A,r2*.98f,r3,ms,k);float s=r3/1.5f;m.cone(A-F.y*.5f-F.x*.5f,A+F.x*foot-F.y*.6f,r3*1.08f,r3*.85f,mb,.6f);m.box(A+F.x*(foot*.42f)-F.y*(1.1f*s+.6f),{foot*.86f,.28f,r3*.75f},F,mb,.15f);}
static void arm(Model&m,int g,V S,V E,V W,float r0,float r1,float r2,float r3,int mu,int ml,int mh,float hand=1.45f,float k=.7f){m.grp=g;m.ell(S,{r0,r0,r0},M{},mu,k);m.cone(S,E,r1,r2,mu,k);V bul=mixv(E,W,.3f);m.cone(E,bul,r2,r2*1.08f,ml,k);m.cone(bul,W,r2*1.05f,r3,ml,k);m.ell(W+norm(W-E)*.5f,{hand,hand*1.1f,hand*.9f},along(W-E),mh,.3f);}
// weapon held at a grip point given in body space: channels gx gy gz (from chest), ga angle, gw yaw. Returns weapon frame; hands follow.
static M grip(const Body&b,Joints&j,Pose&p,V&G,float sep,bool two=true,float drop=1.6f){V O=j.C-j.U.y*drop;G=O+mul(j.R,V{p["gx"],p["gy"],p["gz"]+b.shw*.35f});M W=mm(j.R,mm(rotY(-p["gw"]),rotZ(p["ga"])));aimArm(b,j.Sn,G,j.En,j.Hn,j.FAn);G=j.Hn;if(two)aimArm(b,j.Sf,G+W.x*sep,j.Ef,j.Hf,j.FAf);return W;}
// ---- generic keys ----
static vector<Key> runK(float s,float lean,float lift=1,float stride=1,float arms=1,float ne=62){vector<Key> k;const int N=8;float fx[N]={9.5f,5.5f,-1,-7.5f,-11.5f,-10,-1.5f,6.5f},fy[N]={2.6f,2,2,2.6f,6.5f,11.5f,10.5f,6.5f},fr[N]={-22,0,0,28,62,70,30,-12},py[N]={-1.4f,-2.8f,-1.2f,.6f,-1.4f,-2.8f,-1.2f,.6f};
 for(int i=0;i<N;i++){int o=(i+4)%N;float ph=i*2*M_PI/N;k.push_back({(float)i/N,{{"nfx",fx[i]*s*stride},{"nfy",2+(fy[i]-2)*lift*s},{"nfr",fr[i]*lift},{"ffx",fx[o]*s*stride},{"ffy",2+(fy[o]-2)*lift*s},{"ffr",fr[o]*lift},{"py",py[i]*lift*s},{"lean",lean},{"twist",-cosf(ph)*12*arms},{"na",8-cosf(ph)*48*arms},{"ne",ne-cosf(ph)*18*arms},{"fa",8+cosf(ph)*48*arms},{"fe",ne+cosf(ph)*18*arms}}});}return k;}
static vector<Key> walkK(float s,float lean,float stride=.62f,float arms=.42f,float ne=24,float bob=.5f){auto k=runK(s,lean,1,stride,arms,ne);for(auto&q:k){for(auto f:{"nfy","ffy"})q.p[f]=2+(q.p[f]-2)*.42f;for(auto f:{"nfr","ffr"})q.p[f]*=.6f;q.p["py"]*=bob;}return k;}
static vector<Key> strip(vector<Key> k,vector<string> c){for(auto&q:k)for(auto&n:c)q.p.erase(n);return k;}
static vector<Key> with(vector<Key> k,Pose e){for(auto&q:k)for(auto&x:e)q.p[x.first]=x.second;return k;}
// thrown on the back: hip = body hip height, thick = resting height of the pelvis
static void dieBack(Char&c,float hip,float thick,int fr=11,float fps=14,Pose ex={}){float d=-(hip-thick),h=hip;vector<Key> k={{0,{{"roll",-8},{"py",0},{"px",0},{"lean",-14},{"head",20},{"na",30},{"fa",50},{"nz",30},{"fz",30},{"nfx",-4},{"ffx",5},{"nfy",2},{"ffy",2},{"nfr",0},{"ffr",0},{"dead",0}}},
 {.3f,{{"roll",-46},{"py",d*.35f},{"px",-5},{"lean",-10},{"nfx",0},{"nfy",thick*.6f},{"ffx",6},{"ffy",thick},{"na",80},{"fa",110},{"ne",30},{"fe",20}}},
 {.55f,{{"roll",-88},{"py",d},{"px",-9},{"lean",-4},{"nfx",-3},{"nfy",thick-h*.8f},{"ffx",1},{"ffy",thick-h*.62f},{"na",120},{"fa",130},{"head",-6}}},
 {.72f,{{"roll",-82},{"py",d+2.2f},{"px",-10},{"nfx",0},{"nfy",thick-h*.86f},{"ffx",4},{"ffy",thick-h*.7f},{"na",150}}},
 {1,{{"roll",-90},{"py",d},{"px",-11},{"lean",0},{"nfx",-12},{"nfy",thick-h*.94f},{"ffx",-6},{"ffy",thick-h*.74f},{"nfr",-10},{"ffr",10},{"na",168},{"ne",14},{"fa",22},{"fe",30},{"head",-10},{"nz",14},{"fz",26},{"dead",1}}}};
 for(auto&e:ex)for(auto&q:k)q.p[e.first]=e.second;c.an("die",fr,fps,false,k,{-1.5f,0,0});}
static void hurtA(Char&c,float s=1,Pose ex={}){Pose a={{"lean",-20},{"bend",-8},{"na",-20},{"fa",40},{"head",24},{"nfx",-7*s},{"ffx",4*s},{"py",-2*s},{"nz",40},{"fz",40}},b={{"lean",-10},{"na",-6},{"fa",26},{"head",12},{"nfx",-6*s},{"ffx",4*s},{"py",-1*s}};for(auto&e:ex){a[e.first]=e.second;}c.an("hurt",3,12,false,{{0,a},{1,b}},{-2,0,0});}
static int runAll(int ac,char**av,vector<std::function<Char()>> L){string dir=ac>1?av[1]:".",id=ac>2?av[2]:"",only=ac>3?av[3]:"";for(auto&f:L){Char c=f();if(id.size()&&id!="all"&&c.id!=id)continue;bake(c,dir,only);}return 0;}
