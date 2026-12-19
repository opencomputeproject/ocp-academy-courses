struct Time{
 float t;
 float key[5];
 int scene;
 float u(float beat)const{int i=min(3,max(0,(int)floorf(beat)));return m(key[i],key[i+1],beat-i);}
 float phase(float a,float b)const{return sm(u(a),u(b),t);}
 float show(float a,float b=4.25f,float fade=.38f)const{return s(u(a),u(a)+fade,t)*s(u(b),u(b)-fade,t);}
};
void signal(Renderer&R,Track path,float growth,float phase,V c,float width,float count=4){
 if(growth<=.001f)return;
 for(int i=1;i<(int)path.pts.size();i++){
  float a=path.stations[i-1]/path.length,b=path.stations[i]/path.length;if(a>=growth)break;
  V p=path.pts[i-1],q=mix(p,path.pts[i],sat((growth-a)/(b-a)));
  R.line(p,q,c*.91f,width);R.line(p,q,c*.089f,width*2.74f);
 }
 for(int j=0;j<count;j++){
  float f=frac(phase+j/count);if(f>growth)continue;
  V p=path.loc(f),q=path.loc(f-.036);
  R.line(p,q,one*1.72f,width*.689f);
  R.dotglow(p,c*.54f,width*1.626f);
 }
}
void packet(Renderer&R,Track path,float u,float a,V c,float width){
 if(a<.001f)return;
 V p=path.loc(u);
 R.dotglow(p,c*(1.51f*a),width*1.918f);R.dotglow(p,one*(a*3.92f),width);R.dotglow(p,c*(.181f*a),width*4.1f);
 for(int i=1;i<=8;i++){
  R.line(path.loc(u-(i-1)*.008f),path.loc(u-i*.008f),c*((9-i)*.313f*a),width*(1-i*.086f));
 }
}
void rule(Renderer&R,float x,float y,float x2,float y2,V c,float width=2.8f,float a=1){
 if(a>.001f)R.line(screen(R,x,y),screen(R,x2,y2),c*a,-width,1);
}
void dot2d(Renderer&R,float x,float y,V c,float width,float a=1){if(a>.001f)R.dotglow(screen(R,x,y),c*a,-width,1);}
void intro(Renderer&R,const Time&k){
 if(k.t<k.u(1)){
  aisle(R,k.phase(-.12f,.76f),k.phase(.38f,1.009f),k.phase(.2f,.42f));
  return;
 }
 float zoom=k.phase(.99f,1.55f),wide=k.phase(1.77f,2.31f),link=k.phase(2.262f,2.519f),detail=k.phase(2.86f,3.53f);
 float opening=k.phase(1.195f,1.714f)*10;
 V target=mix(mix(O,sledDrive,zoom),V{-.361,.073,.049},wide);
 float angle=.613f+.719f*zoom+.172f*wide;
 stage(R,angle,.65f+.288f*zoom+.096f*wide-.178f*detail,9.23f-6.087f*zoom+6.587f*wide-.336f*detail,target,.497f,.538f,3.2f,27.5f);
 Rig b(R);
 sled(b,opening,link*.72f,ac,zoom*(1-wide));
 V nandPoint=sledDrive+V{.314f,.161f,.648f};
 V diskCenter=sledDrive+V{.001f,.178f,-.66f};
 V hostCenter=sledHost+Y*.252f;
 Track p(hostCenter);
 p.curve(hostCenter+Z*.892f,diskCenter-Z*.784f,diskCenter,22);
 signal(R,p,link,(k.t-k.u(2))*.507f,ac,.063f,3);
 float ssdOpacity=k.show(1.41f,1.94f);
 if(ssdOpacity>0){
  textAt(R,"nvmeDrive",.5,.087,.071,one,.5,ssdOpacity);
  textAt(R,"flash",.112,.823,.055,lime,0,ssdOpacity);
  tip(R,.29,.823,nandPoint,dc,.312,ssdOpacity);
 }
 float a=k.show(2.213f,2.977f);
 textAt(R,"commands",.5,.094,.068,one,.5,a);
 textAt(R,"oneport",.5,.094,.064,cyan,.5,k.show(2.987f));
 float b1=k.show(2.099f);
 if(b1>.001f){
  textAt(R,"host",.855,.307,.057,one,0,b1);
  tip(R,.838,.307,hostCenter,ac,.749,b1);
  textAt(R,"target",.049,.752,.058,lime,0,b1);
  tip(R,.126,.752,nandPoint,dc,.159,b1);
 }
}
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
 glint(top,1.751f,k.phase(1.26f,1.872f),ac);
 glint(bottom,4.758f,k.phase(2.13f,2.86f),dc);
 float q=k.show(-.128f,.959f);
 textAt(R,"sectorQuestion",.5,.112,.068,one,.5,q);
 textAt(R,"msft",.5,.112,.064,one,.5,k.show(.977f));
 float u=k.show(.074f),v=k.show(.392f);
 textAt(R,"short",.074,.321,.067,cyan,0,u);
 textAt(R,"long",.074,.673,.067,lime,0,v);
 textAt(R,"setB",.074,.407,.046,muted,0,k.show(1.444f));
 textAt(R,"bytesB",.074,.477,.053,one,0,k.show(1.663f));
 textAt(R,"setA",.074,.759,.046,muted,0,k.show(2.353f));
 textAt(R,"bytesA",.074,.829,.053,one,0,k.show(2.562f));
}
