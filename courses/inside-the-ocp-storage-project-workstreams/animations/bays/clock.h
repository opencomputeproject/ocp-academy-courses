struct Time{
 float t;
 float key[6];
 int scene;
 float u(float beat)const{int i=min(4,max(0,(int)floorf(beat)));return m(key[i],key[i+1],beat-i);}
 float phase(float a,float b)const{return sm(u(a),u(b),t);}
 float show(float a,float b=5.25f,float fade=.38f)const{return s(u(a),u(a)+fade,t)*s(u(b),u(b)-fade,t);}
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
