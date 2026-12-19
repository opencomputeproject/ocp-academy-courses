// Staging and commit use two separate paths. Logical slots are not physical chips.
void transfer(Renderer&R,const Time&k){
 float shift=k.phase(.654f,1.212f),orbit=k.phase(1.123f,2.846f);
 float received=k.phase(.058f,.616f),commit=k.phase(2.126f,2.581f),activate=k.phase(2.714f,2.936f);
 float verify=k.phase(3.388f,3.946f);
 V boardPos={-3.28f,.052f,0},drivePos={3.12f,0,0};
 stage(R,.063f-.528f*shift+.318f*orbit+.16f*verify,.719f+.105f*shift+.126f*orbit,7.86f-.64f*shift+.363f*verify,drivePos*shift,.5f-.256f*shift,.527f-.022f*shift,1.926f,25);
 R.copyShade=-.714f*shift;
 Rig disk(R,drivePos),host(R,boardPos,.718);
 if(shift<.998f)hostBoard(host,.427f,ac);
 drive(disk,10,.281f+.57f*received, mix(ac,dc,activate));
 V ctl=disk(controller),from=host(V{0,.334f,0}),node=ctl+Y*.214f;
 Track journey(from);
 journey.curve(from+V{1.459f,1.347f,-1.25f},ctl+V{-1.663f,1.419f,-1.233f},ctl);
 float before=k.show(-.12f,.766f);
 textAt(R,"download",.5,.116,.069,one,.5,before);
 textAt(R,"host",.259,.813,.054,muted,.5,before);
 textAt(R,"controller",.754,.813,.054,cyan,.5,before);
 if(before>.002f){
  signal(R,journey,received,0,ac*(.42f*before),.073f,0);
  for(int i=0;i<7;i++){
   float u=k.phase(.036f+.061f*i,.304f+.061f*i);
   packet(R,journey,u,s(0,.07f,u)*s(1,.925f,u),ac,.145f);
  }
 }
 // Brief overlay rising on receipt. Static until the host commits to slot 3.
 float held=k.show(.548f,2.238f);
 if(held>.001f){
  Rig block(R,node+Y*(.157f*held),held);
  for(int i=0;i<3;i++){
   V p=Y*(i*.092f);
   block.box(p,{.678,.064,.578},Mat(steel,.136,ac*.236f),.024);
   block.line(p+V{-.304f,.023f,.291f},p+V{.31f,.023f,.291f},ac*.96f,.024);
  }
 }
 textAt(R,"staged",.244,.164,.056,cyan,.5,k.show(1.126f,1.982f),.427f);
 textAt(R,"commit",.244,.164,.057,one,.5,k.show(1.993f,2.611f),.427f);
 textAt(R,"immediate",.244,.164,.061,lime,.5,k.show(2.646f),.427f);
 textAt(R,"action",.244,.811,.051,muted,.5,k.show(2.434f),.427f);
 float header=k.show(1.003f);
 textAt(R,"slots",.516,.164,.06,one,0,header,.447f);
 for(int i=0;i<3;i++){
  float y=.341f+.178f*i;
  float alpha=k.show(i==0?1.077f:i==1?1.377f:1.449f);
  float active=i==1?k.phase(1.726f,1.834f)*s(.488f,0,activate):i==2?s(.512f,1,activate):0;
  float image=i==2?commit:0;
  V stripe=mix(mix(steel,ac,image),dc,active);
  rule(R,.518,y+.068f,.946,y+.068f,stripe,3.713f,alpha);
  if(active>.001f)dot2d(R,.497,y,dc*2.1f,10.94f,active);
  textAt(R,i==0?"slotOne":i==1?"slotTwo":"slotThree",.517,y,.054,mix(muted,lime,active),0,alpha);
  textAt(R,i==0?"protected":"write",.673,y,.045,muted,0,alpha);
  textAt(R,"active",.951,y,.046,lime,1,active);
 }
 if(commit>.001f&&activate<1){
  P start=R.project(ctl);
  auto tracePoint=[&](float x,float y){return R.eye+(screen(R,x,y)-R.eye)*.72f;};
  V destination=tracePoint(.494f,.694f);
  Track action(tracePoint(start.x/R.W,start.y/R.H));
  action.curve(tracePoint(.438f,.391f),tracePoint(.423f,.691f),destination);
  signal(R,action,commit,0,ac*(1-activate),.049f,0);
  packet(R,action,commit,1-activate,ac,.141f);
 }
 textAt(R,"checkSlot",.734,.866,.047,cyan,.5,k.show(3.43f),.453f);
}
// A verifier can treat the two signed inputs as separate evidence.
void verifier(const Rig&v,float measured,float reference,float compare){
 v.box({0,-1.439,0},{2.051,.143,.968},darkPlate,.052);
 v.box({0,-1.336,0},{1.901,.104,.85},alu,.045);
 v.box({0,-.99,-.217},{.483,.763,.261},bluePlate,.059);
 v.box({0,.243,-.062},{3.391,2.32,.326},alu,.084);
 v.box({0,.245,.099},{3.337,2.242,.142},darkPlate,.048);
 v.box({0,.246,.174},{3.122,2.043,.042},Mat(V{.007,.019,.037},.063),.016);
 v.peg({1.358,-.842,.179},Z,.032,.018,lit(dc*.9f));
 for(int i=0;i<2;i++){
  float amount=i?reference:measured;float y=i?-.174f:.683f;V c=i?dc:ac;
  v.box({0,y,.206f},{2.72,.679,.021},Mat(navy,.012,c*(.052f*amount)),.007);
  for(int j=0;j<16;j++){
   float x=(j-7.5f)*.143f;
   float value=.17f+.321f*r(113*j+7);
   float p=s(j/18.f,(j+3)/18.f,amount);
   v.box({x,y,.237f},{.09f,m(.054f,value,p),.043f},lit(mix(steel,c*.82f,p)),.012);
  }
  v.line({-1.346f,y-.259f,.247f},{-1.346f,y+.259f,.247f},c*amount,.035f);
 }
 if(compare>.001f){
  float x=m(-1.198f,1.202f,compare),a=s(0,.106,compare)*s(1,.871,compare);
  v.line({x,-.5f,.294f},{x,.987f,.294f},one*(a*2.1f),.025f);
  v.glow({x,.243f,.291f},one*(a*.246f),.551f);
 }
}
void referenceBook(const Rig&book,float signedBy){
 for(int i=2;i>=0;i--){
  Rig b=book.offset(V{.097f*i,.107f*i,-.133f*i});
  b.box(O,{2.19,2.673,.114},i==0?bluePlate:darkPlate,.038);
  b.box({0,.002,.066},{2.012,2.481,.061},i?alu:Mat(silver,.176),.027);
 }
 book.box({0,.026,.108},{1.811,2.25,.023},Mat(navy,.083),.01);
 book.print("rim",{0,.691f,.124f},1.059,one,X,-Y);
 for(int i=0;i<4;i++){
  float row=.243f-i*.171f;
  book.box({-.167f,row,.14f},{.929,.068,.032},Mat(metal,.12),.012);
  book.box({.462f,row,.14f},{.239,.068,.032},lit(dc*.58f),.012);
 }
 book.peg({.557,-.738,.148},Z,.379,.097,Mat(brass,.41),32);
 book.peg({.557,-.738,.207},Z,.327,.054,Mat(graph,.15,dc*(.112f*signedBy)),32);
 for(int j=0;j<12;j++){
  float a=tau*j/12;
  book.peg({.557f+.265f*cosf(a),-.738f+.265f*sinf(a),.236f},Z,.022,.021,lit(dc*signedBy),10);
 }
 book.peg({.557,-.738,.243},Z,.113,.041,Mat(brass,.471,dc*(.37f*signedBy)),8);
 book.box({-.261,-.761,.141},{.726,.059,.046},lit(dc*(.11f+.6f*signedBy)));
}
void attest(Renderer&R,const Time&k){
 float pair=k.phase(.546f,1.344f),trio=k.phase(1.776f,2.383f),rotate=k.phase(.106f,2.887f);
 float signing=k.phase(1.021f,1.458f),device=k.phase(1.341f,1.742f);
 float seal=k.phase(2.034f,2.323f),family=k.phase(2.372f,2.932f);
 float compare=k.phase(3.013f,3.378f),record=k.phase(3.388f,3.767f);
 float span=5.699f+.698f*pair+1.241f*trio,center=-4.38f+2.19f*(pair+trio);
 stage(R,.0f,.188f+.066f*trio,span,V{center,0,0},.5,.487f,1.147f,21);
 Rig disk(R,V{-4.38,0,0},1-.259f*pair,-.334f+.539f*rotate,.531f+.109f*pair);
 Rig monitor(R,V{0,0,0},max(.031f,pair),-.163f*(1-trio));
 Rig book(R,V{4.38f,-.112f,0},max(.006f,s(.39f,1,trio)),-.27f-.079f*seal,-.127f,.021f);
 drive(disk,10,.041f+.696f*signing,ac,.107f*signing);
 if(pair>.001f)verifier(monitor,k.phase(1.691f,1.889f),k.phase(2.852f,3.064f),compare);
 if(trio>.39f)referenceBook(book,seal);
 V at=disk(controller+Y*.107f),ref=book(V{.556,-.74,.31});
 V upper=monitor(V{-1.307,.68,.289}),lower=monitor(V{1.24,-.19,.289});
 Track first(at),second(ref);
 first.curve(at+Y*.812f,upper-X*.814f,upper);
 second.curve(ref-X*1.755f+Z*.699f,lower+X*1.042f,lower);
 signal(R,first,device,.0f,ac*.666f,.038f,0);
 signal(R,second,family,.0f,dc*.683f,.04f,0);
 packet(R,first,device,s(0,.17,device)*s(1,.88,device),ac,.137f);
 packet(R,second,family,s(0,.128,family)*s(1,.871,family),dc,.138f);
 float left=R.project(disk.o).x/R.W,mid=R.project(monitor.o).x/R.W,right=R.project(book.o).x/R.W;
 textAt(R,"measured",.5,.117,.065,one,.5,k.show(-.17f,.753f));
 textAt(R,"driveName",left,.121,.058,one,.5,k.show(1.047f));
 textAt(R,"measurement",left,.213,.045,cyan,.5,k.show(1.214f),.286f);
 textAt(R,"verifier",mid,.121,.058,one,.5,k.show(1.534f));
 textAt(R,"maker",right,.121,.056,one,.5,k.show(2.232f),.275f);
 textAt(R,"signedRef",right,.213,.045,lime,.5,k.show(2.403f),.27f);
 textAt(R,"family",right,.787,.045,lime,.5,k.show(2.55f),.284f);
 textAt(R,"compare",mid,.787,.049,one,.5,k.show(2.975f),.262f);
 textAt(R,"serial",left,.787,.045,cyan,.5,k.show(3.383f),.281f);
 textAt(R,"record",left,.875,.045,muted,.5,k.show(3.549f),.271f);
 V p=disk(V{-1.866f,.082f,1.159f});
 if(record>.001f)tip(R,left-.031f,.723,p,ac,-1,record);
}
