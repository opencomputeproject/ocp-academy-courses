#include "cues.h"
#include "chips.h"

const V midnight={.005,.013,.027},ice={.053,.62,1.19},leaf={.44,1.1,.032};
#include "studio.h"

namespace routing {
const V sky={.53,.86,1},mint={.73,1,.37},sun={1,.77,.39};
const V board={.009,.056,.079};
const Mat rim(metal,.37),pad(graph,.22);
inline string digit(int i){return "n"+to_string(i);}
void mark(Renderer &f,V p,string key,float h,V color,float opacity=1) {
    P a=f.project(p);
    f.label(key,a.x/f.W,a.y/f.H,h,opacity,color);
}
void camera(Renderer &f,V focus,float d,float pitch,float yaw,float shift=.065f) {
    V v=spin(V{0,sinf(pitch),cosf(pitch)},Y,yaw);
    f.cam(focus+v*d,focus,29,0,.41f,0,0,shift);
    lightBox(f,focus,d*.45f);
    floorGrid(f,20,1.16);
    f.bloom=.285f;
}
void copy(Renderer& f,string key,float start,float end,float y=.123,float size=.055,V c=one) {
    float a=s(start,start+.23f,f.t)*s(end,end-.2f,f.t);
    f.label(key,.5f,y,size,a,c);
}
void panelBoard(Renderer& f,V p,float w,float d) {
    f.box(p+Y*.153f,{w,.298,d},Mat(graph,.29),.058);
    f.box(p+Y*.285f,{w-.065f,.056,d-.065f},Mat(brass,.35),.019);
    f.box(p+Y*.35f,{w-.09f,.107,d-.09f},Mat(board,.25),.023);
    for(int i:{-1,1})for(int j:{-1,1}) {
        V b=p+V{(w*.5f-.214f)*i,.41,(d*.5f-.214f)*j};
        f.rod(b,Y,.097,.031,rim,12);
        f.rod(b+Y*.019f,Y,.054,.013,pad,6);
    }
}
void lane(Renderer& f,int i,float power,float alpha=1) {
    V q=X*(i-7.5f);
    f.box(q+V{0,.433,-.35},{.963,.078,5.18},pad,.027);
    for(int sign:{-1,1})
        f.box(q+V{.46f*sign,.478,-.38},{.027,.015,5.02},Mat(brass,.37,ice*(.15f*power)));
    V port=q+V{0,.55,2.88};
    f.box(port,{.911,.28,1.056},rim,.052);
    f.box(port+Y*.138f,{.842,.032,.962},Mat(black,.12),.012);
    f.box(port+V{0,.144,-.453},{.779,.039,.069},lit(leaf*(.036f+power)));
    for(int k=-3;k<=3;k++)
        f.box(port+V{k*.109f,-.051,.533},{.062,.117,.054},Mat(brass,.42));
    mark(f,port+Y*.173f,digit(i),.032f,mix(sky,mint,power),alpha);
}
void tile(Renderer& f,V p,int number,float power,float opacity) {
    f.box(p,{.855,.241,1.114},Mat(chips::silicon,.27f,ice*.023f),.044);
    f.box(p+Y*.124f,{.761,.033,1.003},Mat(black,.09,ice*.047f+leaf*(power*.049f)),.011);
    f.box(p+V{0,.128,.475},{.703,.048,.055},lit(mix(ice*.53f,leaf,power)));
    mark(f,p+Y*.149f,digit(number),.03f,mix(one,mint,power),opacity);
}
// One packet per 64 B. The numbered face travels with the packet.
void stripe(Renderer& f) {
    float t=f.t;
    bool reading=t>=cue::read;
    float split=sm(cue::stripe,6.49,t);
    float yaw=reading?m(.055f,-.048f,sm(35,45,t)):-.185f*(1-sm(0,7.5,t));
    camera(f,Y*.61f,m(22.42,21.36,split),m(.78f,1.01f,split),yaw,.07);
    panelBoard(f,O,16.79,7.24);
    for(int i=0;i<16;i++) {
        float when=i==0?cue::zero:i==1?cue::one:cue::rest+(i-2)*.076f;
        float power=reading?s(35.9,37.26,t):s(when,when+.42,t);
        lane(f,i,power,split);
        for(int j=0;j<4;j++) {
            int id=i+16*j;
            V dest={i-7.5f,.602f,-2.22f+j*1.242f};
            V src={(i-7.5f)*.866f,1.03f,-2.05f+j*1.131f};
            f.box(dest-Y*.121f,{.86,.024,1.115},Mat(rubber,.1),.008);
            float picked=j==0?power:id==16?s(cue::wrap,cue::wrap+.57,t):0;
            V packet=mix(src,dest,split)+Y*(.172f*split*(1-picked));
            if(!reading) {
                float emphasis=id==16?s(cue::which,18.2,t)*s(19.93,19.34,t):0;
                packet+=Y*(.089f*emphasis);
                tile(f,packet,id,max(picked,.61f*emphasis),s(cue::number+.021f*id,cue::number+.31f+.021f*id,t));
            } else {
                float arrive=id==63?42.95f:39.08f+3.56f*r(id+819);
                float landed=s(arrive,arrive+.53f,t);
                // Empty slots stay visible until the corresponding piece returns.
                float launch=s(36.31f,38.42f,t);
                if(j==0)f.line(dest,dest+Z*((2.34f-dest.z)*launch),ice*(launch*s(39.26f,38.53f,t)),.039);
                if(landed>0)tile(f,dest+Y*((1-landed)*.164f),id,landed,landed);
            }
        }
    }
    if(!reading) {
        copy(f,"buffer",-1,5.36);
        copy(f,"stripe",5.36,11.94);
        copy(f,"units",7.48,11.94,.21,.036,sky);
        copy(f,"p0",11.94,13.98,.123,.054,mint);
        copy(f,"p1",13.98,15.48,.123,.054,mint);
        copy(f,"first",15.48,17.35);
        copy(f,"ask",17.35,19.14,.123,.054,sun);
        copy(f,"back",19.14,20.93,.123,.054,mint);
    } else {
        copy(f,"parallel",34.53,38.89);
        copy(f,"returns",38.89,40.9);
        copy(f,"ordered",40.9,43.69);
        copy(f,"complete",43.69,cue::write,.123,.056,mint);
    }
}
void local(Renderer& f) {
    float t=f.t;
    camera(f,Y*.46f,15.46,.864f,.075f*(1-sm(21,25,t)));
    panelBoard(f,O,11.84,4.54);
    copy(f,"ch0",20.77,28.93,.123,.064,mint);
    float positions=s(cue::positions,26.05,t);
    mark(f,V{-4.14f,.83,-.734f},"piece",.046f,one);
    mark(f,V{-4.14f,.64,1.13f},"position",.038f,sky,positions);
    float at[]={20.62f,cue::sixteen,cue::thirtytwo,cue::fortyeight};
    for(int i=0;i<4;i++) {
        float x=(i-1.5f)*2.04f+1.48f;
        float reveal=s(at[i],at[i]+.41f,t);
        float mapped=s(26.22f+i*.49f,26.64f+i*.49f,t);
        V q={x,.54f,-.734f},local={x,.55f,1.13f};
        f.box(q,{1.76,.23,1.77},rim,.05);
        f.box(q+Y*.11f,{1.68,.049,1.67},pad,.018);
        for(int k=-3;k<=3;k++) {
            V a={x+k*.15f,.444,.422};
            f.box(a,{.047,.072,.85},Mat(brass,.36,ice*mapped));
        }
        f.box(local,{1.58,.268,1.25},Mat(black,.22,ice*(.076f*mapped)),.044);
        for(int k=-3;k<=3;k++)
           f.box(local+V{k*.176f,0,.624},{.086,.123,.126},Mat(brass,.46));
        if(reveal>0) {
            V block=q+Y*(.28f+.67f*(1-reveal));
            f.box(block,{1.62,.29,1.59},Mat(board,.24,leaf*.057f),.046);
            f.box(block+V{0,.145,.68},{1.44,.039,.072},lit(leaf));
            mark(f,block+Y*.155f,digit(i*16),.063f,mint,reveal);
        }
        mark(f,local+Y*.143f,digit(i),.049f,sky,mapped);
    }
}
void die(Renderer& f) {
    float t=f.t;
    float lift=s(30.55,33.96,t);
    V q=X*.57f;
    camera(f,V{-.86f,.935f+.501f*lift,0},9.37,.265f+.04f*lift,m(.53f,.28f,sm(29,34.75,t)),.016);
    chips::memoryStack(f,q,true,lift,.48f+.47f*lift);
    for(int i=0;i<4;i++) {
        V a={-2.68,.112f,(i-1.5f)*.34f},b={-.392,.112f,a.z};
        f.tube(a,b,.036f,Mat(brass,.31),8);
        f.line(a,mix(a,b,s(29.12f+i*.17f,30.76f+i*.17f,t)),ice*1.45f,.042f);
    }
    f.label("logical",.228,.54,.041,1,sky);
    // Attach the annotation to the controller layer, not the memory dies.
    V pin=q+V{-.863f,.15f,.928f};
    P b=f.project(pin);
    float x=b.x/f.W,y=b.y/f.H;
    f.label("base",x-.203f,y,.043,1,one);
    V end=pin-f.rt*(f.W*.113f/(b.d*f.focal));
    f.line(pin,end,mist*.9f,-1.85f);
    f.dotglow(pin,one*1.7f,-6.2f);
    f.label("nand",.232,.208,.053,s(30.68,31.15,t),mint);
    f.label("detail",.232,.299,.034,s(31.90,32.26,t),sky);
}
void loading(Renderer& f) {
    float t=f.t,progress=sm(55.42f,59.5f,t);
    camera(f,Y*.49f,21.52,.93,.088f*(1-sm(45.55,50,t)),.085f);
    panelBoard(f,O,16.79,7.24);
    for(int i=0;i<16;i++) {
        float focus=i==0?1:s(55.23,57,t);
        lane(f,i,focus);
        for(int j=0;j<16;j++) {
            float filled=j?s(j-.88f,j,progress*15):1;
            V a={i-7.5f,.528,1.982f-j*.306f};
            f.box(a,{.825,.11,.263},Mat(rubber,.105),.019);
            if(filled>0)f.box(a+Y*(.032f+.101f*filled),{.825,.122,.261},
                Mat(board,.25,mix(ice*.34f,leaf*.51f,focus)*filled),.021);
        }
    }
    copy(f,"write",45.42,47.53);
    copy(f,"target",47.53,50.66,.12,.057,sun);
    copy(f,"size",50.66,52.81);
    copy(f,"subtotal",52.81,55.24,.119,.056,mint);
    copy(f,"source",46.22,55.24,.211,.036,sky);
    copy(f,"growth",55.24,59.11,.121,.053,sky);
    copy(f,"count",55.24,59.11,.211,.036,mint);
    copy(f,"full",59.11,61.15,.12,.055,mint);
}
void interfaces(Renderer& f) {
    float t=f.t;
    int n=t<cue::two?1:t<cue::fourAXI?2:4;
    float split=n==1?0:s(n==2?64.67f:65.24f,n==2?65.07f:65.64f,t);
    float shared=s(cue::link,74.23,t);
    float divide=s(cue::divide,72.21,t);
    camera(f,Y*.55f,16.3,.866,.076f*cosf(.31f*(t-61)),.073);
    panelBoard(f,O,10.73,6.34);
    V bus={0,.603,2.364};
    f.box(bus,{3.3,.378,.955},rim,.049);
    f.box(bus+Y*.186f,{3.13,.083,.813},Mat(black,.2),.027);
    for(int k=-7;k<=7;k++) {
        V q=bus+X*(.193f*k);
        f.box(q+Z*.488f,{.088,.141,.164},Mat(brass,.46));
        f.box(q+Y*.242f,{.075,.039,.629},Mat(brass,.19,leaf*(.23f+shared)));
    }
    for(int i=0;i<n;i++) {
        float pitch=9.08f/n,x=(i+.5f-n*.5f)*pitch;
        V q={x,.684f,-1.738};
        f.box(q,{pitch-.14f,.515,2.092},Mat(metal,.41),.066);
        f.box(q+Y*.272f,{pitch-.212f,.091,1.986},Mat(board,.2,ice*.09f),.026);
        f.box(q+V{0,.291,.825},{pitch-.361f,.088,.107},lit(ice*(.56f+.35f*split)));
        mark(f,q+Y*.324f,"quarter",.054f,one,divide);
        float beat=s(67.82f+i*.635f,68.28f+i*.635f,t)*s(71.54f,71.19f,t);
        mark(f,q+Y*.324f,"grain",.04f,one,beat);
        for(int j=-2;j<=2;j++) {
            V a={x+j*.131f,.508f,-.72f},b={a.x,.508f,-.234f};
            V d={x*.302f+j*.095f,.508f,1.92f},c={d.x,.508f,1.31f};
            f.cable({a,b,c,d},.036f,Mat(brass,.35f),7);
            float u=s(67.83f+i*.57f,69.45f+i*.57f,t);
            f.line(a,b,ice*(u*.77f),.033f);
            f.line(b,c,ice*(u*.77f),.033f);
            f.line(c,d,ice*(u*.77f),.033f);
        }
    }
    copy(f,"ch0",61,63.18);
    if(t>=63.18&&t<67.61)f.label(n==1?"one":n==2?"two":"four",.5,.123,.054,1,sky);
    copy(f,"granule",67.61,71.46,.123,.05);
    copy(f,"capacity",71.46,73.52,.123,.05,sky);
    copy(f,"shared",73.52,75.73,.123,.055,mint);
}
void scheduling(Renderer& f) {
    float t=f.t;
    float serial=s(79.54,79.91,t)*s(88.42,87.81,t);
    float run=sm(75.82,77.5,t);
    float step=min(9.249f,max(0.f,(t-79.89f)*1.175f));
    int selected=int(step);
    float finale=sm(87.79f,89.61f,t);
    camera(f,Y*.67f,21.23,.967f,m(-.063f,.029f,sm(75.76,89.7,t)),.088f);
    panelBoard(f,O,16.79,7.24);
    for(int i=0;i<16;i++) {
        float activity=m(1,selected==i?1.f:0.f,serial);
        lane(f,i,activity*run);
        V origin=X*(i-7.5f);
        f.box(origin+V{0,.721,-2.16},{.853,.427,1.336},rim,.047);
        f.box(origin+V{0,.932,-2.16},{.769,.064,1.26},Mat(chips::silicon,.25),.016);
        for(int j=0;j<4;j++) {
            V slot=origin+V{0,.973,-2.61f+j*.299f};
            f.box(slot,{.681,.04,.223},Mat(board,.2,leaf*(.41f+.15f*finale)),.009f);
        }
        float advance=m(m(.66f*run,.82f,finale),frac(step),serial);
        for(int j=-1;j<=1;j++) {
            V a=origin+V{.17f*j,.509,2.39},b=origin+V{.17f*j,.509,-1.52};
            f.tube(a,b,.032f,Mat(copper,.36),7);
            f.line(a,b,ice*(.08f+.63f*activity*run),.033f);
        }
        V p=origin+V{0,.69f,1.89f-3.024f*advance};
        float strength=activity*run;
        if(strength>.01f) {
            f.box(p,{.667f*strength,.199,.582},Mat(graph,.2,ice*strength),.038f*strength);
            f.dotglow(p+Y*.133f,ice*(.71f*strength),.31f);
        }
    }
    copy(f,"concurrent",75.51,77.9,.123,.053,sky);
    copy(f,"same",77.9,79.67);
    copy(f,"serial",79.67,83.06);
    copy(f,"idle",83.06,86.37,.123,.055,sun);
    copy(f,"where",86.37,87.76);
    copy(f,"flight",87.76,89.04,.117,.046);
    copy(f,"placed",89.04,92,.108,.053,mint);
    copy(f,"reads",89.11,92,.207,.04,sky);
}
} // namespace routing

void Renderer::mainScene() {
    t=min(t,cue::hold);
    if(t<cue::local)routing::stripe(*this);
    else if(t<cue::base)routing::local(*this);
    else if(t<cue::read)routing::die(*this);
    else if(t<cue::write)routing::stripe(*this);
    else if(t<cue::virtuals)routing::loading(*this);
    else if(t<cue::schedule)routing::interfaces(*this);
    else routing::scheduling(*this);
}
