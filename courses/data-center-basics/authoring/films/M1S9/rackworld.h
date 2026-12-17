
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
