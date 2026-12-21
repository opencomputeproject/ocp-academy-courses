// Laptop chassis and fan assemblies adapted from DC Basics English 3D / M1S4.
void bolt(Renderer& R,V p,V axis,float radius,Mat mat=Mat(metal,.47),int detail=1){
 R.rod(p,axis,radius,radius*.31f,mat,detail?14:8);
 R.rod(p+axis*radius*.18f,axis,radius*.51f,radius*.09f,Mat(rubber,.04),6);
 if(detail)R.rod(p-axis*.14f*radius,axis,radius*1.23f,radius*.17f,Mat(graph,.44),14);
}
void fan(Renderer& R,V p,float rad,float theta,int detail,float hot=0){
 int n=detail?56:24;V axis=Z;
 auto pos=[&](float x,float y,float z){return p+V{x,y,z}*rad;};
 auto circle=[&](float a,float r,float z){return pos(r*cosf(a),r*sinf(a),z);};
 auto ring=[&](float r0,float z0,float r1,float z1,Mat mat){
  for(int k=0;k<n;k++){
   float u=tau*k/n,v=tau*(k+1)/n;
   R.face(circle(u,r0,z0),circle(v,r0,z0),circle(v,r1,z1),circle(u,r1,z1),mat);
  }
 };
 Mat frame(black,.23),edge(metal,.49);
 for(int k:{-1,1}){
  R.box(pos(0,k*.99,0),V{2.14,.15,.372}*rad,frame,rad*.032f);
  R.box(pos(k*.99,0,0),V{.15,1.88,.372}*rad,frame,rad*.021f);
  for(int j:{-1,1}){
   V at=pos(.861*k,.861*j,.013);
   R.box(at,V{.36,.366,.376}*rad,frame,rad*.044f);
   bolt(R,at+Z*(.224f*rad),Z,.075f*rad,edge,detail);
  }
 }
 ring(1.05,-.17,1.05,.172,frame);
 ring(1.05,.172,.988,.20,edge);
 ring(.988,.20,.929,.155,frame);
 ring(.929,.155,.92,-.196,Mat(graph,.19,fire*(hot*.025f)));
 ring(.978,.193,.986,.197,lit(mix(aqua,fire,hot)*.59f));
 // curved blade sections
 for(int k=0;k<9;k++){
  float ang=theta+k*tau/9;
  auto blade=[&](float u,float v){
   float a=ang-.44f*u*u+.11f*u+(.81f-.268f*u)*v;
   float rr=.235f+.658f*u+.03f*sinf(v*pi)*u;
   return circle(a,rr,.167f*(v-.5f)+.08f*u*u+.03f*sinf(pi*v));
  };
  int steps=detail?8:3,wd=detail?3:1;
  for(int j=0;j<steps;j++){
   for(int q=0;q<wd;q++){
    float a=float(j)/steps,b=float(j+1)/steps,c=float(q)/wd,d=float(q+1)/wd;
    R.face(blade(a,c),blade(b,c),blade(b,d),blade(a,d),Mat(V{.035,.054,.084}*(.9f+.17f*r(k)),.295f,fire*(.014f*hot)));
   }
   if(detail)R.line(blade(float(j)/steps,1),blade(float(j+1)/steps,1),mix(mist,gold,hot)*.21f,rad*.004f);
  }
 }
 R.rod(pos(0,0,-.218),Z,.254f*rad,.057f*rad,Mat(metal,.43),n);
 R.rod(pos(0,0,-.25),Z,.216f*rad,.026f*rad,Mat(black,.22),n);
 R.rod(p,Z,.293f*rad,.38f*rad,Mat(black,.31),n);
 R.rod(pos(0,0,.204),Z,.257f*rad,.04f*rad,edge,n);
 R.rod(pos(0,0,.228),Z,.223f*rad,.031f*rad,Mat(graph,.31),n);
 if(detail){
  R.rod(pos(0,0,.24),Z,.079f*rad,.04f*rad,Mat(silver,.58),18);
  for(int j=0;j<3;j++)bolt(R,circle(tau*j/3,.158,.249),Z,rad*.022f,Mat(metal,.32),0);
 }
}
void laptop(Renderer&f,V p,V ink,float progress,float energy){
    V desk=p+Y*.096f+Z*.056f;
    f.box(desk,V{2.38,.133,1.625},Mat(titanium,.47f),.043f);
    f.box(desk-Y*.059f,V{2.32,.057,1.53},Mat(steelBlue,.34f),.023f);
    V keys=desk+Y*.068f-Z*.205f;
    f.box(keys,{2.182,.013,.812},Mat(graph,.27f),.005f);
    for(int r=0;r<5;r++)for(int i=-7;i<=7;i++){
        if(r==4&&abs(i)<3&&i!=0)continue;
        V center=keys+X*(.143f*i)+Z*(.152f*(r-2))+Y*.014f;
        f.box(center,V{r==4&&i==0?.697:.126,.034,.124},Mat(black,.134f),.007f);
        f.box(center+Y*.018f+Z*.021f,V{.036,.003,.008},lit(mist*.286f));
    }
    f.box(desk+Z*.491f+Y*.07f,V{.862,.009,.433},Mat(steelBlue,.16f));
    f.box(desk+Z*.491f+Y*.075f,V{.85,.008,.421},Mat(titanium,.29f));
    for(int j:{-1,1})f.rod(desk+X*(j*.798f)-Z*.689f+Y*.084f,X,.061f,.416f,Mat(black,.259f));
    V screen=p+V{0,.90,-.654};
    f.box(screen,{2.39,1.474,.103},Mat(metal,.459f),.027f);
    f.box(screen+Z*.048f,{2.342,1.43,.032},Mat(rubber,.156f),.015f);
    V face=screen+Z*.071f;
    f.panel(face,X*1.123f,Y*.654f,Mat(steelBlue,.036f,V{.002,.012,.035}));
    f.rod(face+Y*.688f,Z,.012,.012,lit(ice*.58f),14);
    f.box(face+Y*.583f+Z*.009f,V{2.24,.139,.011f},lit(V{.064,.142,.247}));
    for(int i=0;i<3;i++)f.rod(face+V{-1.033f+.082f*i,.582,.018},Z,.018f,.007,lit(i==0?amber:i==1?leaf:ice),18);

    // The lower bubble is the answer. Only the authored response event reveals tokens.
    for(int side:{-1,1}){
        V point=face+V{.948f*side,.228f*side,.032};
        V tone=side==1?mist:ink;
        f.rod(point,Z,.109f,.02f,lit(tone*(.62f+.3f*energy)),28);
        if(side>0){
            f.rod(point+V{0,.033,.015},Z,.036f,.01f,lit(steelBlue),20);
            f.rod(point+V{0,-.044,.015},Z,.048f,.01f,lit(steelBlue),24);
        }else{
            for(int i:{-1,1})f.rod(point+V{i*.036f,0,.015},Z,.017f,.009f,lit(steelBlue),14);
        }
        V bubble=point-X*(.976f*side);
        Mat fill=lit(tone*(.073f+energy*.052f));
        f.box(bubble,{1.266,.345,.028},fill,.012);
        for(int i:{-1,1})f.rod(bubble+X*(.633f*i),Z,.172f,.028f,fill,20);
        for(int k=0;k<2;k++){
            float width=(k==0?1.21f:.778f)*(side>0?1:s(k*.5f,(k+1)*.5f,progress));
            if(width>.002f)f.box(bubble+V{-.616f+width*.5f,.059f-k*.117f,.021},V{width,.054,.01},lit(tone*.815f));
        }
    }
}
