// The source of every cue is the approved performance, in seconds.
#include "cues.h"
const V leaf={.37f,1.05f,.083f}, ice={.157f,.69f,1.23f}, midnight={.003,.009,.022};
const V mint=V{184,240,112}/255.f, snow=V{150,220,255}/255.f, honey=V{255,201,102}/255.f;
const V steelBlue={.031,.066,.108},glass={.012,.103,.18},amber={1.36,.762,.022},heatTint={1.94,.167,.048};
V orbit(float az,float el){return {sinf(az)*cosf(el),sinf(el),cosf(az)*cosf(el)};}
#include "studio.h"
#include "chips.h"
const V warm={1.65,.57,.065}, rayBlue={.012,.62,1.4}, coral={1,.52,.33};

void stage(Renderer& f,V target,float distance,float az,float el,float down=.074f,float ap=2.f,float dx=0) {
    f.cam(target+orbit(az,el)*distance,target,34,0,ap,0,dx,down);
    lightBox(f,target,distance*.29f);
    f.bloom=.28f;f.exposure=.79f;f.glare=.168f;f.occlusion=.42f;
    floorGrid(f,22,1);
}
void copyAt(Renderer &f,string name,float from,float to,float y=.112f,float h=.062f,V c=one,float x=.5f,float cap=.88f){
    float a=s(from,from+.225f,f.t)*s(to,to-.17f,f.t);
    if(a<.001f)return;
    auto &pic=masks.at(name);
    float hh=min(h,cap*16.f/9*pic.h/pic.w);
    f.label(name,x,y+.013f*(1-s(from,from+.385f,f.t)),hh,a,c);
}
void plate(Renderer& f,V p,float w,float d,V accent){
    f.box(p+Y*.075f,{w,.14,d},Mat(black,.37f),.045);
    f.box(p+Y*.155f,{w-.112f,.025,d-.112f},lit(accent*.66f),.011);
    f.box(p+Y*.221f,{w,.103,d},Mat(steelBlue,.37f),.028);
    for(int i:{-1,1})for(int j:{-1,1}){
        V bolt=p+V{(w/2-.105f)*i,.278f,(d/2-.105f)*j};
        f.rod(bolt,Y,.048f,.01f,Mat(metal,.38f),12);
        f.panel(bolt+Y*.006f,X*.03f,Z*.008f,Mat(black));
    }
}
void packet(Renderer &f,V a,V b,V col,float u,float size=.048f){
    if(u<=0 || u>=1)return;
    V p=mix(a,b,u);
    float k=s(0,.06,u)*s(1,.94,u);
    f.line(mix(a,b,max(0.f,u-.14f)),p,col*(1.8f*k),size);
    f.dotglow(p,one*(3.7f*k),size*1.28f);f.dotglow(p,col*(.42f*k),size*3.1f);
}
// Chassis adapted from the DC Basics service-journey laptop.
void laptop(Renderer&f,V p,int id){
    float t=f.t;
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
    // Two small profile icons represent shared access.
    for(int j=0;j<2;j++){
        V u=face+V{.876f+j*.136f,.581,.021f};
        f.rod(u,Z,.055f,.008f,lit(j?leaf*.54f:ice*.57f),24);
        f.rod(u+Z*.007f+Y*.016f,Z,.0175f,.006f,lit(steelBlue*.62f),16);
        f.rod(u+Z*.007f-Y*.024f,Z,.024f,.006f,lit(steelBlue*.62f),18);
    }

    for(int k=0;k<4;k++){
        float phase=s(5.04f+k*.765f+id*.28f,5.54f+k*.765f+id*.28f,t);
        if(phase<=0)continue;
        float w=(1.12f+.42f*r(k+14*id))*phase;
        V center=face+V{(k%2?1:-1)*(1.00f-w*.5f),.319f-k*.252f,.015};
        f.box(center,{w,.182,.014},lit((k%2?leaf:ice)*.252f));
        for(int l=0;l<3;l++)f.box(center+V{w*(-.382f+l*.251f),0,.011},{w*(.153f+.05f*r(l+6*k)),.04,.01},lit(ice*1.56f));
    }
}

void model(Renderer& f){
    float t=f.t,move=sm(2.36,5.1,t),look=sm(7.75,10.24,t);
    V target=mix(V{0,1.38,0},V{-3.515,.805,-.56},look);
    stage(f,target,m(7.1,10.8,move)-6.98f*look,m(-.61f,.084f,s(0,6,t))-.176f*look,
            .39f+.134f*move-.354f*look,.098f,3.5f);
    plate(f,O,3.15,3.15,warm);
    chips::accelerator(f,Y*.275f,.58f);
    for(int i=0;i<7;i++)for(int j=0;j<7;j++)for(int k=0;k<6;k++){
        if(i!=0&&i!=6&&j!=0&&j!=6&&k!=5)continue;
        int id=i*10+j*170+k;
        float enter=s(-.35f+.092f*k,.49f+.124f*k,t);
        V p={.259f*(i-3),.932f+k*.251f+.061f*sinf(.87f*t)-(1-enter)*.25f,.259f*(j-3)};
        float br=.12f+.48f*r(id)+.77f*gauss((i+j+k-t*5)*.6f);
        f.box(p,{.225,.225,.225},Mat(V{.31,.092,.015},.23f,warm*br),.014f);
    }
    for(int i:{-1,1}){
        laptop(f,X*(3.51f*i),i==1?1:0);
        for(int j=-1;j<=1;j++){
            V a={1.55f*i,.23f,.155f*j},b={2.34f*i,.23f,.155f*j};
            f.line(a,b,ice*.25f,.025f);
            packet(f,a,b,leaf,(t-3.25f-.23f*j-.15f*i)/1.13f);
        }
    }
    copyAt(f,"shared",-.6,3.04,.088,.063,honey);
    copyAt(f,"learned",.18,3.04,.177,.045);
    copyAt(f,"one",3.03,5.25,.102,.059,honey);
    copyAt(f,"own",5.25,9.91,.108,.059);
}

// A token generates a paired key and value. Distances and counts are illustrative.
void cache(Renderer& f){
    float t=f.t,g=sm(21.7,24.85,t),push=sm(13.52,16.24,t);
    float at=m(.32f,.83f,push)-.24f*g;
    V target={0,.70f,-.14f+.74f*push};
    stage(f,target,8.22f+1.98f*push+2.42f*g,0,at,.061f,1.4f);
    for(int i=0;i<4;i++){
        float a=s(9.51f+i*.52f,10.12f+i*.52f,t);
        if(a<=0)continue;
        V p={1.745f*(i-1.5f),.76f+.15f*(1-a),-.26f-push*1.08f-1.1f*g};
        f.box(p,{1.585,1.04,.949},Mat(steelBlue,.312f),.064);
        f.box(p+Z*.477f,{1.44,.877,.015},Mat(glass,.16f));
        f.line(p+V{-.61,-.38,.488},p+V{.61,-.38,.488},rayBlue*.973f,.029f);
        P point=f.project(p+Y*(.045f*push)+Z*.502f);
        copyAt(f,"t"+to_string(i+1),9.83f+i*.52f,23.08,point.y/f.H,.044f-.011f*push,one,point.x/f.W,.119);
    }
    if(t>13.8f){
        for(int i=0;i<8;i++){
            float at=i<4?14.1f+.29f*i:23.45f+.41f*(i-4);
            float a=sm(at,at+.77f,t);
            if(!a)continue;
            V start={1.745f*(min(i,3)-1.5f),.61f,-.92f};
            float x=1.745f*(i-1.5f)*(1-g*.49f)-1.76f*g;
            for(int j=0;j<2;j++){
                V end={x,.28f,1.12f+.984f*j};
                V q=mix(start,end,a);
                V color=j?leaf:ice;
                float scale=1-g*.49f;
                f.box(q,{1.519f*scale*a,.365f*a,.77f*a},Mat(color*.078f,.26f,color*.14f),.032f*a);
                for(int u=-3;u<=3;u++){
                    float w=.17f+.44f*r(3+u+i*157+j*53);
                    f.box(q+V{u*.19f*scale*a,.19f*a,0},{.138f*scale*a,.012f,w*a},lit(color*(.42f+.27f*r(i+13*u))));
                }
                if(i<4){
                    float read=(t-16.62f-i*.28f)/1.23f;
                    packet(f,end+Y*.25f,start,color,read,.072f);
                }
            }
        }
        for(int j=0;j<2;j++){
            auto p=f.project({-4.11f,.36f,1.12f+.984f*j});
            copyAt(f,j?"values":"keys",14.63f+.39f*j,22.83f,p.y/f.H,.042f,j?mint:snow,p.x/f.W,.114f);
        }
        for(int i=0;i<3;i++){
            float a=sm(25.14f+i*.36f,25.77f+i*.36f,t);
            if(a<=0)continue;
            V p={3.56f-1.05f*i,.505f*a,-.18f};
            f.rod(p,Y,.34f,.14f,lit(ice*.21f),38);
            f.rod(p+Y*.086f,Y,.203f,.026f,lit(leaf*.69f),28);
            for(int j=0;j<3;j++)f.box(V{-.8f*j-1.56f,.38f*a,-.62f+i*.32f},{.71f*a,.242f,.285f},lit((i%2?leaf:ice)*.61f));
        }
    }
    copyAt(f,"token",9.84,13.85,.10f,.061f,snow);
    copyAt(f,"both",13.85,16.44,.10f,.061f);
    copyAt(f,"reuse",16.44,19.44,.10f,.058f,mint);
    copyAt(f,"kv",19.44,27.14,.104,.065,snow);
    copyAt(f,"long",22.82,27.14,.215,.049f,one,.308);
    copyAt(f,"more",25.08,27.14,.215,.049f,one,.69);
}

void budget(Renderer& f){
    float t=f.t,zoom=sm(27.7,32.15,t),sp=sm(27.14,28.6,t)*(1-sm(29.6,31.4,t));
    float sweep=sm(34.0,45,t),shortage=sm(44,47,t);
    V left={-4.25,.275,0};
    V target=mix(left+Y*(.82f+.75f*sp),V{-.04,.45,0},zoom);
    stage(f,target,m(8.8f,13.13f,zoom)-.13f*sweep,m(-.57f,0.f,zoom),
        .32f+.182f*zoom-.12f*shortage,.082f-.052f*zoom,2.6);
    plate(f,left-Y*.275f,2.38,2.38,ice);
    chips::memoryStack(f,left,false,sp,.93f);
    auto xc=[&](int i){return -2.46f+.738f*i;};
    for(int i=0;i<11;i++){
        float x=xc(i)+(i==10?.268f:0.f),enter=sm(31.2f+i*.126f,31.83f+i*.126f,t);
        if(!enter)continue;
        bool excess=i==10;
        if(!excess){
            V p={x,.085f*enter,0};
            f.box(p,{.696f,.141f*enter,1.63f},Mat(steelBlue,.18f,ice*.026f),.022f);
            for(float z:{-.76f,.76f})f.line(p+V{-.289,.077,z},p+V{.289,.077,z},ice*.49f*enter,.017f);
        }
        float at=i<8?34.23f+.138f*i:i==8?37.62f:i==9?41.89f:42.58f;
        float a=sm(at,at+.694f,t);if(!a)continue;
        V q={x,.213f+a*.489f,0};
        V tint=i<8?warm:ice;
        f.box(q,{.653f,1.075f*a,1.408},Mat(tint*.147f,.20f,tint*.112f),.035f*a);
        for(int j=0;j<5;j++){
            V o=q+Y*((j-2)*.189f*a);
            f.box(o+Z*.709f,{.503,.088f*a,.016},lit(tint*.7f));
            f.panel(q+Y*(.543f*a)+Z*((j-2)*.229f),X*.234f,Z*.073f,lit(tint*.81f));
        }
        if(excess){
            for(int j:{-1,1}){
                f.line({x-.33f,.16f,.79f*j},{x+.33f,.16f,.79f*j},heatTint*1.4f,.047f);
                f.line({x+.33f*j,.16f,-.79f},{x+.33f*j,.16f,.79f},heatTint*1.4f,.047f);
            }
        }
    }
    float stop=(xc(9)+xc(10))*.5f;
    for(int j:{0,1}){
        float x=j?stop:xc(0)-.369f;
        float on=s(32.6,33,t);
        f.line({x,.023,.95},{x,.023f+1.42f*on,.95},j?heatTint*(on*1.2f):ice*(on*.6f),.022f);
    }
    auto pos=[&](float x){return f.project(V{x,.58f,0}).x/f.W;};
    copyAt(f,"hbm",27.11,29.53,.099,.074f,snow);
    copyAt(f,"budget",29.53,38.89,.10,.064f);
    copyAt(f,"unit",32.16,38.89,.204,.043f,snow);
    copyAt(f,"hbm",31.73,51.65,.751,.056f,snow,pos(left.x));
    copyAt(f,"weight",34.37,51.65,.755,.048,honey,pos(.5f*(xc(0)+xc(7))));
    copyAt(f,"w64",35.03,51.65,.846,.059f,one,pos(.5f*(xc(0)+xc(7))));
    copyAt(f,"kv",36.84,51.65,.751,.048,snow,pos(xc(9)));
    copyAt(f,"c8",37.98,41.74,.845,.056,one,pos(xc(9)));
    copyAt(f,"s24",42.85,51.65,.845,.056,one,pos(xc(9)));
    copyAt(f,"s72",38.89,41.74,.10,.064);
    copyAt(f,"s8",40.25,41.74,.203,.054,mint);
    copyAt(f,"frozen",41.74,46.55,.10,.061,honey);
    copyAt(f,"s88",46.55,51.65,.095,.062);
    copyAt(f,"over",47.65,51.65,.208,.065,coral);
}

// The storage path and the on-package data paths are schematic, not to scale.
void platform(Renderer& f,V p,float load,bool includeFlash,float spread=0){
    plate(f,p,includeFlash?10.064f:6.77f,3.7,ice*.47f);
    for(int i=-12;i<=12;i++){
        float x=.244f*i;
        for(int side:{-1,1})chips::passive(f,p+V{x,.274f,side*1.61f},X);
    }
    chips::accelerator(f,p+Y*.275f,load);
    chips::memoryStack(f,p+V{-3.53f,.274f,0},false,0,.65f);
    if(includeFlash)chips::memoryStack(f,p+V{3.53f,.274f,0},true,spread,1);
}
void stall(Renderer& f){
    float t=f.t,pan=sm(53.18,55.91,t);
    V a={-2.42,0,0},b={2.42,0,0};
    V target=mix(a+Y*.507f,Y*.43f,pan);
    stage(f,target,7.32f+4.15f*pan,-.54f+.62f*pan,.756f-.22f*pan,.071f,2.2f);
    for(int j=0;j<2;j++){
        float show=j?1-sm(53.50f,55.4f,t):0;
        if(show>=1)continue;
        V q=(j?b:a)-Y*(show*1.75f);
        plate(f,q,4.17f,3.21f,j?ice:leaf);
        chips::accelerator(f,q+Y*.275f+X*.513f,j?.02f:.77f);
        for(int k:{-1,1}) {
            V base=q+V{-1.461,.28,.717f*k};
            for(int i=0;i<8;i++){
                V o=base+Y*(.061f+i*.112f);
                f.box(o,{.904,.098,1.221},Mat(metal,.37f),.018);
                f.box(o+Y*.028f,{.909,.025,1.224},lit(ice*.41f));
            }
        }
    }
    copyAt(f,"extra",51.6,58.02,.101,.059);
    copyAt(f,"room",55.65,58.02,.862,.051,snow,.294);
    copyAt(f,"idle",56.49,58.02,.862,.051,honey,.71);
}
void storage(Renderer&f){
    float t=f.t,toDrive=sm(58.11,61.55,t),pull=sm(62.25,64.87,t);
    V chip={-3.09,.275,0},drive={2.89,.275,0};
    V target=mix(mix(chip,drive,toDrive),O,pull)+Y*.265f;
    stage(f,target,6.31f+5.363f*pull+.577f*toDrive-.531f*sm(69.75,73.71,t),
            m(-.34,.38,toDrive)-.46f*pull,.78f-.34f*pull,.03,2);
    plate(f,chip-Y*.275f,3.38,3.38,ice);
    plate(f,drive-Y*.275f,4.09f,2.11f,warm);
    chips::accelerator(f,chip,.79f-.77f*s(62.85,64.18,t));
    chips::ssd(f,drive,1);
    V a=drive-X*1.8f+Y*.063f,b=chip+X*1.401f+Y*.063f;
    for(int i=-2;i<=2;i++){
        V z=Z*(.094f*i);
        f.line(a+z,b+z,warm*.335f,.019f);
        packet(f,a+z,b+z,warm,(t-63.18f-i*.11f)/5.54f,.044f);
        packet(f,a+z,b+z,warm,(t-69.31f-i*.11f)/5.37f,.044f);
    }
    copyAt(f,"move",58,61.28,.115,.061);
    copyAt(f,"ss",61.29,63.8,.10,.075,honey);
    copyAt(f,"comp",64.1,73.75,.794,.06,snow,f.project(chip).x/f.W);
    copyAt(f,"ss",64.1,73.75,.794,.06,honey,f.project(drive).x/f.W);
    copyAt(f,"wait",63.88,67.11,.12,.065,honey);
    copyAt(f,"delay",67.11,69.39,.119,.06);
    copyAt(f,"ready",69.39,70.77,.112,.064,snow);
    copyAt(f,"wait",70.77,72.14,.112,.062,honey);
    copyAt(f,"wall",72.14,73.73,.112,.07,coral);
}
void beside(Renderer& f){
    float t=min(f.t,86.6f),pull=sm(75.56,78.34,t),tight=sm(78.34,82.1,t);
    float open=sm(73.72,75.14,t)*(1-sm(75.57,77.14,t));
    V target=mix(V{3.53f,1.023f+.72f*open,0},V{.0f,.69,0},pull);
    stage(f,target,8.55f+5.02f*pull-.48f*tight,.72f*(1-pull)-.128f*sm(78.9,86.1,t),
        .305f+.351f*pull-.135f*sm(80.43,85.46,t),.088f-.10f*pull,2.37f);
    platform(f,O,.255f+.698f*s(78.93,80,t),true,open);
    for(int i=0;i<8;i++){
        float z=(i-3.5f)*.189f;
        for(int side:{-1,1}){
            V a={2.58f*side,.369f,z},b={1.401f*side,.369f,z};
            V tint=side==1?leaf:ice;
            f.line(a,b,tint*.286f,.021f);
            float on=side==1?77.54f:81.43f;
            for(int j=0;j<9;j++)packet(f,a,b,tint,(t-on-.034f*i-1.087f*j)/.96f,.045f);
        }
    }
    copyAt(f,"hbf",73.67,76.69,.09,.077,mint);
    copyAt(f,"stack",74.61,76.69,.177,.043);
    copyAt(f,"channels",77.14,81.24,.117,.059,mint);
    copyAt(f,"fit",81.24,84.52,.117,.061,snow);
    copyAt(f,"check",84.52,90,.112,.064,one);
    auto p=[&](float x){return f.project(X*x).x/f.W;};
    copyAt(f,"comp",77.4,90,.818,.063,one,p(0));
    copyAt(f,"hbf",77.52,90,.818,.064,mint,p(3.53f));
    copyAt(f,"hbm",81.3,90,.818,.064,snow,p(-3.53f));
    copyAt(f,"cache",82.47,90,.91,.043,snow,p(-3.53f));
    copyAt(f,"weights",78.79,90,.91,.043,mint,p(3.53f));
}
void Renderer::mainScene(){
    t=min(t,86.57f);
    if(t<cue::tokens)model(*this);
    else if(t<cue::numbers)cache(*this);
    else if(t<cue::capacity)budget(*this);
    else if(t<cue::timing)stall(*this);
    else if(t<cue::hbf)storage(*this);
    else beside(*this);
}
