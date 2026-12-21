// Single shared accelerator tray. Conceptual streams are drawn above the substrate.
void tray(Renderer& f,float power) {
    f.box({0,.55,0},{9.32,1.05,4.08},Mat(steelBlue,.36f),.082f);
    f.box({0,.55,2.02},{9.33,1.03,.145},Mat(metal,.32f),.037f);
    for(int sign:{-1,1}) {
        f.box({4.65f*sign,.55,2.068},{.213,1.065,.18},Mat(silver,.31f),.026f);
        for(int j:{-1,1})bolt(f,V{4.65f*sign,.55f+j*.348f,2.173},Z,.053);
        for(int i=0;i<3;i++)fan(f,V{sign*(1.89f+i*.989f),.533,2.163},.415f,f.t*2.31f,1);
        for(int i=0;i<4;i++) {
            V a={sign*(.19f+i*.305f),.568,2.12};
            f.box(a,{.28,.34,.073},Mat(black,.12f),.019f);
            f.box(a+Z*.038f,{.197,.193,.021},Mat(rubber,.01f));
            for(int k=-2;k<=2;k++)f.box(a+V{k*.033f,-.068,.054},{.013,.056,.012},Mat(brass));
            f.box(a+V{.053,.117,.047},{.063,.025,.013},lit(leaf*(.48f+power)));
        }
    }
    f.box({0,1.092,0},{9.12,.083,3.931},Mat(brass,.29f),.017f);
    f.box({0,1.144,0},{9.04,.092,3.86},Mat(chips::substrate,.22f),.026f);
    for(int side:{-1,1}){
        for(int k=0;k<25;k++){
            V a={(k-12)*.307f,1.19,1.666f*side};
            f.box(a+Y*.064f,{.24,.128,.277},Mat(graph,.28f),.013f);
            f.box(a+Y*.13f,{.18,.009,.202},Mat(metal,.27f));
            chips::passive(f,a-X*.149f,Z);
        }
        for(int k=-7;k<=7;k++){
            V a={1.874f*side,1.194,k*.123f};
            f.panel(a,X*.512f,Z*.018f,Mat(brass,.43f));
            if(!(k%3))f.line(a-X*.5f,a+X*.5f,ice*(.16f+.53f*power),.018f);
        }
        for(int k=-4;k<=4;k++){
            V a={4.23f*side,1.272,k*.335f};
            f.rod(a,Y,.114,.18,Mat(graph,.31f));
            f.rod(a+Y*.092f,Y,.109,.021,Mat(silver,.4f));
        }
        for(int k:{-1,1})bolt(f,V{4.303f*side,1.218,1.677f*k},Y,.086);
    }
    chips::accelerator(f,{0,1.19,0},power);
}

void stream(Renderer& f,V a,V b,V col,float level,float phase,int n=2,float lift=.31f){
    if(level<.002f)return;
    auto point=[&](float u){return mix(a,b,u)+Y*(4*lift*u*(1-u));};
    for(int i=0;i<24;i++)
        f.line(point(i/24.f),point((i+1)/24.f),col*(.275f*level),.037f);
    for(int k=0;k<n;k++){
        float u=frac(phase+float(k)/n), e=level*s(0,.08,u)*s(1,.92,u);
        V pos=point(u);
        f.box(pos,{.188f*e,.119f*e,.133f*e},lit(col*1.12f),.019f*e);
        f.dotglow(pos,col*.55f*e,.273f);
        f.line(pos,point(max(0.f,u-.075f)),col*e*1.24f,.083f);
    }
}

void podium(Renderer&f,V p,V tint){
    f.box(p-Y*.097f,{2.747,.195,1.977},Mat(metal,.34f),.044f);
    f.box(p-Y*.175f,{2.641,.205,1.915},Mat(steelBlue,.23f),.045f);
    f.line(p+V{-1.288,-.151,.987},p+V{1.288,-.151,.987},tint*.75f,.024f);
}
