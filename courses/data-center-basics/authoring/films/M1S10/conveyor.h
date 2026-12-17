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
    // Keep all caps blue until a local decision is ready. The amber light marks a flag.
    V color=ice;
    if(tilted && p.x>.78f){
        float glow=s(.78f,.865f,p.x);
        for(int j=0;j<28;j++){
            float a=tau*j/28.f,b=tau*(j+1)/28.f;
            V base=cap+Y*.097f;
            f.line(base+V{cosf(a),0,sinf(a)}*.116f,base+V{cosf(b),0,sinf(b)}*.116f,amber*glow*2,-3.f,1);
        }
    }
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
    for(int j:{-1,1})fan(f,p+V{.18f*j,.72,.312},.151f,f.t*4.96f,1);
}
void production(Renderer& f, float shift, float scan, float ready){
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
    // Bottle infeed and outfeed disappear behind the guarding at each end.
    for(int end:{-1,1}){
        V origin={4.012f*end,0,0};
        f.box(origin+Y*.204f,{.762,.408,1.032},Mat(steelBlue,.21f),.045f);
        f.box(origin+Y*1.383f,{.78,.135,1.05},Mat(titanium,.279f),.033f);
        f.box(origin+Y*.862f+X*(.345f*end),{.09,.991,1.027},Mat(steelBlue,.244f),.021f);
        for(int side:{-1,1}){
            V sidewall=origin+Z*(.497f*side);
            f.box(sidewall+Y*.867f,{.773,.994,.083},Mat(steelBlue,.28f),.026f);
            f.box(sidewall+Y*1.139f+Z*(.045f*side),{.443,.143,.029},Mat(graph,.231f),.008f);
            for(int slit=0;slit<4;slit++)
                f.box(sidewall+Y*(.591f+.077f*slit)+Z*(.045f*side),V{.476,.034,.022},Mat(black,.137f));
            V a=sidewall+Y*1.139f+Z*(.064f*side);
            f.line(a-X*.159f,a+X*.159f,ice,.023f);
        }
    }
    for(int i=-21;i<=21;i++) {
        float x=i*.196f+frac(shift/.196f)*.196f;
        f.box({x,.594,0},{.182,.022,.78},Mat(V{.024,.064,.076},.12f),.004);
    }
    for(int i=-30;i<=11;i++){
        float x=shift+i*.583f;
        if(abs(x)<4.08f) vessel(f,V{x,.605f,0},i%6==0);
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
    f.dotglow({1.371,1.197,-.201},mix(amber,leaf,ready)*2.8f,.04);
    {
        edgeStation(f,V{1.36,.015,-1.4});
        Track route(V{0,1.653,-.017});
        route.go({0,1.679,-.61}).curve({0,1.676,-1.15},{.24,1.176,-1.27},{1.34,1.072,-1.34});
        pipe(f,route,.014f,leaf,.98f,f.t*.82);
        signal(f,route,s(2.98f,4.42f,f.t),leaf);
        Track decision(V{1.54,1.008,-1.083});
        decision.curve({1.79,1.43,-.93},{1.68,1.41,-.43},{1.37,1.243,-.35});
        pipe(f,decision,.011f,leaf,.12f+.77f*ready,f.t*.7);
        signal(f,decision,s(5.56f,6.47f,f.t),leaf);
        f.rod({1.37,1.27,-.355},Y,.067,.074,Mat(black));
        f.rod({1.37,1.351,-.355},Y,.058,.11,lit(mix(amber,leaf,ready)),24);
        f.rod({1.37,1.415,-.355},Y,.059,.018,Mat(metal));
        f.dotglow({1.37,1.351,-.288},mix(amber,leaf,ready)*.34f,.123f);
        // A captive gate indicator marks the deadline on both side rails.
        for(int j:{-1,1}){
            V p={1.37f,.578f,j*.443f};
            f.box(p,{.124,.043,.09},lit(mix(amber,leaf,ready)),.009f);
            f.line(p+Y*.023f-X*.068f,p+Y*.023f+X*.068f,mix(amber,leaf,ready),.018f);
        }
    }
}
