const V pickupPoint={-.969f,.542f,0};
void pickup(const Rig&g,float glow){
 // Enlarged recessed mesh in a machined port. One capsule on each cover.
 g.peg(O,Y,.251f,.012f,Mat(steel,.118f),44);
 g.peg(Y*.009f,Y,.204f,.012f,Mat(rubber,.041f),40);
 g.peg(Y*.014f,Y,.153f,.012f,Mat(graph,.174f),36);
 for(int j=-3;j<=3;j++)for(int k=-3;k<=3;k++)if(j*j+k*k<=11){
  g.peg(V{j*.038f,.026f,k*.038f},Y,.0137f,.013f,Mat(steel,.43,ac*glow*.341f),6);
 }
 circleLine(g,Y*.029f,.235f,dc*(.11f+.941f*glow),.023,0,tau,48);
 if(glow>.001f)g.glow(Y*.034f,dc*(.113f*glow),.556f);
}
void surrogate(const Rig&g,float glow,bool leads=true){
 g.box(O,{6.265,.881,4.282},bluePlate,.079);
 for(int j:{-1,1}){
  Rig side=g.offset(Y*(.447f*j));side.v*=j;side.w*=j;
  side.box(O,{6.23,.074,4.211},ic,.031);
  side.box(Y*.047f,{6.196,.077,4.178},Mat(titanium,.207),.031);
  side.box(Y*.082f,{6.031,.02,4.023},Mat(metal*.661f,.29),.009);
  for(int dx:{-1,1})for(int dz:{-1,1})side.screw({dx*2.841f,.105f,dz*1.768f},Y,.071f);
  for(int dz:{-1,1})side.screw({.155f,.105f,dz*1.844f},Y,.071f);
  if(j<0){
   for(int k=0;k<3;k++)side.box({1.682f,.097f,(k-1)*.572f},{1.991,.019,.341},Mat(steel,.316f),.009);
   side.box({-1.04f,.094f,1.518f},{2.541,.018,.29},Mat(steel,.238),.008);
  }
  pickup(side.offset(V{pickupPoint.x,.093f,0}),glow);
  for(int k=0;k<3;k++)g.screw({-2.66f+k*2.651f,-.083f,j*2.148f},Z*j,.077f);
  V p={3.126f,.028f,j*.173f};
  g.peg(p,X,.139f,.064f,ic);
  g.peg(p+X*.084f,X,.104f,.16f,alu);
  g.peg(p+X*.215f,X,.073f,.155f,ic);
  if(leads){
   Track wire(g(p+X*.238f));
   wire.curve(g(p+X*.856f),g(p+V{1.137f,-.233f,.67f}),g(p+V{2.31f,-.19f,1.218f}));
   wire.curve(g(p+V{3.133f,-.143f,1.442f}),g(p+V{3.676f,-.146f,1.848f}),g(p+V{5.43f,-.046f,1.966f}));
   g.R.cable(wire.pts,g.sc*.043f,Mat(j==1?steel:anod,.304f),10);
  }
 }
}
void pressure(Renderer&R,V source,V target,float energy,float radius,float speed){
 // Expanding cross sections of airborne wave fronts. Screen-space curves are
 // positioned with the camera basis around a real, moving path in the scene.
 if(energy<.001f)return;
 V n=unit(target-source),up=unit(R.up-n*dot(R.up,n));
 for(int j=0;j<4;j++){
  float u=frac(R.t*speed+j*.25f),power=energy*s(0,.169f,u)*s(1,.745f,u);
  V center=mix(source,target,u),last=O;
  float size=radius*(.394f+.721f*u);
  for(int i=0;i<=24;i++){
   float a=m(-1.053f,1.053f,i/24.f);
   V point=center+size*(up*sinf(a)+n*(cosf(a)-1));
   if(i){
    float intensity=power*(.42f+.557f*cosf(a*1.467f));
    R.line(last,point,ac*(intensity*1.915f),.037f*radius,1);
    R.line(last,point,ac*(intensity*.157f),.104f*radius,1);
   }
   last=point;
  }
 }
}
