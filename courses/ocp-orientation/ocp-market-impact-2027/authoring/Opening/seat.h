// The project table at blue hour.
V around(float a){return {sinf(a),0,-cosf(a)};}
void chair(Renderer&R,float angle,float dist,bool hero=false){
    V z=around(angle),x=cross(z,Y),base=z*dist;
    auto at=[&](float i,float j,float k){return base+x*i+Y*j+z*k;};
    auto box=[&](V p,float w,float h,float d,Mat mat,float bevel=0){
        R.obox(p,x*(.5f*w),Y*(.5f*h),z*(.5f*d),mat,bevel);
    };
    V color=hero?V{.153,.322,.037}:V{.016,.042,.105};
    Mat fabric(color,.037f,hero?leaf*.046f:O),welt(color*.46f,.099f);
    Mat steel(metal,.38f),shell(V{.009,.016,.026},.148f);
    R.rod(base+Y*.274f,Y,.033,.36,steel,16);
    for(int k=0;k<5;k++){
        V tip=base+spin(z,Y,k*tau/5)*.306f;
        R.tube(base+Y*.149f,tip+Y*.083f,.021f,steel,8);
        R.rod(tip+Y*.046f,x,.033,.056,shell,12);
    }
    // The back curves around both shoulders and in at the lumbar support.
    auto back=[&](float q,float v,float depth){
        float w=.321f+.012f*v-.026f*sq(1-v)-.044f*spow((v-.875f)*8.f,1);
        float offset=.207f+.067f*v-.071f*q*q-.046f*gauss((v-.234f)/.235f)+.017f*sq(v);
        return at(q*w,.557f+.754f*v-.007f*q*q,offset+depth);
    };
    int sx=hero?32:14,sy=hero?27:14;
    for(int k=0;k<sx;k++){
        float a=2.f*k/sx-1,b=2.f*(k+1)/sx-1;
        for(int j=0;j<sy;j++){
            float v=j/float(sy),u=(j+1)/float(sy);
            R.face(back(a,v,0),back(b,v,0),back(b,u,0),back(a,u,0),fabric);
            R.face(back(a,v,.049),back(b,v,.049),back(b,u,.049),back(a,u,.049),shell);
        }
        R.face(back(a,1,0),back(b,1,0),back(b,1,.049),back(a,1,.049),welt);
        R.line(back(a,.964,-.001),back(b,.964,-.001),hero?leaf*.53f:ice*.2f,.0013);
    }
    for(int side:{-1,1}){
        vector<V> edge;
        for(int j=0;j<sy;j++){
            float v=j/float(sy),u=(j+1)/float(sy);
            R.face(back(side,v,0),back(side,u,0),back(side,u,.049),back(side,v,.049),welt);
            edge.push_back(back(side,v,.015));
        }
        edge.push_back(back(side,1,.015));
        R.cable(edge,.009f,shell,8);
        R.tube(at(.266f*side,.423,.09),at(.351f*side,.641,.027),.016f,steel,10);
        R.tube(at(.351f*side,.641,.027),at(.351f*side,.731,.027),.016f,steel,10);
        box(at(.351f*side,.734f,-.039),.081,.039,.326,shell,.013);
        box(at(.351f*side,.751f,-.039),.073,.016,.314,Mat(graph,.088f),.005);
    }
    box(at(0,.412,-.02),.61,.051,.459,shell,.018);
    box(at(0,.489,-.027),.646,.113,.483,fabric,.036f);
    if(hero)for(int n=-43;n<=43;n++){
        float q=n/46.f;
        for(int j=1;j<sy-1;j++){
            float v=j/float(sy),u=(j+1)/float(sy);
            R.line(back(q,v,-.0012f),back(q,u,-.0012f),leaf*.095f,-.37f);
            if(n%10==0&&j>4)R.tube(back(q,v,-.0017f),back(q,u,-.0017f),.0015f,welt,5,false);
        }
    }
}
void window(Renderer&R){
    R.box({0,-.05f,0},{15,.09,15},Mat(midnight,.132f));
    for(int i=0;i<85;i++){
        float x=28*r(i*537+17)-14.f,z=-8.4f-13.f*r(i*17+41),roof=.352f+2.16f*r(13*i+71);
        R.box(V{x,.5f*roof-4.5f,z},{.87f,roof+9.f,.76f},Mat(midnight,.018f));
        for(int k=0;k<15;k++)for(int j=0;j<3;j++){
            int idx=107*i+7*k+j;
            if(r(idx+831)<.32f)continue;
            V pt={x+.18f*(j-1),roof-.279f*k-.13f,z+.394f};
            R.box(pt,{.119f,.078,.014f},lit(mix(ice,gold,r(idx+71))*(.062f+.48f*r(idx+271))));
        }
        if(i%3==0)R.dotglow({x,roof+.03f,z},gold*1.72f,-2.98f);
    }
    for(int i=-4;i<=4;i++){
        float x=(i+.5f)*2.07f;
        R.box({x,1.75,-3.92},{.092,3.5,.099},Mat(graph,.158f));
        R.box({x-.052f,1.75,-3.92},{.011,3.5,.083},Mat(metal,.287f));
    }
    for(int j:{-1,1})for(int k=0;k<3;k++){
        V p={j*(1.64f+.19f*k),1.73f+.081f*k,-2.38f-.141f*k};
        R.tube(p,p+Y*2.5f,.005f,Mat(metal,.18),8);
        R.tube(p,p+Y*.141f,.101f,Mat(black,.149f),28,true,.04);
        R.rod(p-Y*.012f,Y,.098f,.024,lit(gold*2.84f),28);
        R.dotglow(p-Y*.047f,gold*.42f,.127);
    }
}
void table(Renderer&R){
    R.rod(Y*.708f,Y,1.28f,.093f,Mat(V{.048,.029,.023},.092f),144);
    R.rod(Y*.729f,Y,1.284f,.008,Mat(brass,.31),144);
    R.rod(Y*.679f,Y,1.282f,.009,Mat(black,.209),144);
    R.rod(Y*.324f,Y,.358f,.65,Mat(graph,.146),48);
    // An open laptop with two fluctuating traces.
    V hinge={-.526f,.769f,-.716f},x=unit(V{.958f,0,-.289f}),z=cross(x,Y);
    V y=unit(Y-z*.199f),normal=cross(x,y);
    V screen=hinge+y*.136f;
    R.obox(hinge+z*.146f,x*.212f,Y*.009f,z*.148f,Mat(metal,.284f),.004f);
    for(int j=0;j<6;j++)for(int i=-7;i<=7;i++)
        R.obox(hinge+z*(.031f+j*.026f)+x*(i*.026f)+Y*.011f,x*.0115f,Y*.0024f,z*.0105f,Mat(rubber,.156f));
    R.obox(screen,x*.217f,y*.136f,normal*.005f,Mat(black,.231f),.003f);
    screen+=normal*.006f;
    R.panel(screen,x*.206f,y*.125f,lit(V{.009,.043,.113}));
    for(int k=0;k<10;k++){
        V p=screen+x*(k*.04f-.18f)+normal*.001f;
        R.line(p-y*.105f,p+y*.105f,ice*.122f,-.6f);
    }
    for(int j=-3;j<=3;j++){
        V p=screen+y*(j*.029f)+normal*.001f;
        R.line(p-x*.187f,p+x*.187f,ice*.093f,-.55f);
    }
    for(int w=0;w<2;w++){
        V last=O;
        for(int j=0;j<=75;j++){
            float u=j/75.f,tt=.66f*(R.t-cue::table+35.18644f)+u*6.7f+w*4.36f;
            float h=.046f*sinf(tt)+.019f*cosf(3.2f*tt)+.031f*sinf(5.f*tt)+.025f*w;
            V p=screen+x*((u-.5f)*.374f)+y*h+normal*.003f;
            if(j)R.line(last,p,(w==0?ice:leaf)*1.78f,.00135f);
            last=p;
        }
    }
    V mug={.514f,.764f,-.939f};
    R.rod(mug,Y,.108,.009,Mat(black,.05),48);
    R.rod(mug+Y*.093f,Y,.076,.176,Mat(V{.256,.308,.329},.182f),48);
    R.rod(mug+Y*.181f,Y,.068,.0023,Mat(V{.017,.006,.002},.148f),48);
    vector<V> handle;
    for(int i=0;i<=22;i++){
        float a=pi*i/22;
        handle.push_back(mug+Y*(.103f+.053f*cosf(a))+X*(.071f+.063f*sinf(a)));
    }
    R.cable(handle,.013f,Mat(V{.256,.308,.329},.182f),12);
    V page={.016,.766f,-.942f},px=unit(V{1,0,.196}),pz=cross(px,Y);
    R.obox(page-Y*.004,px*.216f,Y*.006f,pz*.15f,Mat(V{.402,.503,.546},.087f));
    for(int k=-3;k<=3;k++){
        V row=page+px*(k*.043f)+Y*.003f;
        R.obox(row,px*.016f,Y*.0007f,pz*.078f,Mat(steelBlue,.066));
        for(int i=-4;i<=4;i++)
            R.obox(row+pz*(.0168f*i)+Y*.001f,px*.012f,Y*.0004f,pz*.0047f,Mat(silver,.045));
    }
    R.tube(page-pz*.115f-px*.154f+Y*.01f,page-pz*.115f+px*.103f+Y*.01f,.0067f,Mat(black,.317f),10);
    V board={.173f,.771f,-.487f};
    R.box(board,{.297,.024,.231},Mat(V{.014,.064,.057},.198f),.004f);
    for(int i=-8;i<=8;i++)for(int j:{-1,1}){
        R.box(board+V{.011f*i,.013f,.085f*j},{.005f,.003f,.027f},Mat(brass,.247f));
        R.box(board+V{.103f*j,.013f,.011f*i},{.025f,.003f,.005f},Mat(brass,.303f));
    }
    R.box(board+Y*.024f,{.154,.022,.146},Mat(black,.268f),.003);
    R.box(board+Y*.038f,{.132,.012,.121},Mat(titanium,.549f),.003);
    R.box(board+Y*.045f,{.098,.003,.089},Mat(steelBlue,.461f,ice*.066f));
    for(int i=-3;i<=3;i++)for(int j=-2;j<=2;j++)
        R.box(board+V{.0128f*i,.048,.0157f*j},{.011f,.0018f,.0135f},Mat(V{.032,.083,.138},.34f));
}
void chairScene(Renderer&R){
    const float u=R.t-cue::table;
    float wave=sm(.153f,2.423f,u),back=sm(1.17f,5.774f,u),settle=s(4.52f,8.9f,u);
    float slide=sm(4.38f,6.721f,u);
    V aim=mix(V{.173,.822,-.487},V{-.511,.898,-.699},wave);
    aim=mix(aim,V{0,.976f,-1.71f},back);
    V eye=mix(V{.334,1.083,-.175},V{-.169f,1.14f,.041f},wave);
    eye=mix(eye,V{-.482f,1.66f,1.383f},back)+X*(settle*.536f);
    R.cam(eye,aim,31.5f-8.72f*back-1.831f*settle,.047f*(1-back),19.67f-9.87f*back+6.33f*settle);
    R.bg1={.003,.01,.024};R.bg2={.091,.166,.329};R.cx=.52;R.cy=.319;
    R.exposure=.699f;R.bloom=.316;R.glare=.267f;R.occlusion=.67f;R.background();
    R.light({-1.34,2.81,-.98},gold*1.7,1.29);
    R.light({.6,1.52,-.481},mist*.79f,.925f);
    R.light({-.13,1.25,-.131},ice*.689f,.259f);
    R.light({.731,1.92,-2.71},aqua*1.73f,.921f);
    window(R);table(R);
    for(int k:{-2,-1,1,2}) chair(R,k*.767f,1.542f+.061f*r(814+k));
    chair(R,-.031f*slide,1.521f+slide*.321f,true);
    R.fade=.2f+.8f*s(0,.29f,u);
}
