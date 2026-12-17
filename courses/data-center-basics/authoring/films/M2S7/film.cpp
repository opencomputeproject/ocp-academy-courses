#include <cmath>
#include <cstdint>
#include <vector>
#include <array>
#include <memory>
#include <cstring>
#include <cstdio>
#include <string>
#include <map>
#include <algorithm>
#include <thread>
#include <chrono>
#include <functional>
using namespace std;
using V=float __attribute__((ext_vector_type(3)));
const float pi=3.14159265f, tau=pi*2;
const V X={1,0,0},Y={0,1,0},Z={0,0,1},one={1,1,1},O={0,0,0};
inline float sq(float x){return x*x;}
inline float dot(V a,V b){V d=a*b;return d.x+d.y+d.z;}
inline V cross(V a,V b){return a.yzx*b.zxy-a.zxy*b.yzx;}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1.f/sqrtf(dot(a,a)+1e-15f));}
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float frac(float x){return x-floorf(x);}
inline float smooth(float t){ t=sat(t);return t*t*(3-2*t);}
inline float s(float a,float b,float t){return smooth((t-a)/(b-a));}
inline float ease(float t){t=sat(t);return t*t*t*(t*(t*6-15)+10);}
inline float sm(float a,float b,float t){return ease((t-a)/(b-a));}
inline float spow(float x,int k){x=sat(x);while(k-->0)x*=x;return x;}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline float m(float a,float b,float t){return a+(b-a)*t;}
inline float luma(V a){return dot(a,V{.26,.59,.15});}
inline uint32_t hash32(uint32_t x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
inline float r(int a){return (hash32(a)&0xffffff)/16777216.f;}
inline V spin(V a,V axis,float t){return a*cosf(t)+cross(axis,a)*sinf(t)+axis*dot(axis,a)*(1-cosf(t));}
inline V bez(V a,V b,V c,V d,float t){float u=1-t;return (a*u+b*(3*t))*u*u+(c*(3*u)+d*t)*t*t;}
inline float gauss(float a){return expf(-a*a);}
inline V rgb(int h){V c=V{float(h>>16),float((h>>8)&255),float(h&255)}/255.f;return c*c;}
const V aqua={.025,.65,1.36},fire={1.8,.20,.012},gold={1.4,.57,.12},mist={.44,.76,1.12},green={.43,1,.08},blue={.02,.16,.9};
const V black={.013,.019,.028}, rubber={.004,.006,.01},graph={.034,.045,.062},metal={.18,.236,.31},silver={.46,.546,.60},titanium={.29,.34,.41},copper={.54,.178,.058},brass={.68,.38,.124};
struct Mat{V col;float gloss;V glow;Mat(V c=graph,float g=.18,V e=O):col(c),gloss(g),glow(e){}};
Mat lit(V c){return {O,0,c};}
struct Light{V p,c;float radius;};
struct P{float x,y,d;V col;};
struct Beam{V a,b,c;float w;int mode;};
struct Mask{int w,h;vector<unsigned char> pix;};
map<string,Mask> masks;
struct Layer{Mask* mask;float x,y,size,opacity;V c;float origin;};
struct Fill{int w,h; vector<V> pix;void init(int W,int H){w=W;h=H;pix.resize(w*h);}V read(float x,float y){
 int i=min(w-2,max(0,(int)x)),j=min(h-2,max(0,(int)y));float a=sat(x-i),b=sat(y-j);V* p=pix.data()+j*w+i;return mix(mix(p[0],p[1],a),mix(p[w],p[w+1],a),b);
}};
struct Renderer{
 int W,H;float t; V eye,rt,up,fwd;float focal,focus,aperture=0,near=.02,shift=0,tilt=0;
 vector<V> beauty,post;
 vector<float> depth;
 vector<Beam> beams;vector<Light> lights;vector<Layer> text;
 vector<Fill> blur;
 vector<unsigned char> output;
 float fog=0,exposure=1,bloom=.41,occlusion=.56,fade=1,glare=0,shade=0,cx=.5,cy=.5,zoomBlur=0,flash=0;
 V bg1={.002,.005,.009},bg2={.034,.062,.105},fogCol={.045,.10,.16},tint=mist,flashCol=mist;
 float copyShade=0; bool academy=false;
 Renderer(int w,int h):W(w),H(h){depth.resize(W*H);beauty.resize(W*H);post.resize(W*H);output.resize(W*H*3);blur.resize(6);for(auto&b:blur){w=(w+1)/2;h=(h+1)/2;b.init(w,h);}}
 void cam(V a,V b,float fov,float roll=0,float ap=0,float foc=0,float dx=0,float dy=0){
  eye=a;fwd=unit(b-a);rt=spin(unit(cross(fwd,Y)),fwd,roll);up=cross(rt,fwd);focal=H*.5f/tanf(fov*pi/360);focus=foc==0?len(a-b):foc;aperture=ap*H/1080;near=.009f*focus;shift=W*(.5f+dx);tilt=H*(.5f+dy);
 }
 void background(){
  for(int j=0;j<H;j++){float y=float(j)/H-cy;for(int i=0;i<W;i++){
   float x=(float(i)/W-cx)*1.45; float q=1/(1+4*x*x+6*y*y);
   beauty[j*W+i]=mix(bg1,bg2,q*q);
  }}
 }
 void light(V pos,V col,float radius){lights.push_back({pos,col,radius*radius});}
 V shadeAt(V p,V n,Mat a){
  if(a.gloss<0)return a.col;
  V v=unit(eye-p);float nv=dot(n,v);if(nv<0){n=-n;nv=-nv;}
  V ref=n*(2*nv)-v;
  float fres=spow(1.f-nv,2);
  V k=V{-.465f,.76f,.45f},b={.55,.32,-.77};
  float diff=.17f+.76f*sat(dot(n,k))+.19f*n.y+.5f*sat(dot(n,b));
  V base=a.col*(diff*V{.84,.936,1.075}+abs(n.x)*V{.06,.12,.19});
  float sh=spow(dot(ref,k),5);
  float top=spow(ref.y+.015f,3)*(.06f+.8f*spow(1.f-abs(ref.z-.1f)*.69f,2));
  float strip1=spow(1-abs(ref.x+.72f)*.7f,4)*s(-.45,.35,ref.y);
  float strip2=spow(1-abs(ref.x-.69f)*.78f,4)*s(-.74,.05,ref.y);
  float rim1=spow(dot(ref,b),4),rim2=spow(1-abs(ref.y-.34f)*.7f,5);
  V spec=V{.84,.94,1.06}*(sh*1.4f+top+.68f*strip1+rim2*.7f)+V{.31,.74,1.2}*(strip2+rim1*1.48f)+tint*(.058f+fres*.56f)*(.6f+.45f*ref.y);
  for(auto& l:lights){V d=l.p-p;float ds=dot(d,d)+.000001f;float att=l.radius/(ds+l.radius);V L=d*(1.f/sqrtf(ds));
   base+=a.col*l.c*(att*(.06f+sat(dot(L,n))));spec+=l.c*(att*(spow(dot(ref,L),4)+.15f*spow(dot(ref,L),2)));
  }
  base+=spec*(a.gloss*(.68f+fres*.56f))*(V{.45,.45,.45}+a.col/(.084f+luma(a.col))*.56f);
  base+=a.glow;
  if(fog>0){float z=len(eye-p)*fog;base=mix(fogCol,base,1/(1+z*z));}
  return base;
 }
 inline P project(V a,V col=O){
  V d=a-eye;float z=dot(d,fwd),iz=1.f/z;float k=focal*iz;return {shift+k*dot(d,rt),tilt-k*dot(d,up),iz,col};
 }
 inline void raster(P a,P b,P c,bool same){
  if(a.d<=0 ||b.d<=0||c.d<=0)return;
  if((a.x<0&&b.x<0&&c.x<0)||(a.x>=W&&b.x>=W&&c.x>=W)||(a.y<0&&b.y<0&&c.y<0)||(a.y>=H&&b.y>=H&&c.y>=H))return;
  if(a.y>b.y)swap(a,b);if(a.y>c.y)swap(a,c);if(b.y>c.y)swap(b,c);
  float dy=c.y-a.y;if(dy<.0001f)return;
  float xk=(c.x-a.x)/dy,zd=(c.d-a.d)/dy;
  float diff=b.x-a.x-(b.y-a.y)*xk;
  if(abs(diff)<.0001f)return;
  float zx=(b.d-a.d-(b.y-a.y)*zd)/diff;V cd=(c.col-a.col)/dy,cs=(b.col-a.col-(b.y-a.y)*cd)/diff;
  int y0=max(0,(int)ceilf(a.y)),y1=min(H,(int)ceilf(c.y));
  for(int y=y0;y<y1;y++){
   float u=y-a.y,xx=a.x+xk*u;
   float xx2=(y<b.y)?a.x+(b.x-a.x)*(u/(b.y-a.y)):b.x+(c.x-b.x)*((y-b.y)/(c.y-b.y));
   int i0=max(0,(int)ceilf(min(xx,xx2))),i1=min(W,(int)ceilf(max(xx,xx2)));
   float z=a.d+u*zd;V col=a.col+u*cd;
   int row=y*W;
   if(same){for(int x=i0;x<i1;x++){float dep=z+zx*(x-xx);if(dep>depth[row+x]){depth[row+x]=dep;beauty[row+x]=a.col;}}}
   else{for(int x=i0;x<i1;x++){float dep=z+zx*(x-xx);if(dep>depth[row+x]){depth[row+x]=dep;beauty[row+x]=col+(x-xx)*cs;}}}
  }
 }
 void poly(V a,V b,V c,V d,V ca,V cb,V cc,V cd,bool same=false){
  float za=dot(a-eye,fwd),zb=dot(b-eye,fwd),zc=dot(c-eye,fwd),zd=dot(d-eye,fwd);
  if(min(min(za,zb),min(zc,zd))>near){
   P j=project(a,ca),k=project(b,cb),l=project(c,cc),m1=project(d,cd);raster(j,k,l,same);raster(j,l,m1,same);return;
  }
  if(max(max(za,zb),max(zc,zd))<near)return;
  V vs[]={a,b,c,d,a},cs[]={ca,cb,cc,cd,ca};float zs[]={za,zb,zc,zd,za};P ps[8];int m1=0;
  for(int i=0;i<4;i++){if(zs[i]>=near)ps[m1++]=project(vs[i],cs[i]);
   if((zs[i]>=near)!=(zs[i+1]>=near)){float f=(near-zs[i])/(zs[i+1]-zs[i]);ps[m1++]=project(mix(vs[i],vs[i+1],f),mix(cs[i],cs[i+1],f));}}
  for(int i=2;i<m1;i++)raster(ps[0],ps[i-1],ps[i],same);
 }
 void flat(V a,V b,V c,V d,V col){poly(a,b,c,d,col,col,col,col,true);}
 void face(V a,V b,V c,V d,Mat mat){V n=unit(cross(b-a,d-a));poly(a,b,c,d,shadeAt(a,n,mat),shadeAt(b,n,mat),shadeAt(c,n,mat),shadeAt(d,n,mat));}
 void panel(V p,V i,V j,Mat mat,bool precise=false){
  V n=unit(cross(i,j));if(precise)face(p-i-j,p+i-j,p+i+j,p-i+j,mat);else flat(p-i-j,p+i-j,p+i+j,p-i+j,shadeAt(p,n,mat));
 }
 void obox(V p,V i,V j,V k,Mat mat,float edge=0){
  V v=eye-p;V ax[]={i,j,k};
  for(int l=0;l<3;l++){
   V n=ax[l],a=ax[(l+1)%3],b=ax[(l+2)%3];float w=dot(v,n);
   if(abs(w)<dot(n,n))continue;
   n=w<0?-n:n;
   if(!edge){panel(p+n,a,b,mat);continue;}
   V ua=unit(a)*edge,ub=unit(b)*edge,un=unit(n)*edge;
   panel(p+n,a-ua,b-ub,mat,true);
   for(int q:{-1,1}){V l0=p+n+(a-ua)*q,l1=l0+ua*q-un;
    V c=shadeAt((l0+l1)*.5f,unit(un+ua*q),mat);flat(l0-b+ub,l1-b+ub,l1+b-ub,l0+b-ub,c);
    for(int z:{-1,1}){V t0=l0+(b-ub)*z;flat(t0,t0+ua*q-un,t0+ub*z-un,t0,c);}
    if(dot(a,v)*q<0){V w0=p+n-ua+(b-ub)*q+a; V w1=w0+ub*q-un;V cc=shadeAt(w0,unit(un+ub*q),mat);flat(w0,w1,w1-2*(a-ua),w0-2*(a-ua),cc);}
   }
  }
 }
 void box(V p,V size,Mat mat,float edge=0){obox(p,X*size.x*.5f,Y*size.y*.5f,Z*size.z*.5f,mat,edge);}
 void tube(V a,V b,float rad,Mat mat,int sides=16,bool cap=true,float rad2=-1){
  if(rad2<0)rad2=rad;
  V axis=unit(b-a),e=unit(cross(axis,abs(axis.y)<.96f?Y:Z)),j=cross(axis,e);
  V prev=e,pa=a+prev*rad,pb=b+prev*rad2;V c1=shadeAt(pa,prev,mat),c2=shadeAt(pb,prev,mat);
  bool end=dot(eye-b,axis)>0;V cent=end?b:a,col=cap?shadeAt(cent,axis,mat):O;
  float co=cosf(tau/sides),si=sinf(tau/sides);
  V nn=e;
  for(int k=1;k<=sides;k++){
   V n=nn*co+cross(axis,nn)*si;V qa=a+n*rad,qb=b+n*rad2;
   V d1=shadeAt(qa,n,mat),d2=shadeAt(qb,n,mat);
   poly(pa,qa,qb,pb,c1,d1,d2,c2);
   if(cap)flat(cent,end?qb:qa,end?pb:pa,cent,col);
   pa=qa;pb=qb;c1=d1;c2=d2;nn=n;
  }
 }
 void rod(V p,V axis,float radius,float length,Mat mat,int sides=18){tube(p-axis*(length*.5f),p+axis*(length*.5f),radius,mat,sides);}
 void cable(const vector<V>& pts,float radius,Mat mat,int sides=12){
  vector<V> lp(sides+1),lc(sides+1);V n;
  for(int k=0;k<pts.size();++k){V p=pts[k],d=unit(pts[min(k+1,(int)pts.size()-1)]-pts[max(k-1,0)]);
   if(k==0)n=unit(cross(d,abs(d.x)<.9f?X:Y));else n=unit(n-dot(n,d)*d);
   V z=cross(d,n),prev=O,pc=O,last=O,lastc=O;
   for(int i=0;i<=sides;i++){
    float a=tau*i/sides;V normal=n*cosf(a)+z*sinf(a);V q=p+normal*radius,col=shadeAt(q,normal,mat);
    if(k&&i)poly(last,lp[i],q,prev,lastc,lc[i],col,pc);
    prev=q;pc=col;last=lp[i];lastc=lc[i];lp[i]=q;lc[i]=col;
   }
  }
 }
 void line(V a,V b,V col,float width,int mode=0){beams.push_back({a,b,col,width,mode});}
 void dotglow(V a,V col,float width,int mode=0){line(a,a,col,width,mode);}
 void drawBeams(){
  for(auto &bm:beams){
   V aa=bm.a,bb=bm.b;float z1=dot(aa-eye,fwd),z2=dot(bb-eye,fwd);
   if(max(z1,z2)<near)continue;
   if(z1<near)aa=mix(aa,bb,(near-z1)/(z2-z1));if(z2<near)bb=mix(bb,aa,(near-z2)/(z1-z2));
   P a=project(aa),b=project(bb);
   float radius=bm.w>0?bm.w*focal*.5f*(a.d+b.d):-bm.w*H/1080.f;
   float size=min(radius,110.f*H/1080)+.65f;
   float dx=b.x-a.x,dy=b.y-a.y,len2=dx*dx+dy*dy;float il=1/(len2+.0001f);
   int j0=max(0,(int)floorf(min(a.y,b.y)-size)),j1=min(H-1,(int)ceilf(max(a.y,b.y)+size));
   bool thin=abs(dy)>size;float ax=thin?dx/dy:0,rr=size*sqrtf(1+ax*ax);
   float lo=min(a.x,b.x)-size,hi=max(a.x,b.x)+size;
   float ir=1/(size*size);V col=bm.c*sat(radius*1.55f);
   for(int y=j0;y<=j1;y++){
    float center=a.x+(y-a.y)*ax;
    int i0=max(0,(int)floorf(thin?max(lo,center-rr):lo)),i1=min(W-1,(int)ceilf(thin?min(hi,center+rr):hi));
    for(int x=i0;x<=i1;x++){
     float f=sat(((x-a.x)*dx+(y-a.y)*dy)*il),dist2=sq(x-a.x-dx*f)+sq(y-a.y-dy*f);float d=m(a.d,b.d,f);
     if(dist2>size*size || (!bm.mode&&depth[y*W+x]>d*1.008f))continue;
     float g=1-dist2*ir;g*=g;
     if(bm.mode==2)g*=g*g*.5f;
     beauty[y*W+x]+=col*g;
    }
   }
  }
 }
 void dust(int count,float brightness=.35f){
  for(int i=1;i<=count;i++){
   float z=focus*(.35f+r(i+123)*1.16f);V pos=eye+(fwd+rt*((frac(r(i+1955)+t*.012f)-.5f)*W/focal)+up*((frac(r(i+6719)+t*.021f)-.5f)*H/focal))*z;
   dotglow(pos,mist*(brightness*r(i+12)),-.65f-1.7f*r(i+28));
  }
 }
 void label(string name,float x,float y,float height,float opacity=1,V col=one,float origin=.5){
  if(opacity<.001f||!masks.count(name))return;
  Mask *p=&masks.at(name);text.push_back({p,x*W,y*H,height*H/p->h,sat(opacity),col,origin});
 }
 void title(string name,float start,float end,float x,float y,float h,float offset=0,float origin=.5,V color=one){
  float a=t-start-offset,b=end-t;float u=1-powf(1-sat(a/.64f),4);
  label(name,x,y+.034f*(1-u)-.017f*(1-s(0,.32,b)),h*(.97f+.03f*u),s(0,.36,a)*s(0,.32,b),color,origin);
 }
 void process();
 void mainScene();



 void endcard(float tm);
 void render(float T);
 void drawShot(float T){
  t=T;fill(depth.begin(),depth.end(),0);beams.clear();lights.clear();text.clear();fog=0;exposure=1;bloom=.41;occlusion=.56;fade=1;glare=0;shade=0;cx=cy=.5;zoomBlur=flash=0;bg1={.002,.005,.009};bg2={.034,.062,.105};fogCol={.045,.10,.16};tint=mist;flashCol=mist;academy=false;
  copyShade=0;mainScene();drawBeams();process();
 }
};
#include "finish.h"
#include "sets.h"
#include "sequence.h"
void Renderer::render(float T){
 for(float cut:{c::acfeed,c::both}){
  float lead=(cut==c::acfeed?.416f:.485f),tail=.11f;
  if(T>=cut-lead && T<cut+tail){
   const float u=sm(cut-lead,cut+tail,T);
   drawShot(min(T,cut-.001f));auto left=output;
   drawShot(max(T,cut+.001f));
   for(size_t i=0;i<output.size();i++)output[i]=(unsigned char)(.5f+m(float(left[i]),float(output[i]),u));
   return;
  }
 }
 drawShot(T);
}
#include "export.h"
