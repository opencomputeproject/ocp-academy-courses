// Compact teaching rack with a rear-service tray. Dimensions are illustrative.
namespace rackmodel {
const V navy={.024,.053,.083},steel={.134,.174,.216},mint={.50,1.06,.10};
const Mat trim(navy,.23),inset(rubber,.105),shell(steel,.24),shine(titanium,.43),
  dark(black,.16),bright(silver,.30),worktop(V{.267,.347,.433},.30);
void frame(Renderer&R){
    // Cabinet, perforated posts, fixed hardware, guide channels and cable managers.
    for(int i:{-1,1}){
        float x=i*.278f;
        for(float z:{-.566f,-.038f}){
            R.rod({x,.022,z},Y,.026,.039,dark);
            R.rod({x,.042,z},Y,.021,.015,shine);
            R.box({x,.400,z},{.052,.645,.068},shell,.004);
            R.box({x+i*.027f,.4,z},{.007,.64,.037},trim,.002);
            R.box({x+i*.031f,.4,z-.016f},{.002,.64,.003},shine);
            for(int j=0;j<24;j++){
                float y=.094f+j*.0265f;
                R.box({x+.031f*i,y,z},{.002,.013,.013},inset);
                R.box({x,y,z+.034f},{.015,.014,.002},inset);
            }
        }
        for(int k=0;k<3;k++){
            float y=.147f+.243f*k;
            R.box({i*.269f,y,-.288f},{.027,.025,.550},trim,.003);
            R.box({i*.272f,y,-.288f},{.027,.011,.444},shell,.002);
        }
        R.box({i*.275f,.395,-.456},{.042,.649,.11},trim,.002);
        for(int c=0;c<4;c++)R.rod({i*.301f,.4,-.492f+c*.024f},Y,.008,.634,Mat(c%2?navy:steel,.18),10);
        for(int j=0;j<4;j++)R.box({i*.301f,.147+j*.168,-.456},{.024,.018,.126},dark,.002);
    }
    for(int top=0;top<=1;top++){
        float h=top?.736f:.065f;
        R.box({0,h,-.299},{.635,.046,.638},trim,.005);
        R.box({0,h,.017},{.586,.034,.023},shell,.004);
        R.box({0,h,.03},{.527,.017,.004},inset);
        for(int g=0;g<23;++g)R.box({-.242f+.005f*g,h,.032},{.002f+g%2*.001f,.012,.001},g%3?shine:shell);
        R.box({.181,h,.033},{.128,.004,.002},lit(mint*.53));
        if(top){
            R.box({0,h+.024,-.296},{.527,.002,.518},shell);
            for(int j=-1;j<2;j++)for(int k=0;k<14;k++)
                R.box({j*.155,h+.025,-.492+k*.017},{.118,.002,.007},inset);
            for(float a:{-.266f,.266f})for(float b:{-.557f,-.037f})bolt(R,V{a,h+.024f,b},Y,.005,shine);
        }
    }
    R.box({0,.402,-.590},{.490,.625,.02},inset);
    for(int i=0;i<2;i++){
        float y=i?.608f:.201f;
        R.box({0,y,-.284},{.473,.194,.552},Mat(V{.050,.081,.114},.216),.007);
        R.box({0,y,-.006},{.489,.18,.018},trim,.003);
        R.box({0,y,.004},{.448,.162,.007},dark,.002);
        for(int j:{-1,1}){
            R.box({j*.231,y,.006},{.023,.164,.008},shell,.002);
            for(int g:{-1,1})bolt(R,V{j*.231,y+g*.067f,.011f},Z,.005f,shine);
            R.box({j*.237f,y,-.277f},{.006,.15,.436},trim,.002);
            for(int v=0;v<16;v++)R.box({j*.241,y,-.126f-.010f*v},{.004,.045,.005},inset);
            for(int g:{-1,1})R.box({j*.244,y+g*.060f,-.299f},{.006,.007,.474},shell,.001f);
        }
        for(int j=0;j<3;j++){
            V hub={-.033f+j*.10f,y,.016};
            fan(R,hub,.041f,1.6f*i+.59f*j,1,.06f);
            for(int g=-2;g<=2;g++)R.box(hub+Y*(g*.013f)+Z*.012f,{.084,.002,.002},dark);
            for(int k:{-1,1})for(int g=0;g<3;g++)R.box(hub+Y*(k*(.051f+g*.009f)),{.086,.004,.004},trim);
        }
        for(int h:{-1,1}){
            R.box({-.146f,y+h*.052f,.011f},{.119,.042,.015},shell,.003);
            for(int j=0;j<5;j++){
                float x=-.188+j*.021;
                R.box({x,y+h*.052f,.019f},{.017,.023,.004},inset,.001);
                R.box({x,y+h*.065f,.020f},{.009,.0025,.002},lit(mist*.3f));
            }
        }
        R.box({-.146,y,.017},{.119,.05,.023},trim,.003);
    }
    R.box({.345f,.407f,-.126f},{.092,.070,.047},trim,.004);
    R.box({.368f,.412f,-.103f},{.034,.032,.03},shine,.002);
}
void tray(Renderer&R,const Layout& v){
    auto p=[&](float x,float y,float z){return V{x,trayY+y,z+v.dz};};
    R.box(p(0,0,-.275),{.433,.161,.549},shell,.004);
    R.box(p(0,.081,-.277),{.431,.003,.527},worktop,.001);
    for(int i:{-1,1}){
        for(int k=0;k<7;k++)R.box(p(i*.106,.083,-.412f-k*.014f),{.142,.001,.007},trim);
        for(int j=0;j<3;j++)bolt(R,p(i*.194,.084,-.065f-j*.202f),Y,.004f,shine);
        // Three nested members, fixed / intermediate / moving.
        R.box({i*.249,trayY,-.276},{.013,.085,.523},trim,.002);
        R.box({i*.239,trayY,-.272f+v.dz*.52f},{.014,.069,.514},shine,.002);
        R.box(p(i*.224,0,-.271),{.017,.049,.506},dark,.003);
        R.box(p(i*.232,0,-.27),{.003,.031,.484},bright,.001);
        for(int j:{-1,1}){
            R.box(p(i*.217,j*.056,-.262),{.003,.011,.460},trim,.001);
            R.box(p(i*.219,j*.056,-.265),{.002,.004,.434},lit(mint*.83f));
            R.box({i*.248,trayY+j*.039f,-.141f+v.dz*.45f},{.005,.009,.220},shine,.001);
        }
        for(int j=0;j<6;j++)bolt(R,p(i*.234f,0,-.047f-j*.086f),i*X,.005f,trim,0);
    }
    // Recessed removable cover on the tray.
    R.box(p(0,.084,-.213),{.367,.003,.28},trim,.001);
    R.box(p(0,.086,-.213),{.357,.003,.27},worktop,.001);
    for(int g=0;g<11;g++)R.box(p(-.09,.088,-.142f-.013f*g),{.110,.002,.006},trim);
    R.box(p(.100,.089,-.198),{.089,.002,.065},bright);
    for(int j=0;j<17;j++)R.box(p(.068+j*.004,.090,-.187f),{j%2?.001f:.002f,.001,.029},inset);
    R.box(p(0,0,.003),{.461,.172,.018},trim,.005);
    R.box(p(0,0,.013),{.409,.137,.007},dark,.003);
    for(int i:{-1,1}){
        R.box(p(i*.216,0,.014),{.023,.159,.008},shell,.002);
        for(int j:{-1,1})bolt(R,p(i*.216,j*.066,.019),Z,.005,shine);
        R.box(p(0,i*.076,.014),{.395,.006,.005},lit(mint*.88f),.001);
    }
    for(int j=-5;j<=5;j++)R.box(p(-.047,j*.011,.019),{.279,.006,.006},shell,.001);
    for(int j:{-1,1}){
        float x=-.047+j*.111;
        R.box(p(x,0,.026),{.02,.065,.025},shine,.003);
        R.box(p(x,0,.036),{.023,.021,.020},shine,.004);
    }
    R.box(p(-.047f,0,.043),{.240,.027,.014},bright,.004);
    R.box(p(-.047f,0,.050),{.193,.014,.002},trim,.001);
    for(int j=0;j<20;j++)R.box(p(-.119f+.0076f*j,0,.051),{.004,.009,.001},shell);
    R.box(p(.15,0,.02),{.080,.114,.011},shell,.002);
    R.box(p(.15,.012,.026),{.057,.045,.012},inset,.003);
    for(int k=0;k<3;k++)R.box(p(.126+.022*k,-.029,.027),{.013,.008,.002},trim);
}
void neighbors(Renderer&R,const Layout& v){
    const float x=v.bundleX(),z=v.bundleZ();
    // Two alternative routes, on the same sockets. The drawing interpolates
    // between layouts only after retraction. A vertical run meets the pull bar.
    V a={-.146f,.608f,.062f},b={x,.488f,z};
    V c={x,.327f,z},d={a.x,.201f,.062f};
    Track center(a);
    center.curve(a+.095f*Z,b+.095f*Y,b,48);
    for(int j=1;j<=20;j++)center.go(mix(b,c,j/20.f));
    center.curve(c-.095f*Y,d+.095f*Z,d,48);
    for(int i=0;i<4;i++){
        float dx=(i-1.5f)*.020f;
        const Mat coat(i%2?V{.92,.29,.023}:V{.98,.385,.028},.115,gold*.115f);
        for(float y:{.608f,.201f}){
            V a={-.146f+dx,y,.029f};
            R.box(a,{.019,.031,.02},shine,.002);
            R.box(a+Z*.015f,{.017,.022,.022},inset,.002);
            R.rod(a+Z*.029f,Z,.009,.018,coat);
            R.rod(a+Z*.029f,Z,.0095,.004,dark);
        }
        vector<V> strand;
        // Keep the four strands separated through the bends.
        int n=int(center.pts.size());
        for(int j=0;j<n;j++){
            V tangent=unit(center.pts[min(n-1,j+1)]-center.pts[max(0,j-1)]);
            V lateral=(j==0||j==n-1)?X:unit(X-tangent*tangent.x);
            strand.push_back(center.pts[j]+lateral*dx);
        }
        R.cable(strand,.0083f,coat,20);
    }
    for(float y:{.357f,.468f}){
        R.box({x,y,z},{.084,.012,.022},dark,.003f);
        R.box({x,y,z+.011f},{.062,.007,.002},Mat(brass,.24),.0008f);
        R.box({x+.030f,y,z+.012f},{.015,.011,.005},shell,.001);
    }
    if(v.warn>0){R.dotglow({x,trayY,z+.012f},gold*(v.warn*.6f),.038f,1);}
}
void tether(Renderer&R,const Layout& v){
    const Mat jacket(V{.007f,.295f,.989f},.153,aqua*(.21f+.47f*v.focusBlue));
    V source={.150f,trayY+.012f,v.dz+.036f};
    R.box(source,{.037,.029,.033},shine,.003);
    R.box(source+Z*.013f,{.033,.028,.027},jacket,.003);
    for(int j=0;j<4;j++)R.rod(source+Z*(.029f+j*.005f),Z,.014f-j*.00075f,.004,jacket);
    V plug={.368f,.412f,-.092f};
    R.box(plug+Z*.014f,{.032,.029,.037},jacket,.003);
    for(int j=0;j<4;j++)R.rod(plug+Z*(.032f+j*.005f),Z,.0135f-j*.00075f,.004,jacket);
    Track lead(source+Z*.045f);
    V bend={.368f,.374f,source.z+.119f};
    lead.curve(source+Z*.153f,bend+Y*.099f,bend,32);
    V anchor=plug+Z*.046f;
    // Solve for the sag of the hanging service loop, holding its length fixed.
    auto loop=[&](float floor){
        Track a(bend);
        V base=V{bend.x,floor,(bend.z+anchor.z)*.5f};
        float half=(bend.z-anchor.z)*.5f;
        a.curve(bend+Y*((floor-bend.y)*.65f),base+Z*(.84f*half),base,40);
        a.curve(base-Z*(.84f*half),anchor+Z*.101f,anchor,40);
        return a;
    };
    float lo=-.06f,hi=.382f;
    for(int j=0;j<18;j++){
        float z=(lo+hi)*.5f;
        if(loop(z).length>.815f)lo=z;else hi=z;
    }
    Track cable=loop((lo+hi)*.5f);
    if(fabsf(cable.length-.815f)>.00001f || lo<.010f)abort();
    for(size_t j=1;j<cable.pts.size();j++)lead.go(cable.pts[j]);
    R.cable(lead.pts,.0095f,jacket,20);
    float scan=s(blue_start,blue_end,v.t);
    if(v.focusBlue>0){
        // One soft glint follows the moving cable from its plug to the anchor.
        for(int j=0;j<16;j++){
            float u=scan-.006f*j;
            if(u<=0)continue;
            V p=lead.loc(u);
            R.dotglow(p,mist*((16-j)*.0145f*v.focusBlue),.016f);
        }
    }
}
}
void Renderer::mainScene(){
    Layout v(t);
    t=v.t;
    const float yaw=.878f,incl=.291f;
    V center={0,.407f,.016f},view={sinf(yaw)*cosf(incl),sinf(incl),cosf(yaw)*cosf(incl)};
    cam(center+view*3.34f,center,22.2f,0,.48f,0,-.194f,-.002f);
    bg1=V{.0009,.0022,.006};bg2=V{.038,.080,.144};cx=.295;cy=.405;
    bloom=.242;glare=.26;occlusion=.69;exposure=.82;tint=V{.295,.555,.84};
    background();
    light({1.46,2.13,1.08},mist*.66f,1.12f);
    light({-1.31,1.64,.33},V{.18,.39,1.08},1.32f);
    light({1.39,.85,-.93},aqua*.48f,1.21f);
    light({-.51,.735,1.83},gold*.51f,1.1f);
    studio(*this,V{0,0,-.26f},.56f);
    for(int i=-8;i<=8;i++){
        float j=i*.541f;
        box(V{j,.0006,1},{.0023,.001,8},lit(mist*.043f));
        box(V{0,.0006,j},{10,.001,.0023},lit(mist*.043f));
    }
    copyShade=-.873f;
    rackmodel::frame(*this);
    rackmodel::tray(*this,v);
    rackmodel::neighbors(*this,v);
    rackmodel::tether(*this,v);
    reflection(*this,.102f,.038f);
}
