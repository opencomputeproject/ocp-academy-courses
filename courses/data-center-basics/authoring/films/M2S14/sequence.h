// A single chip, two different destinations for its heat.
// Physical scale changes across cuts. Tracers encode direction, not velocity.
#include "cue.h"
const V flame={1.73,.289,.038},sky={.014,.50,1.19},lemon={.67,.96,.47},mint={.035,.83,.63};
const V frost={.61,.87,1},sun={1,.71,.43},night={.013,.032,.055};
void hose(Renderer &f,const Track &p,V dye,float phase,float rad=.058f,float boost=1){
 f.cable(p.pts,rad,Mat(dye*.093f,.35f,dye*(.145f+.06f*boost)),18);
 float L=p.length;
 for(float a=frac(phase/.56f)*.56f;a<L;a+=.56f){
  float u=a/L;V h=p.loc(u); V n=unit(p.loc(u+.004f)-p.loc(u-.004f)); V z=unit(f.eye-h),w=unit(cross(n,z)),j=unit(cross(w,n));V b=h+j*(rad*1.09f);
  float val=s(0,.07f,u)*s(1,.93f,u)*boost;
  for(float i:{-1,1})f.line(b+n*.046f,b-n*.04f+w*(i*rad*.61f),(one*.63f+dye*.55f)*val,.013);
 }
}
void board(Renderer& f,V p,float cut,float flow){
 auto box=[&](V q,V size,Mat mat,float e=.002f){f.box(p+q,size,mat,e);};
 box(V{0,-.099f,0},V{2.45,.054,1.95},Mat(V{.009,.065,.079},.28),.012);
 for(int i=0;i<29;i++){
  int a=i%2?1:-1;
  V pt=p+V{.035f*(i-14),-.07f,.58f*a};
  V elbow=pt+V{.11f*(i%5-2),0,a*.21f};
  f.line(pt,elbow,brass*.45f,.0023);
  f.line(elbow,elbow+Z*(.154f*a),brass*.45f,.0023);
 }
 for(int j:{1,-1}){
  for(int k=0;k<8;k++){
   V q={j*.934f,-.012f,.203f*(k-3.5f)};
   box(q,V{.31,.101,.157},Mat(graph,.23),.009f);
   for(int n=-4;n<=4;n++)box(q+V{.033f*n,.058f,0},V{.011,.024,.143},Mat(titanium,.21));
   for(int n=-1;n<=1;n++)box(q+V{-.207f*j,.004f,.049f*n},V{.042,.049,.029},Mat(brass,.29));
  }
  for(int k=0;k<14;k++){
   V q={(k-6.5f)*.096f,-.039f,j*.693f}; box(q,V{.064,.053,.108},Mat(metal,.48));
   box(q+Y*.029f,V{.021,.009,.055},Mat(rubber));
  }
 }
 box(V{0,-.026,0},V{1.32,.08,1.173},Mat(titanium,.35),.023);
 box(V{0,.048,0},V{1.16,.068,1.12},Mat(V{.009,.096,.079},.23),.017);
 box(V{0,.105,0},V{.92,.046,.844},Mat(silver,.5f,flame*.09f),.013);
 for(int k:{-1,1})for(int j:{-1,1}){
  V q={.198f*k,.134f,j*.193f};box(q,V{.378,.022,.364},Mat(copper,.61,flame*(.6f+.074f*cosf(3*f.t))),.009f);
  for(int a=0;a<10;a++)box(q+V{(a-4.5f)*.032f,.012f,0},V{.004,.002,.325},lit(gold*.46f),0);
 }
 if(cut<.002f)return;
 float h=.145f+(1-cut)*1.24f;
 box(V{0,h+.048f,0},V{1.22,.096,1.03},Mat(copper,.51),.028);
 box(V{0,h+.101f,0},V{1.183,.023,.963},Mat(brass,.31),.008);
 // Exposed parallel channels with a shared collector on either side.
 for(int i=-8;i<=8;i++){
  V q={0,h+.14f,.043f*i};box(q,V{.616,.065,.016},Mat(brass,.39),.002);
  if(i==8)continue;
  for(int j=0;j<16;j++){
   V col=mix(sky,flame,j/15.f);
   V a=p+q+Z*.0215f+X*((j-8.f)*.0385f);
   f.line(a+Y*.014f,a+Y*.014f+X*.039f,col*(.48f+.4f*flow),.017f);
  }
  float v=frac(f.t*.92f+i*.323f);
  f.line(p+q+Z*.0215f+X*((v-.5f)*.56f)+Y*.022f,p+q+Z*.0215f+X*((v-.5f)*.56f+.04f)+Y*.022f,(one+mist)*flow,.009);
 }
 for(int k:{-1,1}){
  V dye=k==1?flame:sky;
  box(V{0,h+.158f,k*.409f},V{1.14,.105,.09},Mat(copper,.46f),.009);
  box(V{k*.532f,h+.161f,0},V{.09,.113,.815},Mat(copper,.38),.012);
  box(V{k*.402f,h+.134f,0},V{.17,.032,.70},Mat(dye*.21f,.21f,dye*.52f),.012f);
  for(int j:{-1,1})bolt(f,p+V{k*.526f,h+.225f,j*.408f},Y,.041f);
  V a=p+V{k*.398f,h+.305f,0};
  f.rod(a,Y,.09,.25,Mat(graph,.36));
  coupling(f,a+Y*.025f,Y,.062f,dye*.63f);
  f.rod(a+Y*.126f,Y,.061f,.008f,Mat(rubber,.1f,dye*.49f),28);
 }
}
void transfer(Renderer& f,V p,float q){
 // Section through two of the alternating channels in a plate exchanger.
 auto box=[&](V a,V d,Mat m,float e=.007){f.box(a+p,d,m,e);};
 box(V{0,0,-.267},V{.70,1.53,.12},Mat(graph,.44),.022);
 for(int i=0;i<8;i++)box(V{0,0,-.35f-i*.034f},V{.68,1.49,.023},Mat(i%2?titanium:metal,.36),.01f);
 for(int k:{1,-1}){
  for(int j:{1,-1}){
   V v=p+V{k*.34f,j*.58f,0};
   f.rod(v,X,.080f,.23f,Mat(metal,.41));
   coupling(f,v+X*(.08f*k),X*k,.056f,j==1?flame*.33f:sky*.32f);
   bolt(f,p+V{.297f*k,.70f*j,.10},Z,.03f);
  }
  box(V{k*.293f,0,0},V{.074,1.48,.163},Mat(metal,.35));
  box(V{0,k*.704f,0},V{.641,.084,.165},Mat(titanium,.27));
  box(V{k*.273f,0,.083},V{.013,1.329,.009},lit(mist*.49f));
  for(int a=0;a<38;a++){
   float u=(a+.5f)/38;
   V col=mix(sky,flame,s(.18,.82,u)*.86f+(k==1?0:.14f));
   box(V{k*.139f,(u-.5f)*1.32f,-.094f},V{.242,.035,.127},Mat(col*.12f,.25,col*.21f),0);
   if(a%3==0)for(int j:{-1,1}){
    V v=p+V{k*.14f,(u-.5f)*1.32f,-.021};
    f.line(v,v+V{j*.107f,-k*.048f,0},col*.21f,.006);
   }
  }
  for(int a=0;a<21;a++){
   float u=frac(f.t*.443f+r(432+a*13));
   float x=k*(.064f+.153f*r(7+a*3));
   V h=p+V{x,(u-.5f)*1.238f*k,0};
   float val=s(0,.08f,u)*s(1,.92f,u);
   f.line(h,h-Y*(k*.079f),mix(sky,flame,(h.y-p.y)*.57f+.5f)*2.13f*val,.011);
   if(a%4==0)for(int j:{-1,1}) f.line(h,h-Y*(k*.03f)+X*(j*.02f),one*val,.009);
  }
 }
 // Continuous metal partition. Only a thermal highlight crosses it.
 box(V{0,0,0},V{.042,1.377,.207},Mat(silver,.55),.006);
 for(int a=-3;a<=3;a++){
  float u=frac(f.t*.75f+a*.11f);V h=p+Y*(.156f*a)+Z*.112f;
  f.dotglow(h,flame*(.47f*q),.062f);
  if(q>.01f && f.t<15.0f){
   float v=s(0,.17f,u)*s(1,.83f,u)*q;
   V b=h+X*((u-.5f)*.194f);
   for(int j:{1,-1})f.line(b,b-X*.028f+Y*(.019f*j),gold*(1.7f*v),.011f);
  }
 }
}
void loop(Renderer& f,float boost=1){
 V p={-2.52f,0,0};board(f,p,1,1);
 Track a(p+V{.398,.572,0});a.curve({-2.12,1.27,0},V{-2.01,1.38,0},V{-1.54,1.38,0}).go({-.41,1.38,0});
 Track b(V{-.41,.22,0});b.go({-1.04,.22,0}).curve({-1.78,.22,0},V{-1.43,.63,1.02},V{-2.003,.63,1.02}).curve({-2.7,.63,1.02},V{-2.92,1.299,.63},V{-2.918,.962,0}).curve({-2.918,.876,0},V{-2.918,.68,0},V{-2.918,.57,0});
 hose(f,a,flame,f.t*1.03f,.052f,boost);hose(f,b,sky,f.t*1.03f,.052f,boost);
}
void dry(Renderer&f,V p,float hot,bool room){
 f.box(p,V{1.167,1.55,.76},Mat(night,.31),.046);
 for(int k:{-1,1}){
  f.box(p+X*(k*.545f)+Z*.38f,V{.082,1.506,.071},Mat(titanium,.41),.012);
  f.box(p+Y*(k*.747f)+Z*.39f,V{1.1,.074,.069},Mat(metal,.41),.009);
  if(room)for(int n=0;n<15;n++)f.box(p+V{0,k*.35f+(n-7)*.042f,.398f},V{.94,.021,.076},Mat(metal,.27),.005);
  else fan(f,p+Y*(.356f*k)+Z*.42f,.324f,f.t*2.61f,1,hot*.32f);
  V a=p+V{-.61f,k*.58f,0};if(!room)coupling(f,a,-X,.061,k>0?flame:sky);
 }
 f.box(p+Z*.465f,V{1.015,.047,.028},Mat(black));
 f.box(p+V{.232,0,.484},V{.38,.013,.014},lit(mint*.85f));
}
void plant(Renderer& f,float out){
 V q={2.63f,.8,0};dry(f,q,out,false);
 for(int k:{-1,1}){
  V dye=k>0?flame:sky;
  Track h(V{.416,.8f+k*.58f,0});
  h.go({2.046f,.8f+k*.58f,0});if(k<0)reverse(h.pts.begin(),h.pts.end());hose(f,h,dye,f.t*.91f,.058,.85f);
  for(int a=0;a<10;a++){
   V b=q+V{(a-5)*.077f,.36f*k,.5f}; Track path(b);path.curve(b+Z*.71f,b+V{.97f,.45f,1.19f},b+V{1.079f,1.00f,1.23f});
   path.flow(f,.64f*f.t+a*.027f,.041f,flame,7,out*.69f);
  }
 }
}
void airCoil(Renderer& f,V p){
 f.box(p-Z*.04f,V{.61,1.486,.744},Mat(graph,.22),.026);
 for(int k:{1,-1}){
  f.box(p+Y*(k*.721f),V{.767,.074,.899},Mat(titanium,.42),.018);
  coupling(f,p+V{-.397f,k*.58f,0},-X,.066f,k>0?flame:sky);
  f.rod(p+V{.33f*k,0,.354},Y,.035,1.444,Mat(silver,.33));
 }
 for(int i=0;i<37;i++)f.box(p+V{0,(i-18)*.036f,.354},V{.675,.013,.11},Mat(titanium,.35),.004);
 for(int j:{1,-1}){
  fan(f,p+Y*(j*.348f)+Z*.447f,.31f,f.t*3.74f,1,.32f);
 }
}
void air(Renderer& f,float hot){
 V end={2.79f,.80f,1.02f};
 dry(f,end,hot,true);
 for(int a=0;a<33;a++){
  V p={.071f+(.5f-r(a+149))*.35f,(a%2?1.15f:.46f)+.459f*(r(a+448)-.5f),.55f};
  Track path(p); V b=end+V{-.595f,p.y-.80f,.15f};
  path.curve(p+Z*.958f+X*.24f,b-X*1.14f,b);
  path.flow(f,f.t*.55f+a*.27f,.051f,flame,6,.62f);
 }
}
void Renderer::mainScene(){
 t=min(t,44.36f);float T=t;
 cy=.46;bg1=V{.002,.006,.014};bg2=V{.022,.064,.109};background();
 exposure=.81f;glare=.087f;bloom=.253f;occlusion=.7f;
 light({-2.98,2.12,.82},mist*.71f,1.62);
 light({-1,2.36,-1.61},aqua*.71f,1.23);
 light({.74,.19,1.58},mist*.39f,1.26);
 light({2.67,2.07,1.97},mist*.34f,1.91);
 auto say=[&](string name,float x,float y,float h,V col=one,float opacity=1){label(name,x,y,h,opacity,col);};
 if(T<c::equipment){
   float u=sm(0,c::equipment,T),w=sm(1.38f,2.55f,T);
   V p={-2.52,0,0};V aim=p+Y*(.14f+.071f*w);
   float yaw=-.71f+.99f*u;
   cam(aim+V{sin(yaw)*2.33f,1.47f+1.139f*u,cos(yaw)*2.33f}*(.838f+.099f*u),aim,39,0,3.2f,0,.139f,.0f);
   shade=.96;light(p+Y*.717f,flame*.28f,.72f);
   board(*this,p,w,s(2.36,3.07,T));
   say("chip",.195,.457,.061,one,1-s(1.4f,1.85f,T));
   say("plate",.187,.391,.046,sun,s(1.86,2.41,T));
   say("hot",.187,.504,.037,one,s(2.74,3.41,T));
 }else if(T<c::l2l){
   float u=sm(c::equipment,9.30,T);
   V aim=mix(V{-2.32f,.895f,.15f},V{-1.31f,.75f,.13f},u);
   cam(aim+V{-.89f+.994f*u,1.65f-.53f*u,2.63f+1.70f*u},aim,36,0,1.67f,0,0,.045);
   loop(*this);transfer(*this,V{0,.8f,0},0);
   say("warm",.30,.10,.053,sun,1-s(7.23,7.63,T));
   say("loop",.5,.107,.053,one,s(7.53,8.10,T));
 }else if(T<c::returning){
   float u=sm(9.4,13.2,T),v=sm(14.6,16.93,T);
   cam(V{1.48f*(1-u)-.15f*v,1.20f-u*.396f,6.48f-3.06f*u},V{0,.8,0},38,0,1.14f,0,0,.011);
   transfer(*this,V{0,.8,0},s(10.64,11.37,T));loop(*this);plant(*this,0);
   say("water",.5,.099,.049,one,1-s(11.04,11.46,T));
   say("wall",.5,.095,.05,sun,s(11.27,11.9,T)*(1-s(14.56,14.95,T)));
   say("split",.5,.094,.052,lemon,s(14.84,15.26,T));
   say("a",.218,.50,.046,one,s(11.19,12.09,T));say("b",.782,.50,.046,one,s(11.19,12.09,T));
 }else if(T<c::alternative){
   float u=sm(c::returning,21.6,T);
   V p={-1.57f+1.597f*u,.74f,.206f};
   cam(p+V{.21f+.845f*u,1.24f+.58f*u,4.47f+2.72f*u},p,35,0,1.12f,0,0,.017);
   loop(*this,1.5);transfer(*this,V{0,.8,0},1);plant(*this,s(19.72,20.41,T));
   say("back",.5,.109,.049,frost,1-s(19.43,19.79,T));
   say("out",.5,.109,.05,sun,s(19.77,20.14,T));
   say("loop",.27,.855,.039,one,s(19.77,20.41,T));say("outdoor",.725,.855,.039,one,s(19.77,20.41,T));
 }else if(T<c::distinct){
   float u=sm(c::alternative,27.58f,T),v=sm(28.04f,32.34f,T);
   V p=mix(V{-1.34,.77,.218},V{-.515,.823,.32},u);p=mix(p,V{.15,.79,.419},v);
   cam(p+V{.59f+1.04f*u-.40f*v,1.338f,.1f+4.76f-.91f*u+3.98f*v},p,36,0,1.29f,0,0,.016);
   loop(*this);airCoil(*this,V{0,.8,0});air(*this,s(30.92,31.43,T));
   say("air",.5,.097,.053,one,1-s(26.21,26.64,T));
   say("coil",.5,.097,.047,sun,s(26.56,27.06,T)*(1-s(30.50,30.9,T)));
   say("room",.5,.097,.051,sun,s(30.9,31.46,T));
   say("loop",.226,.854,.040,one,s(31.16,31.84,T));
   say("path",.781,.88,.04,frost,s(31.16,31.84,T));
 }else if(T<c::cdu||T>=c::confirm){
   bool last=T>=c::confirm;
   float a=last?1:sm(34,37.43,T);
   cam(V{.74f*(1-a),1.73f-.63f*a,5.02f-.4f*a},V{0,.8,0},38,0,1.24,0,0,-.029f);
   transfer(*this,V{-1.24,.8,0},1);airCoil(*this,V{1.24,.8,0});
   say(last?"verify":"choose",.5,.103,last?.046f:.05f,one);
   say("alt",.5,.5,.047,lemon);
   say("viawater",.278,.801,.044,frost);say("viaair",.72,.801,.044,sun);
   if(last){say("tofluid",.278,.902,.037,one);say("toair",.72,.902,.037,one);}
 }else{
   float u=sm(c::cdu,c::confirm,T);V p={-.607,.86,.05};
   cam(p+V{-.39f+.46f*u,.96f-.74f*u,3.97f-.272f*u},p,38,0,1.41f,0,0,0);
   transfer(*this,V{0,.8,0},1);loop(*this);plant(*this,1);
   V h={-1.12,.22,0};
   rod(h,X,.174,.478,Mat(metal,.35),30);
   for(int i=0;i<9;i++)rod(h+X*((i-4)*.039f),X,.18,.018,Mat(graph,.31),24);
   rod(h,Z,.198,.337,Mat(titanium,.23),28);
   rod(h+Z*.177f,Z,.151,.028,Mat(black,.31),28);
   for(int i=0;i<8;i++){float a=i*pi*.25f+T*2.01f;line(h+Z*.198f+(X*cosf(a)+Y*sinf(a))*.049f,h+Z*.198f+(X*cosf(a+.49f)+Y*sinf(a+.49f))*.132f,sky,-4);}
   say("cdu",.5,.092,.05,one);
   say("pump",.416,.88,.038,frost,s(38.88,39.3,T));say("ex",.66,.88,.04,sun,s(39.82,40.4,T));
 }
}
