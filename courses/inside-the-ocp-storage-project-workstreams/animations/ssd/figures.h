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
