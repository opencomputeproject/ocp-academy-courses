// A single computer, an open community. Units in the first shot are illustrative metres.
const V leaf={.37f,1.05f,.083f}, ice={.157f,.69f,1.23f}, midnight={.003,.009,.022};
const V mintType=V{141,198,63}/255.f, frostType=one;
V orbit(float az,float el){
    return {sinf(az)*cosf(el),sinf(el),cosf(az)*cosf(el)};
}
void rackRow(Renderer&R,V center,int count,float power){
    for(int x=-count;x<=count;++x){
        V p=center+X*(spacing*x);
        R.box(p+Y*1.17f,{.85f,2.34,1.43},Mat(black,.145));
        for(int k:{-1,1}){
            R.box(p+V{.38f*k,1.17f,.711f},{.046f,2.31f,.049f},Mat(metal,.34f));
            R.line(p+V{.32f*k,.12,.728},p+V{.32f*k,2.29,.728},ice*power,.0084f);
        }
        for(int i=0;i<9;++i){
            V u=p+V{0,.19f+.244f*i,.724};
            R.box(u,{.654,.179,.021},Mat(steelBlue,.127));
            R.line(u+V{-.28,.057,.014},u+V{-.14,.057,.014},(i%4?leaf:gold)*power,.009f);
        }
    }
    for(int j:{-1,1}){
        V u=center+V{0,2.69f,.34f*j};
        R.rod(u,X,.072f,15.5f,Mat(graph,.168f),12);
        R.line(u-X*7.76f+Y*.054f,u+X*7.76f+Y*.054f,(j<0?ice:warm)*.58f,.023f);
    }
}
#include "fabric.h"
void hall(Renderer&R,V root,float reveal,float active,bool hero){
    if(reveal<.00001f)return;
    V base=root-Y*((1-reveal)*5.2f);
    const float w=9,d=5.39,h=4.31;
    Mat concrete(V{.038,.067,.124},.096),roof(V{.146,.237,.327},.18),ridge(V{.204,.327,.417},.142);
    R.box(base+Y*.047f,{20.9,.146,12.84},Mat(V{.009,.018,.037},.051));
    if(!hero)R.box(base+Y*(h*.5f),{w*2,h,d*2},concrete);
    for(int j:{-1,1}){
        V front=base+Z*(j*d);
        R.box(front+Y*(.5f*h),{w*2,h,.23},concrete);
        for(int k=-8;k<=8;k++){
            V bay=front+X*(k*1.036f)+Z*(.131f*j)+Y*(.5f*h);
            R.box(bay,{.98f,3.77f,.156f},Mat(k%4?steelBlue:metal,.14));
            R.box(bay+Z*(.08f*j)+Y*.41f,{.83f,.47f,.024f},lit(mix(ice,gold,r(k+139))*(.09f+.24f*active)));
            if(k%3==0)R.dotglow(bay+Z*(.143f*j)-Y*.68f,gold*1.67f,.086f);
            if(hero)for(int n=-1;n<=1;n++){
                R.box(bay+V{.231f*n,.41f,.112f*j},{.031,.473,.023},Mat(rubber,.081f));
            }
        }
        V side=base+X*(j*w);
        R.box(side+Y*(h*.5f),{.27,h,d*2},Mat(steelBlue,.184f));
        for(int i=-4;i<=4;i++){
            V unit=side+X*(.7f*j)+Z*(1.10f*i);
            R.box(unit+Y*.88f,{.92,1.74,.92},Mat(graph,.126));
            R.box(unit+Y*1.75f,{.94,.11,.95},Mat(metal,.234));
            R.dotglow(unit+Y*1.9f,ice*(.26f+active*.67f),.073f);
        }
        R.line(front+Y*h-X*w,front+Y*h+X*w,ice*(.21f+active*.83f),.048f);
        R.line(side+Y*h-Z*d,side+Y*h+Z*d,ice*(.21f+active*.83f),.048f);
    }
    // The roof closes above the row as a set of panels, from rear to front.
    V top=root+Y*h;
    if(!hero)top=base+Y*h;
    float coverage=hero?s(.21f,.97f,reveal):1.f;
    float roofLength=11.05f*coverage;
    V shutter=top-Z*((11.05f-roofLength)*.5f);
    if(roofLength<.01f)return;
    R.box(shutter,{18.3f,.25f,roofLength},roof);
    R.box(shutter+Y*.11f,{17.6f,.08f,roofLength*.9575f},Mat(V{.051,.086,.131},.168f));
    for(int j=-1;j<=1;j++){
        float extend=hero?s(.16f,.332f,coverage-.319f*(j+1)):1.f;
        if(extend<.001f)continue;
        V bank=top+Y*(.31f-.942f*(1-extend))+Z*(3.42f*j);
        R.box(bank,{15.9,.28,2.79},Mat(black,.106));
        for(int k=-4;k<=4;k++){
            V rotor=bank+V{1.709f*k,.232f,0};
            R.box(rotor,{1.579f,.27f,2.41f},ridge);
            int detail=hero?2:1;
            for(int m=0;m<detail;++m){
                V hub=rotor+Y*.157f+Z*((m-.5f*(detail-1))*1.132f);
                R.rod(hub,Y,.477,.083,Mat(black,.172),hero?16:7);
                if(hero){
                    for(int q=0;q<4;q++){
                        V axis=spin(X,Y,q*pi/4+R.t*1.56f+k*.73f);
                        R.obox(hub+Y*.063f,axis*.431f,Y*.014f,cross(axis,Y)*.055f,Mat(metal,.23));
                    }
                    R.rod(hub+Y*.09f,Y,.093,.057,Mat(silver,.3),9);
                }
            }
        }
    }
}

void arc(Renderer&R,V a,V b,float height,float u,V dye,float seed,float power){
    if(u<=.001f)return;
    auto at=[&](float k){return mix(a,b,k)+Y*(height*4*k*(1-k));};
    float wave=frac(R.t*.79f+seed);
    for(int k=1;k<=30;k++){
        float v0=(k-1)*u/30,v1=k*u/30;
        float lum=power*(.44f+2.74f*gauss((v1-wave)*12.f));
        R.line(at(v0),at(v1),dye*lum,-1.73f);
    }
    R.dotglow(at(u),dye*2.61f,-4.6f);
    R.dotglow(at(u),dye*.41f,-13.f);
}
void campus(Renderer&R){
    const float t=R.t;
    // Travel down the service aisle and crane above its banks before the roof closes.
    const float climb=sm(2.86,9.63,t),zoom=s(5.48,10.54,t),regional=sm(10.24,16.14,t);
    float d=.249f*expf(.451f*t+.57f*s(1.01,4.11,t)+.172f*zoom);
    d=m(d,38.2f+.83f*(t-9.75f),sm(8.83f,10.44f,t));
    float wash=sm(cue::summit-1.85f,cue::summit+.04f,t);
    float elev=m(.219f,.064f,s(0,3.4,t))+.543f*climb+.129f*regional+.202f*sm(16.16,21.9,t);
    float orbitAngle=-.539f+.811f*s(-1.5,7.1,t)+.357f*s(7,13.6,t)-.582f*s(14.2,23,t);
    V look=mix(V{-.013f,1.341f,.682f},V{0,1.21f,.166f},s(1.25,5.49,t));
    look=mix(look,V{0,1.2f,0},zoom);
    float side=s(9.82,12.36,t)*(1-s(15.1,17.61,t));
    d=m(d,206.f+6.f*(t-14.1f),regional);
    d=m(d,69.f,wash*wash);
    V eye=look+orbit(orbitAngle,elev)*d;
    float tilt=.107f*(1-climb)-.008f*regional;
    float fov=44.1f-4.1f*zoom;
    float aperture=6.38f-2.49f*zoom;
    if(t<10.32f){
       float join=sm(7.03f,10.32f,t),rise=sm(2.25f,8.11f,t);
       float yaw=.061f*sin(t*.96f-.76f)+.303f*sm(4.15f,9.1f,t);
       float pitch=.013f+.042f*sin(t*.59f-1.32f)+.533f*rise;
       float radius=3.53f*expf(t*.214f+.103f*sm(3.05f,7.15f,t));
       V target=mix(V{-.086f,1.423f,-2.426f},V{0,1.2f,0},sm(2.19f,7.88f,t));
       eye=mix(target+orbit(yaw,pitch)*radius,eye,join);
       look=mix(target,look,join);
       tilt=m(.011f*sin(t*.79f-.3f),tilt,join);
       aperture=m(1.289f+1.47f*rise,aperture,join);
       fov=m(61.7f-18.22f*sm(1.5f,7.39f,t),fov,join);
    }
    R.cam(eye,look,fov,tilt,aperture,0,side*.172f,0);
    R.bg1=midnight*.24f; R.bg2={.027,.081,.147};R.cx=.55f;R.cy=.35f;
    R.bg2=mix(R.bg2,V{.0035,.0085,.014f},sm(3.4f,4.63f,t)*(1-sm(5.88f,7.3f,t)));
    R.fog=m(.04f,.00275f,s(6,12,t)); R.fogCol={.004,.013,.033};
    R.bloom=.481;R.glare=.418f;R.tint=ice;R.exposure=.721f;
    R.copyShade=.968f*side; R.background();
    R.light({-.456,1.739,1.24},mist*1.44f,.768);
    R.light({.82,.933,1.45},ice*1.83f,1.25);
    R.light({-2,3,2},blue,2.4f);
    if(t>5.58f)R.light({13,18,12},ice*(.68f*sm(5.58f,6.85f,t)),19.2f);
    if(t<9.27f){
        float lift=1-sm(8.68f,9.255f,t);
        R.light({.293f,3.21f,-1.583f},one*(.59f*lift),1.63f);
        R.light({.53f,2.994f,3.36f},mist*(.87f*lift),1.933f);
        fabric::room(R);
    }
    R.box({0,-.283f,0},{1300,.51,1300},Mat(V{.0028,.009,.017},.01));
    if(t>3.45f){
        float grid=sm(3.45f,5.82f,t);
        for(int j=-16;j<=16;j++){
            R.line({float(j*12),0,-140},{float(j*12),0,140},ice*(.026f*grid),-1.f);
            R.line({-170,0,float(j*8)},{170,0,float(j*8)},ice*(.026f*grid),-1.f);
        }
        float rise=sm(7.93,9.37,t);
        hall(R,O,rise,1,true);
        if(t>=8.f){
            for(int k=0;k<1500;k++){
                V tree={(r(237*k+1)-.5f)*255,0,(r(k*1958+54)-.5f)*154};
                if(abs(tree.x)<92&&abs(tree.z)<53)continue;
                float h=.99f+2.3f*r(531*k+8);
                R.tube(tree,tree+Y*h,h*.26f,Mat(V{.008,.038,.04}*(.64f+r(31*k+139)),.05f),5,false,.003);
            }
        }
        if(t>=9.6f){
            const V points[]={{0,0,0},{-57,0,15},{58,0,-16},{-37,0,-33},{30,0,33}};
            // A schematic network of separate sites. Building counts are illustrative.
            for(int j=-3;j<=3;j++)for(int k=-2;k<=2;k++){
                if(!j&&!k)continue;
                V root={j*25.f,0,k*17.f};
                float emerge=sm(10.15f,11.58f,t-.018f*len(root));
                float on=sm(11.64f,13.28f,t-.02f*len(root));
                hall(R,root,emerge,on,false);
                if(emerge>.93f){
                    for(int dir:{-1,1}){
                        V street=root+X*(dir*11.4f);
                        R.line(street+Z*8.5f,street-Z*8.5f,ice*.066f,-1.f);
                        for(int n=-1;n<=1;n++)
                            R.dotglow(street+Y*.87f+Z*(6.1f*n),gold*.81f,-1.84f);
                    }
                }
            }
            for(int j=1;j<5;j++){
                V goal=points[j]+Y*6.f;
                arc(R,Y*6.f,goal,17.f-1.2f*j,s(14.45f+j*.34f,16.29f+j*.29f,t),j%2==0?leaf:ice,.28f*j,1.49f);
                for(int k:{-1,1}){
                    V dest=goal+V{float(k*20),0,-13.f*k};
                    arc(R,goal,dest,7.2f,s(16.52f+j*.23f,17.81f+j*.31f,t),ice,j*.358f,.92f);
                }
            }
        }
    }
    R.dust(174,.084);
    R.zoomBlur=.156f*gauss((t-12.8f)/1.02f)+.49f*wash;
    R.title("prom",cue::prometheus,16.27f,.063,.34,.073,0,0);
    R.title("count",cue::homes,16.3f,.064,.513,.163,0,0,mintType);
    R.title("structures",cue::homes+.13f,16.32f,.063,.672,.063,0,0,frostType);
    R.flash=.236f*powf(wash,6);
}
#include "summit.h"
#include "seat.h"
void Renderer::mainScene(){
    if(t<cue::summit)campus(*this);
    else if(t<cue::table)summit(*this);
    else chairScene(*this);
}
