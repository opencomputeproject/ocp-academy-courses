// A six-sided seed links the opening crystal and the illuminated campus.
const V frost={.44f,.83f,1.28f}, iceBlue={.06f,.395f,1.0f};
void spark(Renderer&R,V p,V c,float size,float k){
 if(k<.003f)return;
 R.dotglow(p,c*k*1.7f,-size*2.8f,1);
 R.dotglow(p,c*k*.31f,-size*10.f,1);
 R.dotglow(p,c*k*.077f,-size*26.f,1);
 for(V d:{R.rt,R.up})for(int q:{-1,1}){
  V x=d*q*(dot(p-R.eye,R.fwd)/R.focal)*(R.H/1080.f)*size*(dot(d,R.rt)>.9f?12:5);
  for(int j=0;j<4;j++)R.line(p+x*j,p+x*(j+1),c*(k*.74f/((j+1)*(j+1))),-size*.54f/(1+j*.3f),1);
 }
}
void sky(Renderer&R,float t,float amt){
 float q=sm(.9,7.6,t);
 // A high, curved horizon. Faint, warm patches of terrestrial light.
 auto limb=[&](float u){return 1.112f-q*.357f+.57f*sq(u-.615f)-.059f*u+.058f*sinf(.65f*t);};
 for(int x=0;x<R.W;x++){
  float u=float(x)/R.W,h=limb(u);
  float aur=.54f+.23f*sinf(28.f*u-t*.36f)+.12f*sinf(62*u+t*.5f)+.08f*sinf(112*u-t*.28f);
  for(int y=0;y<R.H;y++){
   float v=float(y)/R.H,d=v-h;
   V &pix=R.beauty[y*R.W+x];
   pix+=amt*(V{.009,.05,.102}*aur*gauss((d+.11f-.071f*aur)/.156f)+V{.045,.21,.51}*gauss(d/.022f)+V{.28,.63,.98}*gauss(d/.0036f))*s(.051f,-.008f,d);
   pix=mix(pix,V{.0027f,.006,.018}+V{.019,.066,.156}*gauss(d/.073f),amt*s(-.001,.021,d));
  }
 }
 for(int i=0;i<2500;i++){
  int j=i%67;
  float u=frac(r(78+j)+.066f*sq(r(i+58))*(r(223+i)-.5f)+t*.007f);
  float d=.006f+sq(r(590+j))*.36f+(r(i+173)-.5f)*(.029f+sq(r(i*56))*.044f);
  float y=limb(u)+d;if(y>1.02||d<.007)continue;
  V p=R.eye+R.fwd*9+R.rt*((u*R.W-R.shift)*9/R.focal)+R.up*((R.tilt-y*R.H)*9/R.focal);
  R.dotglow(p,mix(V{1,.42,.135},frost,r(j+21))*(.78f*amt*sq(r(i+793))*s(.006,.045,d)),-.45f-1.45f*r(i+91));
 }
}
void snowDust(Renderer&R,float time,float gain){
 for(int i=0;i<1180;i++){
  float z=powf(r(i+790),2.8f),depth=6.95f-z*5.8f;
  float x=frac(r(i+199)+.020f*time*(.3f+z)+(.01f+.032f*z)*sinf(.92f*time+r(i+800)*tau));
  float y=frac(r(i+28910)-time*(.029f+.17f*z)+.023f*cosf(time*.64f+r(i+5)*tau));
  V p=R.eye+(R.fwd+R.rt*((x*1.08f-.04f-R.shift/R.W)*R.W/R.focal)+R.up*((R.tilt/R.H-y*1.088f+.044f)*R.H/R.focal))*depth;
  float w=.4f+1.65f*r(i+21)+sq(z)*r(i+787)*3;
  float b=1+15*spow(z,2)+9*spow(z,3);
  float k=(.02f+.7f*sq(r(i+41)))*(.65f+.35f*sinf(time*2.35f+tau*r(i+304)))*gain;
  V c=mix(frost,V{1,.85,.74},.42f*r(i+79));
  R.dotglow(p,c*(k/(1+.138f*b)),-w-b);
  if(i%7==3)R.dotglow(p,c*k*.13f,-w*4.4f-b);
 }
}
struct Crystal{
 Renderer& R;V p,n,ax;float scale,light,clock;int kind;
 V dir(float a){return spin(ax,n,a);}
 // Cut glass: paired beveled facets, a transparent-looking valley, and
 // two bright blade edges with a separate traveling spectral caustic.
 V hue(V v,V norm,float index){
  V eye=unit(R.eye-v);V refl=norm*2*dot(eye,norm)-eye;
  float e=.5f+.5f*sinf(12*refl.x+6*refl.y+9*refl.z+index*2);
  float h=spow(dot(refl,unit(V{-.52,.62,.45})),3)+spow(1-abs(refl.x+.5f*refl.y-.34f)*.96f,4);
  float g=spow(1-abs(refl.y-.45f*refl.z+.24f),4);
  return light*(V{.018,.057,.147}+V{.105,.49,.78}*sq(e)+V{.85,1.21,1.72}*(h*.97f+.108f)+V{.97,.55,.30}*g*.51f);
 }
 void limb(V a,V b,float rad,float tip,float id,bool detail=true){
  V d=unit(b-a),h=cross(n,d);rad*=scale;tip*=scale;
  V cap=b+d*(tip*.67f),tail=a-d*rad*.17f;
  V top1=a+n*(rad*.61f),top2=b+n*(tip*.61f);
  for(int m:{-1,1}){
   V hi=h*m;
   V u=a+hi*rad,v=b+hi*tip;
   V j=a+rad*(.42f*hi+.456f*n),k=b+tip*(.42f*hi+.456f*n);
   V c=hue(a,n+hi*.1f,id+m),e=hue(b,.75f*n+hi*.66144f,id+.32f*m);
   R.poly(u,v,k,j,e*.39f,c*1.1f,e*.68f,c*1.41f);
   R.poly(top1,top2,k,j,c*.57f,e*.19f,c*.53f,e*.31f);
   R.poly(a-n*rad*.42f,b-n*tip*.42f,v,u,c*.12f,e*.35f,c*.48f,e*.82f);
   R.flat(v,k,top2,cap,c*1.34f);
   R.flat(u,j,top1,tail,c*.7f);
   if(detail){R.line(j,k,(frost*.49f+c*.27f)*light,rad*.128f);R.line(u,v,frost*.62f*light,rad*.077f);}
  }
  R.line(top1,top2,(frost*light)*.72f,rad*.12f);
 }
 void draw(float hex){
  for(int i=0;i<6;i++){
   float a=tau*i/6;
   V d=dir(a)*scale,side=dir(a+pi*.5f)*scale;
   limb(p+d*.144f,p+d*.991f,.037,.017,5+i);
   auto twig=[&](float at,float L,float w,int sign,int k,bool forks){
    V v=(d*.5f+side*(.8660254f*sign));
    V A=p+d*at,B=A+v*L;
    limb(A,B,w,w*.64f,i+at*26+sign*.398f);
    if(forks)for(int c=0;c<k;c++){
     float j=(c+1.f)/(k+1.f);
     V q=A+(B-A)*j;
     float len=L*(.5f-.32f*j);
     limb(q,q+d*len,w*.53f,w*.21f,j*5+i,false);
     if(c!=0||kind!=1)limb(q,q+(v-d)*(len*.81f),w*.45f,w*.22f,6-j*5+i,false);
    }
   };
   for(int h:{-1,1}){
    if(kind==0){
     twig(.239,.16,.018,h,0,false);twig(.309,.23,.022,h,2,true);
     twig(.427,.12,.013,h,0,false);twig(.502,.305,.024,h,3,true);
     twig(.62,.23,.019,h,2,true);twig(.699,.158,.018,h,1,true);
     twig(.781,.13,.014,h,0,false);twig(.851,.073,.011,h,0,false);
    }else if(kind==1){
     twig(.285,.267,.038,h,0,false);twig(.414,.36,.02,h,1,true);
     twig(.565,.145,.018,h,0,false);
     twig(.679,.24,.043,h,0,false);twig(.802,.167,.026,h,0,false);
    }else{
     for(int j=0;j<8;j++)twig(.311f+j*.078f,.107f+.27f*sq(cosf(j*.72f)),.013f,h,3,j==0||j==4);
    }
   }
   V next=dir(a+tau/6)*scale;
   for(float q:{.154f,.194f,.243f}){
    V x=p+d*q+n*(.029f*scale),y=p+next*q+n*(.029f*scale);
    limb(x,y,q==.194f?.017f:.007f,.008,7+i,false);
   }
   if(kind!=2){
    V b=(d+next)*.301f;
    limb(p+b*.58f,p+b,.015,.011,i+1);
    for(V u:{d,next}){
     limb(p+u*.344f,p+b,.011,.018,3+i);
     limb(p+u*.235f,p+b*.72f,.014,.01,5+i);
    }
   }
   for(int j=0;j<5;j++){
    V point=p+d*(j==0?.992f:j==1?.6f:j==2?.809f:.3f)+n*.016f*scale;
    if(j==2||j==3)point=p+d*(j==2?.6545f:.424f)+side*(j==2?.26414f:.199f);
    float k=spow(.5f+.5f*cosf((clock*2.65f)+r(380+i*87+15*j)*tau),6);
    spark(R,point,frost,1.78f+.92f*r(j*3+i),k*light*(.31f+r(27+j*7+i))*(1-hex));
   }
   // When the flakes align, isolate the identical hexagonal seed.
   for(int k=0;k<5;k++){
    const float rd[]={.001f,.098f,.129f,.143f,.157f,.179f},ht[]={.019f,.026f,.04f,.046f,.042f,.028f};
    V z=n*(scale*ht[k]),z1=n*(scale*ht[k+1]);
    V x=p+d*rd[k]+z,y=p+next*rd[k]+z,u=p+d*rd[k+1]+z1,v=p+next*rd[k+1]+z1;
    V C=hue(x,unit(n+(d+next)*(.23f/scale)),float(i+k));
    V c=k==0?C*.066f:k==1?C*.23f:k==2?C*.68f:k==3?C*1.7f:C*.41f;
    R.poly(x,y,v,u,c,c*.57f,c*1.17f,c*.81f);
    if(k==2){R.line(u,v,frost*(.23f+1.5f*hex)*light,.0047f*scale,1);R.line(u,v,iceBlue*.5f*hex,.029f*scale,1);}
   }
  }
 }
};
