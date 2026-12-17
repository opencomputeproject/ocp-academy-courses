// A change of camera at the wheels carries the motion through into the row.
void positioning(Renderer&R,float a){
 float raise=sm(.08,2.29,a),seat=sm(-.96,5.86,a),up=sm(4.74,6.33,a),slip=sm(.002,5.31,a);
 V p=Z*(5.94f*(1-seat));
 V at=p+V{.338f-.338f*raise,.18f+1.163f*raise+.926f*up,.61f-.474f*raise+.42f*up};
 float phi=.922f*(1-slip)-.113f*slip-.367f*up;float r=1.11f+3.867f*raise-3.153f*up;
 V eye=at+V{r*sinf(phi),-.047f+1.196f*raise-.95f*up,r*cosf(phi)};
 R.cam(eye,at,41.f+5.01f*up,-.091f+.113f*raise-.217f*up,4.49,0,.192f+.023f*raise-.139f*up);
 R.fog=.111f;R.fogCol={.006,.02,.047};
 backdrop(R,p);R.copyShade=.921f*sm(-.05,.51,a)*s(5.756f,5.011f,a);
 R.zoomBlur=.228f*(1-s(0,.59,a))+.247f*s(5.36f,6.f,a);
 R.light(p+V{.852,.41,1.219},gold*(1-raise)*.97f,.57f);
 restOfRow(R,1,5);hardware(R,0,0,0);
 for(int j:{-1,1}){
  V p0=V{j*.576f,.006,-.78f};
  R.line(p0,p0+Z*10,mist*.89f,-1.93f);
  R.line(p0,p0+Z*10,cold*.117f,-9.f);
  for(int k=0;k<36;k++){
   V q=p0+Z*(k*.247f);
   R.line(q,q+X*(j*(k%4?.062f:.195f)),mist*.786f,-1.4f);
   float u=frac(k*.092f+a*.91f);
   V chevron=q+X*.246f*j;
   for(int v:{-1,1})R.line(chevron,chevron+V{v*.084f,0,.078},cold*(.17f+1.94f*gauss((u-.5f)/.141f)),-2.43f);
  }
  V u=V{j*.495f,.009,.836f};
  V dye=mix(aqua,green,s(4.397,5.127,a));
  R.line(u,u+Y*2.683f,dye*.724f,-1.741f);
  R.line(u+Y*2.683f,u+Y*2.683f-X*(.495f*j),dye*.771f,-1.71f);
  R.line(u+Y*2.683f,u+Y*2.683f-Z*1.531f,dye*.824f,-1.85f);
  spark(R,u+Y*2.683f,mist,2.f,gauss((a-5.08f)/.24f));
 }
 chassis(R,p+Y*.219f,0,0,true);transport(R,p);
 reflection(R,.294f,p.z+.826f);R.dust(288,.2);
 R.title("dock",20.185,25.481,.068,.331,.028,0,0,V{.57,.81,1});
 pairTitle(R,"trip",20.355,22.984,.066,.463,.086f);
 R.title("weight",23.014,25.514,.065,.459,.096,0,0);
 R.title("move",23.287,25.514,.067,.576,.067,0,0,V{.865,.929,1});
}
V screenPoint(Renderer&R,float x,float y){
 return R.eye+R.fwd+R.rt*((R.W*x-R.shift)/R.focal)+R.up*((R.tilt-y*R.H)/R.focal);
}
void cueLine(Renderer&R,float x,float y,float x2,float y2,V color,float width){
 R.line(screenPoint(R,x,y),screenPoint(R,x2,y2),color,-width,1);
}
void pointTo(Renderer&R,string key,float y,float height,float appear,float fade,V target,V hue){
 float k=s(appear,appear+.413f,R.t)*s(fade,fade-.31f,R.t);if(k<.001f)return;
 auto mark=R.project(target);float px=mark.x/R.W,py=mark.y/R.H;
 float x=.357f;
 float f=sm(appear+.022f,appear+.761f,R.t);
 float turn=m(x,.416f,min(f*2,1.f));
 cueLine(R,x,y,turn,y,hue*k*4.97f,1.44f);
 if(f>.5f)cueLine(R,.416f,y,m(.416f,px,f*2-1),m(y,py,f*2-1),hue*1.33f*k,1.48f);
 if(f>.6f){
  V c=hue*k*s(.671,1,f);
  R.dotglow(target,c*2.14f,-6.34f,1);R.dotglow(target,c*.413f,-22.4f,1);
  for(int i=0;i<36;i++){
   auto p=[&](int i){return screenPoint(R,px+.0052f*cosf(tau*i/36),py+.00924f*sinf(tau*i/36));};
   R.line(p(i),p(i+1),c*.98f,-1.44f,1);
  }
 }
 R.label(key,.068,y+.017f*(1-k),height,k,V{.942,.969,1},0);
}
void plenum(Renderer&R,float live,float h){
 // Floor at 0.00. The underside of the primary steel is at 18 ft.
 const float soffit=5.4864f;
 Mat steel(V{.095,.146,.217},.299),seam(titanium,.23);
 for(int j:{-1,1}){
  V t=V{0,soffit,j*.819};
  R.box(t+Y*.027f,{14,.054,.388},seam,.007);
  R.box(t+Y*.234f,{14,.389,.087},steel,.01);
  R.box(t+Y*.438f,{14,.053,.33},seam,.007);
  for(int i=-9;i<10;i++){
   R.box(t+V{i*.71f,.225,0},{.024,.387,.335},steel);
   bolt(R,t+V{i*.71f,.234,.163},Z,.041,seam,0);
  }
  R.line(t+V{-6.9,0,.193},t+V{6.9,0,.193},mist*(.13f+.67f*h),.009);
  R.box(V{0,4.27f,j*.71f},{13,.113,.133},steel,.014f);
  R.box(V{0,4.359f,j*.71f},{13,.043,.14},seam);
 }
 for(int k=-7;k<=7;k++){
  V at=V{k*.897f,4.35,-.08};
  R.box(at,{.061,.097,1.69},steel,.003f);
  R.rod(at+V{.018f,.546,-.625},Y,.012f,1.125f,Mat(metal,.51),9);
  for(int j:{-1,1})R.box(at+V{.014f,.577f,j*.729f},{.022,1.123,.021},Mat(metal,.21));
 }
 R.box({0,4.884,-.752},{14,1.04,.047},Mat(black,.043,aqua*live*.019f));
 // Air returns through the opening and flows parallel to the beams.
 for(int j=0;j<460;j++){
  float d=r(j*336+7),h0=r(j*72+15),u=frac(r(j*78+119)+R.t*(.51f+.363f*d));
  auto where=[&](float v){
   return V{(h0-.5f)*9+3.11f*v*v,4.36f+(.116f+d*.805f)*s(0,.45f,v)+.048f*sinf(4.9f*v+tau*d),.47f-r(j+89)*.9f};
  };
  float amp=live*.79f*s(0,.14,u)*s(1,.844,u);
  V dye=mix(V{.24,.714,1.027},V{.575,1.16,.729},d);
  float radius=.003f+.0074f*r(j*487);
  for(int n=0;n<4;n++)R.line(where(u-n*.024f),where(u-.024f*(n+1)),dye*amp*(1-.204f*n),radius);
 }
}
void services(Renderer&R,float a){
 float rise=sm(-.84f,4.301f,a),wide=sm(3.686f,6.207f,a),exit=sm(6.93,8.341,a);
 float live=s(.294f,.94f,a),liquid=s(0,.54,a),air=s(1.61,2.655,a);
 V target=mix(V{0,2.317,.584f},V{0,3.77,.152f},rise);target=mix(target,V{.354f,2.739,0},wide);
 float yaw=-.517f+.906f*s(0,5.68,a)+.372f*exit;
 float length=1.783f+3.482f*sm(-.297f,4.72f,a)+4.223f*wide+2.697f*exit;
 V eye=target+V{length*sinf(yaw),-.302f+.579f*rise+1.124f*wide+4.22f*exit,length*cosf(yaw)};
 R.cam(eye,target,43-4.58f*wide+3.66f*exit,-.09f+.1f*rise+.098f*exit,2.64f,0,.158f+.024f*rise-.072f*exit);
 R.fog=.061;R.fogCol=V{.0029,.014,.034};
 backdrop(R,O,wide>.001f);R.copyShade=.994f*(1-.823f*exit);
 R.exposure=.705f;R.zoomBlur=.256f*(1-s(0,.49,a))+.203f*s(7.576,8,a);
 R.light(target+V{-.221,1.23,1.736},mist*.896f,1.238);
 R.light({.3,4.752,.096},aqua*(.511f*air),1.18);
 R.light({.185,3.491,.565},amber*.419f*live,.352f);
 hardware(R,1,live,liquid,true);
 plenum(R,air,wide);
 // Concealed return space and installed racks below.
 restOfRow(R,1,6);
 chassis(R,O,0,live,true);
 R.dust(289,.27);
 float k=sm(4.971,6.027,a)*s(7.779,7.44,a);
 if(k>.001){
  auto top=R.project(V{-1.028f,5.4864,.896}),bottom=R.project(V{-1.028f,0,.896});
  float x=.46f,y=top.y/R.H,z=bottom.y/R.H;
  V c=V{1.38,1.88,2.68}*k;
  cueLine(R,x,z,x,m(z,y,k),c,1.8);
  cueLine(R,x-.012f,z,bottom.x/R.W,z,c*.84f,1.5);
  if(k>.812f)cueLine(R,x-.012f,y,top.x/R.W,y,c*.84f*s(.812,1,k),1.5);
  for(int i:{-1,1}){
   cueLine(R,x,z,x+.005f*i,z-.023f,c,1.9);
   if(k>.926f)cueLine(R,x,y,x+.005f*i,y+.023f,c*s(.926f,1,k),1.92f);
  }
 }
 R.title("over",26.185f,30.86f,.069,.273,.025f,0,0,V{.598,.852,1});
 pointTo(R,"pipe",.646f,.061,26.325f,30.843f,V{-.612f,2.982f,.344f},aqua);
 pointTo(R,"bus",.518f,.054f,27.348f,30.843f,V{-.217,3.628,.344f},gold);
 pointTo(R,"air",.396f,.058f,28.469f,30.843f,V{-.382f,4.891,.352f},V{.427,1.074,.713});
 R.title("hgt",30.882f,33.727f,.064,.384,.076f,0,0);
 R.title("beam",31.158f,33.727f,.067,.517,.049,0,0,V{.793,.902,1});
 R.title("two",31.316f,33.727f,.067,.591,.061,0,0,V{.793,.902,1});
}
// Plan over the equipment mix. Next, locate a demanding position. No row
// total is inferred from these illustrative boxes or the local peak target.
void bay(Renderer&R,V p,int id,float live,float emphasis){
 auto mid=p+Y*1.21f;
 float seed=r(id*18+73),width=.809f+.056f*seed;
 V dye=mix(cold,mist,.14f+.59f*r(id*57-91));
 V body=mix(black,steelBlue,seed);
 R.box(mid,{width,2.341f,1.321},Mat(body,.179),.009);
 R.box(mid+Y*1.172f,{width-.026f,.046f,1.252f},Mat(steelBlue,.32,dye*.057f*live),.017f);
 for(int q=0;q<3;q++){
  V v=mid+V{0,1.201f,(q-1)*.327f};
  R.box(v,{.595,.023,.219},Mat(graph,.141));
  for(int k=0;k<5;k++)R.box(v+Z*(.041f*(k-2))+Y*.014f,{.504,.012,.022},Mat(rubber,.18));
 }
 for(int j:{-1,1}){
  R.box(mid+V{j*.352f,0,.667},{.059,2.238,.021},Mat(graph,.25));
  R.line(mid+V{j*.376f,1.214f,-.619f},mid+V{j*.376f,1.214f,.641f},dye*live*.58f,.0085f);
  R.line(mid+V{j*.375f,-1.142f,.687},mid+V{j*.375f,1.213f,.687},dye*live*.91f,.008f);
  R.line(mid+V{-.377f,1.217f,j*.631f},mid+V{.376f,1.217f,j*.631f},dye*live*.72f,.011f);
 }
 int c=seed<.31f?9:seed<.71f?13:18;
 for(int i=0;i<c;i++){
  V u=mid+V{0,2.158f*((i+.5f)/c-.5f),.683f};
  R.box(u,{.61f,2.041f/c,.081f},Mat(graph,.196,dye*live*.017f),.009);
  for(int k=0;k<3;k++)R.box(u+Z*.043f+Y*((k-1)*.51f/c),{.536f,.357f/c,.009f},Mat(rubber,.212));
  for(int k=0;k<3;k++){
   float phase=tau*r(id*2644+i*19-k*31);
   V q=u+V{-.243f+.042f*k,.064f/c,.052f};
   R.box(q,{.021,.009,.006},lit((k==0?green:mist)*(.28f+.69f*live)*(.63f+.38f*cosf(5*R.t+phase))));
  }
 }
 if(id%4==0){
   for(int w:{-1,1}){
    V left=mid+V{w*.287f,.064f,.747};
    R.rod(left,Y,.021f,2.18,Mat(metal,.42,(w>0?cold:warm)*live*.29f),9);
    for(int j=-2;j<=2;j++)R.rod(left+Y*(j*.368f),Y,.028,.055,Mat(silver,.317),10);
   }
  }
  R.line(mid+V{-.29,1.127,.693},mid+V{.29,1.127,.693},mist*live,.011);
}
void densities(Renderer&R,float a){
 float scale=sm(-.531f,2.4f,a),isolate=sm(2.632f,4.948f,a),local=sm(3.395f,4.817f,a);
 float pulse=sm(3.397f,4.143f,a),drift=sm(.44f,7.613f,a),push=sm(7.169f,8.144f,a);
 float yaw=.816f-.347f*scale-.878f*drift+.32f*push;
 float pitch=.546f+.382f*scale-.739f*isolate-.126f*push;
 float dist=m(12.7f,25.17f,scale);dist=m(dist,6.896f-.868f*sm(4.71,7.71,a),isolate);dist=m(dist,1.032f,push);
 V aim=mix(V{0,1.622f,.162f},V{0,1.09,-4.151},scale);
 aim=mix(aim,V{0,1.542,.16},isolate);aim=mix(aim,V{.13f,1.184f,.645},push);
 V dir=V{sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
 R.cam(aim+dir*dist,aim,41-.97f*local+4*push,.097f-.136f*scale+.096f*local-.17f*push,3.1f,0,.145f+.048f*isolate-.196f*push);
 R.bg1=V{.001,.003,.009};R.bg2=V{.063,.107,.159};R.cx=.62;R.cy=.44;
 R.fog=.034f;R.fogCol=V{.006,.016,.039};R.tint=aqua;R.exposure=.841f;R.glare=.389f;R.bloom=.504f;
 R.copyShade=.98f*sm(.091f,.594f,a)*(1-push);
 R.zoomBlur=.261f*s(.67f,0,a)+.132f*gauss((a-3.821f)/.427f)+.457f*push;
 R.background();
 R.light({-.832,2.405,1.7},mist*(.64f+.479f*local),1.901);
 R.light({2.728,4.785,-4.203},V{.264,.593,1.174},4.51f);
 R.light({.08,2.417,.756},amber*.357f*local,1.195);
 R.box({0,-.099,-5.2},{31,.196,24},Mat(V{.006,.018,.028},.099));
 for(int k=0;k<5;k++){
  float z=-3.819f*k;
  for(int h:{-1,1}){
   V p=V{0,.011,z+h*.988f};
   for(int l=-8;l<=8;l+=2){ V b=p+X*(l*spacing);R.dotglow(b,gold*.64f,-3.4);R.dotglow(b,gold*.123f,-11.4);}
   R.line(p-X*8.135f,p+X*8.135f,mist*.25f,.014f);
   R.box(p+X*8.23f,{.023,.009,1.852},lit(aqua*.22f));
   R.box(p-X*8.23f,{.023,.009,1.852},lit(aqua*.22f));
   if(k){
    V p2=p+Y*2.631f;
    R.box(p2,{16.434,.062,.084},Mat(metal,.247));
    R.line(p2+Y*.036f-X*8.15f,p2+Y*.036f+X*8.15f,aqua*.45f,.013f);
   }
  }
  for(int i=-8;i<=8;i++){
   V p=V{i*spacing,0,z};
   float wave=(a-.031f)*6.11f-(i+7+k*2.04f);
   float g=(.204f+.621f*s(-.862,.12,wave)+1.153f*gauss(wave/2.f))*(1-.879f*pulse);
   if(i||k)bay(R,p,i+57*k,g,local);
   for(int j=0;j<4;j++){
    V tick=p+V{-.36f+j*.233f,.015f,1.17f};
    R.line(tick,tick+Z*(j==0?.193f:.091f),mist*g,.013f);
   }
   if(k==0&&abs(i)>1){
    V ref=p+Y*2.445f;
    float stagger=.296f+.558f*r(i*72);
    R.line(ref-Y*.021f,ref+Y*stagger,cold*(1-pulse)*.889f,.021f);
    R.line(ref+Y*stagger-X*.362f,ref+Y*stagger+X*.362f,aqua*(1-pulse)*.801f,.033f);
   }
  }
 }
 chassis(R,O,0,.498f+.502f*pulse,true);
 if(pulse>0){
  for(int j:{-1,1}){
   V v=V{.465f*j,.041,.872f};
   R.line(v,v+Y*2.571f,amber*pulse*1.2f,.011f);
   R.line(v,v+Y*2.571f,gold*pulse*.222f,.039f);
   R.line(v,v-Z*1.637f,amber*pulse,.014);
   R.line(v+Y*2.571f,v+Y*2.571f-Z*1.637f,amber*pulse,.014);
   R.line(v+Y*2.571f,v+Y*2.571f-X*(j*.465f),amber*pulse,.014);
   V p=V{j*manifoldX,headHt,.726};
   V dye=j<0?warm:cold;
   if(local<.001f)continue; Track bend(p);
   bend.curve(p+Y*.659f*local,p+V{j*.016f,.686f,-.146}*local,p+V{j*.026f,.686f,-.466f}*local).go(p+V{j*.026f,.686f,-2.521f}*local);
   pipe(R,bend,.031f,dye,local,1.58f*R.t,j>0);
   coupling(R,p+Y*.044f,Y,.034f,dye*.42f);
  }
  for(int j=0;j<130;j++){
   float u=frac(a*.624f+r(89+j)),x=(r(j*16)-.5f)*.53f,b=2.061f*r(j+51);
   auto path=[&](float w){return V{x+.063f*sinf(6*w+x*4),.19f+b+(3.331f-b)*w*w,-.62f-1.19f*w-.065f*sinf(5.284f*w)};};
   float amp=s(4.775f,5.571f,a)*s(0,.2,u)*s(1,.745,u);
   R.line(path(u),path(u-.076f),V{.451,.944,.633}*amp*1.19f,.012);
  }
  spark(R,V{.465f,2.612f,.885f},mist,2.91f,gauss((a-4.34f)/.226f));
 }
 R.title("density",34.245,37.432,.067,.35,.0256f,0,0,V{.657,.872,1});
 R.title("avg",34.415,37.432,.064,.498,.126f,0,0);
 R.title("mix",34.73,37.432,.067,.637,.052f,0,0,V{.809,.908,1});
 R.title("local",37.546,41.594,.068,.278,.0288f,0,0,V{1,.776,.48});
 R.title("max",37.696,41.594,.064,.419,.119,0,0);
 R.title("water",38.439,41.594,.068,.602,.0667,0,0,V{.548,.846,1});
 R.title("coolair",38.916,41.594,.068,.694,.0645,0,0,V{.682,.947,.831});
}
// One open span between the outside uprights. Each tray and its face
// move as a single piece. Shorter equipment uses two equal side adapters.
void wideTrays(Renderer&R,V p,float depth,float high,float live,float assemble){
 const float unit=(high-.219f)/44.f, edge=.536f, device=.267f;
 Mat frame(titanium,.36f), lip(silver,.402f), grille(black,.18f);
 enum Kind{compute,fabric,power,controller,guide};
 auto front = [&](int row, int height){
  float pos=sm(.04f,.731f,assemble-.152f*(1-cosf(row*.477f)));
  float reach=.264f+.098f*r(row*34)+(row==13?.24f:0.f);
  return p+V{0,.142f+unit*(row+.5f*height),depth+.016f+(1-pos)*reach};
 };
 auto fit = [&](int row,int units,Kind kind){
  V face=front(row,units);
  float h=unit*units-.0032f;
  float on=live*s(.41f,.91f,assemble);
  bool full=kind==compute||kind==guide;
  float span=full?edge:device;
  R.box(face-Z*.474f,{2*span,h,.944f},Mat(metal,.35f),.002f);
  R.box(face,{2*span,h-.004f,.016f},grille,.002f);
  // These two long returns and the grille run all the way across the tray.
  for(int side:{-1,1}){
   R.box(face+V{0,side*(h*.5f-.003f),.009f},{2*span,.0048f,.009f},side==1?lip:frame);
   V catchPt=face+V{side*(span-.024f),0,.018f};
   R.box(catchPt,{.033f,h-.009f,.023f},frame,.003f);
   R.box(catchPt+Z*.013f,{.016f,.57f*h,.005f},full?Mat(brass,.31f,gold*.17f):grille,.0014f);
   if(!full){
    float width=edge-device;
    V a=face+X*(side*(edge-.5f*width));
    R.box(a-Z*.058f,{width-.004f,h,.128f},frame,.002);
    R.box(a+Z*.009f,{width-.01f,h-.007f,.012f},Mat(steelBlue,.28f),.002);
    for(int i=0;i<units;i++){
     V v=a+V{0,(i-(units-1)*.5f)*unit,.016f};
     for(int k:{-1,1}){
      R.box(v+Y*(k*.006f),{width-.093f,.006f,.003f},grille,.001f);
      R.rod(v+X*((width*.5f-.023f)*k),Z,.006f,.006f,lip,8);
     }
    }
   }
  }
  if(full){
   for(int k=0;k<units*3;k++)
    R.box(face+V{0,(k-.5f*(units*3-1))*.0107f,.010f},{.872f,.0033f,.005f},Mat(steelBlue,.22f));
   // Small intake perforations, no centre latch, mullion or half-tray join.
   for(int k=-25;k<=25;k++)R.box(face+V{k*.017f,0,.013f},{.004f,.65f*h,.003f},grille);
   for(int side:{-1,1}){
    V edgePort=face+V{side*.47f,0,.017f};
    R.box(edgePort,{.041f,.024f,.018f},Mat(metal,.29f),.003f);
    R.box(edgePort+Z*.01f,{.03f,.011f,.006f},grille);
    if(kind==compute)for(int j=0;j<3;j++){
     float blink=(.72f+.27f*sinf(6.8f*R.t+row*3.08f+2.51f*j))*on;
     V led=face+V{side*(.424f-.018f*j),.004f,.018f};
     V tint=j==2?aqua:green;
     R.box(led,{.009f,.007f,.004f},lit(tint*blink));
     R.dotglow(led,tint*blink,.006f);
    }
   }
  }else{
   int count=kind==power?5:kind==controller?7:11;
   float pitch=.441f/count;
   for(int n=0;n<count;n++){
    V port=face+V{(n-.5f*(count-1))*pitch,0,.014f};
    R.box(port,{pitch-.004f,h-.017f,.024f},Mat(kind==power?metal:graph,.28f),.0024f);
    if(kind==power){
     R.box(port+Z*.016f,{.064f,.094f,.012f},grille,.003f);
     R.rod(port+V{0,.014f,.023f},Z,.027f,.006f,frame,14);
     R.rod(port+V{0,.014f,.027f},Z,.021f,.004f,grille,14);
     for(int j=-2;j<=2;j++)R.box(port+V{0,.014f+j*.007f,.03f},{.034f,.002f,.003f},frame);
     R.box(port+V{0,-.028f,.029f},{.046f,.016f,.01f},lip,.002f);
    }else{
     for(int j=0;j<units;j++){
      V jack=port+V{0,(j-.5f*(units-1))*.034f,.015f};
      R.box(jack,{pitch*.79f,.019f,.008f},frame);
      R.box(jack+Z*.005f,{pitch*.66f,.013f,.004f},Mat(rubber,.12f));
     }
    }
    V led=port+V{-.25f*pitch,.5f*h-.012f,.018f};
    V tint=(n%4==3?aqua:green)*on*(.69f+.31f*cosf(5.6f*R.t+row*.73f+2.1f*n));
    R.box(led,{.009f,.005f,.005f},lit(tint));
    R.dotglow(led,tint,.005f);
   }
  }
 };
 fit(0,3,power); fit(3,3,power); fit(6,2,guide);
 for(int i=0;i<9;i++){fit(8+i,1,compute); fit(23+i,1,compute);}
 for(int i=17;i<23;i++)fit(i,1,fabric);
 fit(32,2,guide); fit(34,3,power); fit(37,3,power);
 fit(40,2,fabric); fit(42,2,controller);
 // Keep the service loops beside the outside posts and take the ends to
 // the same central switch bank, even during the tray insertion.
 for(int side:{-1,1})for(int i=0;i<18;i++){
  int row=i<9?8+i:23+i-9;
  float sign=i<9?1:-1;
  V src=front(row,1)+V{side*.47f,0,.024f};
  V dst=front(17+i/3,1)+V{side*(5-i%3)*.441f/11.f,0,.033f};
  float x=p.x+side*(.548f+.0055f*(i%9)),z=p.z+depth+.105f+.006f*(i%3);
  Track f(src);
  f.curve(src+Z*.08f,{x,src.y,src.z+.089f},{x,src.y+.032f*sign,src.z+.074f},7);
  f.go({x,dst.y-.033f*sign,max(z,dst.z+.06f)});
  f.curve({x,dst.y+.018f*sign,dst.z+.084f},dst+V{side*.035f,0,.145f},dst,12);
  V tint=(i%6==0?gold:iceBlue);
  R.cable(f.pts,.0032f,Mat(steelBlue,.25f,tint*.19f*live),6);
 }
}
// Two illustrative rack families in a common space. Show the broad frame
// alongside a narrower tray system. No automatic fit or mating is implied.
void specimen(Renderer&R,V p,bool wide,float live,float assemble){
 float half=wide?.6f:.30f,depth=wide?.61f:.598f,high=wide?2.39f:2.278f;
 V metalwork=wide?V{.114,.153,.199}:V{.282,.334,.389};
 Mat rails(metalwork,.346f), dark(black,.134f),white(snowMetal,.427f),trim(steelBlue,.236f);
 V loc=p+Y*(high*.5f);
 R.box(loc-Z*.059f,V{2*half-.047f,high-.21f,2*depth-.191f},dark,.023);
 for(int side:{-1,1}){
  V sidewall=loc+X*(side*(half-.014f));
  R.box(sidewall,{.019f,high-.166f,1.055},Mat(steelBlue,.193f),.004);
  for(int v=0;v<11;v++){
   V pos=sidewall+X*(side*.011f)+Y*(v-5.f)*.182f;
   for(int g:{-1,1})R.box(pos+Z*(g*.305f),{.007,.132,.369},Mat(graph,.209),.001f);
   R.box(pos+Y*.087f,{.007,.006,.985},rails);
   for(int n:{-1,1})for(int h=0;h<5;h++)R.box(pos+V{.004f*side,(h-2)*.021f,.289f*n},{.004,.013,.271},Mat(rubber,.136));
  }
  for(int j:{-1,1}){
   V post=p+V{(half-.019f)*side,0,(depth-.018f)*j};
   R.box(post+Y*(.503f*high),{.046f,high-.097f,.048},rails,.004);
   R.rod(post+Y*.037f,Y,.029,.056,Mat(rubber,.221),16);
   R.rod(post+Y*.072f,Y,.024,.022,white,12);
   if(j>0)for(int g=0;g<44;g++){
    V h=post+V{0,.146f+.0461f*g,.024};
    R.box(h,{.018,.014,.004},Mat(rubber,.07));
    if(g%4==0)bolt(R,h+V{-.012f*side,.016,.003},Z,.0061f,white,0);
   }
  }
 }
 for(float u:{.097f,high-.037f}){
  V at=p+Y*u;
  R.box(at,{2*half,.073f,2*depth},rails,.007);
  R.box(at+Z*depth,{half*1.907f,.048,.016},trim,.005);
  for(int i=-7;i<=7;i++)R.box(at+V{i*half*.112f,0,depth+.009f},{half*.071f,.021,.003},Mat(rubber,.092));
  R.line(at+V{-.88f*half,.021f,depth+.016f},at+V{.88f*half,.021f,depth+.016f},mist*live,.0027f);
 }
 for(int n=0;n<(wide?4:2);n++){
  V top=p+V{(n-(wide?1.5f:.5f))*.261f,high,0};
  R.box(top,{.205,.012,.774},dark,.007);
  for(int g=-4;g<=4;g++)R.box(top+Y*.009f+Z*(g*.081f),{.171,.007,.026},rails);
 }
 if(wide){wideTrays(R,p,depth,high,live,assemble);return;}
 const int levels=18;
 float step=(high-.219f)/levels;
 for(int i=0;i<levels;i++){
  V v=p+V{0,.142f+step*(.5f+i),depth-.053f};
  float pos=sm(.04f,.731f,assemble-.152f*(1-cosf(i*.477f)));
  float power=live*s(.273f,.787f,pos);
  bool node=i>=7&&i<=10;
  {
   float h=.222f;
   V mid=v+Z*((1-pos)*(.278f+.102f*r(i*34)));
   R.box(mid-Z*.304f,{h*2,step*.93f,.739f},Mat((node?metal:graph),.25f),.006f);
   mid+=Z*.073f;
   R.box(mid,{h*1.96f,step*.846f,.036f},Mat(black,.23),.004);
   int count=node?8:6;
   for(int j=0;j<count;j++){
    float w=1.673f*h/count;
    V t=mid+V{(j-.5f*(count-1))*w,0,.022};
    R.box(t,{w*.902f,step*.631f,.021},Mat(node?graph:rubber,.126f),.002f);
    for(int m=0;m<(node?2:4);m++){
     R.box(t+Y*((m-(node?.5f:1.5f))*step*.124f)+Z*.011f,{w*.818f,step*.059f,.007},Mat(node?black:metal,.188));
    }
    for(int q:{-1,1}){
     float intensity=.46f+.45f*cosf(R.t*6.7f+i*3.38f+j*7.66f+q);
     V led=t+V{w*.235f*q,.238f*step,.016};
     V hue=q>0?green:aqua;
     R.box(led,{.009,.004,.004},lit(hue*(intensity*power)));
     R.dotglow(led+Z*.004f,hue*intensity*power,.005);
    }
   }
   for(int j:{-1,1}){
    V l=mid+V{j*h*.945f,0,.049};
    R.box(l,{.019,step*.734f,.042},Mat(silver,.32f),.004);
    for(int u:{-1,1})R.box(l+Y*(u*step*.322f)-Z*.014f,{.021,.011,.048},rails,.003f);
    if(!node&&i%2==0){
     V tip=l-X*(j*.026f);
     R.rod(tip,Z,.012,.032,Mat(titanium,.32),10);
     Track jumper(tip+Z*.01f);
     jumper.curve(tip+Z*.094f,tip+V{-.073f*j,-.001f,.079},tip+V{-.081f*j,-.03f,0},12);
     R.cable(jumper.pts,.005f,Mat(black,.217f,iceBlue*power*.093f),6);
    }
   }
  }
 }
 for(int j:{-1,1}){
  V riser=p+V{j*(half-.052f),0,depth+.017f};
  R.rod(riser+Y*high*.503f,Y,.019,high-.27f,Mat(black,.413f),14);
  for(int i=0;i<8;i++)R.rod(riser+Y*(.24f+(high-.464f)*i/7.f),Y,.024,.038,rails,14);
  // Fiber bundles route up to the switch trays from each bank.
  for(int i=0;i<11;i++){
   int row=i<5?i:(levels-1-(i-5));
   V src=riser+V{-.016f*j,.143f+step*(.5f+row),.042};
   V dst=riser+V{-(.107f+.013f*(i%5))*j,.142f+step*(7+(i%3)+.55f),.042};
   Track f(src);
   float w=j*(.078f+.003f*i),m=i<5?1:-1;
   f.curve(src+Z*.093f,src+V{w,0,.091},src+V{w,.068f*m,.075},8);
   f.go(V{src.x+w,dst.y-.036f*m,src.z+.075f});
   f.curve(V{src.x+w,dst.y+.068f*m,dst.z+.081f},dst+Z*.139f,dst,11);
   V tint=i%4==0?gold:iceBlue;
   R.cable(f.pts,.0037f,Mat(steelBlue,.197f,tint*.211f*live),6);
  }
 }
}
void alternatives(Renderer&R,float a){
 float view=1-powf(1-sat(a/1.59f),3.31f);
 float orbit=s(.365,5.985,a),out=sm(5.02,6.596,a);
 float rad=.893f+6.071f*view+.209f*orbit+out*3.761f,yaw=-.296f+.482f*orbit;
 V center=mix(V{1.311f,1.185f,.711f},V{0,1.184,.012},view);
 V eye=center+V{rad*sinf(yaw),-.131f+.662f*view+.916f*orbit+5.41f*out,rad*cosf(yaw)};
 R.cam(eye,center,40.f-1.97f*view+out*6.871f,.113f*(1-view)-.136f*out,3.18f,0,0,.003f*view);
 backdrop(R,O);R.glare=.427f;R.bloom=.428f;
 R.zoomBlur=.451f*(1-s(.003,.739,a))+.42f*s(5.446,6.14,a);
 R.exposure=.811f;R.cx=.5;
 R.light({-1.63,2.661,.224},mist*.616f,1.32f);
 R.light({1.66,2.486,.115},mist*.687f,1.21f);
 R.light({.01,1.162,-1.27},aqua*.79f,1.124f);
 V left={-1.388,0,0},right={1.388,0,0};
 for(int i:{-1,1}){
  V pt=i<0?left:right;
  float h=i<0?.689f:.404f;
  for(int j:{-1,1}){
   V base=pt+Y*.01f+X*(j*h);
   R.line(base-Z*.828f,base+Z*.826f,mist*.482f,.009f);
   R.line(base+Z*.826f,base+Z*.826f-X*(j*h),mist*.714f,.008f);
   R.line(base-Z*.826f,base-Z*.826f-X*(j*h),mist*.719f,.008f);
  }
  specimen(R,pt,i<0,s(.071,1.184,a),min(1.4f,a+.29f));
 }
 reflection(R,.224,.671);
 R.dust(464,.216);
 float k=s(1.077,1.48,a)*s(5.633,5.147,a);
 for(int i:{-1,1}){
  P u=R.project((i>0?right:left)+Z*.51f);
  R.label(i<0?"orw":"mgx",u.x/R.W,.899f+.019f*(1-k),i<0?.056f:.047f,k,V{.796,.926,1});
 }
 R.title("next",42.813f,44.99f,.5,.117f,.069f);
 R.title("open",45.011f,47.638f,.5,.117f,.068f);
}
