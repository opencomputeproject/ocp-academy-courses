// Visible engineering cutaway of a drive. The head clearance, motion and track
// width are enlarged for visibility. The shapes represent no particular supplier.
const V spindle={-.969f,.247f,0},pivot={1.469f,.247f,.752f};
const V bronzeTone={.833f,.294f,.049f};
inline V ringPoint(float a,float rad){return V{cosf(a)*rad,0,sinf(a)*rad};}
Mat brushed(V c){return Mat(c,.272f);}
void circleLine(const Rig&b,V center,float radius,V c,float width,float from=0,float to=tau,int n=96){
 V prev=center+ringPoint(from,radius);
 for(int i=1;i<=n;i++){
  V p=center+ringPoint(m(from,to,float(i)/n),radius);
  b.line(prev,p,c,width);prev=p;
 }
}
void platter(const Rig&b,float spinAngle,bool top){
 b.peg({0,-.042,0},Y,1.853,.065,Mat(titanium,.511),112);
 b.peg({0,-.036,0},Y,1.862,.047,Mat(silver,.66),112);
 b.peg({0,-.012,0},Y,1.851,.021,Mat(metal,.41),112);
 if(!top)return;
 // Circular brushed-metal response and highlights from the overhead soft boxes.
 float shift=atan2f(dot(b.R.eye-b.o,b.u),dot(b.R.eye-b.o,b.w));
 auto color=[&](float theta,float radius){
  float a=theta+shift*.822f;
  float l=.092f+.168f*sq(cosf(a-.529f))+.61f*gauss(6.2f*sinf(a-.921f))
          +.167f*gauss(3.85f*sinf(a+1.22f))+.077f*gauss(7*sinf(a+.175f));
  float wav=radius*1.44f+a;
  V iridescent=V{.651f+.146f*cosf(wav),.816f+.087f*cosf(wav-2.095f),.981f+.125f*cosf(wav+2.095f)};
  return iridescent*(l*(.65f+.41f*radius/1.85f));
 };
 constexpr int n=160;
 for(int i=0;i<n;i++){
  float a=tau*i/n,c=tau*(i+1)/n;
  b.R.poly(b(ringPoint(a,.471f)),b(ringPoint(c,.471f)),b(ringPoint(c,1.847f)),b(ringPoint(a,1.847f)),
           color(a,.471f),color(c,.471f),color(c,1.847f),color(a,1.847f));
 }
 // Fixed light source above, rotating azimuthal cues below. The highlights
 // move with the spindle. These strokes are a motion guide, not recorded data.
 for(int i=0;i<12;i++){
  float rad=.581f+.1093f*i;
  float start=spinAngle+r(i*413+917)*tau;
  circleLine(b,O,rad,mist*(.117f+.201f*r(73*i)),.013f,start,start+.142f+.625f*r(159*i),16);
 }
 circleLine(b,O,1.841f,ice*.394f,.012f,0,tau,136);
 circleLine(b,O,1.792f,mist*.193f,.008f,0,tau,136);
 circleLine(b,O,.61f,mist*.195f,.008f,0,tau,80);
}
void hub(const Rig&b,float angle){
 b.peg({0,.009,0},Y,.561f,.042f,Mat(black,.261f),72);
 b.peg({0,.053,0},Y,.525,.091,Mat(metal,.41),72);
 b.peg({0,.102,0},Y,.496,.019,Mat(silver,.42),72);
 b.peg({0,.115,0},Y,.301,.021,darkPlate,64);
 b.peg({0,.136,0},Y,.234,.058,alu,48);
 b.peg({0,.167,0},Y,.189,.013,silverEdge,48);
 b.screw({0,.183,0},Y,.105);
 for(int j=0;j<6;j++){
  float phase=angle+j*tau/6;
  b.screw(ringPoint(phase,.411f)+Y*.129,Y,.061f);
  b.peg(ringPoint(phase+.5236f,.405f)+Y*.115,Y,.036f,.021f,ic,12);
 }
}
void driveBody(const Rig&b){
 b.box({0,-.363,0},{6.265,.393,4.282},Mat(steel,.25),.109);
 b.box({0,-.171,0},{6.173,.133,4.162},ic,.058);
 b.peg({spindle.x,-.146f,0},Y,1.972f,.062f,rub,112);
 for(int z:{-1,1}){
  b.box({0,-.159f,z*2.079f},{6.168,.468,.156},darkPlate,.053);
  b.box({0,.079f,z*2.088f},{6.156,.056,.131},alu,.016);
  for(int j:{-1,1}){
   V p={2.889f*j,.141f,z*1.937f};
   b.box(p,{.486,.597,.419},bluePlate,.071);
   b.peg(p+Y*.293f,Y,.168f,.031f,alu);
   b.screw(p+Y*.331f,Y,.096);
  }
  for(int j=0;j<3;j++)b.screw({-2.664f+2.675f*j,-.246f,z*2.156f},Z*z,.084);
  for(int j=0;j<7;j++)b.box({.835f+.153f*j,-.234f,z*2.156f},{.071,.122,.033},ic,.01);
 }
 for(int x:{-1,1}){
  b.box({x*3.021f,.029f,0},{.209,.748,3.967},darkPlate,.056);
  b.box({x*3.021f,.407f,0},{.179,.049,3.739},alu,.021);
  b.box({x*3.127f,-.059f,0},{.036,.316,3.352},ic,.016);
  for(int j=0;j<3;j++)b.screw({x*3.137f,.223f,(j-1)*1.393f},X*x,.065);
 }
 b.box({1.896f,-.093f,-1.328f},{1.873,.227,1.162},bluePlate,.076);
 b.box({1.915f,.027f,-1.376f},{1.62,.096,.781},ic,.034);
 for(int j=0;j<17;j++){
  b.box({1.246f+j*.084f,.082f,-1.361f},{.049,.029,.387},bronze,.009);
 }
 for(int i:{-1,1})b.screw({1.891f+i*.713f,.102f,-1.357f},Y,.069);
 // Side bulkhead with the electrical flex connector.
 b.box({2.615f,.053f,-.351f},{.466,.362,.655},Mat(copper,.267),.047);
 b.box({2.617f,.247f,-.357f},{.409,.051,.59},bronze,.025);
 for(int i=0;i<6;i++)b.box({2.645f,.277f,-.57f+i*.088f},{.249,.014,.034},ic,.005);
}
void bar(const Rig&b,V a,V q,float height,float width,Mat mat){
 V d=q-a;V n=unit(cross(d,Y));
 b.R.obox(b((a+q)*.5f),b.dir(d)*(.5f*b.sc),b.v*(.5f*height*b.sc),b.dir(n)*(.5f*width*b.sc),mat,min(height,width)*.206f*b.sc);
}
V arm(const Rig&b,float seek,float pulse,bool fine){
 Rig j=b.offset(pivot);j.u=b.dir(V{-cosf(seek),0,-sinf(seek)});j.w=cross(j.u,j.v);
 // Voice coil and steel magnet carrier. The fork pivots as one piece.
 b.box({2.156,.034,1.231},{1.417,.31,1.316},darkPlate,.099);
 b.box({2.137,.212,1.232},{1.379,.112,1.202},alu,.045);
 for(int turn=0;turn<7;turn++){
  float r=.475f-.037f*turn;
  V p={-.238f,.129f,0},a={-.804f,.129f,r},q={-.868f,.129f,-r};
  bar(j,p,a,.061,.036,brushed(bronzeTone));bar(j,p,q,.061,.036,brushed(bronzeTone));bar(j,a,q,.061,.036,brushed(bronzeTone));
 }
 b.box({2.486,.438,1.239},{.46,.176,1.16},Mat(titanium,.367),.063);
 for(int i:{-1,1})b.screw({2.496f,.542f,1.238f+i*.427f},Y,.071);
 // Suspensions sit just above their corresponding surfaces.
 for(int layer=0;layer<3;layer++){
  Rig a=j.offset(V{0,-.165f*layer,0});
  for(int i:{-1,1}){
   bar(a,V{.163f,.111f,i*.259f},V{1.707f,.111f,i*.083f},.081f,.092f,silverEdge);
   bar(a,V{.66f,.114f,i*.206f},V{1.056f,.114f,-i*.148f},.072f,.068f,alu);
   bar(a,V{1.487f,.101f,i*.083f},V{2.182f,.089f,i*.041f},.041f,.048f,bronze);
  }
  a.box({1.566,.112,0},{.292,.079,.179},alu,.018);
  a.box({1.904,.086,0},{.548,.026,.089},silverEdge,.009);
  a.box({2.192,.058,0},{.183,.077,.161},Mat(black,.077,dc*pulse*.307f),.018);
  a.box({2.182,.105,0},{.138,.027,.122},Mat(brass,.266,dc*pulse*.917f),.011);
 }
 b.peg(pivot-Y*.04,Y,.357,.568,darkPlate,48);
 b.peg(pivot+Y*.195,Y,.339,.144,alu,48);
 b.peg(pivot+Y*.268,Y,.281,.04,ic,48);
 b.peg(pivot+Y*.292,Y,.204,.038,silverEdge,48);
 b.screw(pivot+Y*.331f,Y,.114f);
 // The flex tail follows the arm out of the bearing block.
 for(int i=0;i<5;i++){
  float y=.169f+.023f*i;
  Track path(b(V{2.481f,y,-.352f}));
  path.curve(b(V{2.051f,y,-.579f}),b(V{1.394f,y,-.429f}),j(V{.126f,y-.104f,.306f}),16);
  b.R.cable(path.pts,b.sc*.018f,Mat(bronzeTone*(i%2?.58f:.99f),.251f),8);
 }
 V target=j(V{2.197,.127,0});
 if(fine)b.R.dotglow(target,dc*(pulse*1.357f),b.sc*.138f);
 return target;
}
struct DiscPoints{V head,track,platter;};
DiscPoints hdd(const Rig&b,float t,float mark=0,float seek=.843f,float fixedRadius=0){
 driveBody(b);
 Rig rotor=b.offset(spindle);
 const float phase=t*3.126f;
 for(int i=2;i>=0;i--)platter(rotor.offset(-Y*(i*.165f)),phase,i==0);
 hub(rotor,phase);
 V head=arm(b,seek,mark,true);
 float distance=len(head-rotor.o-b.v*(.127f*b.sc))/b.sc;
 if(fixedRadius>0)distance=fixedRadius;
 if(mark>.001f){
  circleLine(rotor,Y*.006f,distance,ac*(mark*1.115f),.028,0,tau,128);
  circleLine(rotor,Y*.006f,distance,ac*(mark*.108f),.087,0,tau,128);
  for(int j=0;j<3;j++){
   float a=phase+j*tau/3;
   circleLine(rotor,Y*.007f,distance,one*(mark*.924f),.023,a,a+.133f,9);
  }
 }
 return {head,rotor(ringPoint(2.73f,distance)),rotor(ringPoint(1.75f,1.824f))};
}
