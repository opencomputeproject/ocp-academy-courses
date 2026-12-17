// Approach the freight entrance from the snowy service yard. A single camera
// follows the crystal over the apron and picks up the skates at the threshold.
void trailer(Renderer&R,V p){
 Mat rail(metal,.42),tire(rubber,.074),skin(V{.213,.306,.419},.31);
 R.box(p+V{0,1.413f,5.41f},{2.68f,2.91f,10.70f},skin,.046f);
 R.box(p+V{0,2.88f,5.41f},{2.724f,.084f,10.77f},Mat(snowMetal,.14),.026);
 R.box(p+V{0,-.185f,5.36f},{2.54f,.303f,10.61f},Mat(black,.23),.022);
 for(int j:{-1,1}){
  for(int i=0;i<31;i++){
   V b=p+V{j*1.343f,1.436f,.244f+i*.338f};
   R.box(b,{.027,2.74,.051},rail);
   if(i%3==0)R.rod(b+X*j*.026f-Y*1.32f,X,.03,.03,lit(amber*1.32f));
  }
  for(float y:{.007f,.085f,2.781f})R.box(p+V{j*1.353f,y,5.42},{.038,.054,10.76},rail);
  for(int i=0;i<3;i++){
   V a=p+V{j*1.044f,-.636f,1.164f+1.028f*i};
   R.rod(a,X,.479,.492,tire,28);
   for(float x:{-.208f,-.111f,.111f,.209f})R.rod(a+X*x,X,.482,.027,Mat(graph,.06),28);
   R.rod(a+X*(.249f*j),X,.282,.035,rail,24);
   R.rod(a+X*(.266f*j),X,.163,.047,Mat(black,.28),20);
   for(int z=0;z<8;z++)R.rod(a+X*(.295f*j)+spin(Y,X,tau*z/8)*.194f,X,.025,.031,Mat(silver,.47),8);
  }
  for(int k=0;k<6;k++)R.box(p+V{j*1.381f,.21f,k*1.72f+.93f},{.019,.059,.988},lit(mix(fire,mist,k%2)*.46f));
 }
}
void dock(Renderer&R,float a){
 // A winter night exterior. The open dock and adjacent trailer share deck height.
 V pale={.57,.773,.957},glow={1.84f,.965f,.353f};
 float opening=sm(8.386f,11.51f,a);
 float yard=s(-.974f,2.916f,R.eye.z);R.fog=m(.069f,.025f,yard);R.fogCol=mix(V{.007,.026,.052},V{.018,.048,.088},yard);
 R.light({-2,4.86,2.91},frost*.72f*yard,5);
 R.light({2,.63,1.282},gold*.57f*yard,2.131);
 R.light({-.1f,2.58,-2.38f},aqua*.86f*yard,4.03);
 R.box({0,-1.27,13},{95,.29,58},Mat(V{.032,.053,.097},.18));
 R.box({0,-.625,-.36},{84,1.23,1.24},Mat(graph,.24));
 R.box({0,7.04,-.498},{74,5.115,.994},Mat(steelBlue,.177));
 R.box({0,9.67f,-9.86},{75,.27,20.43},Mat(snowMetal,.16),.053);
 for(int i=-63;i<64;i++){
  R.box({i*.551f,6.962f,.022f},{.027,4.9,.046},Mat(graph,.21));
  V p={i*.549f,8.677f,.057f};
  R.box(p,{.526,.742,.112},Mat(black,.28,mix(V{.09,.225,.375},V{.643,.35,.119},r(i*42+97))*(.16f+.63f*r(i+282))));
  R.box(p+Z*.065f,{.54,.037,.021},Mat(black,.133));
 }
 for(int i:{0,1,2})R.box(V{0,7.88f+.636f*i,.038},{74,.114,.178},Mat(metal,.367));
 for(int i=-5;i<=5;i++){
  V p={6.4f*i,9.94f,-1.826};
  R.box(p,{5.733f,.452f,2.498f},Mat(steelBlue,.236),.026f);
  for(int q:{-1,1}){
   V pt=p+X*(q*1.403f);
   R.rod(pt+Y*.271f,Y,1.078,.232,Mat(black,.193),24);
   for(int g=0;g<4;g++){V v=spin(X,Y,g*pi/4+a*1.6f+i);R.obox(pt+Y*.398f,v*.956f,Y*.034f,cross(v,Y)*.099f,Mat(titanium,.33));}
   R.rod(pt+Y*.429f,Y,.252,.093,Mat(silver,.27),14);
  }
 }
 for(int i=-4;i<=4;i++){
  V c=X*(i*7.23f);
  R.box(c+V{3.615,2.255,-.44},{2.506,4.58,.88},Mat(V{.093,.141,.221},.22));
  for(int k:{-1,1}){
   V b=c+X*(k*2.195f);
   R.box(b+V{0,2.34,.137},{.442,4.68,.46},Mat(graph,.165),.041);
   R.box(b+V{0,2.243,.35},{.314,4.443,.21},Mat(rubber,.192),.041);
   R.box(b+V{k*.116f,2.256,.457},{.032,4.398,.028},Mat(silver,.38));
   for(int l=0;l<16;l++)R.box(b+V{0,.284f+l*.262f,.472},{.196,.016,.025},Mat(steelBlue,.26));
   R.box(b+V{0,-.394,.357},{.514,.811,.306},Mat(rubber,.067),.064);
   V post=c+V{k*2.379f,-.45f,1.018f};
   R.rod(post,Y,.107f,1.38,Mat(oxide,.257,gold*.31f),12);
   for(int q=0;q<3;q++)R.rod(post+Y*(.513f-.163f*q),Y,.111f,.067,Mat(rubber,.24),12);
   V light=b+V{.337f*k,1.802,.196};
   R.box(light,{.182,.493,.253},Mat(black,.293),.033);
   for(int u:{-1,1}){
    V l=light+Z*.138f+Y*(u*.112f);
    float on=i==0?(u<0?s(.38,.7,opening):1-s(.36,.59,opening)):(u>0?.81:.03);
    V lamp=u<0?green:fire;
    R.rod(l,Z,.067,.041,lit(lamp*(.031f+1.53f*on)),18);
    R.dotglow(l+Z*.023f,lamp*on*.66f,.146);
   }
   R.line(c+V{k*1.786f,-1.11,1.06},c+V{k*1.786f,-1.11,18.86},gold*.54f,-2.7f);
  }
  R.box(c+V{0,4.573,.225},{4.79,.45,.521},Mat(black,.236),.052);
  float lift=i?0:opening*4.51f;
  for(int j=0;j<27;j++){
   float h=lift+(j+.5f)*.169f;
   if(h>4.49f)continue;
   R.box(c+V{0,h,-.027f},{4.182f,.161,.086},Mat(V{.149,.201,.284},.304),.006);
   R.box(c+V{0,h+.041f,.018f},{3.963,.017,.019},Mat(titanium,.22));
   if(j==9||j==10)for(int g=-2;g<=2;g++)R.box(c+V{g*.74f,h,.037f},{.597,.14,.04},Mat(black,.493,aqua*.057f),.02);
  }
  if(lift<4.45f)R.box(c+V{0,lift,.048},{4.179,.081,.174},Mat(black,.194));
  V lintel=c+V{0,5.55f,.149f};
  R.box(lintel,{2.51,1.153,.183},Mat(rubber,.14),.027);
  // Raised bay numerals.
  auto digit=[&](int n,float offset){
   int mask[]={63,6,91,79,102,109,125,7,127,111};
   for(int g=0;g<7;g++)if(mask[n%10]&(1<<g)){
    bool hor=g==0||g==3||g==6;
    float u=hor?0:(g==1||g==2?.185f:-.185f);
    float v=g==0?.362f:g==3?-.362f:g==6?0:(g==1||g==5?.181f:-.181f);
    R.box(lintel+V{offset+u,v,.108f},hor?V{.394,.065,.029}:V{.064,.344,.029},lit(pale*1.057f));
   }
  };
  digit(0,-.301f);digit(i+5,.301f);
  V edge=c+V{0,6.438f,.158f};
  R.box(edge,{6.78,.172,1.675},Mat(metal,.226),.043);
  R.box(edge+Y*.1f,{6.83,.065,1.677},Mat(snowMetal,.123));
  for(int q:{-1,1}){
   V pt=edge+V{q*2.11f,-.105f,.703f};
   R.box(pt,{1.18,.044,.121},lit(glow*1.9f));
   R.line(pt-X*.535f,pt+X*.535f,glow*.34f,.204f);
   R.dotglow(pt,glow*.133f,.503);
  }
 }
 for(int i:{-3,1,3})trailer(R,V{i*7.23f,0,.607});
 for(int k=-23;k<=23;k++){
  float x=k*1.302f;
  for(float depth:{4.81f,10.58f,16.32f})
   R.box({x,-1.115f,depth},{.871,.011,.066},Mat(metal,.264));
 }
 for(int j=0;j<680;j++){
  float x=(r(j*571)-.5f)*79,z=33*r(j+788);
  if(abs(x)<12||abs(x)<19&&z<15)continue;
  V pt={x,-1.113f,z};float h=.671f+r(j+80)*2.551f;
  for(int k=0;k<3;k++){
   V p=pt+Y*(h*(k*.218f+.061f));
   R.tube(p,p+Y*(h*.482f),(.265f-.043f*k)*h,Mat(k==1?V{.041,.078,.125}:steelBlue,.031),8,false,.004);
   R.tube(p+Y*(h*.191f),p+Y*(h*.507f),(.184f-.029f*k)*h,Mat(V{.251,.347,.502},.077),8,false,.002);
  }
 }
}
void transport(Renderer&R,V p){
 // Platform, insulating tread, lash points, wheels and steering indicators.
 R.box(p+Y*.123f,{1.051,.158,1.672},Mat(steelBlue,.37),.035);
 R.box(p+Y*.204f,{1.014,.044,1.66},Mat(black,.22),.016);
 R.box(p+Y*.167f,{1.053,.038,1.671},Mat(brass,.42,gold*.36f),.008);
 for(int j:{-1,1}){
  for(int k:{-1,1}){
   V w=p+V{.443f*j,.088f,.542f*k};
   R.rod(w,X,.091,.194,Mat(rubber,.082),20);
   R.rod(w+X*(j*.099f),X,.059,.009,Mat(silver,.33),20);
   R.rod(w+X*(j*.105f),X,.026,.013,Mat(metal,.18),12);
  }
  V head=p+V{.343f*j,.12,.84f};
  R.box(head,{.187,.027,.018},lit(gold*2.39f));R.dotglow(head+Z*.016f,gold*.48f,.065);
  R.box(p+V{j*.423f,.271f,-.607f},{.078,.109,.176},Mat(oxide,.49,gold*.371f),.012);
 }
}
void corridor(Renderer&R,float a){
 R.fog=.069;R.fogCol=V{.007,.026,.052};
 V floor={.026,.044,.072};float xcam=R.eye.z;
 R.box(V{0,-.074,-14.911},{12.7,.145,30.24},Mat(floor,.121));
 R.box(V{0,5.195,-15.6},{12,.171,31.23},Mat(graph,.177));
 R.box(V{0,2.656,-30},{12.703,5.47,.031},Mat(black,.13));
 for(int j=0;j<21;j++){
  float z=-(j+.5f)*1.45f;
  if(z>xcam+3)continue;
  R.box({0,.002f,z},{11,.002,.009},Mat(steelBlue,.071));
  R.box({0,5.013,z},{11.2,.217,.081},Mat(metal,.23),.013);
  for(int h:{-1,1}){
   V u=V{h*1.839f,0,z};
   R.box(u+Y*.003f,{.067,.004,1.428},Mat(metal,.25,gold*.184f));
   R.box(u+V{h*.094f,.004,0},{.014,.005,1.434},lit(aqua*.51f));
   R.box(u+V{h*.297f,.004,0},{.369,.003,.026},Mat(metal,.19));
   R.box(u+V{h*.76f,.002f,0},{.319,.002,1.413},Mat(black,.21));
   for(int k=0;k<12;k++)R.box(u+V{h*.76f,.005f,k*.115f-.637f},{.283,.003,.038},Mat(graph,.37));
   V side=u+V{h*3.459f,2.45,0};
   R.box(side,{.107,5.043,1.44},Mat((j%4==2?metal:steelBlue),.229));
   for(int k=0;k<14;k++)R.box(side+V{-h*.094f,.148f*k-.514f,0},{.093,.06,1.444},Mat(black,.273));
   R.box(side+V{-h*.135f,-1.44f,0},{.092,.106,1.438},Mat(metal,.208));
   if(j%3==0){
    R.box(side+V{-h*.189f,0,0},{.437,4.97,.256},Mat(steelBlue,.316),.02);
    R.box(side+V{-h*.419f,.685,0},{.045,1.954,.068},lit(frost*1.37f));
    for(int k=0;k<4;k++)R.box(side+V{-h*.426f,-2.284f+.257f*k,0},{.036,.112,.278},Mat(brass,.21,gold*.4f));
   }
   R.box(u+V{-.617f*h,4.863,0},{.321,.056,1.288},Mat(black,.211));
   R.box(u+V{-.617f*h,4.82,0},{.266,.034,1.177},lit(frost*(j%5==0?.73f:1.65f)));
   R.box(u+V{1.827f*h,4.452,0},{.082,.074,1.438},lit(aqua*.77f));
   R.box(u+V{.869f*h,4.762,0},{.286,.096,1.423},Mat(graph,.171));
   R.rod(u+V{.871f*h,4.541f,0},Z,.082,1.45,Mat(metal,.35),10);
   float v=frac(a*.894f-j*.245f);
   R.line(u+V{h*-.195f,.008,.46f},u+V{-h*.195f,.008,-.46f},cold*(.046f+.95f*gauss((v-.45f)/.194f)),.012);
  }
  if(j==10||j==17){
   R.box(V{0,4.404,z},{11.121,1.123,.216},Mat(black,.194),.036);
   R.box(V{0,3.912,z+.118f},{4.43,.053,.07},lit(mist*.976f));
   for(int h:{-1,1}){
    R.box({h*3.864f,1.974,z},{3.21,3.941,.227},Mat(steelBlue,.266));
    R.box({h*2.233f,1.931,z+.133f},{.054,3.84,.077},lit(mist*.971f));
    for(int g=0;g<16;g++)R.box({h*2.513f,.192f+g*.222f,z+.127f},{.217,.092,.045},Mat(black,.24,gold*.297f));
   }
  }
 }
 for(int h:{-1,1}){
  R.box({h*2.183f,.004,-.065},{.027,.009,.361},Mat(silver,.173));
  R.box({h*1.912f,.397,-.692},{.169,.782,.177},Mat(brass,.25,gold*.189f),.023);
  for(int n=0;n<3;n++)R.box({h*1.912f,.286f+n*.17f,-.692},{.17,.074,.183},Mat(black,.312),.007);
 }
 R.box({0,-.009,.161},{3.657,.021,.514},Mat(titanium,.184));
 R.box({0,.002,.196},{3.668,.01,.053},lit(gold*.754f));
 for(int g=-11;g<=11;g++)R.obox(V{.15f*g,.005,-.011f},V{.046f,0,0},Y*.002f,V{.05f,0,.087f},Mat(rubber,.017));
}
void arrival(Renderer&R,float a){
 float drift=sm(5.01,7.45,a),land=sm(5.486,7.744,a),pass=sm(8.043,12.522,a);
 float fadeSky=sm(5.335,7.187,a),indoors=sm(10.9,12.34,a);
 float offset=.218f+.023f*sinf(a*.95f);
 float retreat=1-powf(1-sat(a/2.26f),3);
 float dy=(.03f*sinf(a*1.25f)+.034f*(1-retreat))*(1-drift);
 float run=sm(10.86,20.29,a),sweep=sm(12.655,19.876,a);
 V root=V{0,.005f,-1.161f-17.54f*run};V center=root+Y*1.369f;
 V camExt=bez(V{-15.5,14.3,32.6},V{-9.9,6.9,23.41},V{4.03,1.5,12.22},V{.21,1.5,4.72},sat((a-5.45f)/6.29f));
 V aimExt=V{0,3.366f-1.827f*sm(7.2f,11.84f,a),0};
 float yaw=-.78f*sinf(sweep*pi*1.16f)+.093f;
 float dist=5.223f+1.217f*sinf(pi*sweep);
 V camIn=center+V{dist*sinf(yaw),-.301f+1.322f*sinf(sweep*pi*1.248f),dist*cosf(yaw)};
 V aimIn=center+Y*(.091f-.443f*sm(18.52,20.44,a));
 float focus=1.118f+fadeSky*1.411f;
 float off=m(offset,.173f,drift)-.175f*sm(10.3,11.63,a)+.201f*sm(11.77,13.087,a)-.254f*sm(18.85,20.1,a);
 V eye=mix(camExt,camIn,indoors),aim=mix(aimExt,aimIn,indoors);
 R.cam(eye,aim,38+8*land-6.5f*pass+5.34f*indoors,.079f*drift-.139f*pass+.087f*sin(sweep*pi),3.752f+2.73f*(1-indoors),0,off,dy);
 R.cx=.677f;R.cy=.448;
 R.bg1=V{.001,.003,.009};R.bg2=V{.018,.068,.165};
 R.shade=.88f*(1-drift);R.bloom=.36f+.17f*fadeSky;R.exposure=.83f;R.glare=.435f;R.occlusion=.062f+.438f*fadeSky;
 R.background();
 vector<V> space;
 if(fadeSky<1){
  sky(R,a,1);R.drawBeams();R.beams.clear();if(fadeSky>0)space=R.beauty;
 }
 if(fadeSky>0){
  if(fadeSky<1)R.background();
  corridor(R,a);
  if(R.eye.z>-.98f)dock(R,a);
  if(a>8.163f){
   R.light(root+V{1.546f,2.97f,1.46},mist*1.287f,1.984f);
   R.light(root+V{-1.558,1.762,1.279},V{.224,.493,.97},1.48);
   R.light(root+V{-.478,.165,1.294},gold*.595f,.837f);
   transport(R,root);chassis(R,root+Y*.219f,0,0,true);
   if(indoors>.45f)reflection(R,.22f*s(.45f,.83f,indoors),.72f+root.z);
  }
  if(fadeSky<1){
   R.drawBeams();R.beams.clear();
   for(int j=0;j<R.W*R.H;j++){R.beauty[j]=mix(space[j],R.beauty[j],fadeSky);R.depth[j]=0;}
  }
  R.copyShade=.963f*sm(5.404f,6.968f,a)*(1-sm(11.16f,11.79f,a))+.977f*sm(11.83f,12.537f,a)*(1-sm(19.1f,19.79f,a));
 }
 snowDust(R,a,1-s(10.72,12.38,a));
 float size=m(2.32f,1.097f,retreat)+.058f*cosf(a*1.47f);
 if(a<11.978f){
  float f=1-sm(10.7f,11.996f,a);
  float radius=size*m(1.f,.373f,sm(5.651f,8.69f,a))*m(1.f,.153f,sm(7.85f,11.9f,a));
  V ctr=eye+R.fwd*focus+R.up*(focus*(.014f*sinf(a*1.56f)+drift*(.091f*sinf((a-4.88f)*1.31f)+.055f-.061f*pass)))+R.rt*(focus*.151f*drift*sinf((a-4.42f)*1.36f)*(1-.68f*pass));
  V n=spin(spin(-R.fwd,R.rt,.49f*sin(a*1.41f)+.75f*(1-retreat)),R.up,.44f*cos(a*1.03f)-.16f);
  V axis=spin(unit(cross(R.up,n)),n,-.48f+.467f*a+.12f*sinf(a*1.16f)+2*drift+pass*2.f);
  Crystal flake{R,ctr,n,axis,radius*focus*.25f*f,.71f,a,0};flake.draw(0);
  R.focus=m(focus,len(eye-aim),s(5.66,7.61,a));
  R.aperture*=1-.984f*sm(5.92,7.214,a);
 }
 R.aperture*=.19f+.81f*sm(11.88,12.674,a)+.81f*(1-fadeSky);
 R.zoomBlur=.11f*gauss((a-6.448f)/.447f)+.19f*gauss((a-11.671f)/.366f)+.28f*s(19.57,20.01,a);
 R.fade=.21f+.79f*s(0,.42,a);
 pairTitle(R,"snow",.55,3.16,.071,.432,.093,0,V{.75,.91,1});
 pairTitle(R,"question",3.17,5.96,.071,.432,.102,0,one);
 pairTitle(R,"rackQ",6.015,8.368,.066,.426,.096,0,one);
 pairTitle(R,"answer",8.391,11.488,.066,.435,.078f,0,V{.83,.925,1});
 R.title("tag",12.089,15.55,.067,.333,.0245f,0,0,V{.61,.853,1});
 R.title("spec",12.217,15.55,.063,.453,.088,0,0);
 R.title("version",12.401,15.55,.063,.549,.086,0,0,V{.78,.916,1});
 R.title("origin",15.65,19.412,.064,.392,.059f,0,0,V{.809,.912,1});
 R.title("together",15.789,19.412,.064,.471,.047f,0,0,V{.809,.912,1});
 R.title("others",16.161f,19.412,.063,.569,.069f,0,0);
}
