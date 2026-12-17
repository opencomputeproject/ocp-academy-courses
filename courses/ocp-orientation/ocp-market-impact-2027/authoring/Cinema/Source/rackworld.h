
// Row, drops and the equipment they serve. Installation coordinates in metres.
// All camera moves use the same scene origin at the center of the empty bay.
const V steelBlue={.031,.066,.108}, snowMetal={.41,.512,.647}, oxide={.309,.101,.042};
const V amber={1.71,.472,.046},cold={.016,.68,1.73},warm={2.1,.135,.007};
const float spacing=.94f, headHt=2.375f, manifoldX=.349f;
void pipe(Renderer&R,Track& hose,float w,V dye,float lum,float phase,bool reverse=false,int quality=16){
 R.cable(hose.pts,w,Mat(V{.009,.025,.041},.489,dye*lum*.345f),quality);
 if(lum>.006f)hose.flow(R,(reverse?-1:1)*phase,w,dye,min(88.f,7+hose.length/w*.42f),lum*1.73f);
}
void chassis(Renderer&R,V pos,int variant,float live,bool detail){
 Mat dark(black,.131),stainless(titanium,.32),coolSteel(metal,.29),edge(steelBlue,.3);
 R.box(pos+V{0,1.196,-.074},{.683,2.195,1.229},dark,.013);
 for(int j:{-1,1}){
  V u=pos+X*(.36f*j);
  R.box(u+Y*1.2f,{.039,2.155,1.21},variant?stainless:edge,.011);
  for(int k=0;k<18;k++){
   V side=u+V{j*.0205f,.189f+.119f*k,-.007};
   R.box(side,{.006,.004,1.205},dark);
   if(detail)for(int g=0;g<5;g++)
    R.box(side+Y*(.016f+.011f*g)-Z*.318f,{.007,.006,.423},Mat(rubber,.16));
  }
  for(int h:{-1,1}){
   V v=u+Z*(h*.598f);
   R.box(v+Y*1.2f,{.064,2.28,.06},variant?Mat(snowMetal,.42):coolSteel,.007);
   R.box(v+Y*1.18f+X*(.03f*j),{.016,2.105,.069},edge,.004);
   R.rod(v+Y*.036f,Y,.037,.058,dark);
   R.rod(v+Y*.063f,Y,.034,.015,stainless);
   if(detail)for(int k=0;k<35;k++)R.box(v+V{.032f*j,.144f+.061f*k,0},{.012,.026,.018},dark);
  }
 }
 for(int j:{0,1}){
  V u=pos+Y*(.104f+j*2.21f);
  R.box(u,{.782,.09,1.27},edge,.012);
  R.box(u+Z*.648f,{.663,.064,.049},variant?stainless:dark,.008);
  for(int m=0;m<18;m++)R.box(u+V{-.246f+.006f*m,0,.674},{.003,.022,.002},Mat(m%4?metal:silver,.28));
  R.box(u+V{.193,0,.677},{.146,.008,.006},lit((variant?cold:green)*live*1.31f));
  R.dotglow(u+V{.192,0,.681},(variant?cold:green)*live*.39f,.027);
 }
 int count=variant?8:12;float dy=2.094f/count;
 for(int k=0;k<count;k++){
  V p=pos+V{0,.158f+dy*(k+.5f),.556};
  R.box(p,{.65f,dy-.009f,.135f},variant?stainless:edge,.009f);
  R.box(p+Z*.071f,{.579f,dy*.763f,.019f},Mat(rubber,.053),.004);
  for(int g:{-1,1}){
   V lever=p+V{.277f*g,0,.098};
   R.box(lever,{.018f,dy*.71f,.047f},variant?dark:coolSteel,.005f);
   for(int g1:{-1,1})R.box(lever+Y*(g1*dy*.326f)-Z*.011f,{.019,.014,.054},stainless,.003f);
  }
  if(variant&&detail){
   for(int h=-1;h<=1;h++)fan(R,p+V{h*.16f,.009f,.103f},.069f,23*R.t+k*.665f+h*.35f,0,.11);
  }else{
   for(int j=0;j<6;j++){
    V chip=p+V{(j-2.5f)*.077f,0,.09f};
    R.box(chip,{.068f,dy*.621f,.021f},Mat(graph,.24),.003f);
    for(int i=0;i<(detail?6:3);i++)
     R.box(chip+Z*.011f+Y*(dy*(.235f-i*(detail?.083f:.15f))),{.061f,dy*.051f,.008},Mat(black,.188));
    R.box(chip+Z*.012f+Y*(dy*.306f),{.061,.004,.004},coolSteel);
    for(int i=0;i<(detail?4:1);i++){
     float phase=7.9f*r(i*73+j*11+k*123+101);
     float u=(.14f+.94f*s(-.58,.013,sinf(5*R.t+phase*11)))*live;
     V q=chip+V{-.021f+.013f*i,-dy*.244f,.015};
     V c=phase>5.8f?aqua:green;
     R.box(q,{.0071,.0041,.004},lit(c*u));
     if(detail)R.dotglow(q+Z*.003f,c*(.74f*u),.004);
    }
   }
  }
  if(detail)for(int j:{-1,1}){
   V c=j<0?warm:cold;
   V end=p+V{.212f*j,-.039f,.124};
   V base=p+V{j*manifoldX,.018,.185};
   Track tube(base);
   tube.curve(base+Z*.103f,end+V{.02f*j,.003,.172},end,12);
   pipe(R,tube,.011f,c,live*.75f,R.t*1.37f,j<0,9);
   coupling(R,end,Z,.012f,c*.34f*live,11);
   coupling(R,base+Z*.02f,Z,.012f,c*.47f*live,11);
  }
 }
 for(int j:{-1,1}){
  V pt=pos+X*(j*manifoldX)+Z*.726f;V c=j<0?warm:cold;
  Track riser(pt+Y*.136f);riser.go(pt+Y*headHt);
  pipe(R,riser,.029f,c,live*.86f,R.t*.54f,j>0,22);
  for(int i=0;i<5;i++){
   V u=pt+Y*(.196f+.506f*i);
   R.box(u-Z*.055f,{.046,.042,.124},Mat(metal,.28),.003);
   R.rod(u,Y,.034,.038,Mat(titanium,.42),18);
   bolt(R,u+Z*.033f,Z,.012f,coolSteel,0);
  }
  coupling(R,pt+Y*.144f,Y,.027f,c*.52f*live);
  coupling(R,pt+Y*2.327f,Y,.033f,c*.62f*live);
 }
}
void backdrop(Renderer&R,V p,bool floor=true){
 R.bg1=V{.0007,.0018,.0055};R.bg2=V{.032,.068,.13};R.cx=.675;R.cy=.456;
 R.bloom=.525;R.glare=.52;R.occlusion=.71;R.exposure=.83;R.tint=V{.29,.55,.92};
 R.background();
 R.light(p+V{1.23,2.6f,1.16},mist*.95f,1.06);
 R.light(p+V{-1.52,1.8f,1.49},V{.16,.45,1.21},1.28);
 R.light(p+V{-.404,.88,2.45},mist*.56f,1.65);
 if(floor){
  studio(R,p,.41f);
  for(int i=-14;i<=14;i++){
   float j=i*spacing*.5f;
   R.box(V{j,.0007,2},{.0045,.001,12},lit(mist*.070f));
   R.box(V{0,.0007,j},{14,.001,.0045},lit(mist*.070f));
  }
 }
}
void restOfRow(Renderer&R,float brightness=1,int bays=3){
 for(int i=-bays;i<=bays;i++)if(i){
  V p=X*(i*spacing);float g=brightness*.22f;
  R.box(p+V{0,1.19,.01},{.831f,2.313f,1.33f},Mat(black,.15),.011f);
  for(int j:{-1,1}){
   R.box(p+V{.371f*j,1.2,.693},{.04,2.255,.063},Mat(steelBlue,.25),.004f);
   R.box(p+V{.323f*j,1.21,.679},{.032,2.09,.036},Mat(rubber,.116));
   R.line(p+V{.374f*j,.107,.725},p+V{.374f*j,2.29,.725},aqua*g,.005f);
  }
  for(int k=0;k<13;k++){
   V u=p+Y*(.211f+.164f*k)+Z*.691f;
   R.box(u,{.602,.135,.051},Mat(graph,.217),.007);
   for(int j=0;j<6;j++)R.box(u+Y*(.045f-.017f*j)+Z*.025f,{.546,.011,.007},Mat(rubber,.067));
   for(int j=0;j<7;j++){
    V pt=u+V{(.028f*j-.261f),.031,.034};
    R.box(pt,{.016,.007,.008},lit((j%3?green:cold)*g*(.7f+.43f*sinf(R.t*6+r(i*193+k*51+j)*tau))));
   }
  }
 }
}
void hardware(Renderer&R,float join,float power,float flow,bool macro=false){
 // Fixed distribution at the row, separate busways and supply/return headers.
 for(int i:{-1,1}){
  V c=i==1?cold:warm;
  V p=V{0,2.983f+(i<0?.184f:0),.263f};
  R.rod(p,X,.066f,13.4f,Mat(metal,.43,c*flow*.136f),28);
  R.rod(p-Z*.071f,X,.035f,13.4f,Mat(graph,.18),12);
  R.line(p-X*6.6f+Z*.062f,p+X*6.6f+Z*.062f,c*flow*.75f,.0065f);
  for(int k=-6;k<=6;k++){
   V pt=p+X*((k+.5f)*spacing);
   coupling(R,pt,X,.054f,c*(flow*.3f),14);
   R.rod(pt+Y*.413f-Z*.064f,Y,.009,.825,Mat(metal,.19),6);
  }
  V drop=p+X*(manifoldX*i);
  V end={manifoldX*i,headHt+.39f*(1-join),.726f};
  Track inlet(drop);
  inlet.curve(drop+Z*.351f,end+Y*(.304f+.086f*join),end,18);
  pipe(R,inlet,.033f,c,flow,R.t*.932f,i<0,macro?30:16);
  coupling(R,drop+Z*.103f,Z,.037,c*flow,macro?42:16);
  coupling(R,end+Y*.062f,Y,.037,c*flow,macro?48:18);
  R.rod(end+Y*.122f,Y,.039,.025,Mat(black,.238),22);
  V bar=V{0,i>0?3.628f:4.013f,i*.37f-.166f};
  R.box(bar,{14.6,.213,.246},Mat(steelBlue,.34),.015f);
  for(int z:{-1,1})R.box(bar+Z*(.113f*z),{14.63,.246,.034},Mat(metal,.4),.009f);
  for(int k=-6;k<7;k++){
   V p0=bar+X*(k*spacing);
   for(int j:{-1,1}){
    R.box(p0+X*(.44f*j),{.068,.298,.319},Mat(graph,.27),.009);
    for(int m:{-1,1})bolt(R,p0+V{.447f*j,.097f*m,.16f},Z,.018,Mat(silver,.56),0);
   }
   for(int b=-1;b<=1;b++){
    V rail=p0+V{0,.057f*b,.134f};
    float arrival=s(.04,.64,power-.02f*k+.041f*b);
    R.box(rail,{.82,.043,.013},Mat(oxide,.56,amber*arrival*.282f),.004);
    R.line(rail-X*.41f+Z*.009f,rail+X*.41f+Z*.009f,amber*.46f*arrival,.004f);
    float f=frac(R.t*2.03f+b*.167f);
    R.line(rail+X*(.823f*f-.46f)+Z*.009f,rail+X*(.823f*f-.357f)+Z*.009f,amber*arrival*1.39f,.009f);
   }
   R.rod(p0+Y*(.5f*(4.368f-p0.y)),Y,.013,4.14f-p0.y,Mat(silver,.59),8);
   R.box(p0+Y*(4.247f-p0.y),{.373f,.032,1.11},Mat(graph,.21),.004);
   if(abs(k)>4)continue;
   V tap=p0-Y*.242f;
   R.box(tap,{.26,.255,.297},Mat(black,.31),.012);
   R.box(tap+Z*.15f,{.225,.219,.027},Mat(titanium,.24),.007);
   R.box(tap+Z*.169f,{.138,.148,.015},Mat(rubber,.14),.003);
   for(int j=-1;j<2;j++){
    V sw=tap+Z*.19f+X*(.043f*j);
    R.box(sw+Y*.046f,{.026,.014,.007},lit(green*(k==0?power:.143f)));
    R.box(sw+Y*(-.021f+.031f*power),{.031,.064,.038},Mat(steelBlue,.31),.0025f);
    R.box(sw+Y*(-.017f+.031f*power)+Z*.023f,{.036,.019,.018},Mat(metal,.35),.002f);
   }
   if(k!=0)continue;
   for(int n:{-1,1}){
    V out=tap+V{.061f*n,-.107f,0};
    V at=V{n*.118f,headHt-.028f+.351f*(1-join),-.31f+.114f*i};
    Track route(out);
    route.curve(out+V{n*.099f,-.533f,-.53f},at+V{n*.173f,.676f,-.286f},at,28);
    pipe(R,route,.024,amber,power,R.t*1.18f,false,14);
    coupling(R,out-Y*.067f,Y,.022,amber*power*.45f);
    coupling(R,at+Y*.04f,Y,.028,amber*power*.58f);
   }
  }
 }
}
