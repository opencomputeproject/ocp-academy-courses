struct Track{
 vector<V> pts;vector<float> stations;float length=0;
 Track(V p){pts.push_back(p);stations.push_back(0);}
 Track& go(V p){length+=len(p-pts.back());pts.push_back(p);stations.push_back(length);return *this;}
 Track& curve(V b,V c,V d,int steps=18){V a=pts.back();for(int j=1;j<=steps;j++)go(bez(a,b,c,d,j/float(steps)));return *this;}
 V loc(float u)const{
  float q=sat(u)*length;int idx=min((int)pts.size()-1,max(1,int(lower_bound(stations.begin(),stations.end(),q)-stations.begin())));
  return mix(pts[idx-1],pts[idx],sat((q-stations[idx-1])/(stations[idx]-stations[idx-1]+1e-8f)));
 }
 void flow(Renderer& R,float phase,float radius,V col,float count=14,float power=1,float prog=1,float speed=1,bool rim=true)const{
  if(prog<0)return;
  V norm=Y;
  for(int i=1;i<=count;i++){
   float u=frac(phase*speed+i*.618033989f+sin(i*323.f)*.075f);if(u>prog)continue;
   V a=loc(u),d=unit(loc(u+.001f)-loc(u-.001f));V x=unit(cross(d,abs(d.y)<.90f?Y:X)),y=cross(d,x);
   float ang=i*5.26f;V n=cosf(ang)*x+sinf(ang)*y;
   V p=a+n*radius*(rim?1.028f:r(i)*.75f);
   float rr=radius*(.09f+.16f*r(i*719));
   float f=power*(.7f+2.f*r(i*73))*s(0,.025,u)*s(1,.97,u);
   R.line(p,p-d*radius*(.34f+1.65f*r(i*112)),col*f,rr);
   R.dotglow(p,col*(f*.09f),rr*4);
  }
 }
};
void bolt(Renderer& R,V p,V axis,float radius,Mat mat=Mat(metal,.47),int detail=1){
 R.rod(p,axis,radius,radius*.31f,mat,detail?14:8);
 R.rod(p+axis*radius*.18f,axis,radius*.51f,radius*.09f,Mat(rubber,.04),6);
 if(detail)R.rod(p-axis*.14f*radius,axis,radius*1.23f,radius*.17f,Mat(graph,.44),14);
}
void coupling(Renderer& R,V p,V axis,float rad, V col=O,int amount=30){
 int k=0;for(auto [pos,w,l]:{array<float,3>{-1.3,1.1,.24},{-1.f,1.22,.38},{-.69,1.12,.24},{-.35,1.35,.49},{.21,1.31,.62},{.62,1.12,.24},{.83,1.18,.17},{1.16,1.1,.45},{1.51,1.02,.16}}){
  V base=k==2||k==5?rubber:(k==4||k==6?silver:metal);
  R.rod(p+axis*(pos*rad),axis,rad*w,rad*l,Mat(base,k==2?.12:.65,(k==2||k==5)?col*.7f:O),k==3?8:amount);
  k++;
 }
}
inline void pairTitle(Renderer& R,string k,float start,float end,float x,float y,float size,float align=0,V color=one){
 auto& p=masks.at(k+"1");auto& q=masks.at(k+"2");
 float h1=size*p.h/225.f,h2=size*q.h/225.f;
 R.title(k+"1",start,end,x,y,h1,0,align);R.title(k+"2",start,end,x,y+size*1.018f,h2,.153f,align,color);
}
void fan(Renderer& R,V p,float rad,float theta,int detail,float hot=0){
 int n=detail?56:24;V axis=Z;
 auto pos=[&](float x,float y,float z){return p+V{x,y,z}*rad;};
 auto circle=[&](float a,float r,float z){return pos(r*cosf(a),r*sinf(a),z);};
 auto ring=[&](float r0,float z0,float r1,float z1,Mat mat){
  for(int k=0;k<n;k++){
   float u=tau*k/n,v=tau*(k+1)/n;
   R.face(circle(u,r0,z0),circle(v,r0,z0),circle(v,r1,z1),circle(u,r1,z1),mat);
  }
 };
 Mat frame(black,.23),edge(metal,.49);
 for(int k:{-1,1}){
  R.box(pos(0,k*.99,0),V{2.14,.15,.372}*rad,frame,rad*.032f);
  R.box(pos(k*.99,0,0),V{.15,1.88,.372}*rad,frame,rad*.021f);
  for(int j:{-1,1}){
   V at=pos(.861*k,.861*j,.013);
   R.box(at,V{.36,.366,.376}*rad,frame,rad*.044f);
   bolt(R,at+Z*(.224f*rad),Z,.075f*rad,edge,detail);
  }
 }
 ring(1.05,-.17,1.05,.172,frame);
 ring(1.05,.172,.988,.20,edge);
 ring(.988,.20,.929,.155,frame);
 ring(.929,.155,.92,-.196,Mat(graph,.19,fire*(hot*.025f)));
 ring(.978,.193,.986,.197,lit(mix(aqua,fire,hot)*.59f));
 // curved blade sections
 for(int k=0;k<9;k++){
  float ang=theta+k*tau/9;
  auto blade=[&](float u,float v){
   float a=ang-.44f*u*u+.11f*u+(.81f-.268f*u)*v;
   float rr=.235f+.658f*u+.03f*sinf(v*pi)*u;
   return circle(a,rr,.167f*(v-.5f)+.08f*u*u+.03f*sinf(pi*v));
  };
  int steps=detail?8:3,wd=detail?3:1;
  for(int j=0;j<steps;j++){
   for(int q=0;q<wd;q++){
    float a=float(j)/steps,b=float(j+1)/steps,c=float(q)/wd,d=float(q+1)/wd;
    R.face(blade(a,c),blade(b,c),blade(b,d),blade(a,d),Mat(V{.035,.054,.084}*(.9f+.17f*r(k)),.295f,fire*(.014f*hot)));
   }
   if(detail)R.line(blade(float(j)/steps,1),blade(float(j+1)/steps,1),mix(mist,gold,hot)*.21f,rad*.004f);
  }
 }
 R.rod(pos(0,0,-.218),Z,.254f*rad,.057f*rad,Mat(metal,.43),n);
 R.rod(pos(0,0,-.25),Z,.216f*rad,.026f*rad,Mat(black,.22),n);
 R.rod(p,Z,.293f*rad,.38f*rad,Mat(black,.31),n);
 R.rod(pos(0,0,.204),Z,.257f*rad,.04f*rad,edge,n);
 R.rod(pos(0,0,.228),Z,.223f*rad,.031f*rad,Mat(graph,.31),n);
 if(detail){
  R.rod(pos(0,0,.24),Z,.079f*rad,.04f*rad,Mat(silver,.58),18);
  for(int j=0;j<3;j++)bolt(R,circle(tau*j/3,.158,.249),Z,rad*.022f,Mat(metal,.32),0);
 }
}
void studio(Renderer& R,V center,float strength){
 // Studio cyclorama with contact falloff
 V e=R.eye;int w=R.W,h=R.H;
 for(int y=0;y<h;y++){
  V d=R.fwd+R.up*((R.tilt-y)/R.focal);
  for(int x=0;x<w;x++){
   V ray=d+R.rt*((x-R.shift)/R.focal);
   if(ray.y>=-.0001)continue;
   float dist=-e.y/ray.y;
   V p=e+ray*dist;
   V rel=p-center;
   float shade=1/(1+1.85f*(sq(rel.x)+sq(rel.z)));
   float dim=s(.05,4,dist);
   V lights=mist*.028f+aqua*(.026f*gauss((rel.z+1.f)*1.27f));
   float contact=1.f-.91f/(1+34*(sq(max(0.f,abs(rel.x)-.62f))+sq(max(0.f,abs(rel.z)-.465f))));
   float n=hash32((int)floorf(p.x*8000)+(int)floorf(p.z*9000)*937u)&255;
   V col=(V{.003,.007,.013}+lights*(.28f+shade*2.98f+strength*.5f))*contact*(.89f+.22f*n/255.f);
   int idx=y*w+x;
   R.beauty[idx]=mix(R.beauty[idx],col,s(24,4,dist));
   R.depth[idx]=1/dist;
  }
 }
}
void reflection(Renderer& R,float mult,float z0){
 // soft reflection below the equipment footprint
 if(R.eye.y<=.06||R.fwd.z>-.44)return;
 int w=R.W,h=R.H;
 for(int y=h-1;y>=0;y--){
  V d=R.fwd+R.up*((R.tilt-y)/R.focal);
  for(int x=0;x<w;x++){
   V ray=d+R.rt*((x-R.shift)/R.focal);
   if(ray.y>=-.0001)continue;
   float dist=-R.eye.y/ray.y;V pt=R.eye+ray*dist;
   int j=y*w+x;
   if(pt.z<z0||R.depth[j]>1.001f/dist)continue;
   V mid=R.eye+ray*((z0-R.eye.z)/ray.z);
   P sm=R.project(V{mid.x,-mid.y,mid.z});
   float q=abs(mid.y);if(q>1.45f||sm.y>h-8||sm.y<8||sm.x<9||sm.x>w-9)continue;
   int idx=(int)sm.y*w+int(sm.x);V col=O;
   for(int n=0;n<7;n++){
    int ox=(r(n+17)*2-1)*7,oy=(r(n+35)*2-1)*6;
    col+=R.beauty[idx+ox+oy*w];
   }
   R.beauty[j]+=col*(.14285f*mult*gauss(q*2.68f));
  }
 }
}
void Renderer::endcard(float a){
 academy=true;
 float k=sm(-.17,2.15,a),travel=sm(-.5f,5.91f,a);
 float reveal=1-powf(1-sat((a-.052f)/.94f),3);
 float lift=sm(.92,2.1,a);
 // Sweeping caustic and grid pick up the blue-green wash from the Academy intro.
 for(int j=0;j<H;j++){
  float y=(j+.5f)/H;
  float floor0=sin(y*3.6f-.42f*a)*.079f;
  float cut=.704f+.635f*(1-k)+.11f*travel-.258f*y+floor0;
  float cut2=.068f+.074f*cosf(y*4+a*.666f)-.52f*(1-k)-.187f*y;
  float ny=(y-.44f);
  float gridy=s(.451,.5,abs(frac((y-.03f*travel)*10.0f)-.5f));
  for(int i=0;i<W;i++){
   float x=(i+.5f)/W;
   float g=x-cut,gg=x-cut2;
   float vignet=1-.64f*(sq(x-.512f)+sq(y-.441f));
   V col=mix(V{.064,.081,.252},V{.202,.218,.584},sat(.93f-1.16f*sq(x-.34f)-.93f*sq(y-.292f)));
   float t1=x*.46f+y*.486f+.187f*travel;
   col=mix(col,V{.204,.385,.419},s(.491,1.01,t1)*.85f);
   col=mix(col,V{.5529,.776,.247},s(-.14,.364,g)*.81f);
   col+=V{.073,.095,.111}*(gauss(g/.083f)*.686f);
   col+=V{.097,.135,.225}*(gauss(gg/.195f));
   float wave=gauss((g-.026f)/.233f);
   float phase=(g-.178f*sq(y-.53f))*1.64f-1.81f*a;
   float ribs=s(.86,1,cosf(81.f*phase*.153f+sin(3*y+a)));
   col+=V{.099,.134,.148}*(wave*ribs*.26f);
   float gridx=s(.470,.5,abs(frac((x+.026f*travel)*17.778f)-.5f));
   col+=(.023f*(gridy+gridx))*sat(1.65f*abs(x-.5f)+.68f*abs(ny));
   col+=V{.18,.27,.13}*s(.035,.088,g)*(1-s(.091,.37,g))*.21f;
   col*=vignet*(.95f+.05f*reveal);
   col=mix(V{.012,.021,.048},col,s(-.64,.15,a-.25f*x+.013f*y));
   beauty[j*W+i]=col;
  }
 }
 float sz=m(.374f,.252f,lift)*(.86f+.14f*reveal);
 label("logo",.5,m(.506,.303,lift)+.056f*(1-reveal),sz,s(.05,.63,a));
 title("take",55.47,60.43,.5,.565,.065);
 title("url",55.84,60.55,.5,.736,.046);
 float rule=s(1.34,2.19,a);
 if(rule>0){
  int center=H*.658f;
  for(int j=center;j<center+max(1,int(H*.0032f));j++)for(int i=int(W*(.5f-.057f*rule));i<W*(.5f+.057f*rule);i++) beauty[j*W+i]=V{.62,.843,.294};
 }
 fade=1-.97f*s(5.51,6.05,a);
}
