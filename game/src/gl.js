// Deferred 2D renderer at 270p: G-buffer (albedo / normal+emission / flags) -> lights with tile occlusion and 1px rim -> fx -> bloom -> screen
export const H = 270;
export let W = 480;
let gl, cv, P = {}, T = {}, F = {}, inst, vbo, buf, n = 0, cur = null, prog = null, hdr = true, white, flatN, maskTex, maskW = 1, maskH = 1;
const MAXI = 4096, FS = 24;
export const view = { sw: 1, sh: 1, scale: 1, dpr: 1 };
const VS = `#version 300 es
layout(location=0) in vec4 a0;layout(location=1) in vec4 a1;layout(location=2) in vec4 a2;layout(location=3) in vec4 a3;layout(location=4) in vec4 a4;layout(location=5) in vec4 a5;
uniform vec2 R;out vec2 uv;flat out vec4 p2,fl,ti,p5;out vec2 sp,lc;
void main(){vec2 c=vec2(gl_VertexID&1,gl_VertexID>>1);lc=c;uv=mix(a1.xy,a1.zw,c);vec2 q=(c-.5)*a0.zw;if(a2.x!=0.){float s=sin(a2.x),k=cos(a2.x);q=vec2(k*q.x-s*q.y,s*q.x+k*q.y);}
vec2 p=a0.xy+a0.zw*.5+q;sp=p;gl_Position=vec4(p.x/R.x*2.-1.,1.-p.y/R.y*2.,0,1);p2=a2;fl=a3;ti=a4;p5=a5;}`;
const FG = `#version 300 es
precision highp float;in vec2 uv;in vec2 sp,lc;flat in vec4 p2,fl,ti,p5;uniform sampler2D A,N;uniform vec3 fog;uniform float tm,cx;uniform vec2 pl;layout(location=0) out vec4 o0;layout(location=1) out vec4 o1;layout(location=2) out vec4 o2;
float by(vec2 p){ivec2 i=ivec2(p)&3;int m[16]=int[16](0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5);return (float(m[i.y*4+i.x])+.5)/16.;}
void main(){vec2 u=uv;if(p5.w>0.){float k=1.-lc.y;float w=sin(tm*1.1+(sp.x+cx)*.018)+.5*sin(tm*2.7+(sp.x+cx)*.061);float d=sp.x-pl.x;float ps=(1.-smoothstep(4.,40.,abs(d)))*sign(d)*(1.-smoothstep(20.,90.,abs(sp.y-pl.y)));u.x-=floor((w*k*k*p5.w+ps*k*6.)+.5)/float(textureSize(A,0).x);}vec4 t=texture(A,u);if(t.a<.5||ti.a<by(sp))discard;vec4 n=texture(N,u);vec3 k=n.rgb*2.-1.;k.x*=p2.y;if(p2.x!=0.){float s=sin(p2.x),c=cos(p2.x);k.xy=vec2(c*k.x+s*k.y,-s*k.x+c*k.y);}
float em=(1.-n.a)*2.*p5.y;vec3 a=mix(t.rgb*ti.rgb,fog,p5.z);a=mix(a,fl.rgb*(.55+.45*dot(t.rgb,vec3(1.1))),fl.a);em=max(em,fl.a*.5);
o0=vec4(a,1);o1=vec4(k*.5+.5,em);o2=vec4(p2.z,p2.w,p5.x,1);}`;
const FX = `#version 300 es
precision highp float;in vec2 uv;in vec2 sp,lc;flat in vec4 p2,fl,ti,p5;uniform sampler2D A;uniform float tm,cx;uniform vec2 pl;out vec4 o;
void main(){vec2 u=uv;if(p5.w<0.){float k=1.-lc.y;float w=sin(tm*1.1+(sp.x+cx)*.018)+.5*sin(tm*2.7+(sp.x+cx)*.061);float d=sp.x-pl.x;float ps=(1.-smoothstep(4.,40.,abs(d)))*sign(d)*(1.-smoothstep(20.,90.,abs(sp.y-pl.y)));u.x-=floor((w*k*k*-p5.w+ps*k*6.)+.5)/float(textureSize(A,0).x);}vec4 t=texture(A,u);float a=t.a*ti.a;if(p5.w>0.)a*=smoothstep(0.,.55,lc.y)*(1.-smoothstep(.8,1.,lc.y)*.6);if(a<.004)discard;vec3 c=mix(t.rgb*ti.rgb,fl.rgb,fl.a)*p5.y;o=vec4(c*a,a*(1.-p5.x));}`;
const FW = `#version 300 es
precision highp float;in vec2 uv;in vec2 sp,lc;flat in vec4 p2,fl,ti,p5;uniform sampler2D A;uniform vec2 R;uniform float tm,cx;out vec4 o;
float h(float n){return fract(sin(n*91.345)*47453.5);}float ns(float x){float i=floor(x),f=fract(x);f=f*f*(3.-2.*f);return mix(h(i),h(i+1.),f);}
vec3 S(vec2 p){p=clamp(p,vec2(1.),R-1.);return texelFetch(A,ivec2(p.x,R.y-p.y),0).rgb;}
void main(){if(p5.x<.5){float d=sp.y-ti.x;float wx=sp.x+cx;float rp=sin(sp.y*1.7+tm*2.6+wx*.09)*(.4+d*.16)+sin(wx*.31-tm*3.9)*.6;float m=smoothstep(ti.z-.18,ti.z+.16,ns(wx*.045+ti.w)*.65+ns(wx*.17+ti.w*3.)*.35)*smoothstep(0.,.04,lc.x)*smoothstep(1.,.96,lc.x);m*=1.-smoothstep(.45,1.,lc.y);vec3 c=S(vec2(sp.x+floor(rp+.5),ti.x-1.-d*1.7));float l=max(c.r,max(c.g,c.b));float a=m*ti.y;a=min(a,1.);o=vec4((c*(1.0+.7*l))*fl.rgb*a,a*.8);if(d<1.2)o.rgb+=c*a*.35;}
else if(p5.x>2.5){float d=sp.y-ti.x,wx=sp.x+cx,wy=sp.y+ti.w;float sf=sin(wx*.071+tm*1.7)*.9+sin(wx*.193-tm*2.6)*.6;d-=floor(sf+.5);if(d<0.)discard;
vec2 w=vec2(sin(wy*.10+tm*1.5+sin(wx*.031+tm*.8)*1.6)*1.7*smoothstep(0.,16.,d),sin(wx*.062+tm*1.2)*.9*smoothstep(4.,22.,d));vec3 r=S(sp+floor(w+.5));
vec3 m=S(vec2(sp.x+floor(sin(sp.y*1.25+tm*2.4+wx*.08)*(.5+d*.10)+.5),ti.x-2.-d*1.2));float k=exp(-d/ti.z);
float ca=abs(sin(wx*.083+sin(wy*.061+tm*.8)*1.8+tm*.5)+sin(wy*.107-tm*.7+sin(wx*.047-tm*.45)*2.1))*.5;ca=pow(max(0.,1.-ca*1.5),4.);
vec3 c=r*mix(vec3(1.),fl.rgb*1.7,clamp(.45+d*.006,0.,.92)*ti.y)+m*k*.95+fl.rgb*ca*(.05+dot(r,vec3(.5)))*exp(-d/130.)*ti.y*.9+fl.rgb*.018*ti.y;
if(d<1.)c=c*.5+m*.6+fl.rgb*.62;else if(d<3.)c*=.8;o=vec4(c,1);}
else if(p5.x<1.5){vec2 q=lc-.5;float r=length(q)*2.;float w=1.-smoothstep(0.,.17,abs(r-ti.x));if(w<=.01||r>1.)discard;vec2 n=normalize(q+vec2(1e-4));o=vec4(S(sp-n*w*ti.y)+fl.rgb*w*w*ti.z,1);}
else{vec2 q=lc*2.-1.;float w=(1.-smoothstep(.4,1.,length(q)))*ti.y;if(w<=.02)discard;vec2 f=vec2(sin(sp.y*.23+tm*7.+sin(sp.x*.13+tm*2.)*2.),.6*sin(sp.x*.19-tm*5.+sp.y*.07))*w*1.5;o=vec4(S(sp+floor(f+.5)),1);}}`;
const VL = `#version 300 es
layout(location=0) in vec4 a0;layout(location=1) in vec4 a1;layout(location=2) in vec4 a2;uniform vec2 R;flat out vec4 l0,l1,l2;
void main(){vec2 c=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;vec2 p=a0.xy+c*a0.z;l0=a0;l1=a1;l2=a2;gl_Position=vec4(p.x/R.x*2.-1.,1.-p.y/R.y*2.,0,1);}`;
const FL = `#version 300 es
precision highp float;uniform sampler2D G1,G2,M;uniform vec2 R,cam,ms;flat in vec4 l0,l1,l2;layout(location=0) out vec4 o0;layout(location=1) out vec4 o1;
void main(){vec2 p=vec2(gl_FragCoord.x,R.y-gl_FragCoord.y);ivec2 ip=ivec2(gl_FragCoord.xy);vec2 d=l0.xy-p;float D=length(d);float a=1.-D/l0.z;if(a<=0.)discard;a=a*a*(1.6-.6*a);
vec4 g=texelFetch(G2,ip,0),q=texelFetch(G1,ip,0);
if(l2.z>0.){vec2 u=-d/max(D,.01);float c=dot(u,vec2(cos(l2.y),sin(l2.y)));a*=smoothstep(cos(l2.z),cos(l2.z*.55),c);}
float sh=1.;if(l2.x>0.){float s=0.;for(int i=1;i<=16;i++){vec2 w=(p+cam+d*(float(i)-.5)/16.5)/16.;s+=smoothstep(.45,.75,texture(M,w/ms).r)*(i<2?.15:1.);}sh=exp(-s*.75*l2.x);}
vec3 nn=q.rgb*2.-1.;vec3 L=normalize(vec3(d.x,-d.y,l0.w));float nl=max(dot(normalize(nn),L),0.);nl=mix(nl,nl*nl*1.2+.05,.3);
float rim=0.;if(g.b>.5){vec2 u=normalize(d+vec2(.001));ivec2 s=ivec2(round(u.x),-round(u.y));float e=texelFetch(G2,ip+s,0).b;if(e<.5)rim=2.4*(.35+.65*smoothstep(0.,60.,D));}
vec3 c=l1.rgb*a*sh;o0=vec4(c*(nl+rim)*g.r,1);o1=vec4(c*a*l1.a*.5,1);}`;
const VQ = `#version 300 es
out vec2 uv;void main(){vec2 c=vec2((gl_VertexID<<1)&2,gl_VertexID&2);uv=c;gl_Position=vec4(c*2.-1.,0,1);}`;
const FC = `#version 300 es
precision highp float;in vec2 uv;uniform sampler2D G0,G1,G2,L0,L1;uniform vec3 amb,rimc;uniform float ls,rimd;out vec4 o;
void main(){ivec2 p=ivec2(gl_FragCoord.xy);vec4 a=texelFetch(G0,p,0),n=texelFetch(G1,p,0),g=texelFetch(G2,p,0);vec3 l=texelFetch(L0,p,0).rgb*ls,v=texelFetch(L1,p,0).rgb*ls;
float up=.75+.35*(n.g*2.-1.);vec3 lit=amb*g.g*mix(1.,up,g.r)+l;lit=lit/(1.+max(max(lit.r,lit.g),lit.b)*.16);vec3 c=a.rgb*lit+a.rgb*n.a*1.3;if(g.b>.5){float e=0.;if(texelFetch(G2,p+ivec2(0,1),0).b<.5)e=1.;else if(texelFetch(G2,p+ivec2(int(rimd),0),0).b<.5)e=.8;c+=rimc*e*(.22+a.rgb*1.5);}c=c*1.35+v*.55;o=vec4(c,1);}`;
const FB = `#version 300 es
precision highp float;in vec2 uv;uniform sampler2D S;uniform vec2 px;uniform float th;out vec4 o;
void main(){vec3 c=vec3(0);float w=0.;for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){float k=(x==0?2.:1.)*(y==0?2.:1.);vec3 s=texture(S,uv+vec2(x,y)*px).rgb;if(th>0.){float m=max(s.r,max(s.g,s.b));s*=clamp((m-th)/max(m,.001),0.,1.);s=min(s,vec3(2.5));}c+=s*k;w+=k;}o=vec4(c/w,1);}`;
const FF = `#version 300 es
precision highp float;in vec2 uv;uniform sampler2D S,B1,B2,B3;uniform vec2 R,O;uniform float t,hurt,fade,ca,sat,scan,bl,gr,vg,bri,con;uniform vec3 lift,gain;out vec4 o;
float h(vec2 p){return fract(sin(dot(p,vec2(12.9898,78.233)))*43758.5453);}
vec3 smp(vec2 u){vec2 p=u*R;vec2 f=fract(p)-.5,s=O/R;vec2 k=clamp(f*s+sign(f)*0.,-.5,.5);vec2 i=floor(p)+.5;vec2 e=max(abs(f)*1.-(.5-.5/s),0.)*s*sign(f);return texture(S,(i+e)/R).rgb;}
void main(){vec2 u=uv;vec2 q=u-.5;vec3 c;if(ca>0.){c=vec3(smp(u+q*ca*.012).r,smp(u).g,smp(u-q*ca*.012).b);}else c=smp(u);
vec3 b=texture(B1,u).rgb*.42+texture(B2,u).rgb*.5+texture(B3,u).rgb*.6;c+=b*bl;
float v=dot(q*vec2(1.,.9),q*vec2(1.,.9));c*=1.-smoothstep(.10,.52,v)*.75*vg;c+=vec3(.34,.0,.012)*hurt*smoothstep(.04,.4,v);
c=1.-exp(-c*1.28);c=pow(c,vec3(1.06));float l=dot(c,vec3(.3,.6,.1));c=mix(vec3(l),c,sat);c=c*gain+lift*(1.-l);
c+=(h(floor(u*O/2.)+floor(t*24.))-.5)*.030*gr*(1.-l*.6);c=(c-.32)*con+.32;c=max(c*bri,0.);if(scan>0.){float y=abs(fract(u.y*R.y)-.5)*2.;c*=1.+scan*(.10-.34*y*y);float m=mod(floor(u.x*O.x),3.);c*=mix(vec3(1.),vec3(m<.5?1.12:.94,m>.5&&m<1.5?1.12:.94,m>1.5?1.12:.94),scan*.8);}o=vec4(c*fade,1);}`;
function mk(vs, fs) {
  const p = gl.createProgram();
  for (const [t, s] of [[gl.VERTEX_SHADER, vs], [gl.FRAGMENT_SHADER, fs]]) { const h = gl.createShader(t); gl.shaderSource(h, s); gl.compileShader(h); if (!gl.getShaderParameter(h, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(h) + s.slice(0, 200)); gl.attachShader(p, h); }
  gl.linkProgram(p); if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(p));
  const u = {}; const c = gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS); for (let i = 0; i < c; i++) { const a = gl.getActiveUniform(p, i); u[a.name] = gl.getUniformLocation(p, a.name); }
  return { p, u };
}
function tex(w, h, f16, lin) {
  const t = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, t);
  if (f16 && hdr) gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA16F, w, h, 0, gl.RGBA, gl.HALF_FLOAT, null); else gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, w, h, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
  const m = lin ? gl.LINEAR : gl.NEAREST; gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, m); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, m); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE); return t;
}
function fbo(...ts) { const f = gl.createFramebuffer(); gl.bindFramebuffer(gl.FRAMEBUFFER, f); ts.forEach((t, i) => gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0 + i, gl.TEXTURE_2D, t, 0)); gl.drawBuffers(ts.map((_, i) => gl.COLOR_ATTACHMENT0 + i)); return f; }
export function init(canvas) {
  cv = canvas; gl = cv.getContext('webgl2', { alpha: false, antialias: false, powerPreference: 'high-performance', preserveDrawingBuffer: !!window.__shot }); if (!gl) return false;
  hdr = !!(gl.getExtension('EXT_color_buffer_float') || gl.getExtension('EXT_color_buffer_half_float'));
  if (hdr) { const t = tex(4, 4, 1), f = fbo(t); if (gl.checkFramebufferStatus(gl.FRAMEBUFFER) !== gl.FRAMEBUFFER_COMPLETE) hdr = false; gl.deleteFramebuffer(f); gl.deleteTexture(t); }
  P.g = mk(VS, FG); P.x = mk(VS, FX); P.w = mk(VS, FW); P.l = mk(VL, FL); P.c = mk(VQ, FC); P.b = mk(VQ, FB); P.f = mk(VQ, FF);
  inst = gl.createVertexArray(); gl.bindVertexArray(inst); vbo = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, vbo); buf = new Float32Array(MAXI * FS); gl.bufferData(gl.ARRAY_BUFFER, buf.byteLength, gl.DYNAMIC_DRAW);
  for (let i = 0; i < 6; i++) { gl.enableVertexAttribArray(i); gl.vertexAttribPointer(i, 4, gl.FLOAT, false, FS * 4, i * 16); gl.vertexAttribDivisor(i, 1); }
  white = upload(new Uint8Array([255, 255, 255, 255]), 1, 1); flatN = upload(new Uint8Array([128, 128, 255, 255]), 1, 1);
  T.empty = gl.createVertexArray(); setMask(new Uint8Array(1), 1, 1); return true;
}
export function lose() { return gl.isContextLost(); }
export function resize(sw, sh, dpr) {
  const w = Math.max(400, Math.min(620, Math.round(H * sw / sh / 2) * 2)); view.sw = sw; view.sh = sh; view.dpr = dpr;
  const dw = Math.round(sw * dpr), dh = Math.round(sh * dpr); if (cv.width !== dw || cv.height !== dh) { cv.width = dw; cv.height = dh; }
  // letterbox when the window is narrower than 400:270
  let vh = dh, vw = dw; if (sw / sh < 400 / 270) vh = Math.round(dw * 270 / 400); view.vx = 0; view.vy = (dh - vh) >> 1; view.vw = vw; view.vh = vh; view.scale = vh / H;
  if (w === W && T.g0) return; W = w; for (const k of ['g0', 'g1', 'g2', 'l0', 'l1', 's', 'cp', 'b1', 'b2', 'b3', 'b1t', 'b2t', 'b3t']) if (T[k]) gl.deleteTexture(T[k]); for (const k in F) gl.deleteFramebuffer(F[k]);
  T.g0 = tex(W, H); T.g1 = tex(W, H); T.g2 = tex(W, H); T.l0 = tex(W, H, 1); T.l1 = tex(W, H, 1); T.s = tex(W, H, 1, 1); T.cp = tex(W, H, 1); F.g = fbo(T.g0, T.g1, T.g2); F.l = fbo(T.l0, T.l1); F.s = fbo(T.s); F.cp = fbo(T.cp);
  for (let i = 1; i <= 3; i++) { const q = 1 << i; T['b' + i] = tex(W / q | 0, H / q | 0, 1, 1); F['b' + i] = fbo(T['b' + i]); }
}
export function upload(src, w, h, opt = {}) {
  const t = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, t); gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1); gl.pixelStorei(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL, false); gl.pixelStorei(gl.UNPACK_COLORSPACE_CONVERSION_WEBGL, gl.NONE);
  if (w) gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, w, h, 0, gl.RGBA, gl.UNSIGNED_BYTE, src); else gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, src);
  const m = opt.lin ? gl.LINEAR : gl.NEAREST; gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, m); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, m);
  const r = opt.rep ? gl.REPEAT : gl.CLAMP_TO_EDGE; gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, r); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, r); return t;
}
export const free = t => t && gl.deleteTexture(t);
export function setMask(d, w, h) { if (maskTex) gl.deleteTexture(maskTex); maskTex = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, maskTex); gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1); gl.texImage2D(gl.TEXTURE_2D, 0, gl.R8, w, h, 0, gl.RED, gl.UNSIGNED_BYTE, d); for (const [k, v] of [[gl.TEXTURE_MIN_FILTER, gl.LINEAR], [gl.TEXTURE_MAG_FILTER, gl.LINEAR], [gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE], [gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE]]) gl.texParameteri(gl.TEXTURE_2D, k, v); maskW = w; maskH = h; }
// ---- batched quads ----
export function flush() { if (!n) return; gl.bindBuffer(gl.ARRAY_BUFFER, vbo); gl.bufferSubData(gl.ARRAY_BUFFER, 0, buf, 0, n * FS); gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, cur.a || white); if (prog === P.g) { gl.activeTexture(gl.TEXTURE1); gl.bindTexture(gl.TEXTURE_2D, cur.n || flatN); } gl.drawArraysInstanced(gl.TRIANGLE_STRIP, 0, 4, n); n = 0; stats.draws++; }
export const stats = { draws: 0 };
const NOFL = [0, 0, 0, 0], WH = [1, 1, 1, 1];
// tx {a,n,w,h}; sx..sh source px; x,y dest top-left; o: {flip,rot,lit,amb,flash,tint,rim,emit,fog,add,sc}
export function quad(tx, sx, sy, sw, sh, x, y, w, h, o = {}) {
  if (cur !== tx || n >= MAXI) { flush(); cur = tx; } const i = n++ * FS, iw = 1 / tx.w, ih = 1 / tx.h; let u0 = sx * iw, u1 = (sx + sw) * iw, v0 = sy * ih, v1 = (sy + sh) * ih; if (o.flip) { const t = u0; u0 = u1; u1 = t; } if (o.flipY) { const t = v0; v0 = v1; v1 = t; }
  const f = o.flash || NOFL, t = o.tint || WH; buf[i] = x; buf[i + 1] = y; buf[i + 2] = w; buf[i + 3] = h; buf[i + 4] = u0; buf[i + 5] = v0; buf[i + 6] = u1; buf[i + 7] = v1; buf[i + 8] = o.rot || 0; buf[i + 9] = o.flip ? -1 : 1; buf[i + 10] = o.lit ?? 1; buf[i + 11] = o.amb ?? 1; buf[i + 12] = f[0]; buf[i + 13] = f[1]; buf[i + 14] = f[2]; buf[i + 15] = f[3]; buf[i + 16] = t[0]; buf[i + 17] = t[1]; buf[i + 18] = t[2]; buf[i + 19] = t[3] ?? 1; buf[i + 20] = prog === P.x ? (o.add ?? 0) : prog === P.w ? (o.mode ?? 0) : (o.rim ?? 0); buf[i + 21] = o.emit ?? 1; buf[i + 22] = o.fog ?? 0; buf[i + 23] = prog === P.x && o.sway ? -o.sway : o.soft || o.sway || 0;
}
export const WHITE = { a: null, w: 1, h: 1 };
export function rect(x, y, w, h, o) { quad(WHITE, 0, 0, 1, 1, x, y, w, h, o); }
export function line(x0, y0, x1, y1, th, o) { const dx = x1 - x0, dy = y1 - y0, l = Math.hypot(dx, dy); quad(WHITE, 0, 0, 1, 1, (x0 + x1) / 2 - l / 2, (y0 + y1) / 2 - th / 2, l, th, { ...o, rot: Math.atan2(dy, dx) || 1e-6 }); }
let lights = []; export function light(x, y, r, col, o = {}) { if (x < -r || y < -r || x > W + r || y > H + r || lights.length > 63) return; lights.push([x, y, r, o.z ?? 46, col[0] * (o.i ?? 1), col[1] * (o.i ?? 1), col[2] * (o.i ?? 1), o.vol ?? .35, fx.shadow ? o.sh ?? 1 : 0, o.dir ?? 0, o.cone ?? 0, 0]); }
function use(p) { flush(); prog = p; gl.useProgram(p.p); if (p.u.R) gl.uniform2f(p.u.R, W, H); envU(p); }
export const fx = { bloom: 1, grain: 1, vig: 1, bri: 1, con: 1, sat: 1, crt: 0, shadow: 1 };
export const env = { t: 0, cx: 0, px: -999, py: 0 }; const envU = p => { if (p.u.tm) gl.uniform1f(p.u.tm, env.t); if (p.u.cx) gl.uniform1f(p.u.cx, env.cx); if (p.u.pl) gl.uniform2f(p.u.pl, env.px, env.py); };
// distortion quads read a frozen copy of the scene
export function warpBegin() { flush(); gl.bindFramebuffer(gl.READ_FRAMEBUFFER, F.s); gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER, F.cp); gl.blitFramebuffer(0, 0, W, H, 0, 0, W, H, gl.COLOR_BUFFER_BIT, gl.NEAREST); gl.bindFramebuffer(gl.FRAMEBUFFER, F.s); use(P.w); gl.uniform1i(P.w.u.A, 0); cur = null; } const CP = { get a() { return T.cp; }, w: 1, h: 1 };
export const warp = (x, y, w, h, o) => quad(CP, 0, 0, 1, 1, x, y, w, h, o); export function warpEnd() { flush(); cur = null; use(P.x); gl.uniform1i(P.x.u.A, 0); }
export function begin(fog) { lights = []; stats.draws = 0; gl.bindFramebuffer(gl.FRAMEBUFFER, F.g); gl.viewport(0, 0, W, H); gl.clearColor(0, 0, 0, 0); gl.clear(gl.COLOR_BUFFER_BIT); gl.disable(gl.BLEND); gl.bindVertexArray(inst); cur = null; use(P.g); gl.uniform1i(P.g.u.A, 0); gl.uniform1i(P.g.u.N, 1); gl.uniform3fv(P.g.u.fog, fog); }
export function setFog(f) { flush(); gl.uniform3fv(P.g.u.fog, f); }
const bind = (u, t, i) => { gl.activeTexture(gl.TEXTURE0 + i); gl.bindTexture(gl.TEXTURE_2D, t); gl.uniform1i(u, i); };
export function shade(amb, rimc, cx, cy, rimd = -1) {
  flush(); gl.bindFramebuffer(gl.FRAMEBUFFER, F.l); gl.clear(gl.COLOR_BUFFER_BIT); gl.enable(gl.BLEND); gl.blendFunc(gl.ONE, gl.ONE); use(P.l); const u = P.l.u; bind(u.G1, T.g1, 0); bind(u.G2, T.g2, 1); bind(u.M, maskTex, 2); gl.uniform2f(u.cam, cx, cy); gl.uniform2f(u.ms, maskW, maskH);
  if (lights.length) { const s = hdr ? 1 : .25; lights.forEach((l, k) => { const i = k * FS; for (let j = 0; j < 12; j++) buf[i + j] = j > 3 && j < 7 ? l[j] * s : l[j]; }); gl.bindBuffer(gl.ARRAY_BUFFER, vbo); gl.bufferSubData(gl.ARRAY_BUFFER, 0, buf, 0, lights.length * FS); gl.drawArraysInstanced(gl.TRIANGLE_STRIP, 0, 4, lights.length); }
  gl.disable(gl.BLEND); gl.bindVertexArray(T.empty); gl.bindFramebuffer(gl.FRAMEBUFFER, F.s); use(P.c); const c = P.c.u; bind(c.G0, T.g0, 0); bind(c.G1, T.g1, 1); bind(c.G2, T.g2, 2); bind(c.L0, T.l0, 3); bind(c.L1, T.l1, 4); gl.uniform3fv(c.amb, amb); gl.uniform3fv(c.rimc, rimc); gl.uniform1f(c.rimd, rimd); gl.uniform1f(c.ls, hdr ? 1 : 4); gl.drawArrays(gl.TRIANGLES, 0, 3);
  gl.bindVertexArray(inst); gl.enable(gl.BLEND); gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA); cur = null; use(P.x); gl.uniform1i(P.x.u.A, 0);
}
export function end(o) {
  flush(); gl.disable(gl.BLEND); gl.bindVertexArray(T.empty); use(P.b); let src = T.s, sw = W, sh = H; if (fx.bloom) for (let i = 1; i <= 3; i++) { const w = W >> i, h = H >> i; gl.bindFramebuffer(gl.FRAMEBUFFER, F['b' + i]); gl.viewport(0, 0, w, h); bind(P.b.u.S, src, 0); gl.uniform2f(P.b.u.px, 1.2 / sw, 1.2 / sh); gl.uniform1f(P.b.u.th, i === 1 ? .62 : 0); gl.drawArrays(gl.TRIANGLES, 0, 3); src = T['b' + i]; sw = w; sh = h; }
  gl.bindFramebuffer(gl.FRAMEBUFFER, null); gl.viewport(0, 0, cv.width, cv.height); gl.clearColor(0, 0, 0, 1); gl.clear(gl.COLOR_BUFFER_BIT); gl.viewport(view.vx, view.vy, view.vw, view.vh); use(P.f); const u = P.f.u; bind(u.S, T.s, 0); bind(u.B1, T.b1, 1); bind(u.B2, T.b2, 2); bind(u.B3, T.b3, 3); gl.uniform2f(u.O, view.vw, view.vh); gl.uniform1f(u.t, o.t || 0); gl.uniform1f(u.hurt, o.hurt || 0); gl.uniform1f(u.fade, o.fade ?? 1); gl.uniform1f(u.ca, o.ca || 0); gl.uniform1f(u.sat, (o.sat ?? 1.05) * fx.sat); gl.uniform1f(u.scan, fx.crt); gl.uniform1f(u.bl, fx.bloom); gl.uniform1f(u.gr, fx.grain); gl.uniform1f(u.vg, fx.vig); gl.uniform1f(u.bri, fx.bri); gl.uniform1f(u.con, fx.con); gl.uniform3fv(u.lift, o.lift || [0, 0, 0]); gl.uniform3fv(u.gain, o.gain || [1, 1, 1]); gl.drawArrays(gl.TRIANGLES, 0, 3);
}
// ---- persistent decals (blood, scorch, corpses) painted into a room-sized layer ----
export class Decals {
  constructor(w, h) { this.w = w; this.h = h; this.a = tex(w, h); this.f = fbo(this.a); gl.viewport(0, 0, w, h); gl.clearColor(0, 0, 0, 0); gl.clear(gl.COLOR_BUFFER_BIT); this.q = []; this.t = { a: this.a, w, h }; }
  add(tx, sx, sy, sw, sh, x, y, w, h, o) { this.q.push([tx, sx, sy, sw, sh, x, y, w, h, o]); }
  paint() { if (!this.q.length) return; gl.bindFramebuffer(gl.FRAMEBUFFER, this.f); gl.viewport(0, 0, this.w, this.h); gl.bindVertexArray(inst); gl.enable(gl.BLEND); gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA); cur = null; use(P.x); gl.uniform2f(P.x.u.R, this.w, this.h); gl.uniform1i(P.x.u.A, 0); for (const q of this.q) { q[6] = this.h - q[6] - q[8]; q[9] = { ...q[9], flipY: !q[9]?.flipY, rot: -(q[9]?.rot || 0) }; quad(...q); } this.q.length = 0; flush(); gl.disable(gl.BLEND); }
  free() { gl.deleteTexture(this.a); gl.deleteFramebuffer(this.f); }
}
