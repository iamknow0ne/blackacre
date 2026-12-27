// Sprite baker core: orthographic SDF raymarcher -> pixel-art albedo + normal sheets.
// Units are output pixels. Model space: +x = facing, +y = up, +z = toward viewer.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <thread>
#include <atomic>
#include <algorithm>
#include <cstdint>
using std::vector; using std::string; using std::map;
struct V{float x=0,y=0,z=0;};
static inline V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
static inline V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V operator*(V a,float s){return{a.x*s,a.y*s,a.z*s};}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V norm(V a){float l=len(a);return l>1e-6f?a*(1/l):V{0,1,0};}
static inline float mixf(float a,float b,float t){return a+(b-a)*t;}
static inline V mixv(V a,V b,float t){return a+(b-a)*t;}
static inline float clampf(float x,float a,float b){return x<a?a:x>b?b:x;}
static const float D2R=3.14159265f/180;
struct M{V x{1,0,0},y{0,1,0},z{0,0,1};}; // columns = axes
static inline V mul(const M&m,V p){return m.x*p.x+m.y*p.y+m.z*p.z;}
static inline V mulT(const M&m,V p){return{dot(m.x,p),dot(m.y,p),dot(m.z,p)};}
static inline M mm(const M&a,const M&b){return{mul(a,b.x),mul(a,b.y),mul(a,b.z)};}
static inline M rotZ(float d){float c=cosf(d*D2R),s=sinf(d*D2R);return{{c,s,0},{-s,c,0},{0,0,1}};}
static inline M rotY(float d){float c=cosf(d*D2R),s=sinf(d*D2R);return{{c,0,-s},{0,1,0},{s,0,c}};}
static inline M rotX(float d){float c=cosf(d*D2R),s=sinf(d*D2R);return{{1,0,0},{0,c,s},{0,-s,c}};}
// frame whose +y runs along dir; hint gives roughly +x
static inline M along(V dir,V hint={1,0,0}){V y=norm(dir);V z=cross(hint,y);if(len(z)<1e-3f)z=cross(V{0,0,1},y);z=norm(z);return{cross(y,z),y,z};}
static inline float h3(int x,int y,int z){uint32_t n=x*374761393u+y*668265263u+z*2147483647u;n=(n^(n>>13))*1274126177u;return((n^(n>>16))&0xffff)/65535.f;}
static inline float noise(V p){int X=floorf(p.x),Y=floorf(p.y),Z=floorf(p.z);float u=p.x-X,v=p.y-Y,w=p.z-Z;u=u*u*(3-2*u);v=v*v*(3-2*v);w=w*w*(3-2*w);
 float r=0;for(int i=0;i<8;i++){int a=i&1,b=i>>1&1,c=i>>2&1;r+=h3(X+a,Y+b,Z+c)*(a?u:1-u)*(b?v:1-v)*(c?w:1-w);}return r;}
static inline float fbm(V p){return noise(p)*.55f+noise(p*2.1f)*.3f+noise(p*4.3f)*.15f;}

struct Mat{vector<uint32_t> ramp;            // dark -> light, 0xRRGGBB
  float emit=0;                              // 0..1 self-lit
  std::function<float(V)> tex;               // local-space value offset (about -0.4..0.4)
  float gloss=0;                             // tight highlight
  float bias=0;
  int alt=-1;std::function<bool(V)> altf;};       // decal: where altf(local) is true, use material alt
enum PT{CONE,ELL,BOX,TORUS};
struct Prim{PT t;V c;M m;V a;float r1=0,r2=0,h=0;int mat=0;float k=0;int grp=0;bool sub=false;float disp=0,df=0;float br;V bc;float shell=0;float bias=0;};
struct Model{vector<Prim> p;int grp=0;float bias=0;
  Prim&add(Prim q){q.grp=grp;q.bias=bias;p.push_back(q);return p.back();}
  // tapered capsule from a to b
  Prim&cone(V a,V b,float r1,float r2,int mat,float k=0,float flat=1){Prim q;q.t=CONE;q.c=a;q.m=along(b-a);q.h=len(b-a);q.r1=r1;q.r2=r2;q.a={1,1,flat};q.mat=mat;q.k=k;q.bc=mixv(a,b,.5f);q.br=q.h*.5f+std::max(r1,r2)*std::max(1.f,flat);return add(q);}
  // tapered capsule with an explicit frame (for flat sheets): flat scales local z thickness
  Prim&sheet(V a,V b,float w1,float w2,float thick,V side,int mat,float k=0){Prim q;q.t=CONE;q.c=a;V y=norm(b-a);V x=norm(side-y*dot(side,y));q.m={x,y,cross(x,y)};q.h=len(b-a);q.r1=w1;q.r2=w2;q.a={1,1,thick};q.mat=mat;q.k=k;q.bc=mixv(a,b,.5f);q.br=q.h*.5f+std::max(w1,w2);return add(q);}
  Prim&ell(V c,V r,M m,int mat,float k=0){Prim q;q.t=ELL;q.c=c;q.m=m;q.a=r;q.mat=mat;q.k=k;q.bc=c;q.br=std::max(r.x,std::max(r.y,r.z));return add(q);}
  Prim&box(V c,V r,M m,int mat,float rd=.3f,float k=0){Prim q;q.t=BOX;q.c=c;q.m=m;q.a=r;q.r1=rd;q.mat=mat;q.k=k;q.bc=c;q.br=len(r)+rd;return add(q);}
  Prim&torus(V c,float R,float r,M m,int mat,float k=0){Prim q;q.t=TORUS;q.c=c;q.m=m;q.r1=R;q.r2=r;q.mat=mat;q.k=k;q.bc=c;q.br=R+r;return add(q);} // axis = local y
};
static inline float dprim(const Prim&q,V p,V&lp){V l=mulT(q.m,p-q.c);lp=l;float d;
 switch(q.t){
  case CONE:{float z=q.a.z;V s={l.x,l.y,l.z/z};float tt=clampf(s.y/std::max(q.h,1e-4f),0,1);float r=mixf(q.r1,q.r2,tt);V e={s.x,s.y-tt*q.h,s.z};d=(len(e)-r)*std::min(1.f,z);break;}
  case ELL:{V r=q.a;V a={l.x/r.x,l.y/r.y,l.z/r.z};float k0=len(a);V b={a.x/r.x,a.y/r.y,a.z/r.z};float k1=len(b);d=k1>1e-6f?k0*(k0-1)/k1:-std::min(r.x,std::min(r.y,r.z));break;}
  case BOX:{V a={fabsf(l.x)-q.a.x,fabsf(l.y)-q.a.y,fabsf(l.z)-q.a.z};V m={std::max(a.x,0.f),std::max(a.y,0.f),std::max(a.z,0.f)};d=len(m)+std::min(std::max(a.x,std::max(a.y,a.z)),0.f)-q.r1;break;}
  default:{float a=sqrtf(l.x*l.x+l.z*l.z)-q.r1;d=sqrtf(a*a+l.y*l.y)-q.r2;}
 }
 if(q.disp)d-=(fbm(l*q.df)-.5f)*q.disp*2;
 return d;}
struct Hit{int mat=-1;V lp;int grp=0;float bias=0;};
static float field(const vector<const Prim*>&L,V p,Hit*h){float d=400;for(const Prim*q:L){V lp;float e=dprim(*q,p,lp);
  if(q->sub){float k=q->k;if(k>0){float t=clampf(.5f-.5f*(d+e)/k,0,1);d=mixf(d,-e,t)+k*t*(1-t);}else d=std::max(d,-e);continue;}
  if(q->k>0){float k=q->k;float t=clampf(.5f+.5f*(d-e)/k,0,1);if(h&&t>.5f){h->mat=q->mat;h->lp=lp;h->grp=q->grp;h->bias=q->bias;}d=mixf(d,e,t)-k*t*(1-t);}
  else if(e<d){d=e;if(h){h->mat=q->mat;h->lp=lp;h->grp=q->grp;h->bias=q->bias;}}}
 return d;}
struct Frame{int w,h;vector<uint8_t> alb,nrm;}; // RGBA each; nrm.a = emission
struct Bake{int w=96,h=80;float ox=48,oy=8;float yaw=28;float pitch=0;int ss=4;float amb=.30f;V light=norm({-.35f,.8f,.55f});float outline=2.2f;float scale=1;float ao=1.1f;};
static Frame render(const Model&m0,const vector<Mat>&mats,const Bake&b){
 Frame f;f.w=b.w;f.h=b.h;f.alb.assign(b.w*b.h*4,0);f.nrm.assign(b.w*b.h*4,0);
 M view=mm(rotX(b.pitch),rotY(-b.yaw));Model m=m0;
 for(auto&q:m.p){q.c=mul(view,q.c)*b.scale;q.bc=mul(view,q.bc)*b.scale;q.m=mm(view,q.m);q.a=q.t==CONE?q.a:q.a*b.scale;q.r1*=b.scale;q.r2*=b.scale;q.h*=b.scale;q.br*=b.scale;q.k*=b.scale;q.disp*=b.scale;q.df/=b.scale;}
 int S=b.ss,n=S*S;struct Smp{int mat;V n;float v,z;int grp;};
 vector<Smp> buf(b.w*b.h*n);
 float zmin=1e9,zmax=-1e9;for(auto&q:m.p){zmin=std::min(zmin,q.bc.z-q.br-3);zmax=std::max(zmax,q.bc.z+q.br+3);}
 vector<const Prim*> L;
 for(int y=0;y<b.h;y++)for(int x=0;x<b.w;x++){float wx=x+.5f-b.ox,wy=b.h-y-.5f-b.oy;L.clear();bool any=false;
  for(auto&q:m.p){float dx=q.bc.x-wx,dy=q.bc.y-wy,R=q.br+q.k+q.disp+1.2f;if(dx*dx+dy*dy<R*R){L.push_back(&q);if(!q.sub)any=true;}}
  for(int s=0;s<n;s++){Smp&o=buf[(y*b.w+x)*n+s];o.mat=-1;if(!any)continue;
   V p={wx+((s%S)+.5f)/S-.5f,wy-(((s/S)+.5f)/S-.5f),zmax};bool hit=false;
   for(int i=0;i<90&&p.z>zmin;i++){float d=field(L,p,nullptr);if(d<.04f){hit=true;break;}p.z-=std::max(d*.8f,.05f);}
   if(!hit)continue;Hit h;field(L,p,&h);float e=.12f;
   V nn=norm({field(L,p+V{e,0,0},0)-field(L,p-V{e,0,0},0),field(L,p+V{0,e,0},0)-field(L,p-V{0,e,0},0),field(L,p+V{0,0,e},0)-field(L,p-V{0,0,e},0)});
   float ao=1;for(int i=1;i<=4;i++){float r=i*b.ao;ao-=(r-std::max(0.f,field(L,p+nn*r,0)))*.176f/b.ao/i*1.3f;}ao=clampf(ao,.15f,1);
   {const Mat&a=mats[h.mat];if(a.alt>=0&&a.altf(h.lp*(1/b.scale)))h.mat=a.alt;}
   const Mat&mt=mats[h.mat];float dif=std::max(0.f,dot(nn,b.light));float v=(b.amb+(1-b.amb)*(dif*.85f+.15f*nn.y))*mixf(.45f,1,ao)+mt.bias+h.bias;
   if(mt.tex)v+=mt.tex(h.lp*(1/b.scale));
   if(mt.gloss){V hv=norm(b.light+V{0,0,1});v+=mt.gloss*powf(std::max(0.f,dot(nn,hv)),18);}
   o={h.mat,nn,v,p.z,h.grp};}}
 vector<float> dz(b.w*b.h,-1e9);vector<int> gm(b.w*b.h,-1);
 for(int i=0;i<b.w*b.h;i++){int c=0;std::map<int,int> cnt;for(int s=0;s<n;s++){auto&o=buf[i*n+s];if(o.mat>=0){c++;cnt[o.mat]++;}}
  if(c*2<n)continue;int bm=0,bc=-1;for(auto&k:cnt)if(k.second>bc){bc=k.second;bm=k.first;}
  V nn;float v=0,z=0;int c2=0;int g=0;for(int s=0;s<n;s++){auto&o=buf[i*n+s];if(o.mat==bm){nn=nn+o.n;v+=o.v;z+=o.z;g=o.grp;c2++;}}
  nn=norm(nn);v/=c2;z/=c2;dz[i]=z;gm[i]=g;const Mat&mt=mats[bm];int N=mt.ramp.size();int k=clampf(floorf(v*N),0,N-1);uint32_t col=mt.ramp[k];
  f.alb[i*4]=col>>16;f.alb[i*4+1]=col>>8&255;f.alb[i*4+2]=col&255;f.alb[i*4+3]=255;
  f.nrm[i*4]=(nn.x*.5f+.5f)*255;f.nrm[i*4+1]=(nn.y*.5f+.5f)*255;f.nrm[i*4+2]=(nn.z*.5f+.5f)*255;f.nrm[i*4+3]=mt.emit*255;}
 // interior contour: darken pixels sitting well behind a neighbour
 if(b.outline>0){auto alb=f.alb;for(int y=0;y<b.h;y++)for(int x=0;x<b.w;x++){int i=y*b.w+x;if(!f.alb[i*4+3]||f.nrm[i*4+3])continue;bool e=false;
   const int D[4][2]={{1,0},{-1,0},{0,1},{0,-1}};for(auto&d:D){int X=x+d[0],Y=y+d[1];if(X<0||Y<0||X>=b.w||Y>=b.h)continue;int j=Y*b.w+X;if(gm[j]>=0&&gm[j]!=gm[i]&&dz[j]-dz[i]>b.outline)e=true;}
   if(e)for(int c=0;c<3;c++)f.alb[i*4+c]=alb[i*4+c]*.42f;}}
 return f;}
// ---- keyframed pose tracks ----
typedef map<string,float> Pose;
struct Key{float t;Pose p;};
struct Anim{string name;int frames;float fps;bool loop;vector<Key> keys;Pose base;};
static float ease(float t){return t*t*(3-2*t);}
static Pose sample(const Anim&a,float t){ // t in 0..1 ; Catmull-free smooth interpolation per channel
 Pose o=a.base;map<string,vector<std::pair<float,float>>> tr;for(auto&k:a.keys)for(auto&c:k.p)tr[c.first].push_back({k.t,c.second});
 for(auto&c:tr){auto&v=c.second;if(a.loop&&v.size()>1){ // wrap
    if(v.back().first<1)v.push_back({1+v.front().first,v.front().second});if(v.front().first>0)v.insert(v.begin(),{v[v.size()-2].first-1,v[v.size()-2].second});}
  if(t<=v.front().first){o[c.first]=v.front().second;continue;}if(t>=v.back().first){o[c.first]=v.back().second;continue;}
  for(size_t i=0;i+1<v.size();i++)if(t>=v[i].first&&t<=v[i+1].first){float d=v[i+1].first-v[i].first;o[c.first]=mixf(v[i].second,v[i+1].second,d>1e-5f?ease((t-v[i].first)/d):1);break;}}
 return o;}
// spring chain for cloth/hair: N points, first pinned
struct Chain{vector<V> p,q;float seg;Chain(){}Chain(V a,int n,float s,V dir={0,-1,0}):seg(s){for(int i=0;i<n;i++){p.push_back(a+dir*(s*i));}q=p;}
 void step(V anchor,V wind,float grav=.5f,float damp=.86f,float floor=-1e9,int it=1,std::function<void(int,V&)> col=nullptr){for(int k=0;k<it;k++){for(size_t i=1;i<p.size();i++){V v=(p[i]-q[i])*damp;q[i]=p[i];p[i]=p[i]+v+V{0,-grav,0}+wind*((float)i/p.size());}
  p[0]=anchor;for(int j=0;j<6;j++){p[0]=anchor;for(size_t i=1;i<p.size();i++){V d=p[i]-p[i-1];float l=len(d);V c=d*((l-seg)/std::max(l,1e-4f));if(i>1){p[i-1]=p[i-1]+c*.5f;p[i]=p[i]-c*.5f;}else p[i]=p[i]-c;if(p[i].y<floor)p[i].y=floor;if(col)col(i,p[i]);}}}}
};
// two-bone IK in a plane; bend>0 bends toward +x for knees
static V ik(V a,V b,float l1,float l2,V pole){V d=b-a;float L=clampf(len(d),.01f,(l1+l2)*.999f);V u=norm(d);float x=(l1*l1-l2*l2+L*L)/(2*L);float h=sqrtf(std::max(0.f,l1*l1-x*x));V pp=norm(pole-u*dot(pole,u));return a+u*x+pp*h;}
static V ikEnd(V a,V b,float l1,float l2){V d=b-a;float L=len(d);return L>(l1+l2)*.999f?a+norm(d)*((l1+l2)*.999f):b;}
// ---- atlas ----
struct Out{string name;float fps;bool loop;vector<Frame> fr;};
void savePNG(const char*fn,int w,int h,const uint8_t*d);
struct Sheet{string id;Bake b;vector<Out> an;};
static void writeSheet(const Sheet&s,const string&dir){ // trims every frame, shelf-packs, writes <id>.png <id>_n.png <id>.json
 struct R{int a,f,x0,y0,w,h,X,Y;};vector<R> rs;for(size_t a=0;a<s.an.size();a++)for(size_t k=0;k<s.an[a].fr.size();k++){auto&f=s.an[a].fr[k];int x0=f.w,y0=f.h,x1=-1,y1=-1;for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++)if(f.alb[(y*f.w+x)*4+3]){x0=std::min(x0,x);x1=std::max(x1,x);y0=std::min(y0,y);y1=std::max(y1,y);}if(x1<0){x0=y0=0;x1=y1=0;}rs.push_back({(int)a,(int)k,x0,y0,x1-x0+1,y1-y0+1,0,0});}
 vector<R*> o;long area=0;int mw=0;for(auto&r:rs){o.push_back(&r);area+=(r.w+2)*(r.h+2);mw=std::max(mw,r.w+2);}std::sort(o.begin(),o.end(),[](R*a,R*b){return a->h>b->h;});
 int W=64;while(W<mw||(long)W*W<area)W*=2;if(W>4096)W=4096;int X=0,Y=0,rh=0;for(R*r:o){if(X+r->w+2>W){X=0;Y+=rh;rh=0;}r->X=X+1;r->Y=Y+1;X+=r->w+2;rh=std::max(rh,r->h+2);}int H=(Y+rh+3)&~3;
 vector<uint8_t> A(W*H*4,0),N(W*H*4,0);for(auto&r:rs){auto&f=s.an[r.a].fr[r.f];for(int y=0;y<r.h;y++){memcpy(&A[((r.Y+y)*W+r.X)*4],&f.alb[((r.y0+y)*f.w+r.x0)*4],r.w*4);memcpy(&N[((r.Y+y)*W+r.X)*4],&f.nrm[((r.y0+y)*f.w+r.x0)*4],r.w*4);}}
 // normal sheet must stay opaque in RGB: store emission in a third sheet-free way -> alpha 255-emit/2 ; readers use (1-a)*2
 for(size_t i=0;i<N.size();i+=4)N[i+3]=A[i+3]?255-N[i+3]/2:255;
 savePNG((dir+"/"+s.id+".png").c_str(),W,H,A.data());savePNG((dir+"/"+s.id+"_n.png").c_str(),W,H,N.data());
 FILE*j=fopen((dir+"/"+s.id+".json").c_str(),"w");fprintf(j,"{\"w\":%d,\"h\":%d,\"anims\":{",W,H);size_t i=0;for(size_t a=0;a<s.an.size();a++){fprintf(j,"%s\"%s\":{\"fps\":%g,\"loop\":%s,\"f\":[",a?",":"",s.an[a].name.c_str(),s.an[a].fps,s.an[a].loop?"true":"false");
  for(size_t k=0;k<s.an[a].fr.size();k++,i++){auto&r=rs[i];/* x,y,w,h, offset of left/top from the ground origin */fprintf(j,"%s[%d,%d,%d,%d,%d,%d]",k?",":"",r.X,r.Y,r.w,r.h,(int)(r.x0-s.b.ox),(int)(r.y0-(s.b.h-s.b.oy)));}fprintf(j,"]}");}fprintf(j,"}}");fclose(j);
 printf("%s: %zu anims %zu frames %dx%d\n",s.id.c_str(),s.an.size(),rs.size(),W,H);}
template<class F> static void parallel(int n,F f){int T=std::max(1u,std::thread::hardware_concurrency());std::atomic<int> i{0};vector<std::thread> t;for(int k=0;k<T;k++)t.emplace_back([&]{int j;while((j=i++)<n)f(j);});for(auto&x:t)x.join();}
