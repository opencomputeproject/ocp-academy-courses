struct Time{
 float t;
 float key[5];
 int scene;
 float u(float beat)const{int i=min(3,max(0,(int)floorf(beat)));return m(key[i],key[i+1],beat-i);}
 float phase(float a,float b)const{return sm(u(a),u(b),t);}
 float show(float a,float b=4.25f,float fade=.38f)const{return s(u(a),u(a)+fade,t)*s(u(b),u(b)-fade,t);}
};
void rulerSSD(const Rig&b,bool longer,float power,V hue){
 const float span=longer?9.59f:3.642f;
 const float half=span*.5f;
 b.box({0,0,0},{span,.263,1.183},bluePlate,.071);
 b.box({0,.115,0},{span-.102f,.148,1.169},Mat(metal,.38),.036);
 b.box({0,.201,0},{span-.198f,.063,1.091},darkPlate,.024);
 b.box({-.161f+half,-.037,0},{.478,.175,1.246},darkPlate,.023);
 b.box({.079f+half,.022,0},{.311,.052,.803},board,.013);
 for(int i=0;i<22;i++)if(i!=15)b.box({.156f+half,.049f,-.371f+i*.035f},{.135,.011,.023},bronze,.004);
 for(int j:{-1,1}){
  for(int i=0;i<(longer?6:3);i++){
   V p={m(-half+.143f,half-.143f,i/(longer?5.f:2.f)),.223f,.517f*j};
   b.screw(p,Y,.045f);
  }
  b.box({0,-.021f,.589f*j},{span-.244f,.047,.033},rub,.009);
  b.line({.149f-half,.085f,.593f*j},{half-.149f,.085f,.593f*j},hue*(.34f+power*.62f),.021f);
 }
 // EDSFF ejector and status indicator at the service end.
 b.box({-.038f-half,.013,0},{.212,.438,1.291},ic,.048);
 b.box({-.119f-half,.03,0},{.194,.334,.934},alu,.044);
 b.box({-.179f-half,.055,0},{.167,.187,.705},darkPlate,.041);
 b.box({-.061f-half,.223,0},{.149,.062,.673},lit(hue*(power*.61f+.13f)),.015);
 for(int i=-3;i<=3;i++){
  float w=span-2.387f;
  b.box({.946f,.255f,i*.131f},{w,.131,.063},Mat(steel,.418,hue*(.031f*power)),.018);
 }
 b.box({1.168f-half,.251f,0},{1.864,.057,.921},Mat(navy,.099),.019);
 b.box({.339f-half,.283f,0},{.064,.012,.813},lit(hue*(.39f+power*.56f)));
 b.print(longer?"long":"short",{1.057f-half,.285f,-.045f},.989,one);
 for(int i=0;i<14;i++)b.box({1.675f-half+i*.023f,.284f,.029f},{.007f+.015f*r(i),.011,.561},bluePlate);
}
void profiles(Renderer&R,const Time&k){
 float a=k.phase(.016f,.633f),b=k.phase(.791f,1.423f),c=k.phase(1.81f,2.338f),d=k.phase(2.79f,3.413f);
 float tilt=-.284f+.213f*a+.076f*b-.109f*c+.09f*d;
 stage(R,tilt,.716f+.34f*a+.115f*b-.116f*c+.092f*d,9.6f-.628f*a-.23f*b+.317f*c-.084f*d,O,.611f,.557f,2,20);
 Rig top(R,V{-2.63f-.43f*(1-b),.096f+.168f*(b-c),-1.468f},1,.149f*(1-a),.018f*(1-b),-.061f*(1-a));
 Rig bottom(R,V{.0f+.338f*(1-c),-.142f+.163f*(c-d),1.412f},1,-.11f*(1-a),.036f*(1-c),.018f*(1-c));
 rulerSSD(top,false,.06f+.91f*b,ac);
 rulerSSD(bottom,true,.06f+.91f*c,dc);
 auto glint=[&](Rig body,float span,float u,V col){
  if(u<.001f||u>.999f)return;
  V p={m(-span,span,u),.33f,.591f};
  float pulse=s(0,.1,u)*s(1,.89,u);
  body.glow(p,col*(pulse*3.3f),.089f);body.glow(p,col*(pulse*.37f),.316f);
  body.line(p,p-X*(.051f*span),one*pulse,.036f);
 };
 // A highlight follows the order in which the customer choices are spoken.
 glint(top,1.751f,k.phase(1.46f,1.945f),ac);
 glint(bottom,4.758f,k.phase(2.015f,2.98f),dc);
 textAt(R,"sectorQuestion",.5,.112,.068,one,.5,k.show(-.128f,1.f));
 textAt(R,"example",.5,.112,.064,one,.5,k.show(1.f,3.f));
 textAt(R,"finish",.5,.112,.064,one,.5,k.show(3.f));
 textAt(R,"short",.063,.321,.067,cyan,0,k.show(.074f));
 textAt(R,"long",.063,.673,.067,lime,0,k.show(.302f));
 // 7.05 and 10.06 seconds. Both values remain visible through the last frame.
 float shortSize=k.show(1.510f), longSize=k.show(2.085f);
 textAt(R,"shortBytes",.063,.403,.054,one,0,shortSize);
 textAt(R,"per",.063,.469,.045,muted,0,shortSize);
 textAt(R,"longBytes",.063,.755,.054,one,0,longSize);
 textAt(R,"per",.063,.821,.045,muted,0,longSize);
}
