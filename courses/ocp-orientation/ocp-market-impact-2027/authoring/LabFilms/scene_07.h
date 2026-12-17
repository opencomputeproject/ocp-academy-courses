// A fictional three-pole interface, simplified to make the fit visible.
void plugPair(Renderer& f,float separation,float fit,float dimensions) {
    for(int side:{-1,1}) {
        V a=X*(side*separation);
        V tone=side<0?ice:leaf;
        auto point=[&](float x,float y=0,float z=0){return a+V{side*x,y,z};};
        f.rod(point(2.59),X,.159f,3.62f,Mat(rubber,.25f),28);
        for(int i=0;i<7;i++){
            f.rod(point(.72f+i*.061f),X,.237f-.009f*i,.055f,Mat(graph,.22),32);
        }
        f.box(point(.43f),{.676,.751,.56},Mat(steelBlue,.25),.062f);
        f.box(point(.066f),{.145,.884,.659},Mat(titanium,.46),.025f);
        f.box(point(.155f),{.041,.814,.626},lit(tone*.58f),.007f);
        for(int k=0;k<7;k++){
            f.box(point(.245f+k*.0625f,0,.290f),{.025,.506,.036},Mat(graph,.24),.008f);
        }
        for(int i:{1,-1}) {
            f.box(point(.39f,.343f*i,.266f),{.45,.009,.021},lit(tone*.7f));
            for(int j:{1,-1}) bolt(f,point(.063f,.32f*i,.326f*j),Z*j,.033f);
        }
        for(int i=-1;i<=1;i++) {
            V tick=point(0,.239f*i);
            if(side<0){
                f.rod(tick+X*.127f,X,.059,.28f,Mat(brass,.76f),32);
                f.tube(tick+X*.263f,tick+X*.28f,.059,Mat(brass,.76),32,true,.046f);
            }else{
                f.rod(tick-X*.018f,X,.104f,.064f,Mat(black,.3),32);
                f.rod(tick-X*.051f,X,.067f,.009f,Mat(rubber,.03),36);
            }
            if(dimensions>.002f) f.line(tick+Z*.012f,tick+Z*.012f-X*(side*separation),tone*dimensions,-1.9f);
        }
        if(dimensions>.002f) {
            V top=point(.055f,.441f,.389f), bottom=point(.055f,-.441f,.389f);
            f.line(top,bottom,leaf*dimensions,-2.8f);
            for(V start:{top,bottom}){
                f.line(start-X*.055f,start+X*.055f,leaf*dimensions,-2.5f);
                f.dotglow(start,leaf*dimensions,-5.8f);
            }
        }
    }
    if(fit>.001f) {
        float pulse = frac(f.t*.69f);
        V spark = V{-2.7f+5.4f*pulse,.098,.11};
        f.line(spark-X*.69f,spark,leaf*(2.45f*fit),-3.18f,1);
        f.dotglow(spark,leaf*(1.78f*fit),-7.8f,1);
        f.dotglow(spark,leaf*(.31f*fit),-26.f,1);
    }
}
void Renderer::mainScene() {
    t=min(t,45.95f);
    if(t<9.77f || t>33.97f) {
        const bool opening=t<9.77f;
        float u=opening?sm(-1,10,t):sm(33,46,t);
        float entry=opening?sm(4.43f,6.55f,t):1.f;
        V target={0,1.17,.01};
        float angle = opening?.62f-.81f*u:-.48f+.86f*u;
        cam(target+orbit(angle,.13+.135*u)*(opening?5.48f+1.49f*u:6.54f+.91f*u),target,37,0,2.32,0,0,.078f);
        lightBox(*this,target,2.27f);
        floorGrid(*this,12,1.2);
        chassis(*this,X*(-1.078f),0,.94f,true);
        if(entry>.002f) chassis(*this,V{1.078f,0,-6.1f*(1-entry)},1,entry,true);
        title("lead",1.80,4.42,.5,.11,.057);
        title("second",4.47,6.84,.5,.11,.057,0,.5,frostType);
        title("question",6.85,9.57,.5,.11,.065,0,.5,mintType);
        title("choice",34.12,38.46,.5,.11,.062);
        title("compare",38.48,42.21,.5,.11,.058,0,.5,frostType);
        title("request",42.26,47,.5,.11,.054,0,.5,mintType);
        return;
    }
    float u = sm(9.65,22.5,t);
    float middle = sm(23.16,26.62,t);
    float close = sm(17.08,20.96,t)*(1-sm(24.46,26.45,t)) + sm(30.81,32.78,t);
    float separation = m(.42f,.026f,close);
    float dimensions = s(26.34,27.28,t)*(1-s(30.4,31.27,t));
    float azimuth = -.88f+1.13f*u-.24f*middle;
    cam(orbit(azimuth,.22f+.16f*sinf(.44f*t))*(3.81f+1.35f*u-.53f*middle),O,33.0f,0,2.7f,0,0,.016);
    lightBox(*this,O,1.46f);
    plugPair(*this,separation,close,dimensions);
    title("shared",17.22,22.37,.5,.131,.063);
    title("route",22.5,26.24,.5,.131,.059,0,.5,mintType);
    title("drawing",26.3,31.50,.5,.125,.063);
    title("dimension",27.15,31.5,.293,.857,.046,0,.5,mintType);
    title("ratings",29.10,31.5,.692,.857,.046,0,.5,frostType);
    title("tested",32,33.93,.5,.125,.058,0,.5,mintType);
}
