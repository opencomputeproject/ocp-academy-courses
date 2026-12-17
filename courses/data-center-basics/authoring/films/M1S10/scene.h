// All positions are in one coordinate frame, with the camera at x=0 and
// the response beacon at x=1.37 along the conveyor.
#include "cues.h"
const V leaf={.37f,1.05f,.083f}, ice={.157f,.69f,1.23f}, midnight={.003,.009,.022};
const V mint=V{184,240,112}/255.f, snow=V{171,221,255}/255.f, honey=V{255,201,102}/255.f;
V orbit(float az,float el){return {sinf(az)*cosf(el),sinf(el),cosf(az)*cosf(el)};}
#include "studio.h"
void signal(Renderer &f,const Track&tr,float progress,V color){
    if(progress<.001f||progress>.999f)return;
    auto p=tr.loc(progress);
    f.dotglow(p,color*4.f,.037,1);
    f.dotglow(p,color*.65f,.085,1);
    f.line(p,tr.loc(progress-.082f),color*2.8f,.016f,1);
}
#include "conveyor.h"
float windowAt(float t,float a,float b){return s(a,a+.265,t)*s(b,b-.22,t);}
void copyLine(Renderer &f,string name,float a,float b,float y,float h,V c=one,float maxwidth=.88f,float x=.5f){
    float k=windowAt(f.t,a,b);
    if(k<.001f)return;
    auto &pic=masks.at(name);
    float height=min(h,maxwidth*16.f/9*pic.h/pic.w);
    f.label(name,x,y+.016f*(1-s(a,a+.44,f.t)),height,k,c);
}
void station(Renderer &f){
    float shift=(f.t-2.99f)*.238f;
    float distance=abs(shift-.583f*roundf(shift/.583f));
    float scan=s(.114f,.023f,distance);
    float ready=s(6.25,6.49,f.t);
    production(f,shift,scan,ready);
    // The beam is tied to the lens. Sweep across the cap at each exposure.
    if(scan>.001f) {
        float z=(shift-.583f*roundf(shift/.583f))*.7f;
        f.line({-.11,1.277,z},{.11,1.277,z},ice*scan*2.5f,-2.9f);

    }
}
void plantCamera(Renderer &f,V aim,float angle,float elev,float reach,float focus=2.f,float y=.07f,float x=0){
    f.cam(aim+orbit(angle,elev)*reach,aim,34,0,focus,0,x,y);
    lightBox(f,aim,max(.85f,reach*.285f));
    floorGrid(f,24,.81);
    f.bloom=.307f;
    f.exposure=.87f;
}
void fileCard(Renderer &f,V p,float size,V tint){
    // A report in the queue, shown with three contrasting marks.
    V a=f.rt*size,b=f.up*size,n=-f.fwd*size;
    f.obox(p,a*.52f,b*.413f,n*.04f,Mat(steelBlue,.19,tint*.10f),.013f*size);
    p+=n*.045f;
    for(int j:{-1,1}){
        f.line(p+b*(j*.39f)-a*.50f,p+b*(j*.39f)+a*.50f,tint*1.75f,-2.78f);
        f.line(p+a*(j*.50f)-b*.39f,p+a*(j*.50f)+b*.39f,tint*1.75f,-2.78f);
    }
    for(int i=0;i<3;i++){
        V pt=p-a*.32f+b*(.19f-i*.19f);
        f.line(pt,pt+a*(i==1?.40f:.60f),tint*1.9f,-2.9f);
    }
}
void network(Renderer& f){
    using namespace clocked;
    float t=f.t;
    V local={1.36,1.113,-1.4},regionalRack={-2.17,0,-4.45};
    float up=1-s(outage+.03f,outage+.55f,t)+s(restore,restore+.76f,t);
    float reveal=s(remote,remote+.75,t);
    for(int i=-1;i<=1;i++)chassis(f,regionalRack+X*(i*.861f),0,.25+.39*up,false);
    Track link(local);
    link.curve(local+V{.41,1.7,-.72},regionalRack+V{1.18,2.91,.41},regionalRack+Y*2.34f,60);
    for(int i=0;i<60;i++){
        float a=i/60.f,b=(i+1)/60.f;
        if(a>reveal)break;
        float hide=s(.22,.04,abs(a-.5f))*(1-up);
        if(hide>.35f)continue;
        float val=up*(.89+2.15*gauss(15*(a-frac((t-9.6f)*.765f))));
        if(i%6<=2||up>.5f)f.line(link.loc(a),link.loc(b),ice*val+mist*.25f,-4.6f);
    }
    if(up<.99f){
        V center=link.loc(.5);
        for(int j:{1,-1}){
            V v=(f.rt+f.up*j)*.186f;
            f.line(center-v,center+v,amber*(1-up)*2.1f,-10.f,1);
        }
    }
    if(t>=clocked::wait){
        // Only queued analysis is dispatched. The inspection stream stays green.
        for(int j=2;j>=0;--j){
            float form=s(clocked::wait+.15*j,clocked::wait+.33f+.15*j,t);
            float travel=sm(regional+.74*j,regional+.74*j+1.98f,t);
            float k=form*(1-s(.86,1,travel));
            if(k<.001f)continue;
            V p=link.loc(travel)+f.up*(.48f+.087f*j)*s(.36f,.02f,travel)+f.rt*(.33f+.073f*j)*s(.36f,.02f,travel);
            fileCard(f,p,.405f*k,mix(amber,ice,s(regional,regional+.26f,t)));
        }
    }
}
#include "sites.h"
#include "retime.h"
void Renderer::mainScene(){
    t=pace(t);
    using namespace clocked;
    if(t<remote){
        // Track one bottle from its crooked cap through the camera and beacon.
        float center=(t-2.99f)*.238f;
        float wide=sm(2.03f,5.21f,t),returning=sm(5.36,8.61,t);
        V aim=mix(V{center,1.111f,0},V{.604,1.059,-.526},wide);
        aim=mix(aim,V{center,1.06,-.13},returning);
        plantCamera(*this,aim,-.49f+.65f*s(0,5.8,t)-.62f*returning,.185f+.27f*wide-.32f*returning,1.84f-.54f*s(0,2.4,t)+2.86f*wide-2.39f*returning,7-5*wide+3*returning,.041f+.049f*wide);
        station(*this);
        copyLine(*this,"image",camera+1.07f,response+.3f,.105,.061);
        copyLine(*this,"ready",6.32f,remote,.089,.064,mint);
        copyLine(*this,"early",7.16,remote,.165,.046);
    }else if(t<local){
        float a=sm(remote-.5f,local+.41f,t);
        plantCamera(*this,V{.065,1.04,-1.67},.057f+.145f*a,.56f-.12f*a,11.5f-1.13f*a,1.29f,.071f);
        station(*this);network(*this);
        copyLine(*this,"remote",remote,outage,.10,.06);
        copyLine(*this,"down",outage,local,.10,.063,honey);
    }else if(t<clocked::wait){
        float a=sm(local-.45,clocked::wait+.61,t);
        plantCamera(*this,V{.805,1.005,-.663},-.21f-.42f*a,.41f+.31f*a,3.59f+.91f*a,2.34f,.127f);
        station(*this);
        copyLine(*this,"local",local,clocked::wait,.092,.062,mint);
        copyLine(*this,"resources",17.22,clocked::wait,.177,.044);
    }else if(t<edge){
        float a=sm(clocked::wait-.71,decision+.24,t);
        float widen=sm(decision-.7,edge,t);
        plantCamera(*this,mix(V{.16,1.21,-1.62},V{-.165,1.19,-1.619},a),.185f-.31f*a+.163f*widen,.426f+.012f*a+.105f*widen,10.71f+.21f*a+.29f*widen,1.46f,.107f);
        station(*this);network(*this);
        copyLine(*this,"queue",clocked::wait,restore,.104,.061,honey);
        copyLine(*this,"restored",restore,regional,.104,.061,snow);
        copyLine(*this,"regional",regional,decision,.09,.06,snow);
        copyLine(*this,"when",27.0f,decision,.172,.045);
        copyLine(*this,"stays",decision,edge,.09,.06,mint);
        copyLine(*this,"moves",decision+.92f,edge,.172,.045);
    }else if(t<aicc-.46f){
        float a=sm(edge-.4f,aicc,t);
        V aim=mix(V{1.365,.817,-1.23},V{.71,.91,-.656},a);
        plantCamera(*this,aim,.69f-.47f*a,.39f+.21f*a,2.61f+2.27f*a,4.5-2.1*a,.126f);
        station(*this);
        copyLine(*this,"near",edge,aicc-.46f,.085f,.062f,mint);
        copyLine(*this,"nearby",edge+.68f,aicc-.46f,.167f,.045f);
    }else{
        t=min(t,constraints);
        examples(*this);
    }
}
