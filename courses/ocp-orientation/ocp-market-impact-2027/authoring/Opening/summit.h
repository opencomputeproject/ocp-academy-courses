// An illustrative keynote hall. Each wave adds rows in proportion to attendance.
// Coordinates use the center of the front lip of the stage as the origin.
namespace keynote {
const V primary=rgb(0x8DC63F), indigo=rgb(0x343895), deep=rgb(0x262673);
const V navy=rgb(0x151845), ink=rgb(0x19194D), amber=rgb(0xF6B71C);
const V grey=rgb(0x5F6062);
const V softWhite=one*.78f;
const float bankPitch=7.48f, seatPitch=.605f, rowPitch=.93f;
const int rows=25, seatsPerBank=10;

void projection(Renderer&R,float x,float w,float h,int screen){
    V ctr={x,1.59f+h*.5f,-4.66f};
    R.box(ctr,{w+.23f,h+.23f,.26f},Mat(black,.173));
    R.box(ctr+Z*.142f,{w+.01f,h+.01f,.021},lit(deep*.72f));
    auto point=[&](float u,float v){return ctr+V{w*(u-.5f),h*(v-.5f),.16f};};
    // LED panels display a wireframe chip and signal paths across the side walls.
    for(int j=0;j<25;j++){
        float f=j/25.f,g=(j+1)/25.f;
        V a=mix(navy*.41f,indigo*.985f,f*f),b=mix(navy*.41f,indigo*.985f,g*g);
        R.poly(point(0,f),point(1,f),point(1,g),point(0,g),a,a,b,b);
    }
    auto track=[&](float u,float v,float a,float b,float r,V dye){
        R.line(point(u,v),point(a,b),dye,r);
    };
    for(int i=0;i<26;i++)for(int j=0;j<11;j++)
        R.dotglow(point(.027f+i*.0377f,.05f+j*.09f),one*.104f,.011f);
    for(int side:{-1,1}){
        if(screen && screen!=side)continue;
        for(int i=-3;i<=3;i++){
            auto uv=[&](float u,float v){
                float xpos=screen?.5f+side*(u-.5f):.5f+.5f*u*side;
                return point(xpos,v);
            };
            float y=.5f+i*.067f, y2=.5f+i*.129f;
            float u0=screen?.018f:.234f, u1=.338f+.058f*abs(i);
            V a=uv(u0,y),b=uv(u1,y),c=uv(u1+.128f,y2),d=uv(.951f,y2);
            V dye=(i%2==0?primary:one)*(.61f+.19f*cosf(R.t*1.8f+float(i)));
            R.line(a,b,dye,.019f);R.line(b,c,dye,.019f);R.line(c,d,dye,.019f);
            R.dotglow(d,dye*1.7f,.043f);
            float f=frac(R.t*.44f+r(813+i*179+side*7));
            V p=f<.35?mix(a,b,f/.35f):f<.55?mix(b,c,(f-.35f)/.2f):mix(c,d,(f-.55f)/.45f);
            R.dotglow(p,dye*2.1f,.063f);
        }
    }
    if(!screen){
        for(int i=0;i<3;i++){
            float ratio=.234f-i*.046f;
            for(int j:{-1,1}){
                float x0=.5f-.5f*ratio,x1=.5f+.5f*ratio;
                float y0=.5f-ratio,y1=.5f+ratio;
                V c=i==0?one*.76f:i==1?primary:one*.43f;
                track(x0,.5f+j*ratio,x1,.5f+j*ratio,.036f,c);
                track(.5f+j*ratio*.5f,y0,.5f+j*ratio*.5f,y1,.036f,c);
            }
        }
        for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
            V p=point(.5f+i*.035f,.5f+j*.07f)+Z*.016f;
            R.panel(p,X*.164f,Y*.164f,lit(primary*(.38f+.6f*sq(sinf(R.t-1.8f*i+j)))));
        }
    }
    R.line(point(0,0),point(1,0),primary*.87f,.034f);
}
void rig(Renderer&R,float width,float y,float z){
    const Mat steel(grey*.48f,.075);
    for(int v:{0,1})R.box({0,y+.36f*v,z},{width,.063,.104},steel);
    for(int j=0;j<66;j++){
        float x=width*(j/66.f-.5f),x2=x+width/66.f;
        R.line({x,y+.36f*(j%2),z},{x2,y+.36f*((j+1)%2),z},one*.26f,.023f);
    }
    for(int j=-15;j<=15;j++){
        float x=j*width*.031f;
        V p={x,y-.249f,z};
        V aim=unit(V{-.15f*x,-y,2.f-z});
        R.box(p+Y*.139f,{.19,.238,.23},Mat(graph,.159f));
        R.rod(p,aim,.149f,.384f,Mat(black,.21),10);
        V color=j%4==0?primary:one;
        R.rod(p+aim*.199f,aim,.122f,.025f,lit(color*1.6f),12);
        R.dotglow(p+aim*.217f,color*1.81f,-2.8f);
        R.dotglow(p+aim*.217f,color*.18f,-11.9f);
    }
}
void stage(Renderer&R){
    // Three independent projection surfaces, staggered wing flats and a black drape.
    R.box({0,4.55,-5.47},{48,9.1,.26},Mat(navy*.217f,.021f));
    for(int i=-94;i<=94;i++){
        V at={i*.247f,4.43f,-5.216f+.04f*sinf(i*.68f)};
        R.box(at,{.114f,8.86f,.133f},Mat(navy*.377f,.036f));
    }
    projection(R,0,12,6,0);
    for(int j:{-1,1}){
        projection(R,11.1f*j,7.81f,4.76f,j);
        for(int q=0;q<6;q++){
            float x=j*(15.83f+.829f*q);
            float h=6.93f-.434f*q;
            R.box({x,h*.5f,-4.24f+.274f*q},{.87f,h,.78f},Mat(indigo*.74f,.083f));
            R.line({x,1,-3.81f+.274f*q},{x,h,-3.81f+.274f*q},(q%2?one:primary)*.978f,.048f);
        }
        for(int k=0;k<7;k++){
            V amp={j*6.67f,7.49f-.429f*k,-3.519f-.013f*k*k};
            R.box(amp,{.683f,.403f,.55f},Mat(rubber,.09f));
            R.box(amp+Z*.28f,{.607f,.317f,.012f},Mat(graph,.113));
        }
        // Illuminated front steps and confidence monitors.
        for(int i=0;i<5;i++){
            V step={j*8.77f,.082f*(5-i),.138f+.292f*i};
            R.box(step,{2.51f,.164f*(5-i),.301f},Mat(grey*.35f,.12));
            R.line(step+Y*(.082f*(5-i))+Z*.149f-X*1.252f,
                   step+Y*(.082f*(5-i))+Z*.149f+X*1.252f,one*.647f,.014f);
        }
        for(float x:{3.1f,12.8f}){
            V stand={j*x,1.087f,-.446f};
            R.obox(stand,X*.458f,unit(V{0,1,.487f})*.206f,unit(V{0,-.487f,1})*.137f,Mat(black,.072));
        }
        for(int j1=0;j1<5;j1++){
            V p={j*(3.301f+3.412f*j1),.99f,-2.98f};
            R.rod(p,Y,.14,.21f,Mat(black,.11f),8);
            R.dotglow(p+Y*.138f,primary*1.69f,.094f);
        }
    }
    R.box({0,.451f,-2.488f},{35.7f,.902f,4.976f},Mat(navy*.76f,.069f));
    R.box({0,.909f,-2.475f},{35.81f,.034f,5.012f},Mat(grey*.628f,.15f));
    for(float y:{.16f,.828f})
        R.line({-17.85f,y,.012f},{17.85f,y,.012f},(y>.2f?one:primary)*.839f,.023f);
    // A lectern, brushed-metal cap, side rails, slim microphone and reading surface.
    V p={0,.933f,-1.133f};
    R.box(p+Y*.041f,{1.03f,.082f,.74f},Mat(graph,.2f),.023f);
    R.box(p+Y*.622f,{.803f,1.14f,.483f},Mat(ink,.2f),.013);
    for(int j:{-1,1}){
        R.box(p+V{.401f*j,.642f,.211f},{.041f,1.111f,.082f},Mat(silver,.35f));
        R.line(p+V{.346f*j,.128f,.247f},p+V{.346f*j,1.18f,.247f},primary,.009f);
        V origin=p+V{.297f*j,1.247f,-.134f};
        V bend=origin+Y*.177f,tip=bend+V{-.125f*j,.103f,-.103f};
        R.tube(origin,bend,.009f,Mat(black,.17),8);
        R.tube(bend,tip,.009f,Mat(black,.17),8);
        R.tube(tip,tip-Z*.064f,.026f,Mat(graph,.17),9);
    }
    R.box(p+Y*1.198f,{.971f,.067f,.649f},Mat(metal,.281f),.013f);
    R.box(p+Y*1.237f,{.95f,.011f,.606f},Mat(black,.221f));
    R.box(p+V{0,.72,.248},{.354,.392,.014},lit(indigo*.64f));
    for(int k=0;k<3;k++){
        V patch=p+V{0,.696f-.068f*k,.256f};
        R.line(patch-X*.102f,patch+X*.102f,primary*.96f,.009f);
    }
    rig(R,38.5f,8.417f,-3.197f);
}
void theatre(Renderer&R){
    R.box({0,-.136f,12.47f},{47.5f,.27f,35.86f},Mat(navy*.52f,.037f));
    for(int j:{-1,1}){
        // Low foreground walls keep the view clear as the camera rises.
        for(int i=0;i<12;i++){
            float z=-3.4f+2.91f*i;
            float h=7.3f-5.752f*s(4.7f,21.f,z);
            R.box({23.73f*j,h*.5f,z},{.22f,h,2.874f},Mat(indigo*.286f,.044));
            R.box({23.48f*j,h*.5f,z-1.359f},{.346f,h,.189f},Mat(grey*.483f,.082f));
            R.line({23.286f*j,.22f,z-1.359f},{23.286f*j,h-.084f,z-1.359f},primary*.951f,.029f);
            if(i%2==1){
                R.box({23.4f*j,1.12f,z},{.44f,2.24f,1.808f},Mat(navy*.47f,.11f));
                R.line({23.122f*j,2.259f,z-.78f},{23.122f*j,2.259f,z+.78f},one*.78f,.038f);
            }
        }
        for(int aisle=0;aisle<=3;aisle++){
            float x=j*(1.135f+aisle*bankPitch-.242f);
            float end=28.49f;
            R.box({x,.011f,.5f*(1.38f+end)},{.027f,.011f,end-1.38f},lit(one*.412f));
            if(aisle>0){
                float x2=x-1.12f*j;
                R.box({x2,.011f,.5f*(1.38f+end)},{.027f,.011f,end-1.38f},lit(one*.328f));
            }
            for(int i=0;i<23;i++){
                V p={x-.17f*j,.012f,1.75f+i*1.179f};
                R.box(p,{.084f,.021f,.252f},lit(primary*.782f));
            }
        }
    }
    for(float z:{10.19f,18.684f,27.81f}){
        for(int side:{-1,1})for(int i=0;i<3;i++){
            V p={side*(4.078f+i*bankPitch),.014f,z};
            R.line(p-X*2.97f,p+X*2.97f,one*.292f,.015f);
        }
    }
}
void seat(Renderer&R,V p,float fill,float raised,bool detail,int seed){
    // The front rows are fully modeled. Distance-only simplifications keep small seats legible.
    V color=mix(ink*.793f,primary*(.617f+.173f*r(seed)),fill);
    V rail=mix(grey*.893f,primary,fill);
    Mat fabric(color,.053f,primary*(fill*.064f));
    Mat frame(grey*.166f,.109f);
    const float width=.488f;
    V back=p+V{0,.674f,.242f};
    if(detail){
        for(int j:{-1,1}){
            V foot=p+X*(.201f*j);
            R.tube(foot+Z*.205f,foot+Y*.42f+Z*.152f,.018f,frame,6);
            R.tube(foot-Z*.237f,foot+Y*.42f-Z*.151f,.018f,frame,6);
            R.box(p+V{.263f*j,.51f,.137f},{.025f,.278f,.034f},frame);
            R.box(p+V{.263f*j,.635f,0},{.054f,.03f,.395f},frame,.0065f);
            R.box(back+V{j*.228f,-.131f,.051f},{.018f,.399f,.034f},frame);
        }
        R.box(p+Y*.409f,{.484f,.053f,.397f},frame,.011f);
        R.box(p+Y*.458f,{.484f,.104f,.444f},fabric,.028f);
        R.obox(back,X*(width*.5f),V{0,.237f,.023f},V{0,-.0041f,.042f},fabric,.031f);
        R.box(back+V{0,.043f,.055f},{.101f,.043f,.006f},Mat(grey,.08f));
        for(int k=-1;k<=1;k++)
            R.box(back+V{.023f*k,.043f,.06f},{.011f,.027f,.003f},lit(one*.58f));
        // White seam along the top edge and a small metal hinge.
        R.line(back+V{-.197f,.218f,.058f},back+V{.197f,.218f,.058f},rail*.833f,.0061f);
    } else {
        R.box(p+Y*.461f,{.488f,.114f,.453f},fabric);
        R.box(back,{.483f,.473f,.082f},fabric);
        R.box(p+Y*.284f,{.371f,.392f,.287f},frame);
    }
    V top=back+Y*.229f+Z*.016f;
    R.line(top-X*.204f,top+X*.204f,rail*(.199f+.54f*fill),.025f);
    if(fill>.002f){
        float gleam=gauss((raised-.33f)*4.1f);
        V accent=mix(primary,one,gleam)*(.476f+.364f*r(seed));
        R.dotglow(top+Y*.038f,accent*(fill+.57f*gleam),.043f);
    }
}
void audience(Renderer&R,float t,float dist){
    // Center banks fill from the stage toward the back. Later years add both side banks.
    const float beats[]={cue::y23,cue::y24,cue::y25,cue::y26};
    float active=0;
    const int counts[]={440,705,1084,1500};
    for(int i=0;i<4;i++){
        float start=i==0?cue::summit+.294f:beats[i]-.169f;
        float duration=i==0?cue::count23-start+.21f:i==2?1.48f:1.146f;
        active+=(counts[i]-(i==0?0:counts[i-1]))*s(start,start+duration,t);
    }
    for(int row=0;row<rows;row++){
        float z=2.532f+rowPitch*row+(row>=8?1.118f:0)+(row>=16?1.118f:0);
        for(int b=0;b<3;b++)for(int sign:{-1,1}){
            float x=1.327f+b*bankPitch;
            for(int i=0;i<seatsPerBank;i++){
                int bankStart=row>=18?1080+60*(row-18)+20*b:(b==2?720+20*row:40*row+20*b);
                int n=bankStart+i*2+(sign>0);
                int seed=n*47+386;
                float k=(active-n+14.f*r(seed+37))/20.f;
                float fill=s(0,1,k);
                float rise=s(-8.85f,-5.6f,k);
                // Seats near the initial viewpoint are present before the hall starts expanding.
                if(n<440)rise=1;
                if(rise<=0)continue;
                V point=V{sign*(x+seatPitch*i),-.992f*(1-rise),z};
                if(dot(point-R.eye,R.fwd)<-.72f)continue;
                bool detail=dist<39.f && abs(point.x)<10.6f;
                seat(R,point,fill,k,detail,seed);
            }
        }
    }
}
void confetti(Renderer&R,float v){
    if(v<-.116f)return;
    const V hues[]={primary,one,amber,primary,one,primary,indigo};
    for(int i=0;i<1200;i++){
        float age=v+.116f-r(i*997+13)*.78f;
        if(age<0)continue;
        float side=i%2?1:-1;
        float z=1.9f+25.49f*r(i*157+31);
        V start={side*21.66f,.71f,z};
        float travel=(1-expf(-age*1.26f))*(4.98f+16.996f*r(i+449));
        V p=start+V{-side*travel,age*(6.93f+7.72f*r(i+344))-4.88f*age*age,4.2f*age*(r(i+728)-.5f)};
        if(p.y<.09f)continue;
        V axis=spin(X,unit(V{r(i+11),r(i+81),r(i+215)}),age*7.1f+r(i+152)*tau);
        float size=.124f+.139f*r(i*11+13);
        R.panel(p,axis*size,unit(cross(axis,Z))*(size*.39f),lit(hues[i%7]*(.54f+.78f*sq(cosf(age*6.44f+i)))));
    }
}
}
void summit(Renderer&R){
    float t=R.t,u=t-cue::summit,v=t-cue::y26;
    // Take the audience from a conversation near the stage to the full room.
    float crane=sm(.38f,cue::count23-cue::summit+.65f,u);
    float pull=sm(cue::y23-.84f,cue::table+.12f,t);
    float tilt=.032f+.59f*crane+.247f*pull;
    float heading=-.047f+.186f*crane-.184f*pull;
    float distance=9.54f+2.09f*s(0,3.5f,u)+41.3f*crane+32.31f*pull;
    V origin={0,1.635f,1.317f+4.437f*crane+5.913f*pull};
    R.cam(origin+orbit(heading,tilt)*distance,origin,39.f-5.29f*pull,0,1.65f,0,.181f*sm(.97f,cue::crowd-cue::summit+.66f,u),.019f*crane);
    R.bg1=keynote::navy*.48f;R.bg2=keynote::ink*.849f;
    R.cx=.668f;R.cy=.467f;
    R.glare=.169f;R.bloom=.315f;R.tint=one*.49f;R.exposure=.86f;
    R.background();
    R.light({0,5.89f,1.879f},one*.748f,7.4f);
    R.light({-9.83f,6.78f,7.96f},one*.647f,8.f);
    R.light({11.6f,6.78f,14.98f},one*.48f,9.f);
    keynote::theatre(R);keynote::stage(R);keynote::audience(R,t,distance);
    keynote::confetti(R,v);
    float trigger[]={cue::y23,cue::y24,cue::y25,cue::y26};
    R.title("people",cue::crowd,cue::table,.057f,.29f,.038f,0,0,one);
    for(int i=0;i<4;i++){
        string key=to_string(23+i);
        float start=trigger[i],end=i<3?trigger[i+1]:cue::table;
        float alpha=s(start,start+.138f,t)*(1-s(end-.154f,end,t));
        float lift=.048f*(1-s(start,start+.304f,t))-.023f*s(end-.182f,end,t);
        R.label("year"+key,.057f,.411f+lift,.069f,alpha,one,0);
        if(i==0){
            alpha*=s(cue::count23,cue::count23+.167f,t);
            lift=.048f*(1-s(cue::count23,cue::count23+.304f,t))-.023f*s(end-.182f,end,t);
        }
        R.label("n"+key,.053f,.561f+lift,.126f,alpha,mintType,0);
    }
    R.title("place",cue::y26+1.15f,cue::table,.057f,.719f,.055f,0,0,one);
    R.flash=.236f*(1-sm(0,.45f,u))+.032f*gauss((v-.14f)/.197f);
    R.fade=1-.8f*sq(sm(cue::table-.826f,cue::table,t));
}
