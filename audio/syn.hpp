#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <functional>
#include <algorithm>
#include <sstream>
#include <map>
using std::vector;using std::string;using std::function;
typedef vector<float> Buf;
static const float SR=44100;static const float TAU=6.2831853f;
static uint32_t RS=12345;static inline float rnd(){RS=RS*1664525u+1013904223u;return (RS>>8)/16777216.f;}static inline float rn(){return rnd()*2-1;}
static inline float mtof(float m){return 440*powf(2,(m-69)/12);}
static inline float clampf(float x,float a,float b){return x<a?a:x>b?b:x;}static inline float mixf(float a,float b,float t){return a+(b-a)*t;}
static inline float db(float d){return powf(10,d/20);}
struct Bq{float b0=1,b1=0,b2=0,a1=0,a2=0,x1=0,x2=0,y1=0,y2=0;float operator()(float x){float y=b0*x+b1*x1+b2*x2-a1*y1-a2*y2;x2=x1;x1=x;y2=y1;y1=y+1e-20f;return y;}
 void set(float B0,float B1,float B2,float A0,float A1,float A2){b0=B0/A0;b1=B1/A0;b2=B2/A0;a1=A1/A0;a2=A2/A0;}};
static Bq LP(float f,float q=.707f,float sr=SR){Bq b;float w=TAU*f/sr,c=cosf(w),a=sinf(w)/(2*q);b.set((1-c)/2,1-c,(1-c)/2,1+a,-2*c,1-a);return b;}
static Bq HP(float f,float q=.707f,float sr=SR){Bq b;float w=TAU*f/sr,c=cosf(w),a=sinf(w)/(2*q);b.set((1+c)/2,-(1+c),(1+c)/2,1+a,-2*c,1-a);return b;}
static Bq BP(float f,float q,float sr=SR){Bq b;float w=TAU*f/sr,c=cosf(w),a=sinf(w)/(2*q);b.set(a,0,-a,1+a,-2*c,1-a);return b;}
static Bq PK(float f,float q,float g,float sr=SR){Bq b;float A=powf(10,g/40),w=TAU*f/sr,c=cosf(w),a=sinf(w)/(2*q);b.set(1+a*A,-2*c,1-a*A,1+a/A,-2*c,1-a/A);return b;}
static Bq HS(float f,float g,float sr=SR){Bq b;float A=powf(10,g/40),w=TAU*f/sr,c=cosf(w),a=sinf(w)/2*1.414f,s=2*sqrtf(A)*a;b.set(A*((A+1)+(A-1)*c+s),-2*A*((A-1)+(A+1)*c),A*((A+1)+(A-1)*c-s),(A+1)-(A-1)*c+s,2*((A-1)-(A+1)*c),(A+1)-(A-1)*c-s);return b;}
struct SVF{float s1=0,s2=0,lp=0,bp=0,hp=0;void t(float x,float f,float q){float g=tanf(3.14159f*clampf(f,10,SR*.45f)/SR),k=1/q,a=1/(1+g*(g+k));hp=(x-(g+k)*s1-s2)*a;bp=g*hp+s1;lp=g*bp+s2;s1=g*hp+bp;s2=g*bp+lp;}};
static void flt(Buf&b,Bq q){for(auto&x:b)x=q(x);}
static inline float blep(float t,float dt){if(t<dt){t/=dt;return t+t-t*t-1;}if(t>1-dt){t=(t-1)/dt;return t*t+t+t+1;}return 0;}
struct Saw{float p=0;Saw(){p=rnd();}float operator()(float f){float d=f/SR;p+=d;if(p>=1)p-=1;return 2*p-1-blep(p,d);}float sq(float f,float w=.5f){float d=f/SR;p+=d;if(p>=1)p-=1;float q=p+1-w;if(q>=1)q-=1;return (p<w?1.f:-1.f)+blep(p,d)-blep(q,d);}};
static inline int S(float s){return (int)(s*SR+.5f);}
static void fades(Buf&b,float in,float out){int n=b.size(),a=S(in),r=S(out);for(int i=0;i<a&&i<n;i++)b[i]*=(float)i/a;for(int i=0;i<r&&i<n;i++)b[n-1-i]*=(float)i/r;}
static void gainb(Buf&b,float g){for(auto&x:b)x*=g;}
static float peak(const Buf&b){float p=0;for(float x:b)p=std::max(p,fabsf(x));return p;}
static void norm1(Buf&b,float t=.95f){float p=peak(b);if(p>0)gainb(b,t/p);}
static void addb(Buf&a,const Buf&b,float t,float g=1){int o=S(t);if((int)a.size()<o+(int)b.size())a.resize(o+b.size(),0);for(size_t i=0;i<b.size();i++)a[o+i]+=b[i]*g;}
static Buf rev(Buf b){std::reverse(b.begin(),b.end());return b;}
// ---- plucked string ----
struct Str{float T60=5,bright=.55f,damp=.35f,pick=.13f;function<float(float)> bend;};// bend: semitone offset over time
static Buf pluck(float f,float dur,Str o={}){int n=S(dur);Buf out(n);int M=4096;vector<float> d(M,0);int P=(int)(SR/f);Buf ex(P+2);float l=0;for(auto&x:ex){l+=((rn())-l)*mixf(.12f,1,o.bright);x=l;}float m=0;for(auto x:ex)m+=x;m/=ex.size();for(auto&x:ex)x-=m;
 Buf e2=ex;int pp=std::max(1,(int)(P*o.pick));for(int i=0;i<(int)ex.size();i++)e2[i]=ex[i]-ex[(i+ex.size()-pp)%ex.size()]*.9f;norm1(e2,1);
 int w=0;float y1=0,a=o.damp;float dl=a/(1-a);Bq dc=HP(25);for(int i=0;i<n;i++){float t=i/SR;float ff=o.bend?f*powf(2,o.bend(t)/12):f;float D=SR/ff-dl;float rp=w-D;while(rp<0)rp+=M;int k=(int)rp;float u=rp-k;float A=d[(k+M-1)%M],B=d[k%M],C=d[(k+1)%M],E=d[(k+2)%M];
   if(D<3){A=B;}float v=((((E-A)*(1/6.f)+(B-C)*.5f)*u+(A+C)*.5f-B)*u+(C-A*(1/3.f)-B*.5f-E*(1/6.f)))*u+B;
   y1=(1-a)*v+a*y1;float g=powf(10,-3/(ff*o.T60));float x=y1*g+(i<(int)e2.size()?e2[i]:0);d[w]=x;w=(w+1)%M;out[i]=dc(x);}
 fades(out,.0005f,std::min(.02f,dur*.2f));return out;}
// ---- amp + cab ----
static void cab(Buf&b,int v=0){float k=v?1.05f:1;Bq q[]={HP(78),PK(115*k,1.1f,3.5f),PK(420*k,.9f,-4.5f),PK(1500*k,1.f,1.5f),PK(2700*k,1.3f,5.f),PK(3900*k,2.5f,-3),LP(5200*k,.8f),LP(5600*k,.65f),LP(9000)};Buf c=b;for(auto&f:q)flt(c,f);int d1=17+v*3,d2=41+v*5,d3=97-v*7;for(size_t i=0;i<b.size();i++)b[i]=c[i]+(i>=(size_t)d1?c[i-d1]*.22f:0)-(i>=(size_t)d2?c[i-d2]*.13f:0)+(i>=(size_t)d3?c[i-d3]*.08f:0);}
static void amp(Buf&b,float gain,int v=0,float tight=130,bool docab=true){const int O=4;float R=SR*O;Bq h1=HP(tight),h2=HP(tight*.6f),ts=PK(740,.6f,7);Bq u[4]={LP(17000,.51f,R),LP(17000,.6f,R),LP(17000,.9f,R),LP(17000,2.56f,R)},dn[4]={u[0],u[1],u[2],u[3]};Bq c1=HP(60,.7f,R),l1=LP(9500,.7f,R),c2=HP(90,.7f,R),l2=LP(8000,.7f,R),tm=PK(650,.7f,-5,R),tb=PK(3200,.7f,3,R);
 for(auto&x:b){float y=ts(h2(h1(x)));float o=0;for(int k=0;k<O;k++){float z=k?0:y*O;for(auto&q:u)z=q(z);z=tanhf(z*gain*.9f);z=l1(c1(z));z=z*gain*.55f;z=z>0?tanhf(z+.12f)-.119f:tanhf(z*.85f+.12f)-.119f;z=l2(c2(z));z=tanhf(z*2.6f);z=tb(tm(z));z=tanhf(z*1.3f)*.8f;for(auto&q:dn)z=q(z);o=z;}x=o;}
 if(docab)cab(b,v);}
// ---- stereo loop bus ----
struct Bus{Buf L,R;Bus(int n=0):L(n,0),R(n,0){}int n()const{return L.size();}
 void add(const Buf&b,float t,float g=1,float pan=0){int N=n();long o=(long)floor(t*SR+.5);float gl=g*cosf((pan+1)*.785398f)*1.2f,gr=g*sinf((pan+1)*.785398f)*1.2f;o=((o%N)+N)%N;for(size_t i=0;i<b.size();i++){L[o]+=b[i]*gl;R[o]+=b[i]*gr;if(++o>=N)o=0;}}
 void add2(const Buf&l,const Buf&r,float t,float g=1){int N=n();long o=(long)floor(t*SR+.5);o=((o%N)+N)%N;for(size_t i=0;i<l.size();i++){L[o]+=l[i]*g;R[o]+=r[i]*g;if(++o>=N)o=0;}}
 void mix(const Bus&b,float g=1){for(int i=0;i<n();i++){L[i]+=b.L[i]*g;R[i]+=b.R[i]*g;}}
 void fx(function<void(Buf&)> f){for(Buf*p:{&L,&R}){Buf t(*p);t.insert(t.end(),p->begin(),p->end());f(t);std::copy(t.begin()+n(),t.end(),p->begin());}}
 void eq(vector<Bq> q){fx([&](Buf&b){for(auto&f:q)flt(b,f);});}
 void drive(float g){for(auto&x:L)x=tanhf(x*g);for(auto&x:R)x=tanhf(x*g);}};
// FDN reverb, wraps the tail around the loop
static Bus reverb(const Bus&in,float t60,float size=1,float damp=.35f,float pre=.02f,float lowcut=180,bool wrap=true){int N=in.n();Bus out(N);static const int BL[8]={1123,1361,1583,1811,2053,2333,2677,3001};vector<vector<float>> d(8);int len[8],ix[8]={0};float g[8],lp[8]={0};for(int i=0;i<8;i++){len[i]=(int)(BL[i]*size)|1;d[i].assign(len[i],0);g[i]=powf(10,-3*len[i]/SR/t60);}
 struct AP{vector<float> b;int i=0;float g=.65f;float operator()(float x){float y=b[i]-g*x;b[i]=x+g*y;if(++i>=(int)b.size())i=0;return y;}};AP a[2][4];int al[4]={142,379,107,277};for(int c=0;c<2;c++)for(int k=0;k<4;k++)a[c][k].b.assign(al[k]*(.7f+.3f*size)+c*13,0);Bq h[2]={HP(lowcut),HP(lowcut)};int pd=S(pre);
 for(int p=wrap?0:1;p<2;p++)for(int i=0;i<N;i++){int j=i-pd;float l,r;if(j<0){if(wrap){j+=N;l=in.L[j];r=in.R[j];}else l=r=0;}else{l=in.L[j];r=in.R[j];}l=h[0](l);r=h[1](r);for(int k=0;k<4;k++){l=a[0][k](l);r=a[1][k](r);}
  float o[8],s=0;for(int k=0;k<8;k++){float v=d[k][ix[k]];lp[k]+=(v-lp[k])*(1-damp);o[k]=lp[k]*g[k];s+=o[k];}s*=.25f;for(int k=0;k<8;k++){d[k][ix[k]]=o[k]-s+((k&1)?r:l)*.5f;if(++ix[k]>=len[k])ix[k]=0;}
  if(p){out.L[i]=(o[0]-o[2]+o[4]-o[6])*.7f+ (o[1]-o[5])*.2f;out.R[i]=(o[1]-o[3]+o[5]-o[7])*.7f+(o[2]-o[6])*.2f;}}
 return out;}
static Bus delay(const Bus&in,float tl,float tr,float fb,float lpf=2600){int N=in.n();Bus o(N);int a=S(tl),b=S(tr);Bq q1=LP(lpf),q2=LP(lpf),h1=HP(200),h2=HP(200);for(int p=0;p<3;p++)for(int i=0;i<N;i++){int j=(i-a+N)%N,k=(i-b+N)%N;float l=h1(q1(in.L[j]+o.R[j]*fb)),r=h2(q2(in.R[k]+o.L[k]*fb));o.L[i]=l;o.R[i]=r;}return o;}
// ---- loudness + master ----
static float lufs(const Bus&b){Bq k1[2]={HS(1500,4),HS(1500,4)},k2[2]={HP(38,.5f),HP(38,.5f)};int N=b.n(),H=S(.1f);vector<float> e;float s=0;int c=0;for(int i=0;i<N;i++){float l=k2[0](k1[0](b.L[i])),r=k2[1](k1[1](b.R[i]));s+=l*l+r*r;if(++c==H){e.push_back(s/H);s=0;c=0;}}
 vector<float> m;for(size_t i=0;i+4<=e.size();i++)m.push_back((e[i]+e[i+1]+e[i+2]+e[i+3])/4);auto L=[](float x){return -.691f+10*log10f(x+1e-12f);};double a=0;int n=0;for(float x:m)if(L(x)>-70){a+=x;n++;}float g=L(a/std::max(n,1))-10;a=0;n=0;for(float x:m)if(L(x)>g){a+=x;n++;}return L(a/std::max(n,1));}
static void comp(Bus&b,float thr,float ratio,float att,float rel){int N=b.n();float e=0,ca=expf(-1/(att*SR)),cr=expf(-1/(rel*SR));Bq sc=HP(110);for(int p=0;p<2;p++)for(int i=0;i<N;i++){float x=fabsf(sc(.5f*(b.L[i]+b.R[i])));x=std::max(x,.0001f);e=x>e?mixf(x,e,ca):mixf(x,e,cr);if(p){float o=20*log10f(e)-thr;float g=o>0?db(-o*(1-1/ratio)):1;b.L[i]*=g;b.R[i]*=g;}}}
static void limiter(Bus&b,float ceil,bool wrap=true){int N=b.n(),A=S(.004f);Buf g(N,1);for(int i=0;i<N;i++){float p=std::max(fabsf(b.L[i]),fabsf(b.R[i]));if(p>ceil)g[i]=ceil/p;}
 Buf m(N,1);for(int i=0;i<N;i++)if(g[i]<1)for(int k=-A;k<=A;k++){int j=i+k;if(j<0||j>=N){if(!wrap)continue;j=(j+N)%N;}m[j]=std::min(m[j],g[i]);}
 float r=1,cr=expf(-1/(.09f*SR));Buf s(N);for(int p=0;p<2;p++)for(int i=0;i<N;i++){r=m[i]<r?m[i]:mixf(m[i],r,cr);s[i]=r;}
 // moving average over A keeps it click-free and still under the ceiling
 double a=0;for(int k=0;k<A;k++)a+=s[wrap?(N-A+k)%N:0];for(int i=0;i<N;i++){int j=i-A;a+=s[i]-s[j<0?(wrap?j+N:0):j];int c=i-A/2;(void)c;m[i]=a/A;}
 for(int i=0;i<N;i++){int j=i+A/2;if(j>=N)j=wrap?j-N:N-1;b.L[i]=clampf(b.L[i]*m[j],-ceil,ceil);b.R[i]=clampf(b.R[i]*m[j],-ceil,ceil);}}
static void wav(const string&fn,const Buf&l,const Buf*r){int n=l.size(),c=r?2:1;FILE*f=fopen(fn.c_str(),"wb");auto u=[&](uint32_t v,int k){fwrite(&v,k,1,f);};fwrite("RIFF",1,4,f);u(36+n*c*2,4);fwrite("WAVEfmt ",1,8,f);u(16,4);u(1,2);u(c,2);u(SR,4);u(SR*c*2,4);u(c*2,2);u(16,2);fwrite("data",1,4,f);u(n*c*2,4);vector<int16_t> o(n*c);for(int i=0;i<n;i++){o[i*c]=clampf(l[i]*32767+rn()*.5f,-32767,32767);if(r)o[i*c+1]=clampf((*r)[i]*32767+rn()*.5f,-32767,32767);}fwrite(o.data(),2,o.size(),f);fclose(f);}
static void master(Bus&m,const string&name,float target=-14,bool loop=true,float cthr=-20){m.eq({HP(30),PK(44,.8f,-3.f),PK(280,.8f,-1.5f),PK(760,.7f,2.2f),HS(6500,2.f)});float l=lufs(m);float g=db(-16-l);for(auto*p:{&m.L,&m.R})gainb(*p,g);comp(m,cthr,2,.012f,.16f);for(int k=0;k<4;k++){l=lufs(m);g=db(target-l);for(auto*p:{&m.L,&m.R}){gainb(*p,g);for(auto&x:*p){float a=fabsf(x);if(a>.6f)x=(x>0?1:-1)*(.6f+.55f*tanhf((a-.6f)/.55f));}}limiter(m,.86f,loop);}
 printf("%-16s %.2fs LUFS %.1f peak %.2f\n",name.c_str(),m.n()/SR,lufs(m),std::max(peak(m.L),peak(m.R)));
 if(!loop){fades(m.L,.001f,.3f);fades(m.R,.001f,.3f);wav("wav/"+name+".wav",m.L,&m.R);return;}
 int P=S(.5f),N=m.n();Buf a,b;for(int i=-P;i<N+P;i++){int j=(i+N)%N;a.push_back(m.L[j]);b.push_back(m.R[j]);}wav("wav/"+name+".wav",a,&b);FILE*f=fopen(("wav/"+name+".len").c_str(),"w");fprintf(f,"%.9f",N/(double)SR);fclose(f);}
// ---- drums ----
static Buf kick(float v=1,float f1=48,float sweep=170,float dec=.28f,float click=.6f,float dr=2.2f){int n=S(dec*2.4f);Buf b(n);float p=0;Bq h=HP(2200),pk=PK(3600,1,5);for(int i=0;i<n;i++){float t=i/SR;float f=f1+sweep*expf(-t*38)+240*expf(-t*190);p+=f/SR;float x=sinf(TAU*p)*expf(-t/dec*1.9f);x=tanhf(x*dr*(1+.4f*v));x+=pk(h(rn()))*expf(-t*230)*click*v;b[i]=x*(.55f+.45f*v);}fades(b,.0005f,.04f);return b;}
static Buf snare(float v=1,float f=185,float ndec=.13f,float ring=.5f,float dr=1.8f){int n=S(.45f);Buf b(n);float p=0,q=0,s=0;Bq h=HP(900),pk=PK(4200,.8f,5),l=LP(11000);for(int i=0;i<n;i++){float t=i/SR;p+=f*(1+.5f*expf(-t*60))/SR;q+=f*1.78f*(1+.2f*expf(-t*50))/SR;s+=f*2.77f/SR;float x=(sinf(TAU*p)*.9f*expf(-t*17)+sinf(TAU*q)*.5f*expf(-t*20)+sinf(TAU*s)*.25f*expf(-t*24))*ring*1.5f;x+=l(pk(h(rn())))*(expf(-t/ndec*1.6f)*.75f+expf(-t*160)*.7f);b[i]=tanhf(x*dr*(.6f+.6f*v))*(.45f+.55f*v);}fades(b,.0004f,.05f);return b;}
static Buf hat(float v=1,float dec=.045f,float tone=1){int n=S(dec*6+.02f);Buf b(n);float r[6]={205.3f,304.4f,369.6f,522.7f,540,800};float p[6];for(auto&x:p)x=rnd();Bq h=HP(7200),h2=HP(6500),pk=PK(9500,1,4);for(int i=0;i<n;i++){float t=i/SR,x=0;for(int k=0;k<6;k++){p[k]+=r[k]*2.7f*tone/SR;p[k]-=floorf(p[k]);x+=p[k]<.5f?1:-1;}x=x*.12f+rn()*.35f;b[i]=pk(h2(h(x)))*expf(-t/dec)*v;}fades(b,.0004f,.01f);return b;}
static Buf modal(vector<float> f,vector<float> d,vector<float> a,float dur,float strike=.4f,float drop=0){int n=S(dur);Buf b(n,0);for(size_t k=0;k<f.size();k++){if(f[k]>17000)continue;float p=rnd();float e=1,c=expf(-6.9f/(d[k]*SR));for(int i=0;i<n;i++){p+=f[k]*(1+drop*expf(-i/SR*30))/SR;b[i]+=sinf(TAU*p)*e*a[k];e*=c;}}Bq h=HP(1500);for(int i=0;i<n;i++)b[i]+=h(rn())*strike*expf(-i/SR*300);fades(b,.0005f,.03f);return b;}
static Buf clank(float f0,float dur,int N=14,float br=1,uint32_t seed=0){uint32_t s=RS;if(seed)RS=seed;vector<float> f,d,a;for(int k=0;k<N;k++){float r=powf(1+k*.83f+rnd()*.7f,1.18f);f.push_back(f0*r);d.push_back(dur*(.35f+rnd()*.8f)/(1+k*.12f/br));a.push_back((.5f+rnd()*.5f)/powf(1+k,.35f/br));}if(seed)RS=s;Buf b=modal(f,d,a,dur*1.15f,1.0f);norm1(b,.9f);return b;}
static Buf crash(float v=1,float dec=1.5f,uint32_t seed=77){uint32_t s=RS;RS=seed;vector<float> f,d,a;for(int k=0;k<70;k++){float x=380*powf(38,rnd());f.push_back(x);d.push_back(dec*(1.3f-.6f*log10f(x/300)*.6f)*(.6f+.6f*rnd()));a.push_back(.05f+.06f*rnd());}RS=s;Buf b=modal(f,d,a,dec*1.3f,.6f);Bq h=HP(3500),h2=HP(500);for(size_t i=0;i<b.size();i++){float t=i/SR;b[i]=h2(b[i]+h(rn())*(.35f*expf(-t/dec*3.2f)+.3f*expf(-t*22)));}norm1(b,.8f*v);return b;}
static Buf tom(float v,float f,float dec=.35f){int n=S(dec*2);Buf b(n);float p=0;Bq l=LP(3500);for(int i=0;i<n;i++){float t=i/SR;p+=f*(1+.9f*expf(-t*28))/SR;b[i]=tanhf((sinf(TAU*p)*expf(-t/dec*2.4f)+l(rn())*.5f*expf(-t*45))*1.9f)*v;}fades(b,.0005f,.04f);return b;}
static Buf bell(float f,float dur,float br=1){float r[10]={.5f,1,1.19f,1.5f,2,2.52f,2.66f,3.02f,4.1f,5.43f},g[10]={.5f,.8f,.55f,.3f,.7f,.3f,.25f,.25f,.15f,.1f};vector<float> F,D,A;for(int k=0;k<10;k++)for(int j=0;j<2;j++){F.push_back(f*r[k]*(1+(j?.0011f:-.0009f)));D.push_back(dur*(1.1f/(.7f+r[k]*.5f)));A.push_back(g[k]*.5f*(k>4?br:1));}Buf b=modal(F,D,A,dur,.12f*br);norm1(b,.8f);return b;}
// ---- synth voices ----
static Buf ebm(float f,float dur,float cut=900,float env=2200,float res=2.2f,float dr=2.2f,float acc=1){int n=S(dur+.03f);Buf b(n);Saw a,c;float sp=0;SVF v,v2;for(int i=0;i<n;i++){float t=i/SR;sp+=f/SR;float x=a(f*1.002f)*.5f+c.sq(f*.998f,.42f)*.4f+sinf(TAU*sp)*.6f;float e=expf(-t*13)*acc;v.t(x,cut*.3f+env*e,res);v2.t(v.lp,cut*.6f+env*1.6f*e,.8f);float g=t<dur?1:std::max(0.f,1-(t-dur)/.03f);b[i]=tanhf(v2.lp*dr)*(.35f+.65f*expf(-t*3.5f))*g*(.7f+.3f*acc);}fades(b,.001f,.004f);return b;}
static Buf bowed(float f,float dur,float cut=1500,float wob=.12f,float att=.5f,float rel=.8f,int nv=4){int n=S(dur+rel);Buf b(n,0);SVF s;Bq p1=PK(280,2,4),p2=PK(1100,2,3),bn=BP(2600,1.2f);vector<Saw> v(nv);vector<float> det(nv),ph(nv),rt(nv);for(int k=0;k<nv;k++){det[k]=rn()*.10f;ph[k]=rnd()*TAU;rt[k]=4.4f+rnd()*1.6f;}float w1=rnd()*TAU;for(int i=0;i<n;i++){float t=i/SR,x=0;float dr=wob*sinf(TAU*.11f*t+w1);for(int k=0;k<nv;k++)x+=v[k](f*powf(2,(det[k]+dr+.10f*sinf(TAU*rt[k]*t+ph[k])*std::min(1.f,t))/12));x/=nv;float e=std::min(1.f,t/att)*(t>dur?std::max(0.f,1-(t-dur)/rel):1);s.t(x+bn(rn())*.12f,cut*(.45f+.55f*e),.8f);b[i]=p2(p1(s.lp))*e*e*.6f;}return b;}
static const float VOW[6][5]={{730,1090,2440,3400,4500},{570,840,2410,3300,4400},{300,870,2240,3200,4300},{530,1840,2480,3500,4600},{270,2290,3010,3600,4700},{440,1020,2240,3300,4400}};// ah aw oo eh ee oh
static Buf choir(float f,float dur,int v1=0,int v2=5,float att=.5f,float rel=1.0f,float size=1,float breath=.06f){int n=S(dur+rel);Buf b(n,0);const int V=3;Saw s[V];float det[V],ph[V],rt[V];for(int k=0;k<V;k++){det[k]=rn()*.13f;ph[k]=rnd()*TAU;rt[k]=4.8f+rnd();}SVF F[5];float fg[5]={1,.7f,.35f,.22f,.12f};Bq l=LP(5000);float jit=0;for(int i=0;i<n;i++){float t=i/SR,x=0;jit+=(rn()*.5f-jit)*.0015f;for(int k=0;k<V;k++)x+=s[k](f*powf(2,(det[k]+jit*3+.18f*sinf(TAU*rt[k]*t+ph[k])*std::min(1.f,t*1.2f))/12));x=x/V+rn()*breath;float m=clampf(t/std::max(dur,.1f),0,1),y=0;for(int k=0;k<5;k++){float ff=mixf(VOW[v1][k],VOW[v2][k],m)*size;F[k].t(x,ff,5+k*1.5f);y+=F[k].bp*fg[k];}float e=std::min(1.f,t/att)*(t>dur?std::max(0.f,1-(t-dur)/rel):1);b[i]=l(y)*e*e*.5f;}return b;}
static Buf sub(float f,float dur,float att=.02f,float rel=.3f,float g=0){int n=S(dur+rel);Buf b(n);float p=0;for(int i=0;i<n;i++){float t=i/SR;p+=f*powf(2,g*t/12)/SR;float e=std::min(1.f,t/att)*(t>dur?1-(t-dur)/rel:1);b[i]=tanhf(sinf(TAU*p)*1.4f)*.7f*e;}return b;}
static Buf tones(vector<float> f,float dur,float a=.01f){int n=S(dur);Buf b(n,0);for(float x:f)for(int i=0;i<n;i++)b[i]+=sinf(TAU*x*i/SR)/f.size();fades(b,a,a);Bq h=HP(350),l=LP(3000);for(auto&x:b)x=l(h(tanhf(x*1.6f)));return b;}
static Buf noiseSweep(float dur,float f0,float f1,float q,float att=.5f,float pw=1){int n=S(dur);Buf b(n);SVF s;for(int i=0;i<n;i++){float t=(float)i/n;s.t(rn(),f0*powf(f1/f0,t),q);float e=t<att?powf(t/att,pw):powf((1-t)/(1-att),1.5f);b[i]=s.bp*e;}return b;}
static Buf loopNoise(int N,function<float(float)> gen){int X=S(1.5f);Buf t(N+X);for(int i=0;i<N+X;i++)t[i]=gen(i/SR);Buf o(t.begin(),t.begin()+N);for(int i=0;i<X;i++){float u=(float)i/X;o[i]=t[i]*sqrtf(u)+t[N+i]*sqrtf(1-u);}return o;}
