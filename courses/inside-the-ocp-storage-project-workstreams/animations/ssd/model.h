// Original cutaway enterprise drive. The connector and package placement are schematic.
const V controller={1.248f,.20f,-.212f};
const V nand={-.846f,.18f,.547f};
const V edgeFinger={2.46f,.03f,-.175f};
void package(const Rig&b,V p,V size,string legend="",float power=0,V hue=ac){
 b.box(p,size,Mat(black,.10,hue*(power*.13f)),.023);
 V top=p+Y*(size.y*.5f+.004f);
 b.box(top,{size.x-.024f,.009f,size.z-.024f},Mat(graph*.35f,.12,hue*(.18f*power)),.004f);
 b.peg(top+Y*.007f-X*(size.x*.385f)-Z*(size.z*.36f),Y,.022f,.007f,metal,12);
 if(!legend.empty())b.print(legend,top+Y*.0071f,size.x*.69f,metal*.84f+one*(power*.5f));
}
void capacitor(const Rig&b,V p,float scale=1){
 Rig c=b.offset(p,scale);
 c.box({0,.043,0},{.16,.086,.084},Mat(V{.216,.138,.054},.175),.015);
 for(int i:{-1,1})c.box({.066f*i,.043,0},{.046,.087,.089},alu,.008);
}
void assembly(const Rig&b,float power=0,V hue=ac,float chipLift=0,float memory=0){
 b.box({-.025,-.034,0},{4.69,.088,2.264},board,.028);
 // Ground plane, mounting holes, passive components and four lane groups.
 for(int d:{-1,1}){
  b.box({0,.011,1.067f*d},{4.39,.005,.014},Mat(brass*.54f,.22));
  for(int j:{-1,1}){
   V p={2.212f*j,.014f,1.016f*d};
   b.peg(p,Y,.089,.009,bronze);b.peg(p+Y*.006f,Y,.058,.012,rub);
  }
  for(int j=0;j<14;j++)capacitor(b,V{-1.86f+.254f*j,.012f,d*.062f},.56f);
 }
 for(int i=0;i<16;i++){
  float z=-.761f+i*.064f,offset=(i-7.5f)*.016f;
  V a={2.285,.017f,z},c={2.002f+offset,.017f,z},d={1.773f+offset,.017f,z*.86f-.03f};
  V charge=V{.176,.124,.037}+hue*(power*.38f);
  b.line(a,c,charge,.009);b.line(c,d,charge,.009);b.line(d,d-X*.21f,charge,.009);
 }
 // NAND packages, grouped test pads, gold edge plating and MLCC banks.
 for(int i=0;i<4;i++)for(int j:{-1,1}){
  float x=-1.8f+.65f*i;
  package(b,V{x,.081f,j*.552f},V{.58,.137,.748},"nand",memory,mint);
  for(int k=0;k<3;k++)b.peg({x-.115f+.115f*k,.019f,j*.996f},Y,.023f,.012,bronze,9);
 }
 for(int i=0;i<6;i++){
  capacitor(b,V{.526f,.012f,-.88f+.16f*i},.756f);
  capacitor(b,V{1.89f,.012f,.37f+.119f*i},.737f);
 }
 for(int j=0;j<2;j++)package(b,V{.920f+.604f*j,.09,.733},V{.536,.151,.385},"dram");
 for(int j=0;j<4;j++)for(int k=0;k<3;k++){
  V p={2.058f+.102f*k,.019f,.48f+.133f*j};b.peg(p,Y,.037,.012,bronze,12);b.peg(p+Y*.008f,Y,.02,.006,rub,10);
 }
 // Controller on a raised substrate with BGA contact grid and lid.
 const Rig c=b.offset({controller.x,chipLift,controller.z});
 for(int i:{-1,1})for(int j=0;j<13;j++){
  float a=(j-6.f)*.074f;
  c.box({i*.495f,.035f,a},{.077,.05,.039},bronze);
  c.box({a,.035f,i*.495f},{.039,.05,.077},bronze);
 }
 c.box({0,.066,0},{1.035,.066,1.035},Mat(V{.016,.157,.154},.22,hue*(power*.15f)),.025);
 c.box({0,.109,0},{.928,.05,.928},ic,.019);
 c.box({0,.164,0},{.864,.081,.864},Mat(titanium,.4,hue*(power*.38f)),.031);
 c.box({0,.206,0},{.762,.009,.762},Mat(anod,.17,hue*(power*.35f)),.003);
 c.print("nvme",{0,.212,0},.597,silver*.875f+one*(.72f*power));
 for(int i:{-1,1}){
  c.line({-.455f,.142f,i*.455f},{.455f,.142f,i*.455f},hue*(power*1.95f),.023);
  c.line({i*.455f,.142f,-.455f},{i*.455f,.142f,.455f},hue*(power*1.95f),.023);
 }
 if(power>0)c.glow({0,.239,0},hue*(power*.27f),.93f);
}
void shell(const Rig&b,float active,V hue){
 b.box({-.068,-.209,0},{4.962,.225,2.517},darkPlate,.076);
 for(int d:{-1,1}){
  b.box({-.068,-.052,d*1.198f},{4.938,.417,.135},bluePlate,.042);
  b.box({-.068,.096,d*1.254f},{4.666,.029,.049},alu,.012);
  b.box({-.068,-.127,d*1.26f},{4.729,.024,.039},rub,.009);
  for(int i:{-1,1})b.screw({i*2.02f,-.03f,d*1.27f},Z*d,.072f);
  for(int i=0;i<8;i++)b.box({-.616f+.159f*i,-.042f,d*1.267f},{.078,.094,.01},rub);
  b.box({2.353f,-.061f,1.03f*d},{.142,.379,.245},darkPlate,.033f);
 }
 b.box({-2.391,0,0},{.276,.42,2.46},darkPlate,.069);
 b.box({-2.53,-.034,0},{.093,.447,2.384},rub,.032);
 for(int i=0;i<10;i++)b.box({-2.585f,0,-.865f+.166f*i},{.052,.217,.074},alu,.018);
 for(int i=0;i<2;i++){
  V p={-2.585f,.076f-.154f*i,.983f};V color=(i?dc:hue)*(i?.82f:active);
  b.box(p,{.043,.069,.133},lit(color),.012);b.glow(p-X*.025,color,.112);
 }
 b.box({2.346f,-.033f,-.153f},{.213,.183,1.52},ic,.024);
 for(int j=0;j<2;j++){
  const int n=j?10:22;
  float z=j?.342f:-.507f;
  b.box({2.482f,-.011f,z},{.345,.068,n*.051f},board,.011f);
  for(int i=0;i<n;i++)b.box({2.529f,.027f,z+(i-(n-1)*.5f)*.051f},{.229,.013,.036},bronze,.005);
 }
}
void cover(const Rig&b,float screwLift=0){
 b.box({-.051,.261,0},{4.967,.245,2.521},Mat(metal,.354),.067);
 b.box({-.045,.38,0},{4.72,.047,2.305},Mat(anod,.203),.021);
 for(int i=0;i<15;i++){
  float z=(i-7)*.146f;float length=abs(i-7)>5?4.56f:1.792f;
  b.box({abs(i-7)>5?-.06f:1.306f,.46f,z},{length,.159,.075},Mat(steel,.394),.026);
 }
 b.box({-.937f,.419,0},{2.607,.041,1.691},Mat(navy,.099),.018);
 b.box({-2.13f,.446,0},{.068,.012,1.456},lit(dc*.77f));
 b.print("nvme",{-.978f,.446,-.28f},1.767f,one);
 b.print("ssd",{-.968f,.446,.236f},1.715f,cyan);
 for(int i=0;i<49;i++){
  float h=.012f+.021f*r(i*131);
  b.box({-1.8f+i*.0352f,.445,.546f},{h,.009,.211},Mat(metal,.034));
 }
 for(int j:{-1,1})for(int k:{-1,1}){
  V p={2.328f*j-.037f,.38f,1.085f*k};b.peg(p,Y,.073f,.011,rub);
  if(screwLift>0)b.peg(p+Y*(screwLift-.074f),Y,.038,.213,alu);
  b.screw(p+Y*(.036f+screwLift),Y,.083);
 }
}
void drive(const Rig&b,float lift=0,float power=0,V color=ac,float chipLift=0,float memory=0){
 shell(b,power,color);
 if(lift>.001f)assembly(b,power,color,chipLift,memory);
 if(lift<9)cover(b.offset({0,lift,0}),sm(.001f,.681f,lift)*.33f);
}
