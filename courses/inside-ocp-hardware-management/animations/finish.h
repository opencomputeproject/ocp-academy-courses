inline V display(V x){
 x=__builtin_elementwise_max(x,V{0,0,0});
 V f=x*(2.51f*x+.026f)/(x*(2.43f*x+.59f)+.14f);
 return __builtin_elementwise_sqrt(f);
}
inline V clamp1(V x){return __builtin_elementwise_min(one,__builtin_elementwise_max(x,V{0,0,0}));}
void Renderer::process(){
 if(!academy){
  if(occlusion>0){
   int ra=max(1,int(H*.003f)),rb=max(2,int(H*.011f)),rc=max(3,int(H*.025f));
   int offs[]={ra,W*ra,W*rb+rb,W*rb-rb,rc,rc*W};
   for(int y=rc;y<H-rc;y++)for(int x=rc;x<W-rc;x++){
    int j=y*W+x;float d=depth[j];if(!d)continue;
    float occ=0;
    for(int i=0;i<6;i++){
     float d1=depth[j+offs[i]],d2=depth[j-offs[i]];
     float q=(d1+d2-2*d)/(d*(i<2?.006f:i<4?.021f:.062f));
     occ+=sat(q)*sat(1.24f-abs(q)*.019f);
    }
    beauty[j]*=1-occlusion*.165f*occ;
   }
  }
  for(int l=0;l<6;l++){
   Fill& o=blur[l];int w=l?blur[l-1].w:W,h=l?blur[l-1].h:H;
   V* src=l?blur[l-1].pix.data():beauty.data();V* tmp=post.data();
   for(int y=0;y<o.h;y++){
    int row=min(h-2,y*2)*w;
    for(int x=0;x<o.w;x++){
     int j=row+min(2*x,w-2);V p=(src[j]+src[j+1]+src[j+w]+src[j+w+1])*.25f;
     tmp[y*o.w+x]=p;
    }
   }
   for(int y=0;y<o.h;y++)for(int x=0;x<o.w;x++){
    int i0=y*o.w+x,a=(y>0?o.w:0),b=(y<o.h-1?o.w:0),c=x>0,d=x<o.w-1;
    V* p=tmp+i0;
    o.pix[i0]=(p[0]*4+(p[-c]+p[d]+p[-a]+p[b])*2+p[-a-c]+p[-a+d]+p[b-c]+p[b+d])*.0625f;
   }
  }
  if(glare>0){
   Fill& p=blur[3];int w=p.w;
   for(int y=0;y<p.h;y++){
    V h=O;
    for(int i=0;i<w;i++){int j=y*w+i;h=h*.921f+p.pix[j]*.079f;post[j]=h;}
    h=O;for(int i=w-1;i>=0;i--){int j=y*w+i;h=h*.921f+p.pix[j]*.079f;p.pix[j]=mix(p.pix[j],(post[j]+h)*V{.82,.98,1.24},glare);}
   }
  }
  for(int y=0;y<H;y++){
   float v=float(y)/H,vy=v-.5f;
   for(int x=0;x<W;x++){
    float u=float(x)/W,vx=u-.5f;int j=y*W+x;V q=beauty[j];
    float dof=abs(1-depth[j]*focus)*aperture;
    V a=blur[0].read(x*.5f-.25f,y*.5f-.25f),b=blur[1].read(x*.25f-.375f,y*.25f-.375f);
    V c=blur[2].read(x*.125f-.4375f,y*.125f-.4375f);
    V e=blur[3].read(x*.0625f-.46875f,y*.0625f-.46875f),d=blur[4].read(x*.03125f-.484f,y*.03125f-.484f),f=blur[5].read(x*.015625f-.492f,y*.015625f-.492f);
    if(dof>.25f){q=mix(q,a,sat((dof-.25f)*.51f));q=mix(q,b,sat((dof-2.15f)*.38f));q=mix(q,c,sat((dof-4.65f)*.19f));q=mix(q,e,sat((dof-10.f)*.088f)*.89f);}
    if(zoomBlur>.001f){
     V zq=q;float xx=shift-x,yy=tilt-y;
     for(int k=1;k<=9;k++){float df=zoomBlur*(k*.024f);zq+=blur[0].read((x+xx*df)*.5f,(y+yy*df)*.5f);}
     q=mix(q,zq*.1f,sat(zoomBlur*3.5f));
    }
    V halo=(a*.16f+b*.19f+c*.21f+e*.37f+d*.27f+f*.25f);
    q+=(halo*halo/(halo+.094f))*bloom;
    float vign=1-.85f*(vx*vx+vy*vy);
    float dim=1;
    if(shade>0)dim=1-shade*s(.59,.07,u);if(shade<0)dim=1+shade*s(.50,.92,u);
    if(copyShade>0)dim*=1-copyShade*s(.61f,.353f,u);
    if(copyShade<0)dim*=1+copyShade*s(.39f,.648f,u);
    // Keep the upper caption strip readable as objects travel below it.
    dim*=1-.83f*s(.275f,.10f,v);
    q=q*(vign*exposure*dim);
    q+=flashCol*flash;
    q=display(q);
    q+=V{.012,.014,.021}*(1-sat(luma(q)*2));
    // Maintain legibility against the silver chassis as the camera turns.
    #if FILM==1
    float inset=s(5.1f,7.01f,t)-s(45.27f,48.5f,t)+s(55.78f,57.85f,t);
    if(inset>.001f && depth[j]>0){
       // Rack focus on the tray during cut-ins. Leave the remote console in shade.
       float worldX=eye.x+(fwd.x+rt.x*((x-shift)/focal)+up.x*((tilt-y)/focal))/depth[j];
       q=mix(q,V{.023,.052,.093},inset*.99f*s(-4.73f,-6.63f,worldX));
       float distant=s(focus+3.f,focus+6.5f,1.f/depth[j]);
       q=mix(q,V{.034,.074,.118},distant*inset*.86f);
    }
    float second=s(20.95f,21.6f,t)-s(45.74f,46.33f,t);
    q=mix(q,V{.018,.05,.091},(.55f+.32f*second)*s(.237f+.141f*second,.133f+.106f*second,v)*inset);
    #elif FILM==2
    if(v<.42f && depth[j]<1.116f/focus)q=mix(q,V{.023,.054,.096},.89f*s(.415f,.288f,v)*s(1.5f,2.4f,t));
    #endif
    post[j]=q;
   }
  }
 }else{post.swap(beauty);}
 // Project a thin callout from the card onto the finished image.
 if(pointerOpacity>.001f){
    auto stroke=[&](P a,P b,float r,V color){
       float dx=b.x-a.x,dy=b.y-a.y,inv=1.f/(dx*dx+dy*dy+.0001f);
       float radius=r*H/1080.f;
       for(int j=max(0,(int)(min(a.y,b.y)-radius-2));j<min((float)H,max(a.y,b.y)+radius+2);j++)
       for(int i=max(0,(int)(min(a.x,b.x)-radius-2));i<min((float)W,max(a.x,b.x)+radius+2);i++){
          float q=sat(((i-a.x)*dx+(j-a.y)*dy)*inv);
          float d=sqrtf(sq(i-a.x-q*dx)+sq(j-a.y-q*dy));
          post[j*W+i]=mix(post[j*W+i],color,pointerOpacity*sat(radius+.61f-d));
       }
    };
    for(int k=0;k<2;k++){
       float r=k?2.67f:5.02f;
       V col=k?V{.72,.95,.44}:V{.025,.118,.087};
       stroke(pointerStart,pointerElbow,r,col);stroke(pointerElbow,pointerTip,r,col);
       stroke(pointerTip,pointerTip,k?8.3f:11.3f,col);
    }
 }
 for(auto &el:text){
  int w=el.mask->w,h=el.mask->h;float a=el.x-w*el.size*el.origin,b=el.y-h*el.size*.5f;
  float iv=1/el.size;auto p=el.mask->pix.data();
  for(int y=max(0,(int)ceilf(b));y<min(H,int(b+h*el.size));y++){
   float v=(y-b)*iv;int iy=(int)v;float g=v-iy;
   if(iy<0||iy>=h-1)continue;
   for(int x=max(0,(int)ceilf(a));x<min(W,int(a+w*el.size));x++){
    float u=(x-a)*iv;int ix=(int)u;float f=u-ix;if(ix<0||ix>=w-1)continue;
    auto q=p+iy*w+ix;float al=m(m(q[0],q[1],f),m(q[w],q[w+1],f),g)*(el.opacity/255);
    if(al>0)post[y*W+x]=mix(post[y*W+x],el.c,al);
   }
  }
 }
 for(int j=0;j<W*H;j++){
  V cc=clamp1(post[j]*fade)*255.f+.5f;
  output[j*3]=cc.x;output[j*3+1]=cc.y;output[j*3+2]=cc.z;
 }
}
