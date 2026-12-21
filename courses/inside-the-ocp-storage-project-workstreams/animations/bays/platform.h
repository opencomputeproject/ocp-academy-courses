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
// Generic geometry based on 2U storage server dimensions. Units are 25 mm.
// +Z faces the viewer. Front carrier bezels face +Z. Rear I/O faces -Z.
constexpr float W2=8.74f,H2=1.78f,D=25.88f,dx=4.258f,dy=1.123f;
constexpr float fanSize=3.2f,fanDepth=1.52f,fanZ=-11.183f;
constexpr float backZ=-6.854f,diskZ=-3.657f,scale=147.f/(25*6.265f);
constexpr float rackLeft=-8.516f;
const V sampleBay={dx*.5f,dy,diskZ};
inline float columnX(int i){return dx*(i-1.5f);}
inline float fanX(int i){return (i-1)*dx;}
const Mat gunmetal(V{.036,.068,.112},.257f),lid(V{.246,.312,.385},.279f);
void hostTray(const Rig&b){
 b.box({0,-1.352f,-18.771f},{16.805,.291,13.133},darkPlate,.085);
 hostBoard(b.offset({-1.635f,-.721f,-16.156f},2.019f));
 // Upper fins over the package. A second fin stack and memory occupy the rear.
 for(int j=-13;j<=13;j++)b.box({-1.635f+.114f*j,.415f,-16.156f},{.055,1.363,3.297},Mat(titanium,.36),.016);
 for(int j:{-1,1})b.box({-1.635f+j*1.64f,.041f,-16.156f},{.093,.637,3.592},Mat(copper,.413),.028);
 b.box({-1.631f,-1.037f,-22.423f},{12.835,.251,6.202},board,.078);
 // Low-profile expansion boards and rear brackets.
 for(int i=0;i<4;i++){
  float x=-7.192f+i*.878f;
  b.box({x,-.751f,-22.416f},{.292,.367,4.69},ic,.043);
  b.box({x,.215f,-22.793f},{.082,2.108,5.422},board,.028);
  b.box({x,1.317f,-22.793f},{.105,.127,5.506},alu,.022);
  b.box({x,.048f,-25.607f},{.799,2.782,.142},alu,.043);
  for(int j=0;j<6;j++)b.box({x+.061f,.39f,-24.82f+.826f*j},{.103,.934,.586},ic,.036);
 }
 for(int i=0;i<2;i++){
  float x=-1.779f+3.753f*i;
  b.box({x,-.346f,-22.541f},{3.338,1.08,5.114},gunmetal,.067);
  for(int j=0;j<13;j++)b.box({x,-.134f+1.12f,-24.732f+.363f*j},{3.152,.045,.152},alu,.016);
  for(int j:{-1,1})b.box({x+1.447f*j,.63f,-22.542f},{.192,.75,4.921},darkPlate,.042);
 }
 for(int j:{-1,1}){
  V p={6.88f,.797f*j,-19.201f};
  b.box(p,{3.211,1.536,12.749},bluePlate,.082);
  b.box(p+Y*.77f,{3.016,.059,12.474},Mat(metal,.237),.021);
  for(int n:{-1,1}){
   for(int i=0;i<13;i++)b.box(p+V{0,.814f,3.766f*n+i*.192f-.861f},{2.396,.044,.085},ic,.018);
   for(int s:{-1,1})b.screw(p+V{1.342f*s,.824f,5.948f*n},Y,.075);
  }
 }
}
void walls(const Rig&b){
 b.box({0,-1.726f,-D*.5f},{W2*2,.108,D},bluePlate,.033);
 b.box({0,.007f,-D+.076f},{W2*2-.182f,3.424,.143},bluePlate,.066);
 for(int s:{-1,1}){
  b.box({s*(W2-.076f),0,-D*.5f},{.152,H2*2,D},Mat(steel,.298),.044);
  b.box({s*(W2-.143f),1.714f,-D*.5f},{.271,.128,D-.052f},alu,.037);
  b.box({s*(W2-.164f),-1.465f,-D*.5f},{.183,.224,D-.436f},alu,.039);
  // Drawer slide and rack ear. The wall top defines the chassis envelope.
  b.box({s*(W2+.079f),-.097f,-13.469f},{.151,1.217,23.737},alu,.038);
  b.box({s*(W2+.146f),-.07f,-13.469f},{.144,.743,23.197},darkPlate,.035);
  b.box({s*(W2+.213f),-.064f,-13.469f},{.111,.368,22.531},alu,.038);
  for(int i=0;i<9;i++){
   b.screw({s*(W2+.002f),1.161f,-1.054f-i*2.893f},X*s,.077f);
   b.screw({s*(W2-.136f),1.775f,-.563f-i*3.041f},Y,.062f);
  }
  b.box({s*9.023f,-.016f,-.376f},{.856,3.467,.686},gunmetal,.067);
  b.box({s*9.017f,-.04f,.048f},{.681,3.273,.168},alu,.043);
  for(int j:{-1,1})b.screw({s*9.035f,j*1.391f,.152f},Z,.107f);
  b.box({s*9.025f,0,.155f},{.516,2.324,.127},ic,.049f);
  for(int j=0;j<5;j++)b.box({s*9.025f,-.749f+.368f*j,.237f},{.24,.097,.064},lit((j==0?ac:j==1?dc:steel)*.562f),.019);
 }
}
void fanWall(const Rig&b){
 // 80 mm square frames. The rear duct extends each front rotor housing
 // to a 38 mm module depth. The front rotor never passes the backplane.
 for(int k=0;k<3;k++){
  float x=fanX(k), z=fanZ+fanDepth*.5f-.41f;
  fan(b.R,b(V{x,0,z}),fanSize/2.14f*b.sc,b.R.t*3.877f+k*.784f,1,0,0);
  for(int s:{-1,1}){
   b.box({x+s*1.526f,0,fanZ},{.148,3.164,1.517},darkPlate,.022);
   b.box({x,s*1.524f,fanZ},{3.166,.148,1.518},gunmetal,.034);
   b.box({x+s*1.646f,0,fanZ},{.084,3.289,1.56},alu,.027);
   b.box({x+s*1.034f,1.618f,fanZ},{.457,.061,1.163},alu,.026);
  }
  b.box({x,1.608f,fanZ},{1.064,.112,.565},darkPlate,.04);
  for(int i=0;i<6;i++)b.box({x-.361f+i*.148f,1.672f,fanZ},{.071,.047,.396},alu,.016);
  for(int i=0;i<5;i++){
   float y=(i-2)*.555f;
   b.box({x,y,fanZ-.735f},{3.066,.068,.069},alu,.021);
  }
 }
 for(int j=0;j<4;j++){
  float xlo=j==0?-8.507f:fanX(j-1)+1.715f,xhi=j==3?8.507f:fanX(j)-1.715f;
  float width=xhi-xlo,xx=(xlo+xhi)*.5f;
  b.box({xx,0,fanZ},{width,3.321,.871},bluePlate,.036);
  b.box({xx,1.642f,fanZ},{width,.105,1.379},alu,.023);
  for(int i=-4;i<=4;i++)b.box({xx,i*.308f,fanZ+.442f},{width*.72f,.114,.042},ic,.013);
 }
}
void partition(const Rig&b){
 // Horizontal ribs with real open intervals feed air past the twelve sockets.
 for(int j=-1;j<=1;j++) {
  V p=V{0,j*dy,backZ};
  b.box(p-Y*.45f,{17.033,.193,.185},board,.015);
  b.box(p+Y*.103f,{17.033,.247,.177},board,.028);
  for(int c=0;c<4;c++){
   float x=columnX(c);
   b.box(p+V{x+.627f,.03f,.173f},{2.314,.506,.268},ic,.031);
   for(int pin=0;pin<17;pin++)b.box(p+V{x-.297f+.116f*pin,.082f,.313f},{.066,.157,.028},bronze,.009);
   b.box(p+V{x+.351f,-.056f,-.191f},{1.637,.427,.247},darkPlate,.024);
   for(int i=0;i<7;i++)b.box(p+V{x-1.868f+.601f*i,-.054f,0},{.095,.991,.179},board,.018);
  }
 }
 for(int i=0;i<=4;i++)b.box({rackLeft+i*dx,0,backZ},{.169,3.38,.262},alu,.043);
 b.box({0,1.618f,backZ},{17.09,.107,.388},Mat(pcb,.27),.026);
 for(int i=0;i<34;i++)b.box({-8.236f+.501f*i,1.674f,backZ},{.218,.063,.223},alu,.019);
 // Narrow bundles stay low in the open space between the partition and fans.
 for(int j:{-1,1})for(int n=0;n<4;n++){
  V a=b(V{j*(5.915f+n*.15f),-.56f,backZ-.32f});
  Track cable(a);
  cable.curve(b(V{j*6.251f,-.742f,-8.009f}),b(V{j*7.891f,-1.168f,-8.366f}),b(V{j*(7.728f+n*.12f),-1.354f,-9.785f}));
  b.R.cable(cable.pts,.054f,Mat(n<2?anod:steel,.205),8);
 }
}
void cover(const Rig&b,int unit){
 // Sealed 3.5-inch bodies. No exposed disks or heads in installed carriers.
 b.box(O,{4.064,1.019,5.88},darkPlate,.089);
 b.box({0,.437f,0},{4.04,.102,5.863},alu,.044);
 b.box({0,.489f,0},{3.977,.059,5.794},lid,.028f);
 b.box({0,.513f,0},{3.744,.024,5.392},Mat(metal,.265),.011);
 b.box({0,.53f,.011f},{2.97,.017,3.422},Mat(V{.279,.336,.4},.062),.008);
 b.box({0,.547f,-1.232f},{2.695,.022,.396},darkPlate,.009);
 b.box({-1.224f,.562f,-1.232f},{.079,.011,.306},lit(dc*.31f));
 for(int i=0;i<30;i++)b.box({-1.24f+i*.084f,.544f,1.127f},{.028f+.041f*r(31*i+unit),.014,.539},ic);
 for(int i=0;i<5;i++)b.box({-.192f,.544f,-.727f+i*.288f},{1.739f-.589f*r(i*79+unit),.014,.064},Mat(steel,.127));
 for(int x:{-1,1}){
  for(int y:{-1,1})b.screw({1.783f*x,.535f,2.527f*y},Y,.078f);
  b.screw({1.793f*x,.532f,.057},Y,.066f);
 }
}
void bezel(const Rig&b,int unit,float select,bool test){
 b.box({0,0,.0f},{4.138,1.011,.526},gunmetal,.069);
 b.box({.021f,.0f,.258f},{4.041,.931,.102},rub,.034);
 b.box({.152f,0,.314f},{3.042,.767,.103},bluePlate,.025);
 // Carrier vents, inset handle, status indicators, and release button.
 for(int j=-1;j<=1;j++)for(int i=0;i<11;i++){
  b.box({-1.023f+i*.23f,j*.201f,.371f},{.163,.118,.047},ic,.019);
 }
 b.box({1.819f,0,.324f},{.339,.73,.135},alu,.033);
 b.box({1.819f,0,.409f},{.227,.462,.091},ic,.026);
 b.box({-1.713f,0,.319f},{.499,.777,.148},Mat(steel,.367),.033);
 float level=.191f+.432f*sq(sinf(b.R.t*3.106f+unit));
 if(test){
  b.box({.04f,.024f,.381f},{.621,.409,.075},rub,.055);
  for(int j:{-1,1})b.peg({j*.149f,.014f,.437f},Z,.111f,.146f,alu,18);
 }
 b.box({-1.716f,.114f,.409f},{.306,.09,.062},lit(test?ac*.24f:dc*.724f),.022f);
 b.box({-1.716f,-.105f,.409f},{.306,.09,.062},lit(test?dc*.37f:ac*level),.022f);
 for(int j:{-1,1})b.line({-1.91f,j*.438f,.418f},{1.921f,j*.438f,.418f},dc*(select*1.07f),.044);
}
void carrier(const Rig&b,int unit,float select,bool test){
 if(test){
  Rig g=b.offset(O,scale);g.u=b.w;g.w=-b.u;
  surrogate(g,select,false);
  // Both microphone cables emerge through an opening in the instrument carrier.
  for(int j:{-1,1}){
   Track wire(b(V{j*.149f,.037f,3.513f}));
   wire.curve(b(V{j*.149f,.036f,4.735f}),b(V{j*.149f+.465f,.016f,4.715f}),b(V{j*.149f+.986f,-.403f,5.978f}));
   wire.curve(b(V{j*.149f+1.244f,-.594f,6.781f}),b(V{j*.149f+1.863f,-1.787f,7.973f}),b(V{j*.149f+4.746f,-2.049f,11.179f}));
   b.R.cable(wire.pts,.061f,Mat(j==1?steel:graph,.366),10);
  }
 }else cover(b,unit);
 for(int j:{-1,1}){
  b.box({j*2.058f,-.051f,.072f},{.06,.788,5.957},alu,.024);
  for(int i=0;i<3;i++)b.screw({j*2.092f,-.084f,-2.429f+i*2.434f},X*j,.061f);
 }
 bezel(b.offset({0,0,3.224f}),unit,select,test);
}
void server(Renderer&R,float select=0,float extension=0,bool test=false){
 Rig b(R);
 walls(b);hostTray(b);partition(b);fanWall(b);
 for(int i=0;i<=4;i++)b.box({rackLeft+dx*i,0,-3.456f},{.064,3.33,6.525},Mat(anod,.144),.016);
 for(int row=0;row<3;row++)for(int col=0;col<4;col++){
  const bool hero=row==2&&col==2;
  V p={columnX(col),(row-1)*dy,diskZ};
  for(int sign:{-1,1}){
   V guide=p+V{2.09f*sign,-.21f,+.227f};
   b.box(guide,{.054,.353,6.509},alu,.017f);
   if(hero)b.line(guide+V{0,.755f,-3.121f},guide+V{0,.755f,3.161f},dc*(.91f*select),.042f);
  }
  if(row!=2)b.box(p+V{0,.566f,.074f},{4.187,.042,6.037},darkPlate,.012);
  if(!hero||extension<21)carrier(b.offset(p+Z*(hero?extension:0.f)),4*row+col,hero?select:0,hero&&test);
 }
}
