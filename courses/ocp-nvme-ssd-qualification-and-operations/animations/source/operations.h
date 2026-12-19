// Timings show one request. Durations and distances on screen are illustrative.
void queueCells(const Rig&b,float fill,V color){
 b.box({0,.005,0},{1.946,.225,.658},bluePlate,.068);
 b.box({0,.101,0},{1.883,.097,.589},ic,.026);
 for(int i=0;i<4;i++){
  float x=(i-1.5f)*.444f;
  V at={x,.155f,0};b.box(at,{.403,.081,.455},Mat(steel,.24),.024);
  if(i==2&&fill>.001f){
   b.box(at+Y*(.081f*fill),{.373,.123,.419},Mat(steel,.16,color*(.78f*fill)),.021);
   b.glow(at+Y*.146f,color*(.41f*fill),.529);
   for(int j=-1;j<=1;j++)b.line(at+V{-.124f,.155f,.092f*j},at+V{.123f,.155f,.092f*j},one*fill,.023);
  }
 }
}
void waiting(Renderer&R,V p,float t,float a,V c,float r){
 if(a<=.001f)return;
 auto point=[&](float k){return p+(R.rt*sinf(k)+R.up*cosf(k))*r;};
 for(int i=0;i<56;i++){
  float phase=i*tau/56;
  R.line(point(phase),point(phase+tau/56),c*(.74f*a),.033f,1);
 }
 R.line(p,mix(p,point(-.943f+t*.193f),.49f),c*a,.045f,1);
 R.line(p,mix(p,point(t*1.85f),.815f),c*a,.043f,1);
 R.dotglow(p,one*a,.082f,1);
}
void latency(Renderer&R,const Time&k){
 float pull=k.phase(.018f,.872f);
 float enter=k.phase(.97f,1.32f),fetch=k.phase(2.f,2.265f),read=k.phase(2.25f,2.435f);
 float post=k.phase(2.587f,2.969f),exit=k.phase(3.105f,3.345f),compare=k.phase(3.37f,3.79f);
 const V h={-3.893f,0,0},d={3.429f,0,0},q={-.667f,0,-1.041f},q2={-.667f,0,1.101f};
 stage(R,-.314f*(1-pull)-.08f*compare,.719f+.124f*pull+.087f*compare,3.37f+4.399f*pull,mix(h,O,pull),.5f,.485f-.147f*pull,1.48f,24);
 Rig host(R,h,.625),disk(R,d,.842);
 V start=host(V{0,.316,0}),sq=q+V{.222f,.332f,0},cq=q2+V{.222f,.332f,0},end=disk(controller);
 hostBoard(host,.39f+.53f*enter-.41f*fetch,ac);
 drive(disk,10,.22f+.721f*fetch-.722f*post,dc,0,.43f*(read-post));
 float appearing=k.phase(.19f,.669f);
 if(appearing>.002f){
  queueCells(Rig(R,q,appearing),s(.827f,1,enter)-s(0,.182f,fetch),ac);
  queueCells(Rig(R,q2,appearing),s(.856f,1,post)-s(0,.184f,exit),dc);
 }
 Track submit(start);submit.curve(start+V{1.26f,.858f,-.198f},sq+V{-.932f,.59f,.019f},sq);
 Track in(sq);in.curve(sq+V{1.51f,.288f,-.431f},end+V{-1.43f,.926f,-1.274f},end);
 Track out(end);out.curve(end+V{-1.34f,.72f,1.213f},cq+V{1.057f,.27f,.319f},cq);
 Track done(cq);done.curve(cq+V{-1.06f,.493f,.021f},start+V{1.01f,.63f,.802f},start);
 auto request=[&](Track&path,float u,V color){
  signal(R,path,u,0,color*.61f,.038f,0);
  packet(R,path,u,s(0,.14f,u)*s(1,.87f,u),color,.148f);
 };
 request(submit,enter,ac);request(in,fetch,dc);request(out,post,dc);request(done,exit,ac);
 waiting(R,start+Y*.36f,k.t,k.show(-.22f,.67f),amber,.621f);
 textAt(R,"slow",.5,.094,.068,one,.5,k.show(-.15f,.678f));
 float titleOpacity=k.show(.776f);
 textAt(R,"host",.218,.089,.061,cyan,.5,titleOpacity);
 textAt(R,"nvmeDrive",.755,.089,.061,lime,.5,titleOpacity);
 textAt(R,"sq",.453,.114,.045,one,.5,titleOpacity,.235f);
 textAt(R,"cq",.453,.552,.045,one,.5,k.show(1.288f),.235f);
 // Each interval has its own start and stop. The application clock continues
 // after the completion queue is updated. No threshold is assumed.
 const float left=.115f,right=.885f;
 auto place=[&](float t){return m(left,right,sat((t-k.u(.06f))/(k.u(3.345f)-k.u(.06f))));};
 auto interval=[&](float a,float b,float y,V c,float alpha){
  float tip=place(min(k.t,k.u(b))),begin=place(k.u(a));
  if(tip<=begin||alpha<.001f)return;
  rule(R,begin,y,tip,y,c,5.6f,alpha);
  for(float x:{begin,tip})rule(R,x,y-.021f,x,y+.021f,c,3.63f,alpha);
  dot2d(R,tip,y,c,11.45f,alpha);
 };
 float showHost=k.show(.549f);
 float showDisk=k.show(1.993f);
 rule(R,left,.883,right,.883,steel*.54f,2.91f,showHost);
 interval(.06f,3.345f,.883f,ac,showHost);
 interval(2,2.969f,.711f,dc,showDisk);
 float x0=place(k.u(2)),x1=place(k.u(2.969f)),cx=(x0+x1)*.5f;
 textAt(R,"appWait",.5,.813,.05,cyan,.5,showHost);
 textAt(R,"latency",cx,.634,.049,lime,.5,showDisk);
 textAt(R,"fetch",x0-.022f,.711,.042,muted,1,showDisk);
 textAt(R,"update",x1+.022f,.711,.042,muted,0,k.show(2.814f));
 textAt(R,"trace",.218,.568,.046,cyan,.5,k.show(3.373f));
 textAt(R,"counters",.755,.568,.046,lime,.5,k.show(3.484f));
}
void snapshot(Renderer&R,const Time&k){
 float move=k.phase(.091f,.512f),focus=k.phase(.992f,1.324f),tilt=k.phase(1.113f,2.748f);
 stage(R,-.489f+.261f*move+.236f*tilt,.613f+.231f*move+.183f*tilt,5.79f+1.893f*move-.563f*focus,O,.5f-.259f*move,.488f+.014f*focus,1.9f,25);
 R.copyShade=-.783f*move;
 Rig disk(R);drive(disk,10,.09f+.65f*focus,amber);
 float reveal=k.phase(.068f,.438f);
 if(reveal<.998f)cover(disk.offset(V{-10.05f*reveal,.57f*s(0,.147f,reveal),.78f*reveal}),.287f*reveal);
 textAt(R,"timeout",.5f-.261f*move,.117,.067,warm,.5,k.show(-.17f,1.076f));
 textAt(R,"identity",.5f-.261f*move,.222,.043,one,.5,k.show(.363f,1.076f));
 textAt(R,"fetched",.239,.117,.062,lime,.5,k.show(1.089f));
 textAt(R,"identity",.239,.222,.043,one,.5,k.show(1.089f));
 float present=k.show(.327f);
 textAt(R,"cbh",.514,.112,.053,one,0,present,.437f);
 textAt(R,"newest",.514,.212,.044,cyan,0,k.show(.549f,.98f));
 textAt(R,"example",.239,.826,.042,muted,.5,k.show(.407f));
 // Rows are logical descriptors. All IDs and operations in the example are fictional.
 for(int i=0;i<3;i++){
  float visible=i==1?k.show(.475f):k.show(.372f+i*.096f,1.082f);
  if(visible<=.001f)continue;
  float highlight=i==1?k.phase(.788f,1.027f):i==0?k.show(.671f,.932f,.19f):0;
  float y=.353f+i*.162f-.245f*focus+.026f*(1-visible);
  V color=i?dc:ac;
  textAt(R,i==0?"cidA":i==1?"cidB":"cidC",.517,y,.047,mix(muted,i?lime:cyan,highlight),0,visible);
  textAt(R,i==0?"identify":i==1?"get7":"get3",.672,y,.046,one,0,visible,.29f);
  rule(R,.514,y+.073,.951,y+.073,mix(steel,color,highlight),2.74,visible);
  dot2d(R,.493,y,color*1.77f,9.1f,highlight*visible);
 }
 if(focus>.07f){
  V p=disk(controller);
  tip(R,.485,.515f-.245f*focus,p,dc,.445,focus);
 }
 auto field=[&](string title,string value,float y,float beat,V c){
  float u=k.show(beat);
  textAt(R,title,.516,y,.049,muted,0,u);
  textAt(R,value,.946,y,.059,c,1,u);
 };
 field("progress","one",.433,1.564f,one);
 field("valid","zero",.558,2,one);
 field("time","zero",.682,2.37f,warm);
 textAt(R,"invalid",.944,.786,.045,warm,1,k.show(2.663f));
 textAt(R,"traceNext",.239,.91,.046,cyan,.5,k.show(3.409f));
}
