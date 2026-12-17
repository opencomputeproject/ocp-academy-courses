// M2S7. World axes: Y is vertical, +Z the open rear of the rack.
// Luminous lines are teaching overlays for the power path, not a circuit diagram.
#include "cue.h"
const V ice={.48,.844,1},lime={.719,1,.406},warm={1,.75,.38},lightGray={.76,.843,.94};
const V dc={.348,.962,.066},ac={.018,.537,1.08},amber={1,.461,.053};
const V steel={.083,.132,.188},anod={.022,.045,.079},pcb={.005,.088,.073};
const float sh=2.79f,rail=1.86f;
void words(Renderer& R,string k,float x,float y,float size,V col=one,float anchor=.5,float opacity=1,float maxWidth=.92){
 auto &p=masks.at(k);
 float sc=min(size/180.f,maxWidth*R.W/(R.H*p.w));
 float hw=p.w*sc*R.H/R.W;
 if(x-anchor*hw<.028||x+(1-anchor)*hw>.972||y-.5f*p.h*sc<.026||y+.5f*p.h*sc>.974){
  fprintf(stderr,"Label beyond safe area at %.2f, %s\n",R.t,k.c_str());abort();
 }
 R.label(k,x,y,sc*p.h,opacity,col,anchor);
}
void path(Renderer& f,V p,V q,V color,float u=1,float w=.025,float step=.54,float speed=.78,int over=0){
 if(u<=0)return;
 q=mix(p,q,sat(u)); V d=unit(q-p);float length=len(q-p);
 f.line(p,q,color*1.36f,w*1.88f,over);
 f.line(p,q,color*.16f,w*4.9f,over);
 for(float j=frac(f.t*speed/step)*step;j<length;j+=step)
  f.line(p+d*j,p+d*max(0.f,j-step*.174f),one*2.45f,w*1.27f,over);
}
// Screen-space leader linked to a 3D location. Knee remains fixed in the text margin.
V screen(Renderer& R,float x,float y){
 return R.eye+(R.fwd+R.rt*((x*R.W-R.shift)/R.focal)+R.up*((R.tilt-y*R.H)/R.focal))*R.focus;
}
void pointer3D(Renderer& f,float x,float y,V p,V col,float knee=-1.f){
 V a=screen(f,x,y),b=knee<0?a:screen(f,knee,y);
 if(knee>=0)f.line(a,b,col,-2.25,1);
 f.line(b,p,col,-2.25,1);
 f.dotglow(p,col*3.25,-11,1);f.dotglow(p,col*.48,-21,1);
}
void barPair(Renderer& f,V center,float h,float power){
 // Exaggerated separation and thickness for visibility of both mating contacts.
 f.box(center+Z*.091f,{.37f,h,.073f},Mat(anod,.37),.023);
 for(int j:{-1,1}){
  V p=center+X*(j*.101f);
  f.box(p,{.117f,h,.132f},Mat(copper,.5f,amber*.068f),.019);
  f.box(p+Z*.071f,{.078f,h-.042f,.024f},Mat(brass,.41,dc*(.56f*power)),.009);
  for(int k:{-1,1})bolt(f,p+Z*.087f+Y*(k*(h*.5f-.064f)),Z,.031,Mat(metal,.51),0);
 }
}
void connector(Renderer& f,V p,float power){
 f.box(p-Z*.075f,V{.56,.298,.154},Mat(graph,.26),.02);
 for(int j:{-1,1}){
  V a=p+X*(j*.101f);
  f.box(a,{.161,.193,.169},Mat(black,.36),.012);
  for(int k:{-1,1})f.box(a+X*(k*.071f)+Z*.083f,{.023,.166,.106},Mat(brass,.6,dc*(power*.44f)),.006);
  f.box(a+Z*.087f,{.098,.148,.018},Mat(copper,.51,dc*(power*.34f)),.005);
 }
}
void supply(Renderer& f,V p,float live){
 f.box(p,{.562,.472,.739},Mat(steel,.38),.022);
 for(int i=0;i<7;i++)f.box(p+V{0,.237f,i*.065f-.163f},{.416,.015,.034},Mat(black,.26));
 for(int i:{-1,1})f.box(p+V{.232f*i,.236f,0},{.02,.025,.664},Mat(metal,.39,ac*.33f),.007);
 V a=p+Z*.367f;
 f.box(a,{.492,.405,.039},Mat(black),.014);
 for(int i=0;i<6;i++)f.box(a+V{.121f,.128f-i*.048f,.022f},{.137,.018,.011},metal);
 f.box(a+V{-.083,0,.081},{.239,.242,.172},Mat(anod,.37),.013);
 f.box(a+V{.126,-.164,.022},{.117,.026,.012},lit(dc*live));
}
void tray(Renderer& f,V center,bool conventional,float live,float slide=0){
 V p=center-Z*slide;
 f.box(p,{2.94,.568,3.13},Mat(steel,.33),.038);
 f.box(p+Y*.281f,{2.87,.026,3.01},Mat(metal,.23),.012);
 for(int j:{-1,1}){
  f.box(p+V{1.475f*j,-.089f,0},{.049,.16,3.15},Mat(metal,.44),.012);
  f.box(p+V{1.491f*j,-.095f,0},{.035,.051,3.16},Mat(silver,.23));
  for(int i=0;i<3;i++)bolt(f,p+V{1.471f*j,.154f,float(i)-1},X*j,.033,Mat(titanium,.35),0);
 }
 // Front handles, drive bays and indicators.
 V front=p-Z*1.578f;
 f.box(front,{2.92,.534,.048},anod,.009);
 for(int i=0;i<8;i++){
  V a=front+V{-.994f+.284f*i,0,-.039f};
  f.box(a,{.244,.419,.066},Mat(black,.29),.014);
  f.box(a-Z*.039f+Y*.022f,{.19,.267,.017},Mat(steel,.36),.006);
  f.box(a-Z*.052f-Y*.145f,{.128,.024,.019},lit(dc*.61f*live));
  for(int j=0;j<4;j++)f.box(a-Z*.05f+Y*(.091f-.048f*j),{.14,.022,.012},graph);
 }
 for(int j:{-1,1})f.box(front+V{1.296f*j,0,-.072f},{.113,.398,.136},Mat(titanium,.54),.024);
 // Rear grille, latch screws and status lights.
 V rear=p+Z*1.565f;
 f.box(rear,{2.88,.514,.042},Mat(anod,.26),.009);
 for(int j:{-1,1}){
  for(int i=0;i<2;i++){
   if(j==-1&&conventional&&!i)continue;
   V a=rear+V{j*(.597f+.546f*i),0,.029f};
   f.box(a,{.497,.431,.03},black,.012);
   for(int k=0;k<6;k++)f.box(a+V{0,.142f-.058f*k,.02f},{.423,.024,.018},Mat(metal,.21));
  }
  f.box(rear+V{1.417f*j,0,.038f},{.055,.374,.054},Mat(titanium,.45),.009);
 }
 if(conventional)supply(f,rear+V{-.6,0,-.296},live);
 else connector(f,rear+Z*.106f,live);
 f.box(rear+V{.776,-.178,.059},{.091,.026,.018},lit(dc*live));
}
void shelf(Renderer& f,V origin,float hot,bool close=false){
 V p=origin+Y*sh;
 f.box(p-Y*.318f,{3.045,.098,3.25},Mat(titanium,.47),.021);
 if(!close)f.box(p+Y*.322f,{3.05,.078,3.25},Mat(metal,.47),.023);
 for(int j:{-1,1})f.box(p+X*(1.499f*j),{.077,.665,3.26},Mat(titanium,.54),.016);
 for(int i=0;i<6;i++){
  V a=p+X*(-1.2f+i*.48f);
  float sel=close?(i==2?hot:0):hot;
  f.box(a,{.455,.529,3.15},Mat(mix(steel,metal,sel),.41,ac*(sel*.09f)),.027);
  V front=a-Z*1.588f;
  f.box(front,{.426,.502,.071},Mat(graph,.37),.024);
  for(int k=0;k<5;k++)f.box(front+V{0,.146f-k*.053f,-.039f},{.306,.024,.015},metal);
  f.box(front+V{0,-.176,-.061},{.342,.072,.132},Mat(titanium,.6),.018);
  V b=a+Z*1.589f;
  f.box(b,{.402,.476,.067},Mat(black,.34),.015);
  fan(f,b+Z*.061f,.161f,f.t*.92f+i,0);
  f.box(b+V{0,-.2,.036},{.29,.027,.012},lit(dc*(.44f+.27f*sel)));
  if(close){
   f.box(a+Y*.263f,{.395,.023,2.922},Mat(mix(metal,pcb,sel),.39),.009);
   for(int j:{-1,1}){
    f.box(a+V{j*.205f,.279,0},{.024,.027,3.029},Mat(titanium,.39,sel*ac*.41f),.008);
    for(int k:{-1,1})bolt(f,a+V{.151f*j,.282,1.335f*k},Y,.023);
   }
   for(int k=0;k<12;k++)f.box(a+V{0,.279,-.982f+.061f*k},{.262,.019,.027},Mat(black,.21),.006);
   for(int k=0;k<7;k++)f.box(a+V{0,.279,.772f+.061f*k},{.262,.019,.027},Mat(black,.21),.006);
   if(i==2){
    for(int j:{-1,1}){
     V z=a+V{.126f*j,.352,-.19};
     f.rod(z,Y,.061,.153,Mat(black,.34)); f.rod(z+Y*.083f,Y,.052,.015,Mat(silver,.54));
    }
    for(int j=0;j<6;j++)f.box(a+V{0,.362f,.171f+.048f*j},{.31,.151,.026},Mat(titanium,.5),.007);
    f.box(a+V{0,.391,.019},{.326,.212,.196},Mat(brass,.38),.018);
   }
  }
 }
 for(int j:{-1,1})f.box(p+V{0,.317f*j,1.632},{2.964,.027,.025},lit(ac*(.09f+.63f*hot)));
}
void rack(Renderer& f,V p,bool conventional,float mark,float trace,float drop,float pull=0,float loads=0){
 for(int j:{-1,1}){
  for(int k:{-1,1}){
   V a=p+V{1.58f*j,0,1.65f*k};
   f.box(a,{.151,7.064,.18},Mat(metal,.43),.022);
   f.box(a+X*(j*.079f),{.056,7.03,.077},Mat(steel,.38),.011);
   for(int i=0;i<28;i++)f.box(a+V{0,3.246f-i*.241f,k*.092f},{.065,.101,.01},Mat(black,.18));
   f.rod(a-Y*3.619f,Y,.097,.209,Mat(titanium,.36));
   f.rod(a-Y*3.746f,Y,.164,.074,black);
  }
  f.box(p+Y*(j*3.492f),{3.32,.202,3.501},Mat(steel,.41),.041);
  f.box(p+V{0,j*3.473f,1.751},{3.098,.068,.032},Mat(titanium,.45),.012);
 }
 f.box(p-Y*3.847f,{3.65,.144,4.09},Mat(anod,.43),.059);
 f.box(p-Y*3.943f,{3.49,.06,3.98},Mat(metal,.33),.017);
 if(!conventional){
  shelf(f,p,mark);
  barPair(f,p+V{0,-.12,rail},6.389,mark*.81f);
  V a=p+V{-1.681,3.44,2.012},b=p+V{-.995,sh,1.724};
  Track power(a);power.curve(a-Y*.44f,b+Z*.634f-X*.244f,b);
  f.cable(power.pts,.083,Mat(anod,.41,ac*mark*.42f));
  f.rod(a,Y,.115,.232,metal);
  f.box(b,{.32,.327,.27},Mat(graph,.27,ac*mark*.156f),.023);
  path(f,b+Z*.151f,p+V{0,sh,1.91},ac,trace,.041,.309,.42,1);
  path(f,p+V{0,sh,2.013},p+V{0,-3.199,2.013},dc,drop,.053,.801,1.28,1);
 }else{
  f.box(p+V{-1.359,.035,1.906},{.314,6.587,.28},Mat(steel,.47),.035);
  f.box(p+V{-1.357,.035,2.056},{.092,6.394,.024},Mat(anod,.49,ac*.37f),.008);
 }
 for(int i=0;i<(conventional?9:8);i++){
  float y=-2.936f+i*.687f;
  float jog=i==4?pull:0,live=jog>.029?0:1;
  tray(f,p+Y*y,conventional,live,jog);
  if(conventional){
   V a=p+V{-1.36,y,2.085},b=p+V{-.675,y,2.093};
   f.box(a,{.271,.286,.298},Mat(anod,.4),.02);
   Track wire(a);wire.curve(a+Z*.517f-Y*.39f,b+Z*.46f-Y*.23f,b);
   f.cable(wire.pts,.051,Mat(anod,.38,ac*.74f));
   f.box(b-Z*.138f,{.212,.201,.352},Mat(anod,.39),.021);
   f.box(b-Z*.314f,{.249,.272,.068},Mat(metal,.42,ac*.17f),.018);
   path(f,b-Z*.289f,b-Z*.289f+X*.687f,dc,1,.037,.297,.47,1);
  }else if(live){
   float tap=sat((drop-(sh-y)/6.0f)*14.f);
   V a=p+V{.04,y,1.99};
   path(f,a,a+V{.324,0,-.334},dc,tap,.036,.293,.52,1);
   if(loads>0){
    V b=p+V{.424,y,1.682};
    float u=.49f+.28f*sinf(i*2.76f+1.36f*f.t)+.145f*cosf(i*4.46f-f.t);
    f.box(b+X*.465f,{.963,.193,.061},Mat(black,.17),.017);
    f.box(b+X*(.458f*u),{u*.91f,.116,.068},lit(dc*loads),.008);
   }
  }
 }
}
void board(Renderer& f,V p,bool acServer,float reg,float feed,float output){
 // The same board and camera are used for both power arrangements.
 V mid=p+V{0,-.15,0};
 f.box(mid-Y*.081f,{2.993,.117,3.181},Mat(metal,.4),.024);
 f.box(mid,{2.876,.083,3.068},Mat(pcb,.29),.017);
 for(int j:{-1,1}){
  V end=p+V{j*1.458f,-.119,0};
  f.box(end,{.073,.291,3.159},Mat(titanium,.5),.021);
  f.box(end+V{j*.057f,-.056,0},{.066,.088,3.17},Mat(steel,.36),.009);
  f.box(end+V{j*.101f,-.097,0},{.055,.083,3.14},Mat(titanium,.54),.009);
  for(int k=0;k<3;k++)bolt(f,end+V{0,.152,k-1.04f},Y,.022f);
  for(int k=0;k<3;k++){
   V a=p+V{1.203f*j,.036f,k*.449f-.709f};
   f.box(a,{.274,.266,.377},Mat(graph,.38),.012);
   f.box(a+Y*.131f,{.277,.02,.299},Mat(metal,.34),.008);
   for(int l=0;l<6;l++)f.box(a+V{0,.145f,l*.039f-.098f},{.209,.014,.015},anod);
  }
 }
 // Rear chassis and mating connector. AC alternative carries a discrete PSU.
 V b=p+Z*1.67f;
 if(!acServer)connector(f,b,feed);
 else{
  supply(f,p+Z*1.29f,reg);
  V a=p+Z*1.87f-X*.083f;
  f.box(a,{.25,.24,.262},Mat(graph,.39),.018);
  Track cord(a);cord.curve(a+Z*.66f,p+V{-.609,.13,2.595},p+V{-.345,.008,3.138});
  float highlight=s(c::cord-.17f,c::cord+.32f,f.t);
  f.cable(cord.pts,.056f,Mat(anod,.43,ac*(.31f+highlight*.29f)));
  // Illuminate the cable from its outer end into the inlet. Single travelling highlight.
  for(int k=0;k<18;k++){
   float u=sat(18*feed*1.31f-(17-k));
   if(u>0)f.line(cord.pts[k+1],mix(cord.pts[k+1],cord.pts[k],u),ac*1.6f,.050f,1);
  }
  if(feed>0&&feed<.76f)f.dotglow(cord.loc(1-feed*1.31f),ice*2.5f,-11,1);
  f.rod(cord.pts.back(),unit(cord.pts.back()-cord.pts[17]),.088,.171,metal);
 }
 for(int j:{-1,1}){
  V rear=p+V{j*.887f,-.016,1.426};
  f.box(rear,{1.103,.346,.261},Mat(metal,.39),.026);
  f.box(rear+Z*.127f,{.996,.27,.046},Mat(anod,.26),.014);
  for(int l=0;l<8;l++)f.box(rear+V{l*.109f-.384f,-.005,.154},{.046,.197,.033},Mat(black,.19));
  for(int i=0;i<2;i++){
   V d=p+V{j*(.547f+.399f*i),-.055,.899f};
   f.box(d,{.286,.09,.269},Mat(graph,.23),.011);
   f.box(d+Y*.045f,{.259,.026,.248},Mat(metal,.4));
   for(int k=0;k<7;k++)f.box(d+V{-.107f+.036f*k,.097,0},{.019,.107,.227},Mat(titanium,.48),.005);
  }
  for(int i=0;i<4;i++){
   V a=p+V{j*(.59f+.103f*i),.054,-.231};
   f.box(a-Y*.127f,{.077,.084,1.359},Mat(black,.31),.011);
   f.box(a,{.028,.271,1.258},Mat(pcb,.2),.004);
   f.box(a+Y*.132f,{.048,.019,1.249},Mat(metal,.33),.007);
   for(int k:{-1,1})f.box(a+Z*(k*.653f),{.064,.24,.064},Mat(silver,.36),.008);
   for(int k=0;k<6;k++)f.box(a+V{.021,0,k*.196f-.482f},{.023,.159,.137},Mat(graph,.21));
  }
 }
 // Voltage regulator inductors, capacitors and controller.
 V vr=p+V{0,.007,.634};
 f.box(vr-Y*.076f,{.881,.084,.462},Mat(pcb,.37,dc*reg*.096f),.013);
 for(int i=0;i<5;i++){
  V a=vr+V{-.324f+i*.162f,.043,.034};
  f.box(a,{.139,.153,.191},Mat(steel,.51,dc*(reg*.098f)),.016);
  f.box(a+Y*.08f,{.106,.021,.136},Mat(metal,.44,dc*reg*.343f),.008);
  f.rod(a+V{0,.014,-.178},Y,.051,.168,Mat(black,.3),16);
  f.rod(a+V{0,.103,-.178},Y,.042,.013,Mat(silver,.5),16);
 }
 // Processor heat sink with copper heat pipes.
 V chip=p+V{0,-.039,-.39};
 f.box(chip,{.931,.134,.973},Mat(black,.41),.022);
 f.box(chip+Y*.092f,{.816,.093,.873},Mat(copper,.49,amber*output*.213f),.016);
 for(int i=0;i<13;i++)f.box(chip+V{-.362f+.06f*i,.26,-.013},{.034,.291,.773},Mat(titanium,.61,amber*output*.061f),.006);
 for(int i:{-1,1}){
  V a=chip+V{-.396,.347,i*.241};
  Track pipe(a-Y*.17f);pipe.curve(a-Y*.018f,a,a+X*.149f,8).go(a+X*.643f).curve(a+X*.79f,a+X*.793f,a+X*.793f-Y*.17f,8);
  f.cable(pipe.pts,.027f,Mat(copper,.71));
 }
 V front=p-Z*1.429f;
 f.box(front,{2.838,.482,.204},Mat(steel,.42),.018);
 for(int j=0;j<5;j++)fan(f,front+V{j*.545f-1.091f,0,.125},.207,f.t*.59f+j,0);
 if(acServer){
   path(f,b+V{-.083,.012,.21},b+V{-.083,.176,.053},ac,sat((feed-.75f)*12),.022,.31,.50,1);
   path(f,b+V{-.083,.176,.053},b+Y*.271f-Z*.3f,ac,sat((feed-.833f)*6),.023,.31,.50,1);
 }
 V start=acServer?b+Y*.271f-Z*.3f:b+Y*.104f+Z*.117f;
 path(f,start,vr+Y*.157f,dc,reg,acServer?.037f:.030f,.374f,acServer?.32f:.55f,1);
 path(f,vr+Y*.157f,chip+Y*.416f,amber,output,.031,.398,.63,1);
 if(reg>0)f.dotglow(vr+Y*.167f,dc*reg,-23,1);
 if(output>0)f.dotglow(chip+Y*.421f,amber*output,-27,1);
}
void intro(Renderer& f){
 float t=f.t;
 float turn=sm(.06f,c::central+.56f,t),down=sm(c::example+.39f,c::bar+1.43f,t);
 float angle=m(146.f,25.f,turn)*pi/180-down*.245f;
 V target=V{0,.072f-.24f*sinf(down*pi),0};
 f.cam(target+V{sinf(angle)*15.57f,m(3.12f,-1.43f,down),cosf(angle)*15.57f},target,36.9,0,.36,0,.187,-.043f+.034f*down);
 float hot=s(c::openrack,c::central,t),drop=s(c::nominal,c::bar+.526f,t);
 rack(f,O,false,hot,s(c::central,c::central+1.61f,t),drop);
 auto left=[&](string k,float y,float size,V col=one){words(f,k,.066,y,size,col,0,1,.387);};
 if(t<c::openrack){
  left("ask1",.241,.083);left("ask2",.329,.083);
  for(int j:{0,1}){
   V tint=j?dc:ac,col=j?lime:ice;
   float y=.518f+j*.176f;
   for(int k=0;k<72;k++){
    auto v=[&](float a){return screen(f,.069f+.086f*a,y+(j?0:.027f*sinf(tau*(a*1.73f-t*.71f))));};
    f.line(v(k/72.f),v((k+1)/72.f),tint*.87f,-4.f,1);
   }
   words(f,j?"dc":"ac",.177,y,.058,col,0);
   words(f,j?"direct":"alt",.177,y+.061,.043,one,0);
  }
 }else if(t<c::rectifier){
  left("example",.239,.047,ice);left("shelf",.356,.084);
  if(t>c::openrack+.26f)pointer3D(f,.339,.357,V{-.995,sh,1.847},ac,.411);
  left("central",.576,.056);left("central2",.645,.056);
  left("cutaway",.842,.038,lightGray);
 }else{
  left("example",.165,.047,ice);
  if(t<c::bar){
   left("nominal",.322,.091,lime);left("nominal2",.411,.046);
   left("bar",.612,.056,lime);
   pointer3D(f,.28,.612,V{0,m(sh,-2.92f,drop),2.03},dc,.426);
  }else{
   left("bar",.302,.083,lime);
   pointer3D(f,.352,.304,V{0,-.091,2.051},dc,.381);
   left("distributes",.482,.056);left("distributes2",.551,.056);
   if(t>=c::conversion-.25f)left("converts",.727,.047,ice);
  }
  left("cutaway",.872,.038,lightGray);
 }
}
void shelfDetail(Renderer& f){
 float t=f.t;
 float u=sm(c::rectifier,c::example,t);
 V target={0,sh,.14};
 f.cam(target+V{m(4.22f,3.42f,u),4.86f,5.44f},target,36,0,.51f,0,0,.008);
 shelf(f,O,1,true);
 V a={-2.322f,sh+.467f,.022f},b={-.24f,sh+.48f,.022f},c={2.305f,sh+.463f,.022f};
 for(int j:{-1,1}){
  V v={-.24f+j*.207f,sh+.309f,0};
  f.line(v-Z*1.536f,v+Z*1.541f,amber*.92f,.017,1);
 }
 float in=s(c::rectifier+.44f,c::rectifier+2.22f,t),out=s(c::rectifier+2.22f,c::rectifier+3.09f,t);
 path(f,a,b,ac,in,.035,.577,.97,1);
 path(f,b,c,dc,out,.035,.577,.97,1);
 f.dotglow(b,one*in*1.6,-13,1);
 words(f,"rectifier",.5,.086,.067);
 words(f,"in",.176,.303,.065,ice);
 words(f,"out",.863,.602,.065,lime,.5,out);
 words(f,"module",.784,.259,.059,warm);
 pointer3D(f,.719,.295,b,amber,.678);
 words(f,"convert",.5,.921,.052,one);
}
void detail(Renderer& f,bool conventional){
 float t=f.t;

 float pull=conventional?0:sm(c::contacts-.49f,c::contacts+.83f,t)-sm(c::contacts+1.78f,c::contacts+3.51f,t);
 float drift=sm(c::regulator-.3f,c::regulator+3.67f,t);
 // Continuous cutaway. The camera gradually closes in without switching boards.
 float close=conventional?sm(c::acfeed+.15f,c::inside+.61f,t):0;
 V target={0,.05,.438f+close*.158f};
 f.cam(target+V{6.308f,m(3.71f,5.052f,drift),3.242f},target,34.65f-3.43f*close,0,.49,0,0,.007);
 float feed=conventional?sm(c::cord+.09f,c::psu+.65f,t):s(c::contacts+3.39f,c::contacts+3.67f,t);
 float reg=conventional?sm(c::outputDC-.12f,c::outputDC+1.34f,t):s(c::regulator,c::regulator+1.56f,t);
 float output=conventional?0:s(c::regulator+2.22f,c::regulator+3.352f,t);
 V trayPos=-Z*(pull*1.117f);
 board(f,trayPos,conventional,reg,feed,output);
 if(!conventional){
  barPair(f,Z*rail,2.82,1);
  path(f,V{0,1.35,1.997},V{0,-1.34,1.997},dc,1,.029,.486,.84,1);
 }
 if(conventional){
  float cordOn=s(c::cord-.39f,c::cord+.17f,t);
  float psuOn=s(c::psu-.36f,c::psu+.38f,t);
  float convertOn=s(c::convertAC-.45f,c::convertAC+.62f,t);
  float outOn=s(c::outputDC+.35f,c::outputDC+1.2f,t);
  words(f,"acServer",.5,.086,.063);
  words(f,"supply",.139,.282,.056,ice,.5,cordOn);
  if(cordOn>0)pointer3D(f,.141,.327,V{-.29,.032,2.49},ac*cordOn);
  words(f,"psu",.705,.213,.052,mix(one,warm,convertOn),.5,psuOn,.433);
  if(psuOn>0)pointer3D(f,.578,.255,V{0,.243,1.359},mix(mist,amber,convertOn)*psuOn,.452);
  if(convertOn>0)f.dotglow(V{0,.227,1.365},amber*(.62f*convertOn),-17,1);
  if(outOn>0){
   words(f,"out",.813,.755,.054,lime,.5,outOn);
   pointer3D(f,.766,.715,V{0,.165,.701},dc*outOn);
  }
  words(f,"lead",.5,.912,.048,ice,.5,s(c::cord-.43f,c::cord+.12f,t)*s(c::inputAC,c::inputAC-.33f,t));
  words(f,"incoming",.5,.912,.048,ice,.5,s(c::inputAC,c::inputAC+.33f,t)*s(c::inside+.60f,c::inside+.29f,t));
  words(f,"psuConvert",.5,.912,.048,one,.5,s(c::inside+.60f,c::inside+1.0f,t)*s(c::electronics+.25f,c::electronics-.08f,t));
  words(f,"result",.5,.912,.048,lime,.5,s(c::electronics+.25f,c::electronics+.6f,t));
 }else if(t<c::regulator){
  words(f,"contacts",.5,.086,.063);
  words(f,"bar",.148,.267,.05,lime);
  pointer3D(f,.165,.31,V{0,.772,1.969},dc);
  words(f,"server",.846,.319,.049);
  pointer3D(f,.825,.36,trayPos+V{1.37,.014,-1.212},mist);
  pointer3D(f,.51,.143,trayPos+V{.097,.118,1.784},amber);
  words(f,"slide",.5,.917,.05);
 }else{
  words(f,"regulator",.5,.088,.062,lime);
  pointer3D(f,.495,.138,V{0,.183,.634},dc);
  words(f,"nominal",.147,.497,.058,lime);
  pointer3D(f,.191,.543,V{0,.116,1.967},dc);
  words(f,"lower",.807,.249,.052,warm,.5,output);
  if(output>.29f)pointer3D(f,.769,.282,V{0,.365,-.398},amber);
  words(f,"board",.5,.916,.048);
 }
}
void comparison(Renderer& f,bool final){
 float t=f.t,pull=sm(c::service-.273f,c::service+.728f,t)-sm(c::service+1.482f,c::share-.036f,t);
 V eye={7.85,3.536,21.95};
 f.cam(eye,O,final?33.f:30.7f,0,.39,0,0,final?-.062f:-.026f);
 for(int j=0;j<2;j++){
  // Parallel axes. Position each rack in its own half of the frame.
  V pos=f.rt*((j-.5f)*(final?11.38f:10.531f));
  rack(f,pos,j,1,1,1,j?0:pull*2.199f);
  if(final){
   V a=pos+(j?V{-.536,.487,1.934}:V{-.46,sh,1.85});
   f.dotglow(a,amber*2.03,-18,1);
   if(j)for(int k=0;k<9;k++)f.dotglow(a+Y*(-3.423f+k*.687f),amber*2.f,-13,1);
  }
  words(f,j?"rackAC":"rack48",j?.75:.25,.094,.059,j?ice:lime);
  if(final)words(f,j?"whereServer":"whereShelf",j?.75:.25,.815,.051,one,.5,1,.428);
 }
 if(!final)words(f,t<c::service?"remove":"access",.5,.897,.052);
 else words(f,t<c::checks?"both":t<c::hold?"checks":"end",.5,.912,.049,t<c::checks?warm:one);
}
void sharing(Renderer& f){
 float t=f.t,drift=sm(c::share,c::voltage,t);
 f.cam(V{m(4.927f,1.253f,drift),m(2.144f,-.7f,drift),15.12f},O,36.95,0,.43,0,.183,-.046f+.032f*drift);
 rack(f,O,false,1,1,1,0,s(c::share,c::share+.882f,t));
 auto left=[&](string k,float y,float size,V col=one){words(f,k,.066,y,size,col,0,1,.399);};
 left("shared",.245,.076,lime);
 pointer3D(f,.408,.245,V{-.834,sh,1.821},dc,.421);
 string cue=t<c::load?"pool":t<c::load+2.108f?"capacity":"eff";
 left(cue+"1",.452,.059);left(cue+"2",.523,.059);
 left("loads",.733,.049,ice);
 pointer3D(f,.261,.733,V{.718,-1.563,1.752},ac,.452);
}
void voltageRatio(Renderer& f){
 float t=f.t;
 f.cam(V{0,1.311,12.29},O,30,0,.1);
 words(f,"voltage",.5,.095,.063);
 words(f,"equal",.5,.904,.049,lightGray);
 words(f,"current",.477,.265,.051,ice);
 words(f,"loss",.773,.265,.051,warm);
 // Equal conductor resistance and load power. Doubling V halves I and quarters I²R.
 float amount=s(c::voltage-.161f,c::voltage+1.021f,t);
 for(int j=0;j<2;j++){
  float y=.416f+j*.242f;
  words(f,j?"twice":"base",.059,y,.047,j?lime:one,0,1,.263);
  for(int k=0;k<2;k++){
   V a=screen(f,k?.656f:.362f,y);
   float width=2.673f,v=(j?(k?.25f:.5f):1)*(j?s(c::voltage+1.079f,c::voltage+2.372f,t):amount);
   V color=k?amber:ac;
   f.box(a+X*(width*.5f),{width+.143f,.611,.249},Mat(steel,.33),.083);
   f.box(a+X*(width*.5f)+Z*.108f,{width,.463,.174},Mat(black,.13),.047);
   if(v>.001){
    float w=max(.066f,v*width);
    f.box(a+X*(w*.5f)+Z*.191f,{w,.383,.162},Mat(color*.53f,.44,color*.37f),min(w*.225f,.038f));
   }
   for(int i=1;i<4;i++){
    V p=a+X*(i*.25f*width)+Z*.203f;
    f.box(p,{.021,.411,.184},Mat(black,.18));
   }
   if(j)words(f,k?"quarter":"half",k?.773:.477,.777,.047,k?warm:ice,.5,s(c::voltage+2.18f,c::voltage+2.658f,t));
  }
 }
}
void Renderer::mainScene(){
 t=min(t,c::hold);
 bool full=t<c::rectifier||(t>=c::example&&t<c::contacts-.49f)||t>=c::share&&t<c::voltage;
 cx=full?.68f:.5f;cy=.482f;bg1=V{.002,.005,.009};bg2=V{.022,.055,.099};background();
 light(V{-2.59,4.47,2.214},mist*.581f,2.74f);
 light(V{2.174,3.105,-.637},aqua*.423f,2.351f);
 light(V{3.36,.34,2.273},mist*.271f,2.61f);
 exposure=.744f;glare=.045f;bloom=.25f;occlusion=.616f;
 if(t<c::rectifier)intro(*this);
 else if(t<c::example)shelfDetail(*this);
 else if(t<c::contacts-.49f)intro(*this);
 else if(t<c::cords)detail(*this,false);
 else if(t<c::share)comparison(*this,false);
 else if(t<c::voltage)sharing(*this);
 else if(t<c::acfeed)voltageRatio(*this);
 else if(t<c::both)detail(*this,true);
 else comparison(*this,true);
}
