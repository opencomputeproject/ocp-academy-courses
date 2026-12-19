// Model coordinates in the bench set are +X right, +Y up, +Z toward the audience.
const V cyan={.45,.85,1},lime={.734,1,.404},warm={1,.752,.393},muted={.75,.846,.943},lavender={.775,.745,1};
const V dc={.321,.98,.066},ac={.021,.501,1.05},amber={1,.423,.042},ice={.28,.77,1.02};
const V steel={.079,.135,.194},anod={.026,.054,.087},pcb={.005,.127,.116},navy={.009,.022,.048},mint={.1,.83,.612};
const Mat darkPlate(anod,.32),bluePlate(steel,.36),alu(metal,.45),silverEdge(silver,.46),bronze(brass,.41),rub(rubber,.097),ic(black,.148),board(pcb,.12);
void stage(Renderer&R,float a,float e,float span,V target=O,float x=.5,float y=.5,float aperture=2.3,float fov=28){
 float d=span*.5f/tanf(fov*pi/360.f);
 V n={sinf(a)*cosf(e),sinf(e),cosf(a)*cosf(e)};
 R.cam(target+n*d,target,fov,0,aperture,d,x-.5f,y-.5f);
 R.cx=x;R.cy=y-.08f;R.bg1={.0013,.0026,.0053};R.bg2={.028,.064,.129};R.bloom=.306;R.occlusion=.8;R.background();
}
V screen(Renderer&R,float x,float y){
 return R.eye+(R.fwd+R.rt*((x*R.W-R.shift)/R.focal)+R.up*((R.tilt-y*R.H)/R.focal))*R.focus;
}
void textAt(Renderer&R,string k,float x,float y,float size,V col=one,float anchor=.5,float a=1,float width=.92){
 if(a<.001f)return;
 auto &p=masks.at(k);
 float scale=min(size/180.f,width*R.W/(R.H*p.w)), hw=p.w*scale*R.H/R.W;
 if(x-anchor*hw<.024||x+(1-anchor)*hw>.976||y-.5f*p.h*scale<.022||y+.5f*p.h*scale>.978){
  fprintf(stderr,"Label beyond safe area at %.2f, %s\n",R.t,k.c_str());abort();
 }
 R.label(k,x,y,scale*p.h,a,col,anchor);
}
void tip(Renderer&R,float x,float y,V p,V col,float knee=-1,float a=1){
 if(a<.001f)return;
 V q=screen(R,x,y),b=knee<0?q:screen(R,knee,y);
 if(knee>=0)R.line(q,b,col*a,-2.5,1);
 R.line(b,p,col*a,-2.5,1);R.dotglow(p,col*(a*3.8f),-10,1);R.dotglow(p,col*(a*.27f),-21,1);
}
void ink(Renderer&R,string k,V p,V right,V down,float width,V col){
 // Perspective-correct silkscreen decal on a flat or inclined face.
 const Mask& glyph=masks.at(k); const float height=width*glyph.h/glyph.w;
 V n=unit(cross(right,down)),eye=R.eye;
 float h=dot(n,p-eye);if(h<=.0005f||dot(p-eye,R.fwd)<.09)return;
 int x0=R.W,y0=R.H,x1=0,y1=0;
 for(int i:{-1,1})for(int j:{-1,1}){
  P q=R.project(p+right*(width*.5f*i)+down*(height*.5f*j));if(q.d<=0)return;
  x0=min(x0,(int)floorf(q.x));x1=max(x1,(int)ceilf(q.x));y0=min(y0,(int)floorf(q.y));y1=max(y1,(int)ceilf(q.y));
 }
 int w=glyph.w;
 V dir=R.fwd+R.rt*((x0-R.shift)/R.focal),delta=R.rt/R.focal;
 float scale=glyph.w/width;
 for(int y=max(0,y0);y<=min(R.H-1,y1);y++){
  V ray=dir+R.up*((R.tilt-y)/R.focal);
  for(int x=max(0,x0);x<=min(R.W-1,x1);x++){
   V r=ray+delta*(x-x0); int j=x+R.W*y;
   float id=dot(n,r)/h;if(id<R.depth[j])continue;
   V d=eye+r/id-p;
   float u=dot(d,right)*scale+.5f*w,v=dot(d,down)*scale+.5f*glyph.h;
   int i=(int)u,l=(int)v;if(i<0||l<0||i>=w-1||l>=glyph.h-1)continue;
   auto g=glyph.pix.data()+l*w+i;float a=m(m(g[0],g[1],u-i),m(g[w],g[w+1],u-i),v-l)/255.f;
   if(a>.002f)R.beauty[j]=mix(R.beauty[j],col,a);
  }
 }
}
struct Rig{
 Renderer&R;V o,u,v,w;float sc;
 Rig(Renderer&f,V p=O,float scale=1,float yaw=0,float pitch=0,float roll=0):R(f),o(p),sc(scale){
  auto rotate=[&](V a){return spin(spin(spin(a,X,pitch),Z,roll),Y,yaw);};
  u=rotate(X);v=rotate(Y);w=rotate(Z);
 }
 V dir(V a)const{return u*a.x+v*a.y+w*a.z;}
 V operator()(V a)const{return o+dir(a)*sc;}
 Rig offset(V p,float scale=1)const{Rig b=*this;b.o=(*this)(p);b.sc*=scale;return b;}
 void box(V p,V size,Mat mat,float edge=0)const{R.obox((*this)(p),u*(size.x*.5f*sc),v*(size.y*.5f*sc),w*(size.z*.5f*sc),mat,edge*sc);}
 void peg(V p,V axis,float r,float depth,Mat mat,int sides=18)const{R.rod((*this)(p),dir(axis),r*sc,depth*sc,mat,sides);}
 void screw(V p,V axis,float r)const{bolt(R,(*this)(p),dir(axis),sc*r,Mat(titanium,.49));}
 void print(string k,V p,float width,V c=one,V right=X,V down=Z)const{ink(R,k,(*this)(p),dir(right),dir(down),width*sc,c);}
 void glow(V p,V c,float rad)const{R.dotglow((*this)(p),c,rad*sc);}
 void line(V a,V b,V c,float rad)const{R.line((*this)(a),(*this)(b),c,rad*sc);}
};
