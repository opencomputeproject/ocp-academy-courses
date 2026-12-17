// Section through the infrastructure serving the network, compute and storage.
// Service messages travel between devices above the deck. Separate physical
// models below the deck stay live before, during and after data transfer.
void mains(Renderer&f,V p){
    f.box(p,V{3.24,1.224,1.41},Mat(steelBlue,.247f),.046f);
    f.box(p+Z*.717f,V{3.132,1.1,.06},Mat(metal,.22f),.021f);
    for(int k=-1;k<=1;k++){
        V q=p+V{1.015f*k,0,.764};
        f.box(q,{.942,.955,.111},Mat(graph,.161f),.025f);
        if(k==0){
            // Filled lightning symbol on the face of the distribution module.
            auto v=[&](float x,float y){return q+V{x,y,.062};};
            auto a=v(.054,.381),b=v(.284,.381),c=v(.046,.084),d=v(.249,.084);
            auto e=v(-.17,-.39),g=v(-.038,-.051),h=v(-.278,-.051);
            f.flat(a,b,c,h,amber);f.flat(h,c,d,g,amber);f.flat(g,d,e,e,amber);
            f.dotglow(q+Z*.086f,amber*(.127f+.269f*s(16.82f,17.33f,f.t)),.423);
        }else{
            for(int i=-2;i<=2;i++){
                V pt=q+V{-.11,.169f*i,.049};
                f.box(pt,{.507,.131,.08},Mat(steelBlue,.23),.008);
                f.box(pt+Z*.052f,{.376,.077,.031},Mat(rubber,.23),.006);
                f.box(pt+X*.34f+Z*.025f,{.088,.123,.067},Mat(silver,.21),.007);
                f.dotglow(pt+V{.341,0,.065},leaf*.867f,.032f);
            }
        }
    }
    for(int i:{-1,1})f.box(p+V{i*1.59f,0,.733},V{.078,1.18,.093},Mat(titanium,.347f),.01f);
}
void heatSink(Renderer&f,V p){
    f.box(p,{3.254,1.23,1.392},Mat(metal,.244f),.033f);
    f.box(p+Z*.689f,{3.123,1.16,.089},Mat(steelBlue,.213f),.022f);
    for(int k=-1;k<=1;k++){
        V q=p+V{.986f*k,.006,.736};
        fan(f,q,.42f,4.34f*f.t+.33f*k,1,.02f);
        f.dotglow(q+Z*.14f,ice*(.068f*s(18.5f,19.23f,f.t)),.428f);
    }
    for(int side:{-1,1})for(int j=0;j<4;j++){
        V q=p+V{.418f*side,-.11f+j*.125f,-.685f};
        f.rod(q,Z,.044f,.584f,Mat(copper,.38f),12);
    }
}
void physical(Renderer &f){
    V supply={-.565f,-2.055f,-.067f},sink={4.05,-2.055,-.067};
    f.box(V{1.72,-2.741,0},V{9.23,.123,1.807},Mat(steelBlue,.27f),.026f);
    mains(f,supply);
    heatSink(f,sink);
    float drawPower=.43f+.48f*s(17.33,17.7,f.t);
    float drawHeat=.42f+.53f*s(18.55,19.21,f.t);
    // Continuous energized bus. Short drops run to all three units.
    auto wire=[&](V a,V b,V hue,float strength,float radius){
        f.tube(a,b,radius,Mat(metal,.41f,hue*strength*.71f),14);
        V d=unit(b-a);
        f.line(a+Z*radius,b+Z*radius,hue*strength*.42f,.021f);
        float l=len(b-a);
        int n=max(1,int(l/.45f));
        for(int k=0;k<n;k++){
            float x=(k+frac(f.t*2.84f))/n;
            f.line(mix(a,b,x)+Z*radius,mix(a,b,x)+Z*radius-d*.074f,hue*strength*1.62f,.033f);
        }
    };
    float power=-.647f,returnY=-1.047f;
    V port={supply.x,power,-.191};
    wire(V{port.x,-1.455,port.z},port,amber,drawPower,.065);
    wire(port,V{-2.075f,power,port.z},amber,drawPower,.051);
    wire(port,V{4.805f,power,port.z},amber,drawPower,.051);
    V hot={sink.x,returnY,.42};
    wire(V{-1.372,returnY,hot.z},hot,heatTint,drawHeat,.053f);
    wire(V{5.508,returnY,hot.z},hot,heatTint,drawHeat,.053f);
    wire(hot,V{sink.x,-1.46f,hot.z},heatTint,drawHeat,.064);
    for(int i=1;i<4;i++){
        float x=node(i).x;
        V a={x-.355f,power,port.z},b={x+.348f,returnY,hot.z};
        wire(a,V{a.x,-.148,a.z},amber,drawPower,.051f);
        wire(V{b.x,-.148,b.z},b,heatTint,drawHeat,.053f);
        for(V pt:{a,b}){
            V tint=pt.y==power?amber:heatTint;
            f.rod(pt,Y,.087f,.145f,Mat(metal,.294f,tint*.144f),14);
            f.dotglow(pt+Z*.091f,tint*.868f,.054);
        }
    }
    // Matte collars keep the separate routes legible at visual crossings.
    for(int i=1;i<=2;i++){
        V x={node(i).x+.348f,power+.074f,hot.z-.14f};
        f.box(x,V{.257,.28,.085},Mat(rubber,.012f),.014);
    }
    f.box(V{port.x,returnY+.058f,hot.z-.16f},V{.238,.218,.082},Mat(rubber,.021f),.018);
    // Independent footprints and casing details.
    for(int i=0;i<4;i++){
        V p=node(i)-Y*.109f-X*(i==0?2.32f:0.f);
        f.box(p,V{2.849,.196,2.031},Mat(steelBlue,.262f),.052f);
        f.box(p+Y*.096f,V{2.753,.031,1.935},Mat(graph,.132f),.013f);
        f.line(p+V{-1.32,0,1.018},p+V{1.32,0,1.018},ice*.358f,.012f);
        for(int k:{-1,1})f.rod(p+V{1.35*k,0,1.02},Z,.026,.006,Mat(silver),10);
    }
}
