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
    V color=ice;
    f.rod(cap,axis,.074f,.066f,Mat(color*.66f,.25,color*.08f),42);
    for(int i=0;i<24;i++){
        V edge=spin(Z,axis,i*tau/24.f);
        f.rod(cap+edge*.073f,axis,.0022f,.054f,Mat(color*.34f,.21),6);
    }
    f.rod(cap+axis*.034f,axis,.057f,.002f,Mat(color*.72f,.3),32);
}
