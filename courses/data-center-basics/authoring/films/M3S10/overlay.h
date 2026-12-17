// Screen typography and plan section cut at handle height, synchronized to 3D movement.
void overlay(Renderer& R){
    Layout v(R.t); float t=v.t;
    const float k=R.H/1080.f;
    const V mint={.65,.92,.39},sky={.284,.792,1},ice={.77,.86,.94},amber={1,.685,.275},muted={.186,.252,.325};
    auto label=[&](string key,float x,float y,V color,float opacity=1,float align=0.f){
        if(opacity<.001)return;
        const Mask& a=masks.at(key);
        if(x-align*a.w/3.f<80 || x+(1-align)*a.w/3.f>1850 || y-a.h/6.f<55 || y+a.h/6.f>1025)
          {fprintf(stderr,"Unsafe title position %s\n",key.c_str());abort();}
        R.label(key,x/1920.f,y/1080.f,a.h/3240.f,opacity,color,align);
    };
    auto stroke=[&](float x,float y,float x1,float y1,float radius,V color,float opacity=1){
        if(opacity<.001)return;
        float dx=x1-x,dy=y1-y;
        for(int j=max(0,int((min(y,y1)-radius-2)*k));j<min(R.H,int((max(y,y1)+radius+2)*k));++j)
         for(int i=max(0,int((min(x,x1)-radius-2)*k));i<min(R.W,int((max(x,x1)+radius+2)*k));++i){
            float u=i/k-x,v=j/k-y;
            float q=sat((u*dx+v*dy)/(dx*dx+dy*dy+.00001f));
            float d=sqrtf(sq(u-q*dx)+sq(v-q*dy));
            V& pix=R.post[j*R.W+i];
            pix=mix(pix,color,opacity*sat((radius-d)*k+.5f));
        }
    };
    auto rect=[&](float x,float y,float x1,float y1,V color,float opacity=1){
        if(opacity<.001)return;
        for(int j=max(0,int(y*k-1.f));j<min(R.H,int(y1*k+1.f));j++)
         for(int i=max(0,int(x*k-1.f));i<min(R.W,int(x1*k+1.f));i++){
            float edge=min(min(i-k*x,k*x1-i),min(j-k*y,k*y1-j));
            V& p=R.post[j*R.W+i];p=mix(p,color,opacity*sat(edge+.5f));
        }
    };
    auto ring=[&](float x,float y,float r,V color,float alpha){
        if(alpha<.001)return;
        float u=x+r,w=y;
        for(int i=1;i<=96;i++){
            float q=i*tau/96,a=x+r*cosf(q),b=y+r*sinf(q);
            stroke(u,w,a,b,3.8f,color,alpha);u=a;w=b;
        }
    };
    auto curve=[&](V a,V b,V c,V d,float radius,V col,float alpha=1){
        V p=a;
        for(int i=1;i<=32;i++){
            V q=bez(a,b,c,d,i/32.f);
            stroke(p.x,p.y,q.x,q.y,radius,col,alpha);p=q;
        }
    };
    const float left=1196,right=1810,mid=(left+right)*.5f;
    const float hit=s(first_end-.53f,first_end+.1f,t),back=s(reset_start-.05f,reset_start+.31f,t);
    const float moved=s(reroute_end-.36f,reroute_end+.14f,t),scope=v.scope;
    const float check=s(drawing_start-.24f,drawing_start+.24f,t);
    auto in=[](float f){return s(.38f,1.f,f);};
    auto out=[](float f){return s(.62f,.0f,f);};
    stroke(left,105,left+46,105,3,mint);
    label("example",left+69,105,mint);
    label("question",left-4,182,one,out(hit));
    label("blocked",left-4,182,amber,in(hit)*out(back));
    label("route",left-4,182,one,in(back)*out(moved));
    label("clear",left-4,182,mint,in(moved)*out(scope));
    label("scope",left-4,182,one,in(scope)*out(check));
    label("drawing",left-4,182,one,in(check));
    label("overhead",mid,278,ice,1,.5);
    stroke(left,278,mid-106,278,1.35f,muted);
    stroke(mid+106,278,right,278,1.35f,muted);
    // Orthographic view limited to tray height. +Z (out of the rack) is down.
    const float base=537,h=347,w=518;
    const float front=base+v.dz*h,tip=front+handleZ*h;
    const float pathBottom=base+(railTravel+handleZ)*h+18;
    const float pathHalfWidth=.261f*w;
    const float xL=mid-.217f*w,xR=mid+.217f*w;
    const V dark={.048,.085,.126},housing={.154,.219,.283};
    rect(mid-.309f*w,base-.614f*h,mid+.309f*w,base,muted);
    rect(mid-.292f*w,base-.594f*h,mid+.292f*w,base-8,dark);
    rect(mid-pathHalfWidth,base,mid+pathHalfWidth,pathBottom,mint,.038f+.087f*scope);
    for(int j:{-1,1}){
        float x=mid+j*pathHalfWidth;
        for(float y=base+8;y<=pathBottom;y+=22)stroke(x,y,x,min(pathBottom,y+10),2.7,mint,.77f+.23f*scope);
        float center=mid+j*.239f*w;
        stroke(center,base-.526f*h,center,front-11,3.7,ice,.56f);
        float side=mid+j*.30f*w;
        stroke(side,base-.57f*h,side,base-7,5,ice,.65f);
    }
    for(int i=-6;i<=6;i++)stroke(mid+i*21-5,pathBottom,mid+i*21+5,pathBottom,2.7,mint,.77f+.23f*scope);
    rect(xL-2,front-.537f*h,xR+2,front+3,ice);
    rect(xL+2,front-.537f*h+4,xR-2,front-3,housing);
    for(int i:{-1,1})for(int j=0;j<6;j++){
        float x=mid+i*.101f*w,y=front-.48f*h+j*6.4f;
        stroke(x-33,y,x+33,y,1.7,dark,.82f);
    }
    label("tray",mid,front-79,one,1,.5);
    stroke(xL,front,xR,front,4,mint);
    // Map the handle, four cables crossing the tray plane, and the loop.
    float a=mid-.158f*w,b=mid+.064f*w;
    stroke(a,front,a,tip-3,3,ice);stroke(b,front,b,tip-3,3,ice);
    stroke(a,tip-3,b,tip-3,3,ice);
    float cx=mid+.15f*w,cy=front+10;
    float bendX=mid+.368f*w,bendY=front+.155f*h;
    rect(cx-9,front-5,cx+9,cy+5,sky);
    curve(V{cx,cy,0},V{cx,bendY+15,0},V{bendX,bendY+5,0},V{bendX,bendY-5,0},5.4,sky);
    stroke(bendX,bendY-5,bendX,base-26,5.4,sky);
    stroke(mid+.304f*w,base-26,bendX,base-26,5.4,sky);
    rect(mid+.308f*w,base-36,mid+.336f*w,base-16,sky);
    float bundle=mid+v.bundleX()*w,crossing=base+v.bundleZ()*h;
    stroke(bundle-21,crossing,bundle+21,crossing,11,dark);
    for(int i=0;i<4;i++){
        float x=bundle+(i-1.5f)*13;
        stroke(x,crossing,x,crossing,5.9,amber);
    }
    ring(bundle,crossing,40,amber,v.warn);
    // Gently cue the exact physical obstruction at the simultaneous stop.
    P contact=R.project(V{v.bundleX(),trayY,v.bundleZ()+.012f});
    ring(contact.x/k,contact.y/k,60,one,v.warn*.93f);
    float attention=s(4.34f,3.93f,t);
    P target=R.project(V{-.048f,trayY,.052f});
    float tx=target.x/k,ty=target.y/k;
    float ax=tx-178,ay=ty-74;
    stroke(tx,ty,ax,ay,4.4f,dark,attention*.78f);
    stroke(tx,ty,tx,ty,10.8f,dark,attention);
    stroke(tx,ty,tx,ty,8,mint,attention);
    stroke(tx,ty,ax,ay,2.1f,mint,attention);
    stroke(ax,ay,ax-55,ay,2.1f,mint,attention);
    label("tray",ax-77,ay,mint,attention,1);
    stroke(left,798,right,798,1.35f,muted);
    float key=out(check);
    stroke(left+4,850,left+61,850,5.6f,sky,key);
    label("blue",left+88,850,sky,key);
    for(int j=0;j<4;j++)stroke(left+7+j*16,909,left+7+j*16,909,6.6,amber,key);
    label("amber",left+88,909,amber,key);
    for(int j=0;j<3;j++)stroke(left+2+j*22,968,left+12+j*22,968,3.1,mint,key);
    label("path",left+88,968,mint,key);
    float alpha=in(check);
    for(int i=0;i<3;i++){
        float y=850+i*59;
        float hot=i==0?1.f:i==1?s(routeCheck_start-.36f,routeCheck_start,t):s(finish_start-.36f,finish_end,t);
        stroke(left+4,y,left+37,y,3.4,mix(muted,mint,hot),alpha);
        label("check"+to_string(i+1),left+62,y,mix(ice,one,hot),alpha);
    }
}
