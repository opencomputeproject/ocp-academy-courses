// Rack budget study. All model coordinates are in metres with +Z toward the front.
constexpr float pitch=.1778f, startY=.123f, frontZ=.47f, trayD=.741f;
const V navy={.024,.055,.088},steel={.141,.190,.228},greenLight={.54,1.44,.11};
const Mat trim(navy,.27), inset(rubber,.095), shell(steel,.302), shine(titanium,.47),dark(black,.185);
float bay(int row){return startY+(row+.5f)*pitch;}
void tray(Renderer& R,int row,V offset,float live,float candidate){
    V center=V{0,bay(row),frontZ}+offset;
    auto pt=[&](float x,float y,float z){return center+V{x,y,z};};
    R.box(pt(0,0,-trayD*.50f),{.440,.168,trayD},shell,.005);
    R.box(pt(0,.083,-.369),{.435,.003,.719},Mat(titanium,.25),.00076f);
    for(float side:{-1.f,1.f}){
        // Slide tracks and inset screws on the enclosure.
        for(float h:{-.051f,.051f}){
            R.box(pt(side*.222,h,-.38),{.007,.018,.647},dark,.001);
            R.box(pt(side*.226,h,-.38),{.003,.008,.637},shine);
            for(int i=0;i<5;++i)bolt(R,pt(side*.228,h,-.083-.143*i),side*X,.004,shell,0);
        }
        for(int i=0;i<18;++i)R.box(pt(side*.2208,.002,-.09-.012*i),{.002,.041,.005},inset);
        for(int i=0;i<7;++i)R.box(pt(side*.129,.085,-.47-.021*i),{.12,.002,.008},inset);
        R.box(pt(side*.145,.0852,-.21),{.110,.001,.074},Mat(silver,.13));
        for(int b=0;b<16;++b)R.box(pt(side*.145-.046+.006*b,.0862,-.200),{.001+.0015*(b%3),.001,.039},dark);
    }
    // Ears, fasteners and handles.
    R.box(pt(0,0,.002),{.482,.169,.024},trim,.004);
    R.box(pt(0,0,.015),{.418,.153,.018},inset,.004);
    for(float side:{-1.f,1.f}){
        float x=side*.224;
        R.box(pt(x,0,.014),{.031,.164,.008},shell,.001);
        for(int g:{-1,1}){
            bolt(R,pt(x,g*.069,.020),Z,.006,shine);
            R.box(pt(x,g*.048,.034),{.014,.013,.043},shine,.003);
        }
        R.box(pt(x,0,.052),{.014,.101,.016},trim,.004);
        R.box(pt(x,0,.061),{.007,.091,.002},Mat(silver,.28));
    }
    // Replaceable modules and drive indicators.
    for(int i=0;i<5;i++){
        float x=-.158+.079*i;
        R.box(pt(x,-.038,.029),{.074,.065,.021},Mat(graph,.23),.002);
        for(int a=0;a<4;a++){
            R.box(pt(x,-.019-.011*a,.0405),{.065,.006,.003},inset);
            R.box(pt(x,-.015-.011*a,.041),{.065,.0018,.003},shell);
        }
        R.box(pt(x,-.059,.041),{.060,.008,.005},inset);
        for(int j=0;j<3;++j){
            float pulse=.35+.65*s(-.62,.1,sinf(5.1*R.t+9*r(676*row+81*i+j*317)));
            V lamp=(j==1?aqua:greenLight)*(live*pulse);
            R.box(pt(x-.023+.009*j,-.059,.044),{.005,.0035,.003},lit(lamp));
            R.dotglow(pt(x-.023+.009*j,-.059,.046),lamp*.48,.005);
        }
    }
    // Real rotors recessed behind grille rails. Lights start after the tray seats.
    for(int i=0;i<4;++i){
        V hub=pt(-.154+i*.080,.036,.026);
        fan(R,hub,.032,7.5f*max(0.f,R.t-(row<2?0.f:row==2?6.70f:row==3?11.54f:23.f))*live+i*.71f,0,.05);
        for(int j:{-1,1})R.box(hub+Y*(j*.018f)+Z*.012f,{.073,.0015,.002},dark);
    }
    R.box(pt(.161,.035,.027),{.067,.068,.009},trim,.002);
    R.box(pt(.161,.048,.032),{.051,.021,.006},inset,.001);
    for(int i=0;i<2;i++){
        V p=pt(.149+i*.024,.048,.036);
        R.box(p,{.021,.016,.003},shell);
        R.box(p+Z*.002f,{.016,.011,.003},inset);
    }
    V accent=(row<2?aqua:greenLight)*live+gold*(candidate*.84f);
    R.box(pt(.161,.020,.033),{.055,.007,.003},lit(accent));
    R.dotglow(pt(.161,.020,.035),accent*.37,.014);
    R.box(pt(0,-.0008,.039),{.393,.0035,.003},lit(accent*.87f+mist*.028f));
}
void rack(Renderer&R,float reveal){
    // Open frame with 8 equal bays, cable guides, rear connectors and individual rails.
    for(int j=0;j<2;++j){
        float y=j?startY+8*pitch+.027:.087;
        R.box({0,y,-.025},{.609,.061,1.055},trim,.009);
        R.box({0,y,.504},{.575,.040,.015},shell,.003f);
        R.box({0,y,.514},{.520,.024,.010},dark,.002);
        for(int g=0;g<21;++g)R.box({-.242+.005*g,y,.521},{.003,.015,.001},g%3?shine:shell);
        R.box({.157,y,.521},{.146,.005,.002},lit(greenLight*.64));
        if(j)for(int g=0;g<14;g++)R.box({0,y+.031,-.459+.038*g},{.412,.003,.018},dark);
    }
    R.box({0,.832,-.462},{.482,1.47,.027},inset);
    for(int row=0;row<8;++row){
        float y=bay(row);
        R.box({0,y,-.44},{.46,.151,.018},trim,.003);
        R.box({0,y,-.422},{.283,.116,.012},inset);
        for(int k=0;k<11;k++)R.box({0,y-.049+.0098*k,-.412},{.268,.004,.006},Mat(navy,.18));
        R.box({-.183,y,-.41},{.035,.065,.044},Mat(steel,.18));
        R.box({-.183,y,-.383},{.021,.043,.013},Mat(copper,.17));
    }
    for(int side:{-1,1}){
        float x=.272f*side;
        for(float z:{-.49f,.452f}){
            R.rod({x,.029,z},Y,.033,.045,dark);
            R.rod({x,.054,z},Y,.021,.026,shine);
            R.box({x,.833,z},{.059,1.464,.075},shell,.005);
            R.box({x+.029f*side,.833,z},{.009,1.413,.044},trim,.002);
            R.box({x+.035f*side,.833,z},{.002,1.42,.003},lit(mist*.18));
            for(int j=0;j<32;j++){
                float y=startY+(j+.5f)*pitch*.25f;
                R.box({x,y,z+.0378f},{.013,.019,.004},inset);
                R.box({x+.0345f*side,y,z},{.002,.013,.012},inset);
            }
        }
        // The rear harness loops around the rear jamb, leaving the opening unobstructed.
        for(int n=0;n<4;++n){
            float y=bay(n),z=-.35f+.014f*n;
            V a={side*.154f,y,-.481f},d={side*.309f,y+.094f,z};
            Track loop(a);
            loop.curve(a-Z*.086f,{side*.355f,y+.008f,-.559f},d,18);
            loop.go({d.x,1.526f,z});
            V sheath=n%2?V{.008,.066,.153}:V{.025,.13,.225};
            R.cable(loop.pts,.005f,Mat(sheath,.22),9);
        }
        // A recessed, bundled cable run and lightly open right side for depth.
        R.box({x,.833,-.341},{.043,1.442,.170},trim,.004);
        for(int c=0;c<4;c++){
            float z=-.386+c*.031f;
            R.rod({x+.026f*side,.828,z},Y,.008,1.409,Mat(c%2?navy:steel,.28));
        }
        for(int j=0;j<8;++j){
            float y=bay(j);
            R.box({x+.034f*side,y,-.34},{.022,.018,.159},dark,.003);
            R.box({x-.035f*side,y-.074,.001},{.034,.019,.898},shell,.002);
            R.box({x-.013f*side,y-.074,.003},{.009,.012,.816},dark);
            R.box({x-.020f*side,y-.074,.01},{.010,.005,.813},shine);
            R.box({x,y-.074,.004},{.031,.024,.879},trim,.004);
            for(float z:{-.18f,.34f})bolt(R,V{x+.0165f*side,y-.074,z},X*side,.007,shine,0);
            if(j>=4 && reveal>0){
                float q=reveal*sat((reveal*1.6f)-.18f*(j-4));
                V c=greenLight*q*.56f;
                // Empty-bay guides remain visible when the fifth chassis is held back.
                V p={x-.017f*side,y,.495};
                R.line(p-Y*.054f,p+Y*.054f,c,.004);
                R.line(p-Y*.054f,p-Y*.054f-X*.043f*side,c,.004);
                R.line(p+Y*.054f,p+Y*.054f-X*.043f*side,c,.004);
                R.line({x-.056f*side,y-.075,.432},{x-.056f*side,y-.075,-.35},c*.35,.003);
            }
        }
    }
}
void lift(Renderer&R,float level,float z,float amber){
    float top=level-.086f;
    R.box({0,top-.014,z},{.494,.028,.755},shell,.004);
    for(int i=-6;i<7;++i){
        R.rod({0,top-.003,z+i*.055f},X,.004,.448,Mat(metal,.29),10);
    }
    R.box({0,.092,z},{.466,.043,.717},trim,.008);
    for(int g:{-1,1}){
        float x=.204*g;
        for(int h:{-1,1}){
            V pt={x,.032,z+.290f*h};
            R.rod(pt,X,.031,.035,dark);
            R.rod(pt+X*(.017f*g),X,.016,.009,shine);
            R.box(pt+Y*.036f,{.039,.034,.048},shell,.003);
        }
        // Two fixed-length scissor stages. The sliding feet move as the table rises.
        float rise=(top-.152f)*.5f;
        float half=sqrtf(sq(.546f)-sq(rise))*.5f;
        for(int j=0;j<2;++j){
            float y=.122+j*rise;
            for(int h:{-1,1}){
                V p={x+h*.012f,y,z+h*half};
                V q={p.x,y+rise,z-h*half};
                R.obox((p+q)*.5f,X*.009f,unit(cross(X,q-p))*.013f,(q-p)*.5f,shine,.003);
                R.rod(p,X,.014,.041,trim);
                if(j)R.rod(q,X,.014,.041,trim);
            }
            R.rod({x,y+.5f*rise,z},X,.019,.064,trim);
            bolt(R,V{x+g*.032f,y+.5f*rise,z},X*g,.013f,shine,0);
        }
        R.box({x*1.21f,top-.014f,z},{.005,.009,.714},lit(mix(mist*.17f,gold,amber)));
    }
    R.box({0,top-.014,z+.379f},{.451,.011,.004},lit(mix(mist*.15f,gold,amber)));
}
void Renderer::mainScene(){
    t=min(t,decision_start);
    float turn=sm(.06f,7.95f,t),tiltDown=sm(7.8f,14.f,t),settle=sm(13.0f,18.82f,t);
    float yaw=.465f+.202f*turn-.35f*tiltDown+.566f*settle;
    float dist=5.62f+.115f*turn-.62f*tiltDown+1.76f*settle;
    float pitchCam=.168f-.057f*turn+.124f*tiltDown-.091f*settle;
    V target={0,.797f,.132f+.142f*turn-.25f*tiltDown+.648f*settle};
    V view={sinf(yaw)*cosf(pitchCam),sinf(pitchCam),cosf(yaw)*cosf(pitchCam)};
    cam(target+view*dist,target,21.4f,0,1.0f,0,-.211f-.02f*settle,-.061f+.025f*turn+.032f*tiltDown-.015f*settle);
    bg1=V{.0009,.0022,.006};bg2=V{.037,.086,.15};cx=.27;cy=.42;
    bloom=.28;glare=.30;occlusion=.69;exposure=.87;tint=V{.295,.555,.84};
    background();
    light({1.62,2.23,1.08},mist*.71f,1.12f);
    light({-1.31,1.64,.33},V{.18,.39,1.08},1.32f);
    light({1.39,.85,-.93},aqua*.57f,1.21f);
    light({-.51,.735,1.83},gold*.48f,1.1f);
    studio(*this,O,.58f);
    for(int i=-8;i<=8;i++){
        float j=i*.588;
        box(V{j,.0006,1},{.0023,.001,8},lit(mist*.043f));
        box(V{0,.0006,j},{10,.001,.0023},lit(mist*.043f));
    }
    copyShade=-.877f;
    rack(*this,s(space_start,space_end,t));
    for(int i=0;i<2;i++)tray(*this,i,O,1,0);
    // Trays 3 and 4 ride a wheeled scissor table, then slide into independent bays.
    // The last proposed server never leaves its table or changes any meter.
    for(int j=2;j<=4;++j){
        const bool first=j==2,next=j==4;
        float enter=first?1:next?s(15.7f,18.78f,t):s(8.06f,9.87f,t);
        float seat=next?0: first?sm(3.565f,6.77f,t):sm(9.88f,11.61f,t);
        float leave=next?0:first?s(6.856f,8.051f,t):s(11.74f,13.21f,t);
        float height=first?sm(.10f,3.39f,t):enter;
        float dz=next?1.28f:.835f;
        float h=m(.326f,bay(j),height);
        float tableZ=frontZ+dz-.5f*trayD+(next?1.64f:1.74f)*(1-enter)+(first?1.76f:3.28f)*leave;
        float amber=next?s(17.94f,18.84f,t):0;
        if(enter==0&&seat==0)continue;
        if(leave<1)lift(*this,h,tableZ,amber);
        V offset=V{0,h-bay(j),(1-seat)*(dz+(next?1.64f:1.74f)*(1-enter))};
        float live=next?0:first?s(6.70f,7.22f,t):s(11.54f,11.78f,t);
        tray(*this,j,offset,live,amber);
    }
    reflection(*this,.115f,.524f);
}
