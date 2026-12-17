// The final campus is a visual metaphor. Each bank of halls repeats a common
// utility spine, and its paths light in the same proportions as the first crystal.
void campusSnow(Renderer&R,float a){
 float fly=1-powf((1-sat(a/2.45f)),2.78f),high=sm(.61,4.822,a),lift=sm(.08,5.923,a);
 float yaw=-.543f+.604f*fly+.992f*lift;
 float pitch=.173f+.458f*fly+.916f*high,dist=.123f+.874f*fly+2.40f*high+.149f*lift;
 V target=mix(V{0,.031f,.843f},V{0,.033f,.497f},fly);
 target=mix(target,V{0,.017f,0},sm(.62,4.18,a));
 V dir={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
 float settle=sm(5.11,5.854,a);
 R.cam(target+dir*dist,target,39+8*(1-fly),.177f*(1-high)-.39f*(1-fly),4.5f,0,
  (.203f*sm(.006,.951,a))*(1-settle),-.023f*fly*(1-high));
 R.zoomBlur=.363f*(1-s(0,.478,a));
 R.shade=.945f*sm(.11,.8,a)*(1-settle);R.bloom=.484;R.glare=.695;R.exposure=.657f;
 R.fog=.162;R.fogCol=V{.004,.012,.03};R.bg1=V{.004,.008,.021};R.bg2=V{.045,.105,.175};
 R.cy=.35;R.cx=.713f;R.background();
 R.light(V{-.5,.62,.49},V{.187,.43,.91},.717);
 R.light(V{.15,.26,.954},mist*.87f,.258);
 R.light(V{.16,.19,-.1},aqua*.76f,.42);
 R.tint=blue;
 R.box(V{0,-.027f,0},V{27,.051,27},Mat(V{.004,.011,.018},.041f));
 // A snowy conifer belt opening into the service road.
 for(int i=0;i<3150;i++){
  float rad=1.034f+.947f*r(i+53),ang=tau*r(i*127+73);
  V p=V{cosf(ang),0,sinf(ang)}*rad;
  if(abs(frac(ang*6/tau)-.5f)>.484f)continue;
  float h=.012f+.038f*r(i+347);
  V col=V{.009,.024,.037}*(.46f+1.13f*r(i*771+21));
  R.tube(p,p+Y*h,h*.252f,Mat(col,.03),5,false,.00012f);
  if(i%3)R.tube(p+Y*h*.386f,p+Y*(h+.00017f),h*.17f,Mat(V{.067,.142,.213},.04),5,false,.00006);
 }
 for(int i=0;i<1398;i++){
  float ang=tau*r(i*347+21),rad=1.71f+3.22f*r(i*7+904);
  V root=V{cosf(ang),0,sinf(ang)}*rad;
  float h=.025f+.173f*sq(r(i*257+99));
  R.box(root+Y*h*.5f,{.042f+.137f*r(i+97),h,.078f},Mat(V{.013,.023,.052},.04f));
  if(i%4==0){
   V high=root+Y*h;
   R.dotglow(high,mix(gold,frost,r(i+21))*.61f,-2.f);
  }
 }
 auto trace=[&](V start,V end,float k,float th,int n,V col){
  V vec=end-start;
  float b=s(-.19f,.12f,k),L=sat(k);
  R.line(start,end,col*.287f,th*.69f);
  if(k>0){
   R.line(start,start+vec*L,col*(1.48f+1.06f*settle),th);
   R.line(start,start+vec*L,col*.236f,th*3.64f);
   spark(R,start+vec*L,mist,1.88f,s(0,.21,k)*s(1,.61,k));
  }
  for(int i=0;i<n;i++){
   float u=(i+.25f)/n;
   V p=start+vec*u;
   R.dotglow(p,mix(gold*.612f,col*2.9f,s(u-.13f,u+.05f,k)),.0039f);
  }
 };
 R.rod(Y*.019f,Y,.175,.038,Mat(graph,.22),6);
 R.rod(Y*.041f,Y,.16,.008,Mat(snowMetal,.25),6);
 R.rod(Y*.044f,Y,.144,.01,Mat(steelBlue,.23),6);
 for(int k=0;k<6;k++){
  V f=spin(Z,Y,k*pi/3),g=cross(Y,f),next=spin(f,Y,pi/3);
  auto local=[&](float x,float y,float z){return x*g+y*Y+z*f;};
  auto cuboid=[&](V p,float w,float h,float d,Mat mat,float bevel=0){
   R.obox(p,g*(.5f*w),Y*(.5f*h),f*(.5f*d),mat,bevel);
  };
  auto road=[&](V a,V b,float w,V c){
   V px=unit(cross(b-a,Y))*w*.5f;
   R.panel((a+b)*.5f,px,(b-a)*.5f,Mat(c,.042));
  };
  float travel=(a-1.775f)/2.49f;
  float lightUp=s(.56,1.32,travel);
  for(float rr:{.114f,.147f,.181f,.211f}){
   trace(f*rr+Y*.054f,next*rr+Y*.054f,(a-1.377f)/.71f,.0031f,11,mist);
  }
  road(f*.18f,f*1.91f,.151,black);
  // Window bays, heat rejection units and utility yards.
  for(int b=0;b<2;b++){
   float depth=b?.275f:.306f,xc=b?.717f:.388f;
   V ctr=f*xc;
   cuboid(ctr+Y*.004f,.184,.01,depth+.028f,Mat(black,.21));
   cuboid(ctr+Y*.042f,.136,.073f,depth,Mat(steelBlue,.17),.002);
   cuboid(ctr+Y*.080f,.139,.006,depth+.005f,Mat(titanium,.21),.00084f);
   cuboid(ctr+Y*.083f,.127,.0027f,depth-.004f,Mat(V{.223,.336,.458},.2));
   for(int j:{-1,1}){
    V side=ctr+g*(j*.0688f);
    for(int r1=0;r1<16;r1++){
     V at=side+f*((r1-7.5f)*depth/16);
     cuboid(at+Y*.041f,.0034,.059,.015,Mat(r1%4?graph:metal,.26));
     cuboid(at+Y*.027f+g*(j*.002f),.0027,.004,.012,lit(mix(gold,mist,r(r1+37*k))*(.157f+.218f*r(r1+911))));
     if(r1%3==1){
      V lamp=at+Y*.034f+g*(.004f*j);
      R.dotglow(lamp,gold*1.3f,.0038);
      R.dotglow(lamp,gold*.181f,.011);
     }
    }
    trace(side+Y*.074f-f*(depth*.5f),side+Y*.074f+f*(depth*.5f),3*travel-b-.56f,.00145f,16,aqua*.684f);
    cuboid(side+Y*.084f,.0024,.0049,depth,Mat(metal,.3));
    for(int n=-4;n<=4;n++){
     V unit=side+local(j*.017,.018,n*depth*.104f);
     cuboid(unit,.019,.025,.021,Mat(metal,.31),.001);
     for(int i=-1;i<2;i++)cuboid(unit+Y*.013f+f*(.005f*i),.016,.002,.0025,Mat(graph,.17));
    }
    for(int row=0;row<2;row++){
     V base=ctr+Y*.09f+g*((.0157f+row*.0318f)*j);
     cuboid(base,.027,.013,depth*.882f,Mat(graph,.227),.00096);
     cuboid(base+Y*.006f,.026,.003,depth*.862f,Mat(titanium,.17));
     for(int i=-4;i<=4;i++){
      V fanCenter=base+f*(i*depth*.092f)+Y*.008f;
      R.rod(fanCenter,Y,.0105,.0034,Mat(rubber,.19),12);
      if(true){
       for(int q=0;q<3;q++){
        V v=spin(g,Y,q*pi/3+2.2f*a+.546f*i);
        R.obox(fanCenter+Y*.0018f,v*.0095f,Y*.00049f,cross(v,Y)*.0017f,Mat(metal,.24));
       }
      }
      R.rod(fanCenter+Y*.002f,Y,.0025,.002,Mat(silver,.38),8);
     }
    }
   }
   V face=ctr+f*(depth*.5f);
   for(int i=-8;i<=8;i++){
    V p=face+g*(i*.00761f)+Y*.043f;
    cuboid(p,.00715,.061,.003,Mat(i%4?metal:silver,.19));
    for(int m:{-1,1})cuboid(p+Y*(m*.015f)+f*.0016f,.006,.008,.00043,Mat(black,.31,mix(mist,gold,r(i+57))*r(i+27)*.47f));
   }
   V entry=face+Y*.022f+f*.010f;
   cuboid(entry,.11,.033,.019,Mat(rubber,.21));
   for(int i=-9;i<=9;i++){
    V p=entry+g*.0056f*i+f*.0098f;
    cuboid(p,.0051,.029,.00084,Mat(V{.017,.053,.092},.38,mix(mist*.458f,gold*.412f,r(63+i))));
    for(int j=-1;j<=1;j++)cuboid(p+Y*(.0076f*j)+f*.00059f,.0053,.00053,.00041,Mat(black,.27));
   }
   cuboid(entry+Y*.0177f,.118,.003,.023,Mat(metal,.37),.00055);
   cuboid(entry+f*.011f,.031f,.033,.004,Mat(graph,.34));
   for(int j:{-1,1})cuboid(entry+f*.0134f+g*(j*.007f),.0128,.028,.00092,Mat(black,.37,iceBlue*.13f));
   trace(entry+Y*.0168f+f*.012f-g*.056f,entry+Y*.0168f+f*.012f+g*.056f,2,.001,11,mist*.61f);
  }
  // Six service spines, each with matching branches.
  for(int l:{-1,1}){
   for(int b=0;b<3;b++){
    V side=spin(f,Y,l*pi/3);
    float start=.253f+.213f*b,span=b==0?.243f:b==1?.362f:.233f;
    V p=f*start+side*.098f;
    V end=f*start+side*span;
    road(p,end,.048,V{.037,.051,.064});
    for(int i=0;i<=6;i++){
     V point=mix(p,end,i/6.f);
     V v1=cross(side,Y);
     R.obox(point+Y*.014f,v1*.023f,Y*.014f,side*.0085f,Mat(steelBlue,.245));
     R.obox(point+Y*.029f,v1*.021f,Y*.0017f,side*.007f,Mat(metal,.25));
     R.dotglow(point+Y*.032f+v1*.017f,gold*.84f,.004f);
    }
    trace(p+Y*.038f,end+Y*.038f,(travel-start)*2.95f,.0053f,18,frost);
    if(b==1)for(int j:{2,4}){
     V fork=mix(p,end,j*.171f)+Y*.036f;
     for(V v:{f,side-f})trace(fork,fork+v*.094f,(travel-start-.17f)*2.61f,.0037f,7,aqua);
    }
   }
   for(int n=0;n<12;n++){
    V p=local(l*.116f,.026f,.24f+.064f*n);
    R.rod(p-Y*.013f,Y,.00088f,.027,Mat(metal,.235),6);
    R.dotglow(p,gold*(1.31f+lightUp),.0037);
    R.dotglow(p,gold*.168f,.009);
   }
  }
  trace(f*.166f+Y*.104f,f*.976f+Y*.104f,travel,.0053f,57,frost);
  spark(R,f*.975f+Y*.104f,frost,2.47f,gauss((a-4.325f)/.16f));
 }
 // A last glint and the crystal's return before the Academy sign-off.
 float crystal=sm(5.027f,5.672f,a);
 if(crystal>0){
  R.drawBeams();R.beams.clear();vector<V> old=R.beauty;V ax=spin(R.rt,-R.fwd,pi*.5f+.16f*(1-crystal));
  Crystal c{R,target-R.fwd*.174f,-R.fwd,ax,.968f,.75f,a,0};c.draw(.81);R.drawBeams();R.beams.clear();
  for(int j=0;j<R.W*R.H;j++)R.beauty[j]=mix(old[j],R.beauty[j],crystal);
 }
 snowDust(R,a+10,.213f+.45f*settle);
 R.fade=1-.935f*sm(5.795,6.04,a);
 pairTitle(R,"shared",48.425,50.92,.067,.416,.098f);
 pairTitle(R,"freedom",50.942,53.38,.067,.416,.098f,0,V{.77,.919,1});
}
