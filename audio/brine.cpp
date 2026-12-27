#include "syn.hpp"
typedef function<float(float)> Fn;static Fn C(float v){return [v](float){return v;};}
static Fn env(vector<std::pair<float,float>> p){return [p](float t){if(t<=p[0].first)return p[0].second;for(size_t i=1;i<p.size();i++)if(t<=p[i].first){float u=(t-p[i-1].first)/(p[i].first-p[i-1].first);u=u*u*(3-2*u);return mixf(p[i-1].second,p[i].second,u);}return p.back().second;};}
static Buf room(const Buf&b,float t60,float wet,float size=.6f,float extra=-1,float damp=.4f){int n=b.size()+S(extra<0?t60*.8f:extra);Bus x(n);for(size_t i=0;i<b.size();i++)x.L[i]=x.R[i]=b[i];Bus r=reverb(x,t60,size,damp,.004f,150,false);Buf o(n);for(int i=0;i<n;i++)o[i]=x.L[i]+(r.L[i]+r.R[i])*wet;return o;}
static Buf nz(float dur,Fn f,float q,Fn a,int mode=0,float dr=1){int n=S(dur);Buf b(n);SVF s;for(int i=0;i<n;i++){float t=i/SR;s.t(rn(),f(t),q);b[i]=tanhf((mode==0?s.bp:mode==1?s.lp:s.hp)*dr)*a(t);}return b;}
static Fn dec(float r,float a=.0008f){return [=](float t){return std::min(1.f,t/a)*expf(-t*r);};}
static Buf osc(float dur,Fn f,Fn a,float dr=1,int w=0){int n=S(dur);Buf b(n);float p=0;Saw s;for(int i=0;i<n;i++){float t=i/SR;p+=f(t)/SR;p-=floorf(p);float x=w==0?sinf(TAU*p):w==1?s(f(t)):s.sq(f(t),.5f);b[i]=tanhf(x*dr)*a(t);}return b;}
static void L(Buf&a,Buf b,float t=0,float g=1){addb(a,b,t,g);}
static void sat(Buf&b,float g){for(auto&x:b)x=tanhf(x*g);}
// crumbs: many tiny modal/noise grains
static Buf grains(float dur,int n,float f0,float f1,float len,Fn dens,float tone=.5f){Buf b(S(dur+len*2),0);for(int i=0;i<n;i++){float t=rnd()*dur;if(rnd()>dens(t))continue;float f=f0*powf(f1/f0,rnd()),l=len*(.3f+rnd());float a=powf(rnd(),2)*.9f+.1f;Buf g=nz(l*3,C(f),2.5f,dec(1.6f/l),0,1);if(tone>0)L(g,osc(l*3,C(f*1.1f),dec(1.8f/l)),0,tone);L(b,g,t,a);}return b;}
// ---- throat: glottal pulse with subharmonics, roughness and breath through moving formants ----
struct Th{float dur;Fn f0,amp;Fn vow;float size=1,rough=.4f,rf=38,breath=.25f,subh=.4f,dr=3,jit=.03f;float hi=6500;};
static Buf throat(const Th&h){int n=S(h.dur);Buf b(n);SVF F[5],nb;Saw s,s2,s3;float j=0,j2=0,rp=0,rn2=.5f;float w=rnd()*9;for(int i=0;i<n;i++){float t=i/SR;j+=(rn()-j)*.004f;j2+=(rn()-j2)*.0009f;float f=h.f0(t)*(1+j*h.jit*14+j2*h.jit*22);rp+=h.rf*(1+j2*6)/SR;rn2+=(rnd()-rn2)*.02f;float am=1-h.rough*clampf(.5f+.5f*sinf(TAU*rp+w)+(rn2-.5f)*2.5f,0,1);float x=s(f)*.7f+s2(f*.5f)*h.subh+s3(f*1.007f)*.35f;x=tanhf(x*1.5f)*am+rn()*h.breath*(.5f+.5f*am);float v=clampf(h.vow(t),0,4.999f);int k=(int)v;float u=v-k,y=0;static const float g[5]={1,.85f,.5f,.32f,.2f};static const int seq[6]={2,5,1,0,3,4};for(int m=0;m<5;m++){F[m].t(x,mixf(VOW[seq[k]][m],VOW[seq[std::min(5,k+1)]][m],u)*h.size,4.5f+m);y+=F[m].bp*g[m];}y+=x*.10f;b[i]=y*sqrtf(h.amp(t));}
 for(int i=0;i<n;i++)b[i]=tanhf(b[i]*h.dr)*powf(h.amp(i/SR),.9f);flt(b,HP(70));flt(b,LP(h.hi));norm1(b,.9f);fades(b,.004f,.02f);return b;}// vowel order: 0 oo 1 oh 2 aw 3 ah 4 eh 5 ee
static Fn hump(float d,float a=.08f,float r=.4f){return [=](float t){return clampf(t/a,0,1)*clampf((d-t)/(d*r),0,1);};}
static string pend;static std::map<string,vector<string>> MF;static vector<string> order;struct G{float g;bool l;};static std::map<string,G> MG;
static void out(const string&name,Buf b,float gain=1,bool loop=false,int var=0,float pk=.89f){ // trim, fade, write
 if(!loop){float p=peak(b);size_t a=0,z=b.size();while(a<z&&fabsf(b[a])<p*.004f)a++;while(z>a+100&&fabsf(b[z-1])<p*.0025f)z--;b=Buf(b.begin()+a,b.begin()+z);fades(b,.0006f,.012f);}norm1(b,pk);string f=name+(var?std::to_string(var):"");
 if(loop){int N=b.size(),P=S(.12f);Buf c;for(int i=-P;i<N+P;i++)c.push_back(b[(i+N)%N]);FILE*q=fopen(("wav/s_"+f+".len").c_str(),"w");fprintf(q,"%.9f",N/(double)SR);fclose(q);b=c;}
 wav("wav/s_"+f+".wav",b,0);if(!MG.count(name)){order.push_back(name);MG[name]={gain,loop};}MF[name].push_back(f);}
static Buf lp(Buf b,float x=.25f){int X=S(x),N=b.size()-X;Buf o(b.begin(),b.begin()+N);for(int i=0;i<X;i++){float u=(float)i/X;o[i]=b[i]*sqrtf(u)+b[N+i]*sqrtf(1-u);}return o;}
static Buf gun(float body,float len,float bright,float dist){Buf b;L(b,nz(.03f,C(5200*bright),.7f,dec(170,.0002f),0,3),0,1.0f);L(b,osc(.35f,[=](float t){return body*(1+3.2f*expf(-t*70));},dec(15),2.5f),0,1.1f);L(b,nz(len,[=](float t){return 350+4200*bright*expf(-t*22);},.8f,dec(3.2f/len),1,3.f),0,1.25f);L(b,nz(.12f,C(1400),1.4f,dec(38),0,2.5f),.001f,.7f);sat(b,dist);return b;}
static Buf cloth(float d,float f,float a=1){return nz(d,[=](float t){return f*(1+.8f*sinf(3.14f*t/d));},1.f,[=](float t){float u=t/d;return a*powf(sinf(3.1416f*std::min(1.f,u)),1.5f);},0);}
static Buf wet(float d,int n,float f0=250,float f1=2600){Buf b(S(d),0);for(int i=0;i<n;i++){float t=rnd()*rnd()*d*.8f,f=f0*powf(f1/f0,rnd()),l=.02f+rnd()*.05f;float up=.6f+rnd()*1.8f;L(b,osc(l*2,[=](float x){return f*(1+up*x/l);},dec(2.2f/l,.003f)),t,.12f+.35f*rnd());L(b,nz(l*2,[=](float x){return f*2*(1+up*x/l);},3,dec(2/l,.002f)),t,.4f*rnd()+.1f);}return b;}
static Buf whoosh(float d,float f,float q,float pk=.45f){Buf b=nz(d,[=](float t){float u=t/d;return f*(.35f+1.3f*expf(-powf((u-pk)*3.2f,2)));},q,[=](float t){float u=t/d;return u<pk?powf(u/pk,2.2f):powf((1-u)/(1-pk),1.6f);},0);L(b,nz(d,[=](float t){float u=t/d;return f*2.6f*(.5f+expf(-powf((u-pk)*4,2)));},1.2f,[=](float t){float u=t/d;return .5f*expf(-powf((u-pk)*6,2));}),0,.6f);return b;}
int main(){RS=7071;
 auto splash=[&](float d,float f,int n,float g){Buf b=nz(d,[=](float t){return f*(1+2.2f*expf(-t*9));},.9f,[=](float t){return std::min(1.f,t/.006f)*expf(-t*5/d);},1,2.2f);L(b,nz(d,[=](float t){return 5200-2600*t/d;},1.2f,[=](float t){return .5f*std::min(1.f,t/.03f)*expf(-t*7/d);},0),0,.7f);L(b,wet(d,n,300,2600),.05f,.9f);return b;};
 for(int v=1;v<=3;v++)out("splash",room(splash(.55f,520+v*90,16,1),1.2f,.18f,.9f),.7f,false,v);
 for(int v=1;v<=3;v++){Buf b=splash(.2f,900+v*120,7,1);out("wade",room(b,.8f,.12f,.5f),.35f,false,v);}
 for(int v=1;v<=2;v++){Buf b=wet(.8f,26,160,900);flt(b,LP(1500));out("bubble",b,.5f,false,v);}
 {Buf b=nz(6.4f,[](float t){return 170+60*sinf(t*1.3f)+40*sinf(t*2.9f);},1.4f,C(1),1,2);L(b,nz(6.4f,C(420),3,[](float t){return .12f+.1f*sinf(t*.98f);},0),0,.6f);Buf w=wet(6.4f,30,120,500);flt(w,LP(800));L(b,w,0,.35f);out("underwater",lp(b,.4f),.6f,true);}
 {Buf b=nz(7.4f,[](float t){return 700+180*sinf(t*.85f);},.8f,[](float t){float u=.5f+.5f*sinf(TAU*t/3.5f);return .15f+.6f*u*u;},0,1.5f);Buf w=wet(7.4f,60,500,2400);L(b,w,0,.5f);out("lapping",lp(b,.4f),.5f,true);}
 {Buf b(S(4.5f),0);L(b,bell(146,4.3f,1.2f),0,1);L(b,bell(98,4.3f,1),0,.6f);L(b,clank(420,.3f,10,1.3f,5),0,.35f);out("bell_toll",room(b,3.4f,.35f,1.6f),1);}
 for(int v=1;v<=2;v++){Buf b=grains(.5f,46,1800,9000,.03f,[](float t){return expf(-t*7);},.9f);L(b,nz(.05f,C(5200),.7f,dec(80),0,2),0,.8f);out("glass",room(b,.7f,.15f,.5f),.7f,false,v);}
 for(int v=1;v<=2;v++){Buf b=throat({1.25f,env({{0,420.f+v*60},{.4f,760.f+v*40},{1.25f,390}}),hump(1.25f,.12f,.5f),env({{0,1},{.4f,3.4f},{1.25f,.6f}}),1.22f,.25f,40,.5f,.15f,2.4f,.05f,8000});out("wail",room(b,2.2f,.4f,1.6f),.75f,false,v);}
 {Buf b=throat({.9f,env({{0,620},{.3f,900},{.9f,680}}),hump(.9f,.06f,.5f),C(5),1.45f,.1f,60,.35f,.05f,2,.03f,9000});L(b,bell(1320,.8f),0,.25f);out("cherub_sing",room(b,1.4f,.3f,1),.55f);}
 for(int v=1;v<=2;v++){Buf b=throat({1.f,env({{0,70.f+v*8},{.4f,96},{1.f,58}}),hump(1.f,.12f,.45f),env({{0,1},{1,.2f}}),.88f,.75f,24,.8f,.7f,3.2f,.08f,3200});L(b,wet(1,30,140,900),0,.8f);flt(b,LP(2600));out("gurgle",b,.7f,false,v);}
 {Buf b=whoosh(.42f,900,1.6f,.5f);L(b,grains(.4f,26,2200,5200,.02f,C(1),.9f),0,.25f);L(b,nz(.42f,C(700),.8f,hump(.42f,.1f,.6f),1,2),0,.4f);out("censer",b,.6f);}
 {Buf b=throat({2.6f,env({{0,170},{.6f,260},{1.3f,640},{1.9f,600},{2.6f,150}}),hump(2.6f,.3f,.45f),env({{0,.3f},{.9f,1.6f},{1.4f,4},{2.6f,1}}),1.12f,.45f,36,.8f,.35f,3,.06f,7500});L(b,throat({2.6f,env({{0,85},{1.2f,130},{2.6f,70}}),hump(2.6f,.3f,.5f),C(1.2f),.85f,.6f,28,.7f,.6f,3,.06f,4000}),0,.5f);L(b,bell(98,2.6f),.1f,.35f);out("boss_roar_mother",room(b,3,.45f,2.2f),.95f);}
 {Buf b=nz(2.2f,[](float t){return 160+700*powf(t/2.2f,2);},.9f,[](float t){return powf(std::min(1.f,t/1.7f),1.5f)*(t>1.8f?std::max(0.f,(2.2f-t)/.4f):1);},1,3);L(b,wet(2.2f,60,200,1800),.1f,.8f);out("flood",room(b,1.8f,.25f,1),.9f);}
 {Buf b=clank(3100,.35f,10,1.4f,33);L(b,tones({1174,1760},.35f,.02f),.04f,.5f);out("charm",room(b,1.2f,.25f,.9f),.6f);}
 FILE*f=fopen("wav/brine.txt","w");for(auto&n:order){fprintf(f,"%s %g %d",n.c_str(),MG[n].g,MG[n].l);for(auto&x:MF[n])fprintf(f," %s",x.c_str());fprintf(f,"\n");}fclose(f);printf("%zu sfx\n",order.size());}
