// Host board, logical processor location, DIMM banks and storage tray.
void hostBoard(const Rig &b,float power=0,V hue=ac){
 b.box({0,-.232,0},{6.4,.156,3.07},board,.055);
 for(int sign:{-1,1}){
  for(int i=0;i<4;i++){
   V p={sign*(1.23f+i*.27f),.002f,0};
   b.box(p-Y*.10,{.203,.162,2.473},ic,.033);
   b.box(p+Y*.072,{.093,.303,2.392},board,.02);
   b.box(p+Y*.238,{.095,.021,2.252},Mat(green*.23,.22,hue*(power*.25f)),.009);
   for(int j:{-1,1})b.box(p+Z*(j*1.225f)-Y*.035,{.168,.26,.129},silverEdge,.027);
   for(int j=0;j<9;j++)b.box(p+V{sign*.053f,.088f,-.966f+.242f*j},{.046,.19,.184},ic,.014);
  }
  for(int i=0;i<6;i++){
   V p={sign*2.502f,-.086f,-1.113f+i*.431f};
   b.peg(p,Y,.149,.175,ic);b.peg(p+Y*.087,Y,.132,.044,alu);
   b.peg(p+Y*.117,Y,.098,.019,Mat(brass,.32));
  }
  b.box({sign*2.944f,-.08,0},{.236,.145,2.77},ic,.024);
  for(int i=0;i<12;i++)b.box({sign*2.944f,.023,-1.21f+i*.215f},{.171,.06,.103},Mat(metal,.41));
 }
 b.box({0,-.088,0},{1.94,.153,1.99},darkPlate,.045);
 b.box({0,.002,0},{1.857,.054,1.913},Mat(copper,.375),.019);
 b.box({0,.059,0},{1.769,.088,1.789},Mat(metal,.412,hue*(.3f*power)),.032);
 for(int i=0;i<23;i++)b.box({-.792f+.072f*i,.155f,0},{.043,.169,1.664},Mat(titanium,.32,hue*(.2f*power)),.012);
 for(int i:{-1,1})for(int j:{-1,1})b.screw({.916f*i,.032,.927f*j},Y,.065);
 for(int i:{-1,1}){
  for(int j=0;j<8;j++){
   V p={-.794f+.224f*j,-.045f,i*1.252f};
   b.box(p,{.18,.224,.269},ic,.035);b.box(p+Y*.123,{.153,.026,.194},alu,.008);
  }
 }
}
const V sledDrive={-.778f,-.056f,1.56f},sledHost={0,0,-1.64f};
const float diskScale=.569f;
void sled(const Rig &b,float lift=0,float power=0,V hue=ac,float isolate=0){
 b.box({0,-.484,0},{6.99,.128,6.416},bluePlate,.049);
 b.box({0,-.372,0},{6.77,.104,6.277},darkPlate,.036);
 for(int j:{-1,1}){
  b.box({j*3.421f,-.093f,0},{.147,.772,6.401},bluePlate,.043);
  b.box({j*3.495f,-.068f,0},{.056,.419,6.335},alu,.024);
  b.box({j*3.524f,-.075f,0},{.028,.126,6.243},darkPlate,.01);
  b.box({j*3.171f,-.031f,3.117f},{.496,.784,.337},darkPlate,.037);
  b.box({j*3.222f,-.036f,3.362f},{.201,.696,.231},alu,.034);
  for(int i=0;i<6;i++)b.screw({3.522f*j,.206f,-2.783f+1.105f*i},X*j,.056f);
 }
 hostBoard(b.offset(sledHost),power,hue);
 for(int i=0;i<4;i++){
  V p={-.778f+(i-1)*1.556f,-.056f,1.56f};
  b.box(p+V{0,-.134f,-1.48f},{1.126,.317,.246},ic,.04);
  b.box(p+V{0,-.159f,1.53f},{1.517,.627,.154},darkPlate,.034);
  Rig disk=b.offset(p,diskScale);disk.u=-b.w;disk.w=b.u;
  if(i!=1)drive(disk,0,.09f,hue);
  for(int j=0;j<7;j++)b.box(p+V{-.574f+.132f*j,-.068f,1.62f},{.062,.253,.041},alu,.015);
  b.box(p+V{.474f,-.058f,1.62f},{.256,.063,.04},lit(i==1?hue*(power*.8f+.21f):dc*.61f));
  b.box(p+V{.474f,-.203f,1.62f},{.256,.069,.04},lit(dc*.621f));
 }
 b.box({0,-.06f,-3.222f},{6.946,.769,.108},bluePlate,.033f);
 for(int i=0;i<12;i++)b.box({-.521f*5.5f+.521f*i,-.019f,-3.163f},{.401,.356,.084},ic,.032f);
 if(isolate>.001f)for(int j=0;j<b.R.depth.size();j++)if(b.R.depth[j])b.R.beauty[j]*=1.f-.971f*isolate;
 Rig disk=b.offset(sledDrive,diskScale);disk.u=-b.w;disk.w=b.u;
 drive(disk,lift,power,hue,0,isolate*.46f);
}
void front(const Rig&b,float power,int key,bool simple){
 b.box({0,-.054,-.142},{6.93,.931,.41},darkPlate,.055f);
 b.box({0,-.042,.07},{6.71,.71,.087},rub,.032);
 for(int j:{-1,1})b.box({j*3.212f,-.044f,.209f},{.171,.726,.28},alu,.044);
 for(int i=0;i<4;i++){
  V p={-.778f+(i-1)*1.556f,-.049f,.145f};
  b.box(p,{1.48,.611,.113},bluePlate,.039);
  if(!simple)for(int j=0;j<6;j++)b.box(p+V{-.571f+.161f*j,.001f,.062f},{.088,.329,.043},rub);
  else b.box(p+V{-.169f,0,.066f},{.985,.305,.042},ic);
  float k=key*7+i;
  float a=.1f+power*(.45f+.49f*sq(sinf(b.R.t*2.79f+k*3.13f)));
  b.box(p+V{.475f,.096f,.079f},{.215,.075,.047},lit(ac*a));
  b.box(p+V{.475f,-.093f,.079f},{.215,.075,.047},lit(dc*power*.69f));
  b.glow(p+V{.475f,.096f,.126f},ac*(.29f*a),.178);
 }
}
void rack(const Rig &b,int index,float open,float select){
 b.box({0,0,-3.48},{7.41,18.497,6.77},Mat(navy,.146),.11);
 for(int i:{-1,1}){
  b.box({i*3.675f,0,-.111f},{.265,18.45,.583},bluePlate,.048);
  b.box({i*3.838f,0,-3.346f},{.067,18.411,6.921},darkPlate,.03);
  b.box({0,i*9.325f,-3.42f},{7.717,.241,6.945},bluePlate,.06);
  b.box({i*3.674f,0,.21f},{.038,18.285,.039},lit(ac*(.141f+select*.691f)));
  for(int j=-16;j<=16;j++)b.box({3.671f*i,.547f*j,.183f},{.146,.189,.045},rub);
 }
 for(int j=-7;j<=7;j++){
  Rig tray=b.offset({0,1.078f*j,0});
  if(!index&&!j){
   if(open>.001f){
    for(int k:{-1,1}){
     tray.box({3.496f*k,-.29f,open*3.19f},{.08,.278,open*6.55f},alu,.015);
     tray.box({3.535f*k,-.302f,open*3.19f},{.034,.085,open*6.38f},ic);
    }
   }
   sled(tray.offset({0,0,-3.016f+open*6.403f}),0,select,ac);
   for(int k:{-1,1})tray.line({-3.481f,.483f*k,.389f+open*6.403f},{3.481f,.483f*k,.389f+open*6.403f},ac*(select*1.15f),.039);
  }else front(tray,index?.45f:.82f,j+index*915,abs(index)>1);
 }
 for(int j:{-1,1}){
  b.box({0,8.609f*j,.018f},{7.035,.962,.289},bluePlate,.049);
  b.box({0,8.609f*j,.178f},{6.716,.718,.066},ic,.026);
  for(int i=0;i<25;i++)b.box({.263f*(i-12),8.609f*j,.214f},{.093,.562,.071},alu);
  b.box({0,8.154f*j,.228f},{5.262,.057,.056},lit(index?ac*.181f:dc*.88f));
 }
}
void aisle(Renderer&R,float travel,float pull,float select){
 float x=travel,track=sm(0,1,pull);
 V target={0,-.24f*(1-x),-.44f+track*4.76f};
 stage(R,m(.694f,.235f,x)+.224f*track,m(.073f,.134f,x)+.318f*track,m(25,8.75f,x)-1.2f*track,target,.5,.498f,2.73f,39);
 R.fog=.016f-.011f*x; R.fogCol=V{.022,.053,.109};
 for(int i=-4;i<=4;i++){
  if(i<-2&&x>.75f)continue;
  rack(Rig(R,V{7.917f*i,0,0}),i,pull,i?0:select);
 }
 // Raised floor, cable run, overhead lights.
 R.box({0,-9.591,4},{96,.28,38},Mat(navy,.046));
 for(int j=-12;j<=12;j++)R.line({j*3.956f,-9.44f,.21f},{j*3.956f,-9.44f,22},mist*.092f,.023);
 for(int j=0;j<8;j++)R.line({-40,-9.44f,.21f+j*3.956f},{40,-9.44f,.21f+j*3.956f},mist*.094f,.023);
 for(int i=-4;i<=4;i++){
  V p={i*7.917f,10.039f,1.643f};
  R.box(p,{6.439,.345,.967},alu,.082);R.box(p-Y*.179,{6.207,.121,.762},lit(ice*1.28f),.053);
  R.line(p-Y*.204,p-Y*.215,ac*.47f,.511);
  R.box({7.917f*i,9.738f,-.315f},{6.649,.463,.593},bluePlate,.07);
 }
}
