// Coordinates in metres. +X is front-to-rear airflow. +Z faces the cutaway camera.
const V chilly={.018,.78,2.9},hot={2.54,.51,.027},leaf={.55,1.38,.1};
const Mat trim(V{.026,.053,.092},.24),inset(rubber,.085),shell(V{.115,.164,.228},.28),shine(titanium,.36),dark(black,.13);
constexpr float cxUnit=-2.174f;
void stage(Renderer&R,V centre,V offset,float fov,float dx=-.159f){
 R.cam(centre+offset,centre,fov,0,1.45f,0,dx,-.028f);
 R.bg1=V{.0009,.0022,.006};R.bg2=V{.022,.056,.107};R.cx=.29;R.cy=.42;
 R.bloom=.30;R.glare=.22;R.occlusion=.63;R.exposure=.835f;R.tint=V{.29,.51,.83};
 R.background();
 R.light(centre+V{1.62,2.27,1.73},mist*.84f,1.58);
 R.light(centre+V{-1.9,1.84,-.39},V{.18,.39,1.08},1.65);
 R.light(centre+V{-.95,.81,2.28},gold*.44f,1.48);
 R.copyShade=-.88;
}
void tag(Renderer&R,string name,V pt,V color=one){
    auto at=R.project(pt);
    writeAt(R,name,at.x*1920.f/R.W,at.y*1080.f/R.H,color,1,.5f);
}
// Arrows live in the section plane. They mark direction, not air speed or mass flow.
void path(Renderer&R,Track& tr,V col,float reveal,float intensity=1,float speed=1,float width=.028f,float step=.58f){
    if(intensity<.001 || reveal<.001) return;
    V dye=col*intensity;
    for(int i=1;i<tr.pts.size();++i){
        float p=tr.stations[i]/tr.length, q=tr.stations[i-1]/tr.length;
        if(q>=reveal)break;
        V a=tr.pts[i-1],b=p>reveal?tr.loc(reveal):tr.pts[i];
        R.line(a,b,dye*.34f,width,1);
        R.line(a,b,dye*.048f,width*3.2f,1);
    }
    for(int n=0;n<=int(tr.length/step)+1;n++){
        float u=(n+frac(R.t*speed*1.17f))*step/tr.length;
        if(u>reveal || u>1)continue;
        V p=tr.loc(u);
        V d=unit(tr.loc(u+.006f)-tr.loc(u-.006f)),side=unit(cross(d,R.eye-p));
        float f=s(0,.10f,u*tr.length)*s(0,.07f,(reveal-u)*tr.length);
        V c=(dye*1.78f+one*(intensity*.135f))*f;
        for(int sign:{-1,1})R.line(p,p-d*width*3.45f+side*width*sign*2.27f,c,width*.79f,1);
        R.line(p,p-d*width*6.8f,c*.73f,width*.68f,1);
    }
}
void row(Renderer&R,float hotGlow){
    // Three front-to-rear racks. The nearest side opens into the server cross sections.
    for(int j=0;j<3;j++){
        float z=-.737f*j;
        auto pt=[&](float x,float y,float dz){return V{x,y,z+dz};};
        for(int side:{-1,1})for(int edge:{-1,1}){
            R.box(pt(.44+side*.54,1.09,edge*.316),{.042,2.13,.055},shell,.006);
            R.rod(pt(.44+side*.54,.024,edge*.316),Y,.029,.045,shine);
            for(int i=0;i<19;++i)R.box(pt(.44+side*.54,.147+i*.102,edge*.344),{.019,.039,.004},inset);
        }
        for(float y:{.068f,2.137f}){
            R.box(pt(.44,y,0),{1.187,.084,.699},trim,.009);
            R.box(pt(.44,y,.351),{1.1,.022,.009},shell,.002);
        }
        for(int i=0;i<10;i++){
            float y=.209+i*.198f;
            R.box(pt(.44,y,-.079),{1.045,.181,.432},dark,.005);
            R.box(pt(.44,y-.084,.205),{1.055,.017,.24},shell,.003);
            R.box(pt(-.117,y,0),{.087,.181,.57},trim,.007);
            for(int b=0;b<7;++b)R.box(pt(-.164,y-.057+.019*b,0),{.009,.009,.511},inset);
            for(int b=0;b<4;b++){
                V p=pt(-.17,y+.071,.105+.035*b);
                V light=(b%2?leaf:chilly)*(.63f+.36f*sin(5*R.t+i+j+b));
                R.box(p,{.006,.011,.023},lit(light));
            }
            R.box(pt(.956,y,0),{.067,.169,.573},trim,.003);
            if(j)continue;
            // Board and sinks sit between intake and exhaust.
            R.box(pt(.46,y-.065,.229),{.89,.011,.181},Mat(V{.012,.134,.1},.21));
            for(float x:{.262f,.614f}){
                R.box(pt(x,y-.04,.223),{.169,.027,.141},Mat(copper,.25));
                for(int k=0;k<8;++k)
                    R.box(pt(x-.071+.020*k,y+.006,.23),{.012,.09,.129},Mat(metal,.31,hot*hotGlow*.066f));
            }
            for(float x:{.045f,.824f}){
                // Axial fans viewed edge-on, with shafts along the server's +X flow.
                V hub=pt(x,y,.227);
                R.rod(hub,X,.021,.056,trim,14);
                for(int k=0;k<7;++k){
                    V d=spin(Y,X,6.5f*R.t+tau*k/7+i);
                    R.obox(hub+d*.037f,d*.026f,X*.018f,cross(X,d)*.008f,shell);
                }
                for(int g:{-1,1}){
                    R.box(hub+Y*.065f*g,{.055,.009,.132},trim,.002);
                    R.box(hub+Z*.065f*g,{.055,.126,.009},trim,.002);
                    for(int h:{-1,1})bolt(R,hub+V{.012f*h,g*.054f,.069f},Z,.0046f,shine,0);
                }
            }
            for(int k=0;k<5;k++)R.box(pt(.408+k*.024,y-.024,.257),{.012,.065,.079},trim);
        }
    }
}
void exchanger(Renderer&R,V mid,float macro){
    // Horizontal finned coil. Air moves down through the fins, fluid inside the tubes.
    auto pt=[&](float x,float y,float z){return mid+V{x,y,z};};
    int fins=macro?43:25;
    for(int i=0;i<fins;++i){
        float x=(i/float(fins-1)-.5f)*1.02f;
        R.box(pt(x,0,0),{.010,.348,.777},Mat(titanium,.34),.001);
    }
    for(int i=0;i<6;++i){
        float z=-.338f+.132f*i;
        for(float h:{-.095f,.095f})R.rod(pt(0,h,z),X,.027,1.10,Mat(copper,.55),14);
        for(int g:{-1}){
            Track bend(pt(g*.55f,-.095,z));
            bend.curve(pt(g*.685f,-.095,z),pt(g*.685f,.095,z),pt(g*.55,.095,z),12);
            R.cable(bend.pts,.027,Mat(copper,.56));
        }
    }
    for(int side:{-1,1}){
        R.rod(pt(.55f,side*.095f,-.012f),Z,.038f,.765f,Mat(copper,.53f),18);
        if(!macro)R.rod(pt(.55f,side*.095f,-.634f),Z,.038f,.568f,Mat(copper,.47f),18);
    }
    for(int g:{-1,1})R.box(pt(.506*g,0,.391),{.039,.398,.035},shine,.004);
}
void roomUnit(Renderer&R){
    auto pt=[](float x,float y,float z){return V{cxUnit+x,y,z};};
    R.box(pt(0,1.295,-.69),{1.36,2.53,.58},trim,.015);
    for(float y:{.051f,2.528f})R.box(pt(0,y,0),{1.4,.101,1.019},shell,.01);
    for(int g:{-1,1}){
        R.box(pt(.661*g,1.29,.428),{.069,2.42,.068},shell,.005);
        R.box(pt(.684*g,1.72,-.059),{.029,1.51,.93},trim,.006);
    }
    R.box(pt(-.672,.53,0),{.049,.844,.915},trim,.006);
    for(int k=0;k<9;k++)R.box(pt(.663,.18+.076*k,-.021),{.095,.016,.823},shell,.003);
    exchanger(R,pt(0,1.55,0),0);
    fan(R,pt(-.143,.55,.190),.371,5.7f*R.t,1);
    for(int j=0;j<9;++j)R.box(pt(-.143,.26+j*.072,.312),{.798,.011,.017},dark);
    for(int k=0;k<11;++k)R.box(pt(0,2.583,-.418+.08*k),{1.20,.012,.037},trim);
    R.box(pt(-.492,2.53,.512),{.184,.016,.006},lit(leaf));
}
void hall(Renderer&R){
    float t=R.t;
    float u=sm(0,11.35f,t),v=sm(22.3f,25,t);
    // The comparison uses a fixed camera. The only structural change is the aisle enclosure.
    float yaw=t<coil_start?-.56f+.335f*u:-.46f+.22f*v;
    float elev=t<coil_start?.26f-.126f*u:.202f-.069f*v;
    stage(R,V{-.296,1.71,-.56},V{sin(yaw),elev,cos(yaw)}*10.1f,31.3f,-.16f);
    studio(R,O,.56f);
    R.box({-.30,-.081,-.57},{5.6,.159,2.66},trim,.021);
    for(int j=0;j<9;j++)for(int k=0;k<4;k++){
        R.box({-2.788f+.62f*j,.001,-1.554+.647*k},{.615,.013,.642},Mat(V{.051,.085,.125},.16));
    }
    // Shared return plenum. The near side of the ceiling is cut away to reveal the return.
    for(float z:{-1.80f,.421f}){
        R.box({-.30,3.452,z},{5.484,.067,.045},shell,.006);
        R.box({-.248,2.795,z},{2.532,.065,.043},shell,.005);
        for(float x:{-2.997f,2.393f})R.box({x,1.712,z},{.031,3.412,.031},trim,.004);
    }
    R.box({-.248,2.80,-.69},{2.538,.038,2.18},trim,.003);
    for(float z:{-1.78f,-1.04f,-.30f,.40f}){
        R.box({-.30,3.452,z},{5.40,.032,.035},trim);
        R.box({-.32,3.47,z},{4.48,.013,.018},lit(mist*.26f));
    }
    R.box({-.30,3.45,-.69},{5.39,.018,2.18},trim);
    float load=s(absorb_start,absorb_end,t);
    row(R,load);
    roomUnit(R);
    float seal=sm(containment_start,containment_end,t);
    if(seal>.001f){
        // Over-rack extension to the return plenum + glazed hot-aisle end closures.
        float h=.614f*seal;
        R.box({1.005,2.178f+h*.5f,-.688},{.035,h,2.198},shell,.002);
        R.box({1.005,2.173f+h,.443},{.060,.036,.040},shine,.004);
        R.line({1.006,2.177,.455},{1.006,2.18f+h,.455},leaf*.95f,.023);
        float high=2.805f*seal;
        for(float z:{.427f,-1.818f}){
            R.box({2.355f,high*.5f,z},{.058,high,.042},shell);
            R.box({1.687f,high,z},{1.379,.061,.047},shell,.006);
            for(int i=0;i<2;i++){
                float x=1.024f+1.33f*i;
                R.line({x,.053,z+.031f},{x,high,z+.031f},leaf*.31f,.016);
            }
            R.line({1.024f,high+.019f,z+.005f},{2.355f,high+.019f,z+.005f},leaf*.58f,.016);
        }
        R.box({2.356f,high*.5f,-.69},{.017,high,2.194},trim);
    }
    // Air trajectories shown at the open section, with no diagonal travel through walls.
    float z=.564f;
    float supply=s(supply_start,supply_end,t),flow=s(absorb_start,absorb_end,t),ret=s(return_start,return_end,t);
    float mixing=s(26.41f,recirc_end,t)*(1-s(30.27f,31.03f,t));
    float through=s(return_start,return_end,t)*(1-.58f*s(25.40f,27.6f,t)*(1-s(31.26f,34.58f,t)));
    Track coldAir(V{cxUnit,1.342,z});
    coldAir.curve(V{cxUnit,.737,z},V{cxUnit,.403,z},V{-1.501,.403,z}).curve(V{-.816,.403,z},V{-1.12,1.104,z},V{-.48,1.104,z}).go(V{.305,1.104,z});
    float boost=s(resupply_start,resupply_start+.39f,t)*s(resupply_end+.27f,resupply_end-.17f,t);
    path(R,coldAir,chilly,supply,.96f+boost*.56f);
    Track inside(V{.295,1.104,z});
    inside.go({1.48,1.104,z});
    path(R,inside,hot,flow,1);
    for(int g:{-1,1}){
        float y=1.104f+g*.592f;
        Track air(V{-.981f,.627f,z});
        air.curve(V{-.865f,y,z},V{-.758f,y,z},V{-.474f,y,z}).go(V{.29f,y,z});
        path(R,air,chilly,s(4.02f,supply_end,t),.76f+boost*.42f,1,.023f,.514f);
        Track exhaust(V{.29f,y,z});
        exhaust.go(V{1.172f,y,z}).curve(V{1.52f,y,z},V{1.837f,y+.18f,z},V{1.924f,g>0?2.11f:1.525f,z});
        path(R,exhaust,hot,flow,.80f,1,.023f,.51f);
    }
    Track back(V{1.475f,1.104,z});
    back.curve(V{2.018f,1.104,z},V{1.946f,1.87,z},V{1.946f,2.49,z}).curve(V{1.946f,3.095,z},V{1.785f,3.108,z},V{1.088f,3.108,z}).go(V{-1.523f,3.108,z}).curve(V{cxUnit,3.108,z},V{cxUnit,2.906,z},V{cxUnit,2.54,z}).go(V{cxUnit,1.752,z});
    path(R,back,hot,ret,through,1.30f,.032f,.64f);
    if(mixing>0){
        Track bypass(V{1.91,1.894,z});
        bypass.curve(V{1.86,2.56,z},V{1.44,2.49,z},V{.79,2.49,z}).go(V{-.42,2.49,z}).curve(V{-1.224,2.49,z},V{-1.25,1.699,z},V{-.234,1.699,z});
        path(R,bypass,hot,s(26.41f,recirc_end,t),1.53f*(1-s(30.27f,31.03f,t)),.90,.038f,.56f);
    }
    if(t>28.8f){
        V inlet={-.224,1.702,.56};
        V c=mix(hot,chilly,seal);
        R.dotglow(inlet,c*.34f,.195f,1);
        R.rod(inlet,Z,.043,.018,lit(c),20);
        for(int i=0;i<24;i++){
            float a=tau*i/24.f,b=tau*(i+1)/24.f;
            R.line(inlet+(X*cos(a)+Y*sin(a))*.093f,inlet+(X*cos(b)+Y*sin(b))*.093f,c,.012f,1);
        }
    }
    tag(R,"unit",V{cxUnit,-.143,.789},lowText);
    tag(R,"rack",V{.434f,-.143,.789},lowText);
    if(t>=mixing_start)tag(R,"hot",V{1.74f,-.143,.789},sunText);
}
void detail(Renderer&R){
    float u=sm(coil_start,outdoors_start,R.t);
    stage(R,V{0,.14,0},V{-1.45f+2.04f*u,.99f-.47f*u,4.08f},33.5f,-.190f);
    exchanger(R,V{0,.12,0},1);
    for(int side:{-1,1}){
        R.box({side*.879f,.12f,-.15f},{.048,2.65,.078},trim,.004);
        R.box({side*.879f,.12f,.388f},{.039,2.65,.043},shell,.006);
        R.box({side*.879f,.12f,.424f},{.005,2.65,.003},lit(mist*.226f));
    }
    for(int i=-2;i<=2;i++){
        float x=.268f*i;
        Track incoming(V{x,.925,.449});
        incoming.go({x,.324,.449});
        path(R,incoming,hot,1,.98,.83,.017,.3);
        Track leaving(V{x,-.091,.449});
        leaving.go({x,-.655,.449});
        path(R,leaving,chilly,1,.98,.83,.017,.3);
    }
    tag(R,"source",V{0,1.04,.44},sunText);
    tag(R,"bottom",V{0,-.796,.44},iceText);
    for(float g:{-1,1}){
        V p={.55f,.12f+g*.095f,.322f};
        R.rod(p+X*.33f,X,.032,.67f,Mat(copper,.48));
        coupling(R,p+X*.165f,X,.034f,metal,16);
        if(g==1){
            Track transfer(V{-.494f,.214f,.419f});
            transfer.go({1.016f,.214f,.419f});
            path(R,transfer,gold,s(coil_start,coil_end,R.t),.98,1,.012,.262);
        }
    }
}
void rejection(Renderer&R){
    float u=sm(outdoors_start,22.35,R.t);
    stage(R,V{0,1.042,0},V{-3.84f+1.272f*u,2.532f,6.84f},27.4f,-.16f);
    studio(R,O,.46f);
    // A separate outdoor heat-rejection unit. Only energy crosses the cut.
    R.box({0,.13,0},{4.1,.254,2.265},trim,.034);
    for(float x:{-1.288f,1.288f})for(float z:{-.534f,.534f}){
        R.box({x,.53,z},{.112,.51,.109},shine,.008f);
        R.box({x,.298,z},{.232,.052,.227},shell,.007f);
    }
    R.box({0,.979,0},{3.12,.669,1.52},trim,.032);
    for(int i=0;i<46;i++){
        R.box({(i-22.5f)*.064,.989,.77},{.017,.475,.033},shell);
    }
    for(int i=0;i<19;i++)R.box({-1.572f,.989,(i-9)*.07},{.032,.46,.017},shell);
    for(float y:{.708f,1.278f})R.box({0,y,0},{3.235,.083,1.623},shine,.011);
    for(float x:{-.748f,.748f}){
        V p={x,1.349f,0};
        R.rod(p,Y,.612,.091,shell,42);
        R.rod(p+Y*.049f,Y,.565,.016,dark,36);
        for(int j=0;j<8;++j){
            V dir=spin(X,Y,6.43f*R.t+tau*j/8.f);
            R.obox(p+Y*.083f+dir*.298f,dir*.23f,Y*.015f,cross(dir,Y)*.057f,shine,.007f);
        }
        R.rod(p+Y*.109f,Y,.103,.083,trim,22);
        for(int j=-1;j<=1;++j){
            Track up(p+V{j*.291,.164,.019});
            up.curve(p+V{j*.312,.484,.034},p+V{j*.403,.768,-.037},p+V{j*.463,.915,0});
            path(R,up,hot,s(18.82f,20.14f,R.t),.96f,1,.033,.442);
        }
    }
    tag(R,"plant",V{0,-.004,1.176},lowText);
}
void Renderer::mainScene(){
    t=min(t,conditions_start);
    if(t>=coil_start&&t<outdoors_start)detail(*this);
    else if(t>=outdoors_start&&t<22.30f)rejection(*this);
    else hall(*this);
}
