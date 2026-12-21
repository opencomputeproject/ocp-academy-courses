// Clock and serial identifiers are illustrative, not packet layouts.
void token(Renderer& f,V p,float r,bool clock,float onset,float pulse=0){
    if(onset<.002f)return;
    V shade=clock?ice:leaf,normal=-f.fwd;
    r*=onset;
    auto point=[&](float x,float y,float z){return p+(f.rt*x+f.up*y+normal*z)*r;};
    f.tube(point(0,0,-.21),point(0,0,.05),r,Mat(steelBlue,.38f),42);
    f.tube(point(0,0,.04),point(0,0,.13),r*.93f,lit(shade*(.49f+pulse*.31f)),42);
    f.tube(point(0,0,.125),point(0,0,.139),r*.857f,lit(midnight),42);
    if(clock){
        for(int j=0;j<12;j++){
            float a=tau*j/12;
            f.rod(point(cosf(a)*.71,sinf(a)*.71,.152),normal,.045f*r,.023*r,lit(shade*.8f),10);
        }
        for(float angle:{pi*.5f,-pi*.2f})
            f.tube(point(0,0,.179),point(cosf(angle)*.56,sinf(angle)*.56,.179),r*.058,lit(shade),12);
        f.rod(point(0,0,.175),normal,r*.097f,r*.132f,lit(shade),24);
    }else{
        auto q=[&](float x,float y){return point(x,y,.187);};
        vector<V> path={q(-.628,-.294),q(-.4,-.294),q(-.4,.294),q(-.05,.294),q(-.05,-.294),q(.283,-.294),q(.283,.294),q(.614,.294)};
        for(int k=1;k<path.size();k++)f.tube(path[k-1],path[k],r*.052f,lit(shade),10);
    }
    f.dotglow(p-normal*r*.22f,shade*(.19f+.24f*pulse),r*1.66f);
}
void Renderer::mainScene(){
    using namespace cue;
    auto& f=*this; t=min(t,hold);
    float incoming=sm(0,readClock,t),zoom=sm(physicalLink,icp,t),back=sm(usb,twoConversations,t);
    float az=.224f+.960f*incoming-.07f*zoom+.16f*sm(icp,distinction,t);
    float el=.788f-.174f*incoming-.036f*zoom+.052f*back;
    float d=18.61f-10.55f*incoming-1.89f*zoom+1.58f*back;
    V target=mix(V{-.184,.81,.52},V{-3.19,.966,.798},incoming);
    stage(f,target,d,az,el,.033f+.109f*incoming);
    board(f,O,s(processor-.2f,processor+.65f,t),s(controller,controller+.72f,t),0,t,0,gate(t,controller-.1f,readClock,.5f));
    float z=f.focus*.8f;
    auto unproject=[&](float x,float y){return eye+z*(fwd+rt*((W*x-shift)/focal)+up*((tilt-H*y)/focal));};
    const float x1=.278,x2=.735;
    labelAt(f,"host",.704,.174,processor-.24f,readClock,snow,.049);
    labelAt(f,"bmc",.314,.174,controller,readClock,mint,.049);
    float rClock=s(readClock,readClock+.6f,t), rSerial=s(serialData,serialData+.6f,t);
    float q=gate(t,clockRequest,serialMessage,.54f),r=gate(t,serialMessage,distinguish,.65f);
    token(f,unproject(x1-.079f,.239),z*.046f,true,rClock,q);
    token(f,unproject(x2-.079f,.239),z*.046f,false,rSerial,r);
    labelAt(f,"clock",x1+.019f,.239,readClock+.24f,70,snow,.044f);
    labelAt(f,"serial",x2+.019f,.239,serialData+.24f,70,mint,.044f);
    centered(f,"physical",physicalLink,shared);
    centered(f,"link",shared,icp);
    centered(f,"protocol",icp,clockRequest);
    centered(f,"request",clockRequest,reply,snow);
    centered(f,"reply",reply,serialMessage,snow);
    centered(f,"message",serialMessage,distinguish,mint);
    centered(f,"pair",distinguish,usb);
    centered(f,"usb",usb,distinction);
    centered(f,"link",distinction,twoConversations);
    centered(f,"pair",twoConversations,70);
    float link=s(shared+.21f,shared+1.71f,t);
    // Overlay logical traffic at the socket and card edge. No cable or connector on a heat sink.
    V a=host+V{-.327,-.913,.944},b=bmc+V{.06,-.25,-.247};
    auto pt=[&](float r){return mix(a,b,r)+Y*(1.231f*4*r*(1-r));};
    if(link>.001f){
        vector<V> path;
        for(int i=0;i<=52;i++){
            V p=pt(i*link/52.f);
            if(i){
                f.line(path.back(),p,ice*.62f,.057f);
                f.line(path.back(),p,mist*.46f,.017f);
            }
            path.push_back(p);
        }
        f.dotglow(path.back(),ice*.71f,.167f,1);
        f.dotglow(a,ice*.88f,.168f,1);

    }
    auto send=[&](float start,float end,bool reverse,bool clock){
        if(t<start||t>end)return;
        float u=s(start+.083f,end-.146f,t);
        float fade=gate(t,start,end,.39f);
        V pos=pt(reverse?1-u:u);
        token(f,pos-fwd*.49f,.246f,clock,fade,.4f);
        f.line(pos,pt(reverse?min(1.f,1-u+.15f):max(.0f,u-.15f)),(clock?ice:leaf)*fade,.064f);
    };
    send(clockRequest+.24f,reply-.021f,false,true);
    send(reply+.031f,serialMessage-.044f,true,true);
    send(serialMessage+.15f,distinguish-.44f,false,false);
}
