#include "cues.h"
const V leaf={.37f,1.05f,.083f}, ice={.157f,.69f,1.23f}, midnight={.003,.009,.022};
const V mint=V{184,240,112}/255.f, snow=V{163,219,255}/255.f, honey=V{255,201,102}/255.f;
const V steelBlue={.031,.066,.108},glass={.012,.103,.18},amber={1.36,.762,.022},heatTint={1.94,.167,.048};
V orbit(float az,float el){return {sinf(az)*cosf(el),sinf(el),cosf(az)*cosf(el)};}
V node(int i){return X*((i-1.5f)*3.44f);}
#include "studio.h"
#include "devices.h"
#include "support.h"

float windowAt(float t,float a,float b){return s(a,a+.245,t)*s(b,b-.19,t);}
void copyLine(Renderer &f,string name,float a,float b,float y,float h,V c=one,float maxwidth=.91f,float x=.5f){
    float k=windowAt(f.t,a,b);
    if(k<.001f)return;
    auto &pic=masks.at(name);
    float height=min(h,maxwidth*16.f/9*pic.h/pic.w);
    f.label(name,x,y+.014f*(1-s(a,a+.41,f.t)),height,k,c);
}
void path(Renderer&f,V a,V b,float u,V tint,float amount,float diameter){
    if(amount<.001f)return;
    V unitDir=unit(b-a),z=unitDir*diameter*4.39f;
    V stem=unitDir*diameter*.82f;
    V side=Y*diameter*.73f;
    f.flat(a+side,b-z+side,b-z-side,a-side,tint*(amount*.86f));
    f.flat(b-z+Y*(diameter*3.44f),b+stem,b-z-Y*(diameter*3.44f),b-z,tint*amount);
    f.line(a,b,tint*(amount*.26f),diameter*.93f);
    if(u>0&&u<1){
        V packet=mix(a,b,u);
        f.line(packet,packet-unitDir*.083f,tint*3.25f,diameter*2);
        f.dotglow(packet,one*4.f,diameter*1.55f);
        f.dotglow(packet,tint*.589f,diameter*4.8f);
    }
}
void connect(Renderer&f){
    // Each arrow is a logical direction. The electrical and thermal paths
    // are actual bus and tube geometry underneath the equipment deck.
    float t=f.t;
    float requestAt[]={2.20,4.51,7.42},arrival[]={3.89,6.08,8.45};
    float left[]={-3.695f-2.32f,-.527f,2.952f},right[]={-2.988f,.557f,3.818f};
    for(int i=0;i<3;i++){
        float u=s(requestAt[i],arrival[i],t);
        float start=10.06f+(2-i)*.48f,v=s(start,start+.481f,t);
        float out=(.86f+.49f*gauss((u-.54f)*3))*s(requestAt[i]-.185,requestAt[i]+.128,t);
        out*=1-.57f*s(9.84f,10.2f,t)+.48f*s(14.6f,16.6f,t);
        float in=(.96f+.45f*gauss((v-.54f)*3))*s(start-.112f,start+.082f,t);
        path(f,V{left[i],.983f,.041},V{right[i],.983f,.041},u,ice,out,.045f);
        path(f,V{right[i],.528f,.041},V{left[i],.528f,.041},v,leaf,in,.045f);
    }
}
void Renderer::mainScene(){
    const float time=t;
    t=min(fromVoice(time),20.91f);
    constexpr float request=2.12f,compute=6.28f,storage=8.44f,response=10.08f,sequence=11.72f;

    V desk=node(0)-X*2.32f;
    region=s(16.61,17.07,t);
    wall=.359f;
    V focus={0,.715,0};
    float d=14.f,ang=0,e=.18f,ap=1.7f,vy=.061f,dx=0;
    if(t<compute){
        float k=sm(1.91f,3.75f,t),journey=sm(3.70f,4.66f,t);
        focus=mix(desk+V{0,.86f,-.018},desk+V{2.976,.796f,-.118},k)+X*(2.92f*journey+.488f*sm(4.64f,6.18f,t));
        ang=m(.147f,.081f,s(-.16,4.36,t))-.215f*journey;
        e=.261f+.086f*k-.068f*journey;
        d=4.49f-.48f*s(0,1.99,t)+4.31f*k-3.26f*journey;
        ap=3.4f-k*1.7f;
        vy=.052f+.028f*k;dx=.064f*(1.f-k);
    }else if(t<storage-.183f){
        float k=sm(compute-.4f,storage+.106f,t);
        focus=node(2)+V{0,.721,.061};
        d=4.94f-.298f*k;ang=-.41f+.649f*k;e=.59f+.217f*k;ap=2.68f;vy=.086f;
    }else if(t<response){
        float k=sm(storage-.431f,response+.43f,t);
        focus=node(3)+V{0,.76,.126};
        d=4.97f-.321f*k;ang=-.611f+.701f*k;e=.412f-.188f*k;ap=2.6f;vy=.082f;
    }else if(t<sequence){
        float k=sm(response-.33f,sequence+.33f,t);
        focus=V{-1.155,.783,.03};
        d=17.45f-.517f*k;
        ang=.047f-.084f*k;e=.233f-.089f*k;
        vy=.06f;
    }else{
        float k=sm(13.19f,16.99f,t);
        focus=mix(desk+V{0,.835,-.011},V{-1.115,-.443,0},k);
        d=m(4.43f-.29f*sm(11.5f,13.51f,t),16.86f,k);
        ang=m(.335f-.243f*s(11.57f,14.42f,t),.0f,k);
        e=m(.249f,.165f,k);
        ap=m(2.78f,1.3f,k);vy=m(.055f,.0f,k);dx=.061f*(1.f-k);
    }
    cam(focus+orbit(ang,e)*d,focus,34,0,ap,0,dx,vy);
    lightBox(*this,focus,max(1.1f,d*.223f));
    exposure=.829f;bloom=.289f;glare=.152f;
    // A dim studio floor grounds the lower equipment without covering pipes.
    box({0,-2.894,0},{54,.129,54},Mat(V{.004,.009,.021},.047f));
    for(int j=-17;j<=17;j++){
        line(V{1.191f*j,-2.828,-19},V{1.191f*j,-2.828,19},ice*.056f,-.92f);
        line(V{-19,-2.828,1.191f*j},V{19,-2.828,1.191f*j},ice*.056f,-.92f);
    }
    physical(*this);
    laptop(*this,desk);switches(*this,node(1));processor(*this,node(2));arrayStore(*this,node(3));
    connect(*this);
    copyLine(*this,"open",-.42,request,.09,.057);
    copyLine(*this,"out",request,4.33f,.094,.058,snow);
    copyLine(*this,"via",2.59f,4.33f,.174,.045f);
    copyLine(*this,"entry",4.34f,compute,.094,.057,mint);
    copyLine(*this,"switchwork",4.44f,compute,.174,.046f);
    copyLine(*this,"server",compute-.005f,storage-.18f,.092,.065f,snow);
    copyLine(*this,"use",compute+.16f,storage-.18f,.17,.045f);
    copyLine(*this,"store",storage-.171f,response,.092,.065f,snow);
    copyLine(*this,"held",storage-.091f,response,.171,.045f);
    copyLine(*this,"back",response,sequence,.137f,.068f,mint);
    copyLine(*this,"receipt",sequence,13.99f,.105f,.058f,mint);
    if(region>.001f){
        float x0=project(desk).x/W;
        label("home",.179f,.082f,.059f,region,snow);
        label("dc",.658f,.082f,.059f,region,mint);
        for(int i=0;i<4;i++){
            P q=project((i?node(i):desk)+Y*.91f);
            const float onset[]={0,17.03f,17.055f,17.102f};float hot=i==0?0.f:s(onset[i],onset[i]+.032f,t);
            label("node"+to_string(i),q.x/W,.207f,.050f,region,mix(one,mint,hot*.46f));
        }
        label("link",.315f,.473f,.040f,region,one);
        label("to",x0,.633f,.047f,region,snow);
        label("from",x0,.726f,.047f,region,mint);
        float p=project(V{-.565,-2.086,0}).x/W,c=project(V{4.05,-2.086,0}).x/W;
        label("power",p,.823,.05,region,mix(one,honey,s(17.34f,17.68f,t)));
        label("cooling",c,.823,.05,region,mix(one,V{1,.58,.388},s(18.65f,19.13f,t)));
    }
}
