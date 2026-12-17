// Bottle inspection line. A camera, a local computer and a remote alternative.
void vessel(Renderer& f,V p,bool tilted) {
    const V offWhite={.51,.73,.756};
    Mat ceramic(offWhite,.33),neck(V{.484,.691,.755},.22);
    f.rod(p+Y*.222f,Y,.115f,.433f,ceramic,32);
    f.tube(p+Y*.439f,p+Y*.524f,.115,neck,32,true,.061f);
    f.rod(p+Y*.557f,Y,.059f,.073f,ceramic,32);
    f.rod(p+Y*.521f,Y,.064f,.013f,Mat(metal,.35),32);
    f.rod(p+Y*.252f,Y,.1164f,.203f,Mat(V{.004,.135,.184},.29),36);
    f.rod(p+Y*.316f,Y,.117f,.016f,lit(leaf*.8f),36);
    f.rod(p+Y*.198f,Y,.117f,.009f,lit(ice*.75f),36);
    for(int i=0;i<12;i++){
        float a=.18f+i*.052f;
        f.rod(p+Y*.25f+V{sinf(a),0,cosf(a)}*.1173f,Y,.0018f,.041f,Mat(silver),5);
    }
    V axis=tilted?unit(V{-.46,1,0}):Y;
    V cap=p+Y*(tilted?.604f:.596f);
    V color=tilted?amber:ice;
    f.rod(cap,axis,.074f,.066f,Mat(color*.66f,.25,color*.08f),42);
    for(int i=0;i<24;i++){
        V edge=spin(Z,axis,i*tau/24.f);
        f.rod(cap+edge*.073f,axis,.0022f,.054f,Mat(color*.34f,.21),6);
    }
    f.rod(cap+axis*.034f,axis,.057f,.002f,Mat(color*.72f,.3),32);
}
void edgeStation(Renderer& f,V p){
    f.box(p+Y*.546f,{.85,1.09,.59},Mat(steelBlue,.33),.032f);
    for(int i:{-1,1}){
        f.box(p+V{.402f*i,.544,.304},{.054,1.066,.069},Mat(titanium,.29),.012f);
        for(int j=0;j<22;j++) f.box(p+V{.427f*i,.119f+.024f*j,0},{.009,.008,.413},Mat(rubber,.12));
    }
    f.box(p+V{0,.984,.304},{.721,.096,.046},Mat(metal,.33),.014);
    for(int i=0;i<8;i++){
        V lamp=p+V{-.284f+i*.031f,.982,.333};
        f.box(lamp,{.014,.021,.005},lit(i%2?leaf:ice));
        f.dotglow(lamp,ice*.34f,.01f);
    }
    for(int i=0;i<3;i++){
        V u=p+V{0,.153f+i*.147f,.313f};
        f.box(u,{.71,.132,.066},Mat(graph,.21),.012f);
        for(int j=-3;j<=3;j++){
            f.box(u+V{-.082f,.013f*j,.035},{.473,.007,.006},Mat(rubber,.14));
            f.box(u+V{.22f,.013f*j,.035},{.084,.007,.006},Mat(metal,.27));
        }
        f.dotglow(u+V{.292,.027,.04},leaf*(.96f+.51f*sinf(f.t*5.33+i)),.007);
    }
    for(int j:{-1,1})fan(f,p+V{.18f*j,.72,.312},.151f,f.t*6.9f,1);
}
void production(Renderer& f, float shift, float scan, float lane, bool computers){
    auto metalFrame=Mat(metal,.35);
    f.box({0,.52,0},{8.1,.12,.79},Mat(graph,.073),.025);
    for(int k:{-1,1}){
        f.box({0,.48,.433f*k},{8.26,.187,.075},metalFrame,.015);
        f.line({-4.08,.52,.471f*k},{4.08,.52,.471f*k},ice*.43f,.005f);
        for(int i=-3;i<=3;i++){
            f.box({i*1.22f,.212,.423f*k},{.081,.44,.081},metalFrame,.01);
            for(int j=0;j<4;j++)bolt(f,V{i*1.22f+j*.23f,.475,.473f*k},Z,.017f,Mat(silver,.38f),0);
        }
    }
    for(int i=-21;i<=21;i++) {
        float x=i*.196f+frac(shift/.196f)*.196f;
        f.box({x,.594,0},{.182,.022,.78},Mat(V{.024,.064,.076},.12f),.004);
    }
    for(int i=-12;i<=11;i++){
        float x=shift+i*.583f;
        if(abs(x)<4.08f) vessel(f,V{x,.605f,i==0?-lane:0},i==0);
    }
    f.box({0,1.04,-.469},{.081,1.211,.081},metalFrame,.007);
    f.box({0,1.678,-.24},{.081,.086,.56},metalFrame,.007);
    f.box({0,1.594,0},{.291,.21,.238},Mat(steelBlue,.31),.014);
    for(int i=0;i<6;i++)f.box({-.107f+i*.034f,1.594,.125},{.016,.124,.012},Mat(black,.132),.003f);
    for(int i=0;i<3;i++)f.rod({0,1.471f-.031f*i,0},Y,.091f-i*.009f,.031f,Mat(i==1?metal:rubber,.324f),32);
    f.rod({0,1.391,0},Y,.066f,.012f,lit(ice),24);
    f.dotglow({.105,1.655,.126},mix(leaf,amber,scan)*2.8f,.018f);
    if(scan>.001f) {
        for(int k:{-1,1}){
            f.line({.035f*k,1.385,0},{.107f*k,1.205,.089},ice*scan,-2.6f);
        }
        f.dotglow({0,1.395,0},ice*(.6f*scan), -13.f);
    }
    f.box({1.37,.78,-.483},{.074,.699,.087},metalFrame,.01);
    f.box({1.37,1.153,-.35},{.23,.177,.271},Mat(steelBlue,.31),.014);
    f.dotglow({1.371,1.197,-.201},leaf*1.78f,.029);
    if(computers) {
        edgeStation(f,V{1.36,.015,-1.4});
        Track route(V{0,1.653,-.017});
        route.go({0,1.679,-.61}).curve({0,1.676,-1.15},{.24,1.176,-1.27},{1.34,1.072,-1.34});
        pipe(f,route,.012f,leaf,.83f,f.t*.82);
    }
}
void Renderer::mainScene(){
    t=min(t,64.18f);
    if(t<11.93f || (t>=27.39f&&t<31.39f) || t>=60.54f) {
        const bool closeup=t>=27.39f && t<31.39f;
        float shift=t<11.93f?min(0.f,(t-4.92f)*.378f):closeup?min(0.f,(t-28.8f)*.39f):min(0.f,(t-62.4f)*.39f);
        float zoom=sm(1.31f,5.25f,t)*(1-sm(6.39f,9.74f,t));
        float angle=-.55f+.84f*sm(0,11.93,t);
        if(closeup){angle=-.37f+.51f*sm(27.39,31.4,t);zoom=.62f;}
        if(t>=60.54f){angle=-.49f+.38f*sm(60.5,64.58,t);zoom=.098f;}
        V aim={-.26f+.72f*s(2.6f,10,t),1.04f,-.03f};
        aim=mix(aim,V{0,1.22f,0},zoom);
        cam(aim+orbit(angle,.12f+.08f*zoom)*(4.3f-2.88f*zoom),aim,34,0,2.9f,0,closeup?-.19f:0,.09);
        lightBox(*this,aim,1.03f);
        floorGrid(*this,12,.71);
        float scan=t<11.93f?s(4.48,5.5,t):closeup?s(28.53,28.8,t):s(61.9,62.49,t);
        production(*this,shift,scan,0,false);
        title("crooked",5.42,7.08,.764,.50,.052,0,.5,mintType);
        title("divert",7.24,9.39,.5,.113,.061);
        title("where",9.42,11.89,.5,.113,.058,0,.5,mintType);
        title("inference",27.39,31.36,.664,.190,.061,0,0,one);
        title("input",28.47,30.07,.664,.310,.047,0,0,frostType);
        title("answer",30.08,31.36,.664,.310,.047,0,0,mintType);
        title("team",62.12,65,.5,.109,.055,0,.5,mintType);
    }else if(t<22.98f){
        float wide=sm(13.63,17.89,t);
        V aim=mix(V{.71,1.12,-.55},V{0.01,1.47,-1.53},wide);
        cam(aim+orbit(.64f-.95f*wide,.52f+.36f*wide)*(4.2f+6.43f*wide),aim,39,0,2.4,0,0,.088f);
        lightBox(*this,aim,2.54);
        floorGrid(*this,21,.67);
        production(*this,0,1,0,true);
        float distance=sm(17.08f,20.63f,t);
        V remote={-1.5f-2.07f*distance,0,-4.53f};
        if(wide>.001f){
            for(int j=-1;j<=1;j++) chassis(*this,remote+X*(j*.86f),0,.92,false);
            arc(*this,V{0,1.702,0},remote+Y*2.35f,1.29f,s(14.68,17.47,t),ice,0,1.73f);
        }
        title("local",11.93,14.55,.5,.107,.058,0,.5,mintType);
        title("remote",14.64,18.15,.5,.102,.051,0,.5,frostType);
        title("distance",18.17,22.91,.5,.107,.055);
    }else if(t<43.78f){
        float u=sm(31,43.8,t);
        V p={0,.552f,.17f};
        cam(p+orbit(-.64f+1.10f*u,.241f-.083f*u)*(2.49f+.25f*u),p,37,0,2,0,.194f,0);
        lightBox(*this,p,.78f,true);
        floorGrid(*this,14,.41);
        edgeStation(*this,O);
        title("service",22.98,24.86,.057,.49,.049,0,0,one);
        title("room",24.88,27.33,.057,.49,.052,0,0,frostType);
        title("aicc",31.39,38.78,.06,.351,.068,0,0,one);
        title("continuum",31.58,38.78,.06,.463,.071,0,0,one);
        title("letters",34.24,38.78,.06,.609,.056,0,0,mintType);
        title("space",39.02,43.77,.06,.34,.059,0,0,frostType);
        title("power",41.38,43.77,.06,.473,.059,0,0,one);
        title("cooling",42.03,43.77,.06,.606,.059,0,0,mintType);
    }else{
        float u=sm(43.76,60.52,t);
        V aim={.76f,.99f,-.63f};
        cam(aim+orbit(.84f-.76f*u,.48f-.26f*u)*(5.96f-1.3f*u),aim,37,0,2.54,0,.135f,.08f);
        lightBox(*this,aim,1.45f);
        floorGrid(*this,17,.66);
        production(*this,(t-51.0f)*.32f,.46f,0,true);
        title("next",45.09,50.22,.5,.117,.063);
        title("choice",50.31,53.20,.5,.117,.063,0,.5,mintType);
        title("joint",53.22,56.36,.5,.093,.055);
        title("together",53.54,56.36,.5,.183,.053,0,.5,mintType);
        title("anywhere",56.41,60.51,.5,.094,.056);
        title("use",56.73,60.51,.5,.185,.054,0,.5,mintType);
    }
}
