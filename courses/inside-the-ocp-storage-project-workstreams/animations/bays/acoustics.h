void opening(Renderer&R,const Time&k){
 float s1=k.phase(-.081f,.466f),zoom=k.phase(.48f,.834f);
 stage(R,-.475f+.418f*s1+.114f*zoom,.632f+.423f*s1+.168f*zoom,6.826f-.487f*s1-3.633f*zoom,mix(V{-.167,0,0},V{-.288,.235,-.649},zoom),.49f,.543f,2.08f,26);
 float lock=.833f,offset=k.phase(.566f,.718f)-k.phase(.902f,1.094f);
 float seek=.949f-.246f*k.phase(.023f,.144f)+.130f*k.phase(.154f,.249f)+.146f*offset;
 V point=pivot+V{-cosf(lock)*2.197f,0,-sinf(lock)*2.197f};
 DiscPoints pts=hdd(Rig(R),k.t,k.phase(.172f,.33f),seek,len(point-spindle));
 float full=k.show(-.12f,.523f),a=k.show(.112f,.535f),b=k.show(.26f,.526f);
 textAt(R,"inside",.5,.086,.066,one,.5,full);
 textAt(R,"head",.955,.172,.053,lime,1,a);
 tip(R,.719,.172,pts.head,dc,.683,a);
 textAt(R,"track",.06,.504,.055,cyan,0,b);
 tip(R,.152,.504,pts.track,ac,.189,b);
 float displaced=k.show(.574f,.979f);
 textAt(R,"off",.941,.154,.06,warm,1,displaced);
 tip(R,.692,.154,pts.head,amber,.603,displaced);
 textAt(R,"delay",.5,.88,.065,one,.5,k.show(.734f));
}
void airflow(Renderer&R,float alpha){
 if(alpha<.001f)return;
 // Direction guides project the internal air path through the chassis.
 for(int i=0;i<3;i++){
  float x=fanX(i);
  Track path(V{x,.571f,1.408f});
  path.curve(V{x,.675f,-2.575f},V{x,.226f,-7.337f},V{x,0,fanZ});
  path.curve(V{x,.204f,-12.865f},V{x,.767f,-16.182f},V{x,.635f,-21.92f});
  for(int j=1;j<path.pts.size();j++)R.line(path.pts[j-1],path.pts[j],ac*(.438f*alpha),.097f,1);
  for(int j=0;j<4;j++){
   float u=frac(j*.25f+R.t*.445f);
   V p=path.loc(u);
   V c=mix(ac,one,.262f)*(alpha*s(0,.061f,u)*s(1,.928f,u));
   R.line(p,p+V{.344,0,.619},c*2,.129,1);
   R.line(p,p+V{-.344,0,.619},c*2,.129,1);
   R.line(p,p+V{0,0,1.612},c,.109,1);
  }
 }
}
void showPlatform(Renderer&R,const Time&k){
 float tilt=k.phase(1.031f,1.502f),sweep=k.phase(1.329f,1.718f),rise=k.phase(1.443f,1.748f);
 stage(R,-.493f+.401f*tilt+.354f*sweep,.345f-.139f*tilt+.537f*sweep,20.486f-5.559f*tilt+7.279f*sweep+3.35f*rise,V{0,0,-10.94f+5.096f*tilt-5.621f*sweep},.493f,.501f,1.85,21);
 server(R);
 float front=k.show(1.171f,1.683f),fans=k.show(1.519f,1.889f);
 textAt(R,"platform",.5,.089,.062,one,.5,k.show(.922f,1.266f));
 textAt(R,"bays",.054,.885,.052,lime,0,front);
 tip(R,.285,.885,V{2.129f,1.123f,.016f},dc,.31,front);
 textAt(R,"fans",.949,.217,.054,cyan,1,fans);
 tip(R,.779,.217,V{fanX(2),.709f,fanZ+.813f},ac,.697f,fans);
 float flow=k.show(1.676f,2.029f);
 textAt(R,"flow",.5,.069,.058,one,.5,flow);airflow(R,flow);
}
void transmission(Renderer&R,const Time&k){
 float move=k.phase(2.081f,2.632f),back=k.phase(2.638f,2.996f);
 stage(R,.343f+.399f*move-.082f*back,.697f-.213f*move+.175f*back,18.451f+.857f*move-1.239f*back,V{.696f+1.396f*move,0,-6.124f+.659f*move},.481f,.459f,1.9f,22);
 server(R,.604f);
 float air=k.show(1.936f),vib=k.show(2.367f);
 pressure(R,V{fanX(2),.869f,fanZ+.771f},sampleBay+Y*.684f,air,1.399f,.676f);
 V last=O;
 for(int i=0;i<=139;i++){
  float f=i/139.f;
  V p={W2+.276f,.015f+.261f*sinf(6*tau*f-12.399f*R.t),m(fanZ,-1.619f,f)};
  float power=vib*(.326f+.85f*gauss(2.14f*sinf(f*7.55f-R.t*2.547f)));
  if(i&&power>.001f){
   R.line(last,p,amber*(2.091f*power),.113f,1);
   R.line(last,p,amber*(.201f*power),.324f,1);
  }
  last=p;
 }
 textAt(R,"through",.061,.135,.058,cyan,0,air);
 tip(R,.341,.135,V{3.14f,1.433f,-7.127f},ac,.372f,air);
 textAt(R,"chassis",.957,.924,.054,warm,1,vib);
 if(vib>.001f)tip(R,.745,.872,V{W2+.275f,.038f,-5.542f},amber,-1,vib);
}
void exchange(Renderer&R,const Time&k){
 float approach=k.phase(3.007f,3.364f),withdraw=k.phase(3.331f,3.614f),insert=k.phase(3.614f,3.966f);
 float offset=withdraw<.9999f?withdraw*21.4f:(1-insert)*21.4f;
 stage(R,.332f+.285f*approach-.223f*insert,.376f+.158f*approach+.2f*insert,14.87f-2.112f*approach-.165f*insert,V{2.123f,.677f,-2.702f+3.914f*approach-2.899f*insert},.498f,.456f,2.61,23);
 server(R,.846f,offset,withdraw>=.9999f);
 textAt(R,"slot",.5,.11,.064,one,.5,k.show(2.941f,3.441f));
 textAt(R,"lab",.5,.11,.064,one,.5,k.show(3.453f,3.703f));
 textAt(R,"sample",.5,.11,.062,one,.5,k.show(3.71f));
 textAt(R,"rails",.782,.886,.056,lime,0,k.show(3.557f));
 tip(R,.758,.886,V{4.191f,1.631f,-.253f},dc,.725f,k.show(3.557f));
}
void microphones(Renderer&R,const Time&k){
 float u=k.phase(4,4.716f);
 stage(R,0,.813f+.426f*u,8.953f-.441f*u,O,.5,.517,1.47,22);
 for(int j:{-1,1}){
  Rig g(R,V{j*3.489f,0,0},.906f,j*(.244f-.19f*u),j<0?0:pi);
  float a=k.show(4.329f);
  surrogate(g,a,false);
  V p=g(V{pickupPoint.x,j<0?.563f:-.563f,0});
  float x=.5f+j*.247f;
  textAt(R,j<0?"faceA":"faceB",x,.871,.056,lime,.5,a);
  tip(R,x,.814,p,dc,-1,a);
 }
 textAt(R,"project",.5,.084,.054,cyan,.5,k.show(3.932f,4.432f));
 textAt(R,"team",.5,.173,.064,one,.5,k.show(4.056f,4.432f));
 textAt(R,"microphone",.5,.122,.065,one,.5,k.show(4.423f));
}
void pickupView(Renderer&R,const Time&k){
 float u=k.phase(4.706f,5.02f);
 stage(R,.412f-.326f*u,.695f+.313f*u,12.531f-4.109f*u,V{2.092f,.69f,-3.917f},.508f,.513f,3.12f,23);
 server(R,1,0,true);
 V p=sampleBay+V{0,.541f,-.909f};
 pressure(R,V{fanX(2),.873f,fanZ+.704f},p,1,1.114f,.741f);
 textAt(R,"result",.5,.114,.061,one,.5,k.show(4.661f));
 tip(R,.435f,.173f,p,dc,.462f);
}
void sequence(Renderer&R,const Time&k){
 if(k.t<k.u(1))opening(R,k);
 else if(k.t<k.u(2))showPlatform(R,k);
 else if(k.t<k.u(3))transmission(R,k);
 else if(k.t<k.u(4))exchange(R,k);
 else if(k.t<cue::cuts.back())microphones(R,k);
 else pickupView(R,k);
}
