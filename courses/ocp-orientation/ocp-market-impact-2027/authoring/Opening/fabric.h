// One illustrative compute aisle. The two elevations deliberately use different
// widths and tray spacing. Illuminated paths follow the cable ways to the network.
namespace fabric {
const V enamel={.011,.015,.024},frame={.075,.103,.142},slate={.035,.053,.086};
const V lime={.41,1.05,.055}, pearl={.78,.92,1.01};
const V cableJacket={.025,.031,.042},latch={.288,.118,.014};
const float bank=1.54f,run=7.74f,midZ=.01f;
constexpr int standardBays=9,wideBays=5;
const float standardFace=run/standardBays-.012f-.184f;
const float rows[3]={4.16f,5.788f,8.408f};
const Mat graphite(enamel,.096),dim(rubber,.054),alu(frame,.187),chrome(metal,.31),rail(silver,.266);
const float underside=2.745f;
struct Face{
 V base,h,n;float w;int id;bool wide;
 V pt(float u,float y,float z)const{return base+h*u+Y*y+n*z;}
 void box(Renderer &R,float x,float y,float d,float sx,float sy,float sd,Mat m,float bevel=0)const{
  R.obox(pt(x,y,d),h*(sx*.5f),Y*(sy*.5f),n*(sd*.5f),m,bevel);
 }
 void tile(Renderer&R,float x,float y,float d,float sx,float sy,V col)const{
   V p=pt(x,y,d),a=h*(sx*.5f),b=Y*(sy*.5f);
   R.flat(p-a-b,p+a-b,p+a+b,p-a+b,col);
 }
};
void led(Renderer&R,V p,int ix,float strength,float radius=.0045f){
 float ph=r(ix*3712+134);
 float t=R.t*(5+ph*8)+ph*53;
 V dye=ph<.77f?lime:(ph<.915f?pearl:V{.91,.507,.093});
 float v=strength*(.08f+.92f*s(-.51f,.13f,sin(t)+.27f*sin(t*3)));
 R.dotglow(p,dye*(2.63f*v),radius*1.4f);
 R.dotglow(p,dye*(.237f*v),radius*3.56f);
}
void opticalPath(Renderer&R,const Track&tr,float seed,float activity,bool bright,int direction){
 float distance=tr.length;
 V tint=bright?lime:pearl;
 float radius=bright?.0068f:.0049f;
 R.cable(tr.pts,radius,Mat(cableJacket,.24f,tint*(bright?.124f:.064f)*activity),6);
 for(int i=1;i<tr.pts.size();++i)
   R.line(tr.pts[i-1],tr.pts[i],tint*(bright?.256f:.123f)*activity,radius*1.41f);
 // Each train has a white head, a coloured tail, and two slower scintillations.
 float repeat=2.12f+.69f*r(int(seed*234));
 float phase=(direction>0?1:-1)*R.t*(1.83f+.75f*r(int(5593*seed)))+seed*7.63f;
 float initial=frac(phase/repeat)*repeat;
 for(float at=initial;at<distance+.45f;at+=repeat){
   float gain=s(-.01f,.18f,at)*s(distance+.08f,distance-.1f,at)*activity;
   if(gain<.001f)continue;
   V head=tr.loc(at/distance);
   R.dotglow(head,pearl*(gain*3.641f),.0146f);
   R.dotglow(head,tint*(gain*.99f),.035f);
   R.dotglow(head,tint*(gain*.216f),.085f);
   for(int i=0;i<13;i++){
     float f=at-direction*i*.028f;
     if(f<=0||f>=distance)continue;
     V a=tr.loc(f/distance),b=tr.loc((f-direction*.0284f)/distance);
     float body=1.f-i/13.f;
     V c=mix(tint,pearl,spow(body,6)*.98f);
     R.line(a,b,c*(gain*body*body*3.1f),.016f);
     R.line(a,b,tint*(gain*body*.331f),.041f);
   }
 }
}
// Wide compute sleds are single full-span chassis. The continuous air inlets,
// folded top and bottom lips and two end latches all belong to that one sled.
void fullWidth(Renderer&R,const Face&A,float y,float height,int row,bool hi,float intensity){
 const float w=A.w-.174f,edge=w*.5f;
 const V satin={.238f,.264f,.276f},low={.006f,.011f,.019f};
 const Mat shell(satin,.16f);
 const float opening=w-.145f;
 A.box(R,0,y,-.016f,w,height-.008f,.039f,shell,.004f);
 A.tile(R,0,y,.004f,opening,height*.66f,low);
 A.box(R,0,y-height*.403f,.007f,opening+.016f,.012f,.012f,alu,.002f);
 A.box(R,0,y+height*.402f,.008f,opening+.016f,.011f,.011f,rail,.002f);
 if(hi){
   // Each louvre is one extrusion. Keep the centre clear of joins, handles,
   // port columns and vertical dividers even on the nearest, most visible rack.
   float detail=s(.77f,2.25f,R.focal*.0053f/len(R.eye-A.pt(0,y,0)));
   A.tile(R,0,y,.0046f,opening-.01f,height*.59f,mix(frame*.50f,low,detail));
   if(detail>.001f)for(int k=0;k<6;k++){
     float gy=y+(k-2.5f)*height*.094f;
     A.tile(R,0,gy,.0056f,opening-.017f,height*.042f,mix(frame*.5f,V{.083,.116,.143},detail));
   }
   A.tile(R,-edge+.175f,y+.069f,.0144f,.152f,.0185f,enamel);
   A.tile(R,edge-.161f,y+.069f,.0144f,.118f,.016f,graph);
   for(int k=0;k<8;k++)
     A.tile(R,edge-.205f+.012f*k,y+.069f,.0148f,k%3?.003f:.008f,.011f,silver);
 }
 for(int i=0;i<5;i++)led(R,A.pt(-edge+.129f+i*.021f,y+.069f,.016f),A.id*37+31*row+i,intensity,.0057f);
 // Only the extreme ends carry release levers.
 for(int side:{-1,1}){
   float u=(edge-.033f)*side;
   A.box(R,u,y,.016f,.048f,height*.81f,.033f,graphite,.005f);
   A.box(R,u,y,.034f,.026f,height*.621f,.016f,Mat(latch*1.37f,.196f),.004f);
   if(hi)A.tile(R,u,y+.028f,.0426f,.018f,.008f,metal);
 }
}
// A standard-width switch is mounted on the rack axis with matching brackets.
// The face width, port pitch and optical connector spacing match the standard bank.
void adapters(Renderer&R,const Face&A,float y,float height,bool hi){
 const float clear=A.w-.174f,margin=.5f*(clear-standardFace);
 for(int side:{-1,1}){
   float x=side*(standardFace+margin)*.5f;
   A.box(R,x,y,-.025f,margin-.004f,height-.009f,.047f,Mat(titanium,.137f),.005f);
   A.tile(R,x,y,-.0006f,margin-.058f,height*.58f,slate);
   A.tile(R,x,y,.0002f,margin-.071f,height*.453f,frame);
   if(hi){
     for(int corner:{-1,1})for(int h:{-1,1}){
       V p=A.pt(x+corner*(margin*.5f-.017f),y+h*height*.319f,.001f);
       R.rod(p,A.n,.007f,.009f,graphite,8);
       R.rod(p+.006f*A.n,A.n,.0036f,.003f,rail,6);
     }
     A.box(R,x,y+.038f,.004f,margin-.073f,.007f,.011f,alu);
   }
 }
}
void module(Renderer&R,const Face& A,float y,float height,int row,bool fabric,bool hi,float intensity){
 if(A.wide&&!fabric){fullWidth(R,A,y,height,row,hi,intensity);return;}
 if(A.wide)adapters(R,A,y,height,hi);
 const float w=standardFace,edge=w*.5f;
 int seed=A.id*3211+row*71;
 const V col=fabric?steelBlue:slate;
 A.box(R,0,y,-.018f,w,height-.005f,.036f,Mat(col,.155f));
 A.tile(R,0,y,.0006f,w-.043f,height*.74f,V{.003,.005,.009});
 float viewDistance=len(A.pt(0,y,0)-R.eye);
 float sharpness=s(.66f,1.85f,R.focal*height*.067f/viewDistance);
 float wnd=w-.096f;
 int count=fabric?10:6;
 if(hi){
   for(int j=0;j<count;j++){
     float px=(j-(count-1)*.5f)*wnd/count;
     float ww=wnd/count*.872f,hh=height*(fabric?.46f:.619f);
     A.tile(R,px,y,.0017f,ww,hh,fabric?metal*.63f:frame*(.297f+.242f*sharpness));
     if(fabric){
       A.tile(R,px,y,.0023f,ww-.004f,hh*.73f,V{.005,.007,.009});
       A.tile(R,px,y-hh*.27f,.0036f,ww*.55f,.0045f,latch);
     }else if(sharpness>0){
       for(int m=0;m<4;m++)A.tile(R,px,y+(m-1.5f)*hh*.21f,.0024f,ww*.91f,hh*.105f,mix(frame*.297f,V{.004,.008,.014},sharpness));
     }
   }
 }
 int n=fabric?7:4;
 for(int j=0;j<n;j++){
   float px=fabric?(j-.5f*(n-1))*wnd/n:(j*.017f-wnd*.441f);
   led(R,A.pt(px,y+.347f*height,.009f),seed+13*j,intensity,fabric?.0052f:.0042f);
 }
 for(int sign:{-1,1}){
   float x=(edge-.021f)*sign;
   A.box(R,x,y,.0114f,.025f,height*.66f,.025f,graphite);
   A.box(R,x,y,.026f,.0155f,height*.56f,.012f,chrome);
   if(hi){
     A.tile(R,x,y,.0323f,.007f,.013f,fabric?lime*.65f:metal);
     A.tile(R,sign*(edge-.052f),y-height*.413f,.002f,.029f,.005f,metal);
   }
 }
}
void cabinet(Renderer&R,const Face&A,bool hero,float gain){
 const float width=A.w,edge=.5f*width;
 const bool wide=A.wide,hi=hero;
 A.box(R,0,1.178f,-.661f,width-.014f,2.284f,1.196f,graphite,.012);
 A.box(R,0,1.182f,-.071f,width-.115f,2.161f,.053f,dim,.006);
 for(int d:{-1,1}){
   A.box(R,d*(edge-.018f),1.178f,-.645f,.021,2.208,1.193,Mat(wide?frame:slate,.165));
   A.box(R,d*(edge-.036f),1.174f,-.004f,.051,2.255,.084,wide?chrome:alu,.004);
   A.box(R,d*(edge-.071f),1.185f,-.018f,.028f,2.144f,.037f,dim);
   A.box(R,d*(edge-.032f),1.179f,-1.246f,.049f,2.229f,.054f,alu);
   for(int k=0;k<12;k++)A.box(R,d*(edge-.009f),1.177f,-.162f-k*.09f,.005f,2.083f,.021f,graphite);
   if(hero){
     for(int k=0;k<32;k++){
       A.tile(R,d*(edge-.041f),.178f+.064f*k,.0385,.013,.017,enamel);
       if(k%4==0)A.box(R,d*(edge-.046f),.15f+.064f*k,.043,.021,.005,.012,chrome);
     }
     for(float v:{-.017f,-1.221f}){
       V pt=A.pt(d*(edge-.056f),.029f,v);
       R.rod(pt,Y,.033f,.058,graphite,10);
       R.rod(pt+Y*.026f,Y,.027f,.018f,rail,10);
     }
   }
 }
 for(int end:{0,1}){
   float y=.098f+2.171f*end;
   A.box(R,0,y,-.588f,width-.022f,.086f,1.34f,alu,.009);
   A.box(R,0,y,.084f,width-.06f,.064f,.007f,wide?alu:graphite);
   if(end){
     A.tile(R,(edge-.145f),y,.088f,.129f,.013f,wide?pearl*.8f:lime*.89f);
     for(int n=0;n<17;n++)A.tile(R,.007f*n+.162f-edge,y,.088f,.004,.022,n%4?metal:midnight);
   }
 }
 int cnt=wide?12:27;
 float pitch=2.067f/cnt;
 for(int k=0;k<cnt;k++){
   bool fabric=wide?(k==5||k==6):(k>=9&&k<18);
   float y=.151f+(k+.5f)*pitch;
   module(R,A,y,pitch,k,fabric,hi,gain);
 }
 // Patch leads leave the service ports for the cable managers at the rails.
 if(hero){
   for(int side:{-1,1}){
    const int loops=wide?2:10;
    for(int k=0;k<loops;k++){
      float y=.19f+1.974f*(k+.52f)/loops;
      float x=side*(.057f+.037f*r(A.id*11+k));
      if(wide){x=.2556f*side;y=.151f+(5.5f+k)*pitch;}
      V a=A.pt(x,y,.053f),b=A.pt(side*(edge-.07f),y+.076f,.102f);
      A.box(R,x,y,.029f,.036f,.019f,.051f,chrome);
      A.box(R,x,y,.058f,.022f,.015f,.027f,graphite);
      Track f(a);
      f.curve(a+A.n*.155f-Y*.052f,b-Y*.117f,b,9);
      R.cable(f.pts,.0051f,Mat((k%3?steelBlue:metal),.23),5);
    }
    // An active uplink is a separate visual path snaking to the overhead tray.
    float uplinkY=.151f+pitch*(wide?6.5f:13.5f);
    V a=A.pt(.142f*side,uplinkY,.066f);
    A.box(R,.142f*side,uplinkY,.034f,.034,.031,.063,chrome);
    A.box(R,.142f*side,uplinkY,.068f,.025,.023,.025,graphite);
    float xx=(edge-(wide?.072f:.108f))*side;
    V bend=A.pt(xx,1.503f,.134f),exit=A.pt(xx,2.432f,.134f);
    Track fiber(a);
    fiber.curve(a+A.n*.171f-Y*.049f,bend-Y*.286f,bend,13);
    fiber.go(exit);
    V end=A.pt(xx,underside+.019f,-.247f);
    fiber.curve(exit+Y*.236f,end+A.n*.24f,end,14);
    opticalPath(R,fiber,float(A.id*8+side*13),gain*(side==1?.9f:.75f),side==1,side);
   }
 }
}
// In the back of the aisle, a row of switch ports and cable managers anchors the perspective.
void spine(Renderer&R){
  for(int i=-1;i<=1;i++){
    V p=X*(i*.886f)+Z*(-3.89f);
    Face A{p,X,Z,.858f,31+i,false};
    A.box(R,0,1.217f,-.583f,.867f,2.389,1.10f,alu,.011);
    A.box(R,0,1.188f,-.023f,.785f,2.193f,.094f,dim);
    for(int d:{-1,1}){
      A.box(R,d*.389f,1.208f,.019f,.026,2.301,.052f,chrome);
      A.box(R,d*.345f,1.215f,.079f,.024,2.13,.036f,graphite);
    }
    for(int k=0;k<14;k++) {
      float y=.251f+.142f*k;
      A.box(R,0,y,.029f,.639f,.119f,.056f,k%3?alu:chrome);
      for(int j=0;j<10;j++){
        V pt=A.pt((j-4.5f)*.057f,y,.059f);
        R.box(pt,{.046f,.071f,.012f},graphite);
        for(int u:{-1,1}){
          R.box(pt+Y*(u*.019f)+Z*.008f,{.032,.019,.01},Mat(steelBlue,.19));
          led(R,pt+Y*(u*.041f)+Z*.011f,k*91+j*35+i*19+u,.69f,.006f);
        }
      }
    }
    for(int j:{-1,1}){
      for(int k=0;k<7;k++){
        V pt=A.pt(j*(.057f+.028f*(k%4)),.293f+k*.278f,.073f);
        Track tr(pt);
        V b=A.pt(j*.338f,pt.y+.117f,.127f);
        tr.curve(pt+Z*.178f-Y*.12f,b-Y*.243f,b,10);
        R.cable(tr.pts,.008f,Mat(k%2?slate:frame,.24),5);
      }
      V base=A.pt(.328f*j,.223f,.132f);
      Track tr(base);tr.go(base+Y*2.134f);
      V top=A.pt(.328f*j,2.83f,.578f);
      tr.curve(tr.pts.back()+Y*.381f,top-Z*.235f,top,12);
      V end=A.pt(.328f*j,2.83f,2.21f);tr.go(end);
      opticalPath(R,tr,4.5f*i+j,.87,j>0,j);
    }
  }
}
void overhead(Renderer&R){
 for(int j:{-1,1}){
    // Cable runway, cross stays and slender work lighting above each bank.
    for(int g:{-1,1}){
        V center={j*(1.713f+g*.247f),underside,midZ};
        R.box(center,{.032,.096,8.3f},alu,.004);
        R.box(center+Y*.044f,{.047,.018f,8.34f},chrome);
        for(int i=0;i<8;i++)
          R.box(center+V{0,-.21f,-3.69f+i*1.046f},{.033f,.382f,.051f},alu);
    }
    for(int i=0;i<40;i++)
       R.box({1.71f*j,underside-.028f,-4.02f+i*.205f},{.472f,.031f,.027f},alu);
    for(int i=0;i<6;i++){
       float x=(1.554f+i*.054f)*j;
       Track run(V{x,underside+.017f,-4.05});
       run.go({x,underside+.017f,4.04f});
       opticalPath(R,run,j*1.277f+i,.89f,i%3==0,(i%2?-1:1)*j);
    }
    for(int i=0;i<6;i++){
      float z=-3.345f+1.348f*i;
      V p=V{1.382f*j,2.655f,z};
      R.box(p,{.085f,.048f,1.23f},graphite,.006f);
      R.box(p-Y*.026f,{.06f,.014f,1.132f},lit(pearl*.89f),.004f);
      R.line(p-Y*.031f-Z*.548f,p-Y*.031f+Z*.548f,pearl*.72f,.029f);
    }
 }
 for(int k=0;k<3;k++){
   float z=-1.903f+k*2.491f;
   for(int j:{-1,1}){
     V tr={0,2.932f,z+.233f*j};
     R.box(tr,{3.994f,.033f,.021f},alu,.002f);
     for(int i:{-1,1})R.box(tr+X*(1.941f*i)-Y*.073f,{.043,.136,.055},chrome);
   }
   for(int n=0;n<11;n++)
      R.box({-.151f*10+n*.299f,2.929f,z},{.021f,.016f,.496f},chrome);
   for(int w=0;w<7;w++){
     float h=2.844f+.017f*w;
     float offset=z+.057f*(w-3);
     Track crossBar(V{-1.779f,underside+.015f,offset});
     crossBar.curve({-1.637f,underside+.015f,offset},{-1.529f,h,offset},{-1.251f,h,offset},9);
     crossBar.go({1.249f,h,offset});
     crossBar.curve({1.522f,h,offset},{1.618f,underside+.015f,offset},{1.771f,underside+.015f,offset},9);
     opticalPath(R,crossBar,7.711f*k+w,.99f,w%3!=0,w%2?-1:1);
   }
 }
}
// Carry the same pulse into the outer aisles as the camera leaves the first row.
// Their cable trays are sparse, leaving the brightest light on the centre aisle.
void branches(Renderer&R,int side){
 float gain=.36f*sm(2.24f,5.33f,R.t);
 for(int j=0;j<3;j++){
   float x=(rows[j]+(j==1?.19f:-.19f))*side;
   V p={x,underside,midZ};
   for(int d:{-1,1})
      R.box(p+X*(d*.153f),{.036f,.063f,8.064f},alu);
   for(int k=0;k<24;k++)
      R.box(p+V{0,-.023f,(k-11.5f)*.344f},{.302f,.023f,.031f},alu);
   for(int k=0;k<8;k++)
      R.box(p+V{0,-.211f,(k-3.5f)*1.073f},{.067f,.439f,.033f},alu);
   for(int n:{-1,1}){
     V a=p+X*(n*.061f)+Y*.024f-Z*3.929f;
     Track path(a);path.go(a+Z*7.858f);
     opticalPath(R,path,71.f*j+side*7.61f+n,gain,(side==n),n);
   }
   for(int k=0;k<4;k++){
     float z=(k-1.5f)*1.928f;
     float u=side*(j==1?-1:1);
     V start=p+Z*z+Y*.025f;
     V end=start+X*(u*.328f)-Y*1.248f;
     Track turn(start);
     turn.curve(start+X*(u*.31f),end+Y*1.241f,end+Y*.888f,9);
     turn.go(end);
     opticalPath(R,turn,11.53f*j-side*5.87f+k,gain,(k%2)==0,k%2?-1:1);
   }
 }
 for(int k=0;k<3;k++){
   float z=-1.903f+k*2.491f;
   for(int d:{-1,1})R.box({5.089f*side,2.856f,z+d*.155f},{6.447f,.027f,.036f},alu);
   for(int n=0;n<16;n++)
      R.box({side*(1.96f+n*.421f),2.843f,z},{.022,.023,.329},chrome);
   for(int i:{-1,1}){
      V a={1.816f*side,underside+.016f,z+i*.071f};
      Track path(a);
      path.curve(a+X*(.134f*side),a+V{.126f*side,.135f,0},a+V{.348f*side,.135f,0},7);
      V b={8.216f*side,underside+.023f,z+i*.071f};
      path.go(b+V{-.388f*side,.128f,0});
      path.curve(b+V{-.145f*side,.128f,0},b-X*(.147f*side),b,7);
      opticalPath(R,path,8.712f*k+3.11f*side+i,gain*1.28f,i>0,i*side);
   }
 }
}
void endPanel(Renderer&R,float front,int direction){
 float x=front-.657f*direction;
 V p={x,1.182f,3.884f};
 for(int d:{-1,1}){
    V v=p+Y*(d*.523f);
    R.box(v,{1.061f,1.001f,.016f},Mat(V{.023,.039,.054},.116f),.006f);
    R.box(v+Z*.011f,{.966f,.904f,.006f},graphite);
    for(int i=0;i<14;i++)
       R.box(v+V{(i-6.5f)*.061f,0,.018f},{.024f,.797f,.009f},Mat(slate,.082f));
    R.box(v+V{.404f*direction,.438f,.019f},{.094f,.018f,.009f},alu);
 }
}
void floor(Renderer&R){
 // Planar reflection of the banks, softened by the grain of the raised floor.
 for(int j=0;j<R.H;j++){
   V d=R.fwd+R.up*((R.tilt-j)/R.focal);
   for(int i=0;i<R.W;i++){
     V ray=d+R.rt*((i-R.shift)/R.focal);
     if(ray.y>-.005f)continue;
     float z=-R.eye.y/ray.y;
     int idx=j*R.W+i;
     if(R.depth[idx]*z>1)continue;
     V p=R.eye+ray*z;
     if(abs(p.x)>9.51f||abs(p.z)>5.88f)continue;
     float q=frac(p.x/.607f+.5f),v=frac(p.z/.607f+.5f);
     float edge=min(min(q,v),min(1-q,1-v));
     float noise=r((int)floorf(307*p.x)*887+(int)floorf(379*p.z));
     V c=V{.025,.036,.056}*(.92f+noise*.16f);
     if(abs(p.x)<bank && p.z>-3.93f && p.z<4.f){
       float rear=(p.z+3.86f)/max(.003f,-ray.z);
       float right=(bank-p.x)/max(.002f,ray.x);
       float left=(bank+p.x)/max(.002f,-ray.x);
       float a=min({rear,right,left});
       V hit=p+V{ray.x,-ray.y,ray.z}*a;
       if(hit.y<2.39f && hit.z<3.86f && a>0){
         P proj=R.project(hit);
         int u=int(proj.x),w=int(proj.y);
         if(u>=0&&u<R.W&&w>0&&w<R.H){
           int ix=u+R.W*w;
           V sample=R.beauty[ix];
           for(int n:{-3,-1,1,3})sample+=R.beauty[min(R.W*R.H-1,max(0,ix+n*R.W*2))];
           c+=sample*.028f;
         }
       }
       c+=mist*.069f*gauss(3.23f*(abs(p.x)-.714f))*(.87f+.13f*cosf(3*p.z));
       c*=.25f+.75f*s(bank,bank-.361f,abs(p.x));
     }
     c*=.29f+.71f*s(.001f,.009f,edge);
     R.beauty[idx]=c;
     R.depth[idx]=1.f/z;
   }
 }
}
void room(Renderer&R){
 spine(R);
 for(int side:{-1,1}){
   bool wide=side>0;
   int bays=wide?wideBays:standardBays;float step=run/bays;
   V n=X*float(-side),h=cross(Y,n);
   for(int k=0;k<bays;k++){
     float z=midZ+(k-(bays-1)*.5f)*step;
     if(z>R.eye.z+step*.5f)continue;
     Face A{{side*bank,0,z},h,n,step-.012f,side*29+k,wide};
     cabinet(R,A,true,1.f);
   }
   {
     branches(R,side);
     endPanel(R,side*bank,-side);
     for(int j=0;j<3;j++){
      float x=rows[j];
      bool inward=j%2==1;
      endPanel(R,x*side,inward?-side:side);
      for(int k=0;k<bays;k++){
        V m=inward?n:-n;
        float z=midZ+(k-(bays-1)*.5f)*step;
        if(z>R.eye.z+step*.5f)continue;
        Face B{{side*x,0,z},cross(Y,m),m,step-.012f,12*k+j,wide};
        cabinet(R,B,false,.45f);
      }
     }
   }
 }
 overhead(R);floor(R);
}
} // namespace fabric
