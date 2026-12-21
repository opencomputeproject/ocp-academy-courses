// Open 2U teaching model. +Z is the service edge, +Y is up.
// 50 mm per scene unit. Edge-MHS v1.0.0 Figs. 14 and 35, DC-SCM 2.2 CFF.
// Host board spans x [-4.23,1.67], z [-3.12,4.18], on standoffs, inside 431 mm.
// The two heat sinks, peripheral population and BMC package location are illustrative.
const V boardInk={.006,.095,.071},maskInk={.007,.20,.134},tagBlue={.012,.215,.47};
const V host={-2.39,1.345,-.83}, secondHost={.04,1.345,-.83};
const V bmc={-3.988,.70,2.30},jack={-3.918,.557,4.367};
const V dimmPoint={-3.44,.906,-.83};
constexpr float pcbY=.26f;
void frameBox(Renderer& f,V p,V u,V v,V ink,float w){
  for(int i:{-1,1}){
    f.line(p+i*u+v,p+i*u-v,ink,w);
    f.line(p+i*v+u,p+i*v-u,ink,w);
  }
}
void cooler(Renderer& f,V p,float power){
 V q=p-Y*(p.y-pcbY);
 f.box(q+Y*.057f,{1.414,.11,1.79},Mat(black,.14),.04f);
 f.box(q+Y*.123f,{1.38,.075,1.78},Mat(titanium,.27),.014f);
 f.box(q+Y*.18f,{1.286,.062,1.68},Mat(copper,.51),.012f);
 f.box(q+Y*.245f,{1.38,.091,1.74},Mat(metal,.39),.015f);
 // Parallel heat sink fins run in the direction of the fan wall.
 for(int k=-10;k<=10;k++){
    V a=q+V{.061*k,.682,0};
    f.box(a,{.028,.793,1.473},Mat(metal*.81f,.42,ice*(.045f*power)),.006);
    f.box(a+Y*.397f,{.033,.012,1.477},Mat(silver,.42,ice*(.12f*power)));
 }
 for(int i:{-1,1}){
   for(int j:{-1,1}){
      V a=q+V{i*.574,.429,j*.804};
      f.rod(a,Y,.07,.337,Mat(graph,.35),12);
      bolt(f,a+Y*.181f,Y,.075f);
   }
   f.box(p+V{.591*i,-.009,0},{.061,.031,1.538},Mat(titanium,.35),.009f);
 }
 if(power>.001f)frameBox(f,p,X*.661f,Z*.766f,ice*power*1.93f,.034f);
}
void memoryStick(Renderer& f,V p,float level,int n){
 f.box(p+Y*.061f,{.152,.121,2.798},Mat(n%2?black:steelBlue,.19),.017f);
 f.box(p+Y*.368f,{.025,.572,2.648},Mat(boardInk,.22,amber*(.24f*level)),.004f);
 for(int side:{-1,1}){
    f.box(p+V{0,.146,1.38*side},{.156,.282,.097},Mat(n%2?tagBlue:titanium,.31),.015f);
    f.box(p+V{0,.276,1.405*side},{.165,.066,.128},Mat(n%2?tagBlue:titanium,.36),.01f);
    for(int k=-4;k<=4;++k){
      V a=p+V{side*.033,.385,.269*k};
      f.box(a,{.042,.317,.205},Mat(black,.26,amber*(level*.1f)),.005);
      f.box(a+V{side*.024,.071,0},{.004,.019,.116},Mat(metal,.16));
      f.box(a+V{side*.024,-.191,0},{.009,.028,.16},Mat(brass,.4));
    }
    f.line(p+V{0,.13,side*1.32},p+V{0,.661,side*1.32},amber*level*2,.03f);
 }
 f.box(p+Y*.656f,{.029,.011,2.65},Mat(boardInk+.13f*brass,.24));
 f.line(p+V{0,.66,-1.315},p+V{0,.66,1.315},amber*level*2.6f,.045f);
 if(level>.01f)f.dotglow(p+Y*.671f,amber*.27f*level,.45f);
}
void compactCard(Renderer& f,V o,float active,float outline){
 // Removable, vertically inserted CFF card. The component face is on +X.
 const V c=o+V{-4.09,.70,2.53};
 f.box(c-Y*.372f,{.218,.136,1.497},Mat(black,.34),.016);
 for(int i:{-1,1}){
   f.box(c+V{0,-.341,.741*i},{.22,.204,.068},Mat(titanium,.32),.009);
   f.box(c+V{0,-.35,1.465*i},{.174,.171,.154},Mat(brass,.26),.014);
   f.rod(c+V{0,-.261,1.465*i},Y,.051,.021,Mat(titanium,.37),12);
 }
 f.box(c,{.038,.71,3.294},Mat(maskInk,.20),.008);
 f.box(c+Y*.355f,{.033,.008,3.274},Mat(brass,.27));
 for(int i=0;i<62;i++)f.box(c+V{.02,-.296,(i-30.5f)*.0226},{.008,.085,.013},Mat(brass,.43));
 for(int j=-3;j<=3;j++){
    float offset=.018f*j;
    V a=c+V{.021,-.07+offset,-.10},v=a+Z*.393f,w=v+V{0,.131,.131};
    for(auto l: {pair<V,V>{a,v},{v,w},{w,w+Z*.68f}}) f.line(l.first,l.second,brass*.44f,.0045f);
 }
 for(int i:{-1,1})for(int j:{-1,1})bolt(f,c+V{.03,.242*i,1.473*j},X,.042,Mat(brass,.39));
 for(int j=0;j<2;j++)for(int k=0;k<25;k++){
    V p=c+V{.033,j?.289:-.224,-1.328+.109*k};
    f.box(p,{.024,.036,.062},Mat(k%3?brass:metal,.31),.004);
    f.box(p+X*.013f,{.009,.036,.035},Mat(k%2?graph:copper,.28));
 }
 for(auto a:{V{.056,0,-1.14},V{.056,.118,-.718},V{.056,-.091,-.718},V{.056,.098,.361},V{.056,-.099,.361},V{.056,.018,.818}}){
    float w=(a.z> .8f||a.z< -1)? .29f:.148f;
    f.box(c+a,{.071,w,w*1.13},Mat(black,.24),.009f);
    for(int k:{-1,1})for(int i=-3;i<=3;i++)
      f.box(c+a+V{-.014,k*w*.544,w*i*.134},{.034,.037,.012},Mat(silver,.32));
    f.box(c+a+X*.036f,{.003,.012,w*.64},Mat(metal,.19));
 }
 V p=o+bmc;
 f.box(p-X*.064f,{.037,.496,.496},Mat(V{.021,.072,.067},.25),.007);
 f.box(p-X*.026f,{.05,.435,.435},Mat(black,.26,leaf*(.034f*active)),.012);
 f.box(p+V{0,.062,0},{.004,.071,.267},Mat(graph,.19));
 for(int j=0;j<3;j++)f.box(p+V{.003,-.031-j*.034,0},{.004,.011,.208-j*.039},Mat(metal,.25));
 f.rod(p+V{.003,.171,-.169},X,.014,.007,Mat(silver,.27),10);
 if(active>.001f){
    frameBox(f,p+X*.006f,Z*.226f,Y*.226f,leaf*active*1.85f,.017);
    f.dotglow(p+X*.018f,leaf*(.072f*active),.364f);
 }
 if(outline>.001f)frameBox(f,c+X*.026f,Y*.355f,Z*1.642f,ice*outline*1.45f,.019);
 // Service connector and bracket at the near edge of the module.
 f.box(o+jack-Z*.236f,{.327,.312,.47},Mat(silver,.37),.017f);
 f.box(o+jack,{.244,.219,.031},Mat(rubber,.04),.007f);
 for(int i=0;i<8;++i)f.box(o+jack+V{.026*(i-3.5),-.057,.018},{.011,.056,.01},Mat(brass,.4));
 for(int i:{-1,1})f.box(o+jack+V{.112*i,.126,.007},{.061,.034,.018},lit((i==-1?leaf:ice)*(.38f+.76f*active)));
}
void board(Renderer& f,V o,float power,float b,float memory,float theta,float warning=1,float outline=0){
    // A folded-metal shell with a real cavity, hemmed side rails and a far fan bank.
    f.box(o+Y*.056f,{8.75,.083,8.69},Mat(metal,.33),.021);
    f.box(o+Y*.105f,{8.56,.014,8.52},Mat(steelBlue,.17));
    for(int side:{-1,1}){
      V s=o+V{4.345*side,.888,0};
      f.box(s,{.07,1.694,8.69},Mat(titanium,.39),.015);
      f.box(s+V{-.034*side,.84,0},{.149,.048,8.674},Mat(silver,.41),.009);
      f.box(s+V{.073*side,-.197,-.12},{.105,.346,8.114},Mat(metal,.39),.025);
      f.box(s+V{.132*side,-.186,-.18},{.025,.107,7.85},Mat(graph,.25),.01);
      f.box(s+V{.146*side,-.184,-.184},{.018,.055,7.667},Mat(titanium,.4));
      for(int k=-3;k<=3;k++){
        bolt(f,s+V{-.029*side,.87,1.24*k},Y,.045f,Mat(silver,.41),0);
        bolt(f,s+V{.041*side,.434,1.24*k},X*side,.063f,Mat(metal,.27),0);
      }
      V ear=s+V{.165*side,0,4.313};
      f.box(ear,{.394,1.709,.087},Mat(metal,.43),.015);
      for(int j:{-1,1}){
        f.box(ear+Y*(.589f*j)+Z*.044f,{.189,.129,.024},Mat(rubber,.12),.01);
        bolt(f,ear+Y*(.589f*j)+Z*.064f,Z,.052);
        f.rod(ear+V{-.076*side,.366*j,.17},Z,.06,.254,Mat(titanium,.41));
      }
      f.rod(ear+V{-.076*side,0,.295},Y,.062,.812,Mat(graph,.23));
    }
    f.box(o+V{0,.893,-4.307},{8.66,1.677,.074},Mat(metal,.3),.016);
    f.box(o+V{0,1.71,-4.262},{8.6,.049,.184},Mat(silver,.38),.011);
    for(int i=0;i<6;i++){
      V a=o+V{(i-2.5f)*1.411,.882,-3.803};
      f.box(a,{1.377,1.45,.86},Mat(graph,.26),.043);
      fan(f,a+Z*.454f,.622,theta*2.32f,false);
      f.box(a+Y*.74f,{1.335,.061,.852},Mat(steelBlue,.33),.013);
      for(int k=-3;k<=3;k++)f.box(a+V{.142*k,.773,0},{.078,.016,.489},Mat(black,.14),.006);
      f.box(a+V{0,.778,.327},{.496,.059,.108},Mat(tagBlue,.36),.012);
    }
    f.box(o+V{0,.086,4.27},{8.62,.111,.116},Mat(titanium,.27),.012);
    for(float x:{-3.57f,-2.88f,-.185f,1.594f}) {
        f.rod(o+V{x,.16,4.077},Y,.071,.101,Mat(brass,.4),8);
        bolt(f,o+V{x,.274,4.077},Y,.052,Mat(titanium,.42),0);
    }
    // No top slab. Board underside is on brass pillars, well below the 2U rim.
    for(float x:{-4.02f,-1.32f,1.493f})for(float z:{-2.953f,.716f,3.994f}){
      V p=o+V{x,.161,z};
      f.rod(p,Y,.084,.099,Mat(brass,.35),8);
      bolt(f,p+Y*.114f,Y,.069,Mat(silver,.45));
    }
    f.box(o+V{-1.28,.235,.53},{5.9,.05,7.30},Mat(boardInk,.195),.009);
    f.box(o+V{-1.28,.235,4.18},{5.881,.035,.006},Mat(brass,.34));
    for(int v=0;v<2;v++){
      V p=o+(v?secondHost:host);
      cooler(f,p,v?power*.23f:power);
      for(int sign:{-1,1}){
        for(int i=0;i<2;i++){
          V at=p+X*((.829f+.221f*i)*sign)-Y*(p.y-o.y-pcbY);
          memoryStick(f,at,v==0&&sign==-1&&i==1?memory:0,i);
        }
      }
      for(int i=-5;i<=5;i++){
        V a=p+V{.196*i,pcbY-1.345,-1.834};
        f.box(a+Y*.074f,{.167,.147,.277},Mat(graph,.33),.012);
        f.box(a+Y*.148f,{.133,.009,.203},Mat(metal,.23));
        f.rod(a+Y*.094f+Z*.24f,Y,.078,.193,Mat(steelBlue,.28),12);
        f.rod(a+Y*.197f+Z*.24f,Y,.072,.017,Mat(titanium,.32),12);
      }
    }
    compactCard(f,o,b,outline);
    for(int k=-1;k<=1;++k){
      V p=o+V{-1.01+.394*k,.368,2.16};
      f.box(p,{.18,.215,1.413},Mat(black,.26),.019);
      f.box(p+Y*.108f,{.068,.015,1.31},Mat(rubber,.09));
      for(int j=-10;j<=10;j++)f.box(p+V{.031,.117,.059*j},{.017,.012,.027},Mat(brass,.34));
      f.box(p+Z*.733f,{.159,.19,.106},Mat(tagBlue,.2),.018);
    }
    for(int k=0;k<16;k++){
      float v=k*.039f;
      V start=o+V{-3.846,.264,1.21+v};
      V corner=start+X*.514f;
      f.line(start,corner,brass*.29f,.008);
      f.line(corner,corner+V{.478,0,-.478},brass*.29f,.008);
      f.line(corner+V{.478,0,-.478},corner+V{1.07,0,-.478},brass*.29f,.008);
    }
    for(int j=0;j<3;j++)for(int i=0;i<5;i++){
      V p=o+V{-3.49+.216*i,.306,3.07+.267*j};
      f.box(p,{.176,.091,.192},Mat(graph,.29),.009f);
      for(int k:{-1,1})f.box(p+X*(k*.094f),{.027,.05,.134},Mat(brass,.33));
    }
    for(int i=0;i<2;i++){
      V p=o+V{-2.388+.42*i,.462,3.839};
      f.box(p,{.402,.381,.957},Mat(titanium,.32),.023);
      f.box(p+Z*.483f,{.292,.271,.027},Mat(rubber,.17),.006);
      for(int j:{-1,1})f.box(p+V{.107*j,.144,.502},{.077,.031,.024},lit(ice*.67f));
    }
    // Low open bays, populated OCP NIC area, drive caddies and separate PSU cages.
    V net=o+V{.824,.44,3.006};
    f.box(net,{1.472,.359,2.389},Mat(graph,.23),.023f);
    f.box(net+Y*.184f,{1.44,.039,2.367},Mat(boardInk,.25));
    for(int i=-5;i<=5;i++)f.box(net+V{.09*i,.336,-.139},{.048,.275,1.055},Mat(metal,.43),.005);
    for(int i:{-1,1}){
      V p=net+V{.348*i,.173,.891};
      f.box(p,{.592,.324,.916},Mat(titanium,.34),.015);
      f.box(p+Z*.46f,{.474,.219,.02},Mat(rubber,.11));
      f.box(p+V{.153,.126,.474},{.077,.039,.017},lit(leaf*.61f));
    }
    for(int i=0;i<2;i++){
      V p=o+V{3.51,.506f+i*.815f,1.827};
      f.box(p,{1.439,.794,4.947},Mat(metal,.31),.032);
      f.box(p+Z*2.481f,{1.363,.736,.054},Mat(black,.15),.019);
      fan(f,p+V{-.346,0,2.548},.308f,theta*2.92f,false);
      f.box(p+V{.358,0,2.525},{.596,.483,.082},Mat(graph,.15),.022);
      f.box(p+V{.358,0,2.57},{.508,.376,.052},Mat(rubber,.08),.011);
      for(int k=-1;k<=1;k++)f.box(p+V{.358+.144*k,k==0?.057:-.061,2.609},{.039,.133,.06},Mat(silver,.38));
      f.box(p+V{.345,.284,2.542},{.501,.073,.083},Mat(tagBlue,.32),.013);
    }
    for(int k=0;k<3;k++){
      V p=o+V{1.943+.324*k,.875,3.011};
      f.box(p,{.313,1.502,2.60},Mat(metal,.32),.016);
      f.box(p+Z*1.309f,{.286,1.464,.068},Mat(graph,.23),.011);
      for(int i=-5;i<=5;i++)f.box(p+V{0,.083*i,1.349},{.17,.037,.011},Mat(rubber,.03));
      f.box(p+V{0,.578,1.38},{.216,.167,.085},Mat(tagBlue,.23),.009);
      f.box(p+V{0,-.586,1.38},{.131,.033,.016},lit(leaf*.78f));
    }
    V cover=o+V{3.511,1.725,1.824};
    for(float z:{-2.16f,2.16f})for(int i:{-1,1})
       bolt(f,cover+V{i*.573,.003,z},Y,.053f,Mat(titanium,.46),0);
    for(int i=0;i<7;i++)for(int j:{-1,1})
       f.box(cover+V{.134*(i-3),0,j*1.478},{.071,.012,.68},Mat(graph,.22),.005);
    f.box(cover,{.969,.014,1.048},Mat(steelBlue,.29),.005);
    for(int i=-2;i<=2;i++)f.box(cover+V{-.021,.011,.146*i},{.63-.056*i,.009,.039},Mat(metal,.33));
    for(int j=0;j<3;j++)for(int k=0;k<6;k++){
      V a=o+V{1.943+.324*j,1.629,2.34+.294*k};
      f.box(a,{.178,.012,.117},Mat(graph,.22),.004);
    }
    for(int j=0;j<6;j++){
      float step=.058f*j;
      V v=o+V{-3.81,.263,2.51+step};
      f.line(v,v+X*.649f,maskInk,.012f);
      f.line(v+X*.649f,v+V{1.187,0,-.538},maskInk,.012f);
      f.line(v+V{1.187,0,-.538},v+V{2.009,0,-.538},maskInk,.012f);
    }
    for(int i=0;i<12;i++){
       V p=o+V{-1.663+i*.13,.294,3.244};
       f.box(p,{.087,.074,.157},Mat(graph,.22),.008);
       f.box(p+Z*.109f,{.079,.042,.044},Mat(brass,.36));
    }
    for(int k=0;k<3;k++){
      V p=o+V{.319+.497*k,.31,1.012};
      f.box(p,{.37,.101,.39},Mat(black,.21),.014);
      for(int i=-3;i<=3;i++)for(int j:{-1,1})f.box(p+V{.044*i,-.012,.21*j},{.018,.043,.049},Mat(titanium,.31));
    }
    V pd=o+V{2.955,.178,-2.018};
    f.box(pd,{2.38,.128,1.958},Mat(boardInk,.21),.016);
    for(int i=0;i<6;i++){
       f.box(pd+V{.334*(i-2.5),.237,-.305},{.261,.355,.615},Mat(steelBlue,.31),.022);
       f.rod(pd+V{.334*(i-2.5),.286,.336},Y,.11,.444,Mat(graph,.28),16);
       f.rod(pd+V{.334*(i-2.5),.518,.336},Y,.107,.027,Mat(titanium,.36),16);
    }
    for(int i=0;i<4;i++){
       vector<V> cable;
       for(int k=0;k<=25;k++)cable.push_back(bez(pd+V{-.81f,.227,-.16+.132*i},pd+V{-1.061,.964,i*.132},o+V{1.46,1.031,-2.32+i*.132},o+V{1.404,.48,-2.47+.132*i},k/25.f));
       f.cable(cable,.048f,Mat(i%2?black:steelBlue,.19),9);
    }
    f.box(o+V{1.413,.376,-2.266},{.33,.23,.664},Mat(black,.18),.02);
    f.box(o+V{2.217,.392,.509},{.918,.531,2.314},Mat(graph,.21),.018);
    for(int i=0;i<7;i++)f.box(o+V{2.216,.657,-.423+.295*i},{.881,.031,.107},Mat(metal,.34),.006);
    V status=o+V{-1.035,.394,4.25};
    f.box(status,{1.614,.309,.155},Mat(graph,.24),.016);
    f.line(status+V{-.596,0,.082},status+V{.596,0,.082},amber*(1.987f*warning),.046f);
    for(int i:{-1,1})bolt(f,status+V{i*.727,0,.086},Z,.035);
}
