#include "cues.h"
const V leaf={.37f,1.05f,.083f}, ice={.107f,.69f,1.23f}, midnight={.003,.009,.022};
const V mint=V{184,240,112}/255.f, snow=V{159,222,255}/255.f, honey=V{255,201,102}/255.f;
const V steelBlue={.031,.066,.108},amber={1.36,.762,.022};
V orbit(float az,float el){return {sinf(az)*cosf(el),sinf(el),cosf(az)*cosf(el)};}
#include "studio.h"
#include "chips.h"
#include "devices.h"
#include "set.h"

void stage(Renderer&f,V target,float d,float az,float el,float dy=.067f) {
    f.cam(target+orbit(az,el)*d,target,34,0,2.7,0,0,dy);
    lightBox(f,target,max(1.1f,d*.223f));
    f.exposure=.76f;f.bloom=.277f;f.glare=.167f;
    if(el>.1f)floorGrid(f,48,1.7);
}
void tag(Renderer& f,string name,V p,V c,float opacity=1,float h=.046f) {
    P pos=f.project(p);
    float radius=.032f+.28125f*h*masks.at(name).w/masks.at(name).h;
    f.label(name,max(radius,min(1-radius,pos.x/f.W)),pos.y/f.H,h,opacity,c);
}
void heading(Renderer& f,string name,V c=one){
    f.label(name,.5,.107,.055,1,c);
}
void bench(Renderer& f){
    using namespace cue;
    float t=f.t, k=sm(0,6.6,t), av=sm(alternating,keep,t), mix=sm(together,contend,t);
    bool opening=t<coding, both=t>=together, final=t>=mixWork;
    float switchOver=s(switchTo-.18f,switchTo+.23f,t);
    float a=opening?1:both?s(translate,translate+.54,t):switchOver;
    float b=opening?1:both?1-s(pause-.23f,pause,t)*s(groups-.22f,pause+1.15f,t):1-switchOver;
    float x=opening?-.134f+.267f*k:both?.159f-.234f*mix:-.184f+.33f*av-.284f*sm(request,measure,t);
    if(final)x=-.124f+.18f*sm(mixWork,startTest,t);
    float zoom=opening?s(2.6f,5.0f,t):1;
    stage(f,V{0,1.51,0},18.63f-.41f*zoom,x,.34f+.13f*zoom,.021);
    tray(f,max(a,b));
    // Both requests share one processor. Ink follows the application, not a bus.
    for(int sign:{-1,1}){
        bool codingSide=sign>0;
        V color=codingSide?ice:leaf,fontColor=codingSide?snow:mint;
        float signal=codingSide?b:a;
        V seat={6.83f*sign,1.075,0};
        podium(f,seat,color);
        float progress=opening?s(1.75f,6.62f,t):final?s(mixWork,startTest,t):
            both?codingSide?.58f*s(together,pause,t)+.42f*s(pause+1.22f,groups+.2f,t):s(translate+.25f,groups,t):
            codingSide?s(alternating,request,t):0;
        laptop(f,seat,color,progress,signal);
        V chip={3.1f*sign,1.19,0};
        chips::memoryStack(f,chip,true,0,signal);
        V edge=chip+V{-sign*.777f,1.416,.16};
        stream(f,edge,V{.79f*sign,1.615f,.17},color,signal,t*.867f,2,.33);
        V port=seat+V{-sign*1.158f,.38,.31},board={4.577f*sign,1.22,.32};
        if(!codingSide && !opening && !both)stream(f,port,board,color,s(request,request+.29f,t)*s(switchTo,switchTo-.26f,t),.421f*(t-request),1,.39);
        else stream(f,board,port,color,signal,t*.721f,1,.39);
        tag(f,codingSide?"code":"translation",seat+Y*2.642f,fontColor,.71f+.29f*signal,.042);
    }
    if(opening)heading(f,t<4.13f?"shared":"overlap");
    else if(final)heading(f,"mixWork");
    else if(both)heading(f,t<pause?(t<translate?"launch":t<contend?"together":"contend"):"pause",t>=contend?honey:one);
    else heading(f,t<keep?"alternate":t<request?"resident":t<switchTo+1.04f?"switchTo":"ssd");

}

// One-model cutaway. HBF comes into view when the narration places weights there.
void single(Renderer&f){
    using namespace cue;
    float t=f.t;
    float pan=sm(11.32,13.55,t), close=sm(reply,parallel+.86f,t), end=sm(deadline,alternating,t);
    if(t<large){
        V p={0,.39,0};float k=sm(coding-.86f,large+.67f,t);
        stage(f,V{0,1.095,0},5.44f-.39f*k,.41f-.56f*k,.269f,.032f);
        podium(f,p,ice);laptop(f,p,ice,s(coding,large+.83f,t),1);
        heading(f,"only",snow);
        return;
    }
    V look={1.94f*(1-pan)-1.53f*close,1.783,0};
    stage(f,look,6.984f+3.84f*pan-4.41f*close+.315f*end,.43f-.46f*pan-.37f*close+.45f*end,.62f-.16f*pan+.049f*close+.158f*end,.114);
    float read=s(reply,parallel,t);
    tray(f,.22f+.78f*read);
    for(int sign:{-1,1}){
        V chip={3.08f*sign,1.19,0};
        V color=sign<0?leaf:ice;
        float e=sign<0?s(offload,hbf,t):1;
        chips::memoryStack(f,chip,sign<0,0,e);
        for(int i=-1;i<2;i++){
            float signal=read*(i==0?1:s(parallel,parallel+.55f,t));
            if(sign==1&&i!=0)continue;
            stream(f,chip+V{-.759f*sign,sign<0?1.41f:1.01f,i*.538f},
                   V{.8f*sign,1.609,i*.544f},color,signal,t*.715f+.112f*i,2,.32f);
        }
        if(sign==1&&close<.1f)tag(f,"hbm",chip+Y*2.024f,snow,1-s(.0,.1,close));
        if(sign<0&&pan>.681f)tag(f,"hbf",chip+Y*2.193f,mint,s(.68,.92,pan));
    }
    tag(f,"xpu",V{0,2.936,0},one);
    heading(f,t<offload?"sizing":t<reply?"offload":t<parallel?"reply":t<deadline?"parallel":"deadline");
}

void translationTime(Renderer& f){
    using namespace cue;
    float k=sm(measure-.8f,together+.48f,f.t);
    stage(f,V{0,1.17,0},5.34f-.32f*k,-.32f+.38f*k,.197f,.049f);
    V p={0,.46,0};podium(f,p,leaf);
    laptop(f,p,leaf,0,1);
    heading(f,"measure");
    tag(f,"word",p+V{.0,.681,-.579},mint,s(first,first+.25,f.t),.038f);
}

void splitGroups(Renderer& f){
    using namespace cue;
    float t=f.t,k=sm(groups-.25f,changing,t), separated=s(split-.5f,split+.45f,t);
    stage(f,V{0,1.77,0},10.91f-.733f*k,-.296f+.637f*k,.68f-.201f*k,.118);
    tray(f,1);
    for(int sign:{-1,1}){
        V p={3.08f*sign,1.19,0}, tint=sign<0?leaf:ice;
        chips::memoryStack(f,p,true,.112f*separated,1);
        for(int i=-1;i<2;i++){
            float z=i*.553f;
            stream(f,p+V{-sign*.771f,1.602f,z},V{.84f*sign,1.61f,z},tint,1,t*.638f+.11f*i,2);
        }
        tag(f,sign<0?"splitA":"splitB",p+Y*2.36f,sign<0?mint:snow,.92f+.08f*separated,.044);
    }
    tag(f,"xpu",V{0,2.945,0},one);
    heading(f,t<interference?"groups":t<limit?"less":"limit",t<limit?one:honey);
}

void expertsScene(Renderer& f){
    using namespace cue;
    float t=f.t,k=sm(changing-.81, mixWork+.32,t),choose=s(router,router+.71f,t),swap=s(cue::next,cue::next+.61f,t);
    stage(f,V{0,.83,0},11.96f-.41f*k,.255f-.421f*k,.687f-.135f*k,.054);
    f.box({0,.156,0},{8.934,.274,4.388},Mat(metal,.29),.052);
    f.box({0,.31,0},{8.82,.092,4.305},Mat(chips::substrate,.25),.021);
    V root={0,.642,1.285};
    f.box(root-Y*.148f,{2.25,.263,1.33},Mat(metal,.33),.056);
    f.box(root,{2.18,.159,1.29},Mat(black,.253),.034);
    f.line(root+V{-.88,.084,.575},root+V{.88,.084,.575},ice*.88f,.042f);
    tag(f,"router",root+Y*.103f,one,1,.037);
    for(int i=0;i<4;i++){
        float intensity=choose*((i==0||i==2)?1-swap:swap);
        V p={(i-1.5f)*2.135f,.399,-.959},col=mix(leaf,ice,swap);
        f.box(p,{1.814,.12,1.635},Mat(brass,.39),.021f);
        for(int j=0;j<5;j++){
            V slab=p+Y*(.141f+j*.163f+intensity*.319f);
            f.box(slab,{1.72,.124,1.489},Mat(steelBlue,.32f,col*.146f*intensity),.028f);
            f.box(slab+Y*.035f,{1.723,.028,1.494},lit(mix(mist*.119f,col,intensity)));
            for(int row=-1;row<=1;row++)for(int line=-1;line<=1;line++)
                f.box(slab+V{.522f*line,.072,.455f*row},{.451,.023,.398},Mat(graph,.28f,col*(.076f+.44f*intensity)));
        }
        stream(f,root+V{(i-1.5f)*.513f,.071,-.611},p+V{0,.621,.744},col,intensity,t*.685f,1,.049);
    }
    heading(f,t<moe?"changing":"moe");
    if(t>=moe)f.label("experts",.5,.204,.040,1,mix(one,mint,choose*(1-swap)));
    if(t>=router)f.label(t<cue::next?"token1":"token2",.5,.925,.047,1,t<cue::next?mint:snow);
}

// Measured intervals, without asserting an observed workload speed.
void measurements(Renderer&f){
    using namespace cue;
    float t=f.t;
    stage(f,V{0,0,0},10,0,.0,0);
    auto at=[](float x,float y){return V{(x-.5f)*10.87f,(.5f-y)*6.114f,0};};
    // The trace is floating; the assistant and translation rows run on one clock.
    auto tick=[&](float x,float y,V color,float onset){
        float k=s(onset,onset+.16f,t);
        if(k<.001f)return;
        V p=at(x,y);
        f.box(p,{.117f,.522f*k,.117f},Mat(color*.245f,.4f,color*.79f),.015f);
        f.dotglow(p,color*k*.32f,.148f);
    };
    auto span=[&](float x0,float x1,float y,float onset,float endTime,V color){
        float u=s(onset,endTime,t);
        if(u>.001f)f.line(at(x0,y),at(m(x0,x1,u),y),color,.027f);
    };
    f.label("first",.5,.122,.053,1,one);
    tick(.217,.285,mist,startTest);
    tick(.785,.285,leaf,startTest+1.1f);
    span(.217,.785,.285,startTest,startTest+1.12f,leaf);
    f.label("switchMark",.217,.388,.041,1,snow);
    f.label("firstToken",.785,.388,.041,s(startTest+1.1f,startTest+1.48f,t),mint);
    if(t<gapTest)return;
    f.label("gaps",.5,.511,.053,s(gapTest,gapTest+.3f,t),one);
    for(int row=0;row<2;row++){
        float y=.664f+.13f*row;
        V tint=row?ice:leaf;
        f.label(row?"code":"translation",.201,y,.039,s(gapTest,gapTest+.34f,t),row?snow:mint);
        float events[]={.38,.456,.542,.626,.77,.869};
        span(.38,.869,y,gapTest,gapTest+3.142f,tint*.33f);
        for(int i=0;i<6;i++){
            float x=events[i]+(row&&i>0&&i<5?(i==3?.076f:.032f):0);
            tick(x,y,tint,gapTest+(x-.38f)*6.41f);
        }
    }
    f.label("example",.5,.931,.033,1,snow);
}

void Renderer::mainScene(){
    using namespace cue;
    t=min(t,hold);
    if(t<coding)bench(*this);
    else if(t<alternating)single(*this);
    else if(t<measure)bench(*this);
    else if(t<together)translationTime(*this);
    else if(t<groups)bench(*this);
    else if(t<changing)splitGroups(*this);
    else if(t<mixWork)expertsScene(*this);
    else if(t<startTest)bench(*this);
    else measurements(*this);
}
