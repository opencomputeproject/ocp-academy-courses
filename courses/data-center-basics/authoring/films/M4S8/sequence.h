// Coordinates in metres. +X is front-to-rear airflow. +Z faces the cutaway camera.
const V chilly={.018,.78,2.9},hot={2.54,.51,.027},leaf={.55,1.38,.1};
const Mat trim(V{.026,.053,.092},.24),inset(rubber,.085),shell(V{.115,.164,.228},.28),shine(titanium,.36),dark(black,.13);
// Rack, upper inlet and air path drawing adapted from the M2S11 course source.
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
void row(Renderer&R,float hotGlow,bool cutaway){
    // Three front-to-rear racks. The nearest side opens into the server cross sections.
    for(int j=-1;j<=1;j++){
        if(cutaway&&j!=0)continue;
        float z=.737f*j;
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
            if(!cutaway)continue;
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
// The model opens to the same side section used in M2S11. The physical inlet
// remains 1.702 metres above the floor in all views including the callback.
void probe(Renderer&R,V p,V tint,float radius,float amount,float pulse){
    if(amount<=.001f)return;
    R.rod(p,-X,.028,.029,shine,20);
    R.rod(p-X*.016,-X,.019,.006,lit(tint*.6f),18);
    p-=X*.022;
    R.dotglow(p,tint*(.37f*amount),radius*2.0f,1);
    R.dotglow(p,tint*(1.54f*amount),radius*.495f,1);
    for(int i=0;i<38;i++){
        auto at=[&](float a){return p+(R.rt*cosf(a)+R.up*sinf(a))*radius;};
        R.line(at(tau*i/38.f),at(tau*(i+1)/38.f),tint*(amount*.86f),radius*.128f,1);
        if(pulse>0){
            auto pul=[&](float a){return p+(R.rt*cosf(a)+R.up*sinf(a))*radius*(1.f+pulse*.94f);};
            R.line(pul(tau*i/38.f),pul(tau*(i+1)/38.f),tint*(amount*.42f*(1-pulse)),radius*.082f,1);
        }
    }
}
void footprint(Renderer&R,float width,float length){
    studio(R,V{.44,0,0},.35f);
    R.box({.44,-.043,0},{length,.085,width},trim,.013);
    for(int j:{-1,1})R.box({.44,-.019,j*(width*.5f-.006f)},{length-.048,.007,.009},shine,.002);
}
void banks(Renderer&R){
   float t=R.t;
   float u=sm(.06f,look+.40f,t);
   float yaw=m(-.985f,-1.570796f,u),elev=m(.248f,.024f,u);
   stage(R,V{.44,m(1.078f,1.297f,u),0},V{sin(yaw),elev,cos(yaw)}*8.18f,22.6f,-.211f);
   footprint(R,2.41,1.43);
   row(R,.1f,false);
   // Cabling and closed side enclosure on the outside rack.
   R.box({.44,1.093,1.086},{1.07,2.03,.024},trim,.004);
   R.box({.44,1.10,1.103},{.921,1.862,.009},Mat(V{.025,.039,.066},.12),.003);
   for(int i=0;i<6;i++)
      R.box({.44,.29f+.038f*i,1.111},{.622,.014,.011},inset,.003);
   for(int i:{-1,1})for(int k:{-1,1})
      bolt(R,V{.44f+.482f*i,1.1f+.96f*k,1.106f},Z,.012f,shine,1);
   for(int side:{-1,1}){
       for(int i=0;i<10;i++){
           for(int rack=-1;rack<=1;rack++){
                V p={-.166f,.209f+.198f*i,.257f*side+.737f*rack};
                R.box(p,{.023,.141,.046},shell,.005);
                for(int edge:{-1,1})bolt(R,p+X*(-.013f)+Y*(edge*.047f),-X,.009f,shine,1);
           }
       }
   }
   float reveal=s(look-.32f,look+.45f,t),progress=rise(t);
   V amber=mix(chilly,hot,s(.06f,.63f,progress));
   for(int j=-1;j<=1;j++){
      V p={-.194f,1.702f,.737f*j};
      V c=j==0?amber:j==-1?chilly:V{.017,2.15,1.19};
      float b=j==0?1.f:(1-.29f*s(questions-.19f,questions+.43f,t));
      auto a=R.project({-.198f,2.18f,.737f*j});
      float x=a.x*1920.f/R.W;
      writeAt(R,j==0?"rackB":j==1?"rackC":"rackA",x,82,one,reveal*b,.5);
      int temp=j==0?int(temperature(progress)+.5f):j<0?21:23;
      writeAt(R,"deg"+to_string(temp),x,145,j==0?mix(iceText,sunText,s(.06f,.63f,progress)):j<0?iceText:tealText,reveal*b,.5);
      float pulse=t<questions?0:frac((t-questions)*.70f);
      probe(R,p,c,.074f,b*reveal,j==0?pulse:0);
      if(t>confirm&&j==0){
          float q=s(confirm,confirm+.7f,t);
          V other=p+Z*.156f-X*.3f*(1-q);
          probe(R,other,amber,.052f,q,0);
      }
   }
}
void side(Renderer&R,bool fixed){
    float t=R.t;
    float q=fixed?1:sm(airCheck,airCheck+2.1f,t);
    float yaw=m(-.812f,-.25f,q);
    stage(R,V{.44,1.47,0},V{sinf(yaw),.114f,cosf(yaw)}*8.55f,26.6f,fixed?-.241f:-.213f);
    footprint(R,.947,2.91);
    row(R,1,true);
    // Ceiling above the rack spans the containment gap. Warm air can rise
    // through the return on the right, outside the ceiling section.
    R.box({.44,2.83,0},{1.195,.057,.786},shell,.008);
    R.box({.44,2.813,.389},{1.15,.024,.020},shine,.002);
    constexpr float z=.414f;
    if(fixed){
        R.box({1.003,2.489,0},{.035,.626,.754},shell,.004);
        R.box({1.003,2.489,.382},{.048,.634,.03},shine,.004);
        R.line({1.003,2.178,.405},{1.003,2.797,.405},leaf,.022);
    }
    {
        R.box({1.75,1.41,-.375},{.052,2.813,.042},shell,.004);
        R.box({1.75,1.41,0},{.033,2.81,.733},trim,.007);
        R.box({1.75,1.41,.375},{.052,2.813,.042},shell,.004);
    }
    float ramp=fixed?1:s(airCheck,airCheck+.63f,t);
    for(int k=0;k<3;k++){
        float y=1.702f-.594f*k;
        Track fresh(V{-.945f,y-.14f,z});
        fresh.curve({-.75f,y-.14f,z},{-.62f,y,z},{-.25f,y,z}).go({.292f,y,z});
        path(R,fresh,chilly,ramp,k?1:.87f,.9f,.025f,.405);
        Track warm(V{.29f,y,z});
        warm.go({1.12f,y,z}).curve({1.39f,y,z},{1.46f,y+.12f,z},{1.46f,y+.594f,z});
        path(R,warm,hot,ramp,.82f,.9f,.025f,.405);
    }
    Track returnAir(V{1.46,2.296,z});
    returnAir.go({1.46,2.888,z});
    path(R,returnAir,hot,ramp,fixed?1:.52f,.9f,.026,.39);
    if(!fixed){
        Track leak(V{1.46,2.296,z});
        leak.curve({1.46,2.475,z},{1.177,2.479,z},{.91,2.479,z}).go({-.357,2.479,z});
        leak.curve({-.925,2.479,z},{-.866,1.702,z},{-.224,1.702,z});
        path(R,leak,hot,s(exhaust-.3f,crossed-.3f,t),1.29f,.98,.033f,.47f);
    }
    V inlet={-.203,1.702,z};
    probe(R,inlet,fixed?chilly:hot,.093f,1,0);
    tag(R,fixed?"closed":"open",V{.44,3.05,.38},fixed?limeText:sunText);
    tag(R,"front",V{-.51,-.118,.44},iceText);
    tag(R,"rackB",V{.45,-.118,.44},one);
    tag(R,"rear",V{1.40,-.118,.44},sunText);
    auto pos=R.project(inlet);
    writeAt(R,fixed?"temp22":"temp29",pos.x*1920.f/R.W-m(169.f,47.f,q),pos.y*1080.f/R.H+99,fixed?iceText:sunText,1,1);
}
void Renderer::mainScene(){
    if(t>=callback){t=callback;side(*this,true);}
    else if(t>=airCheck){t=min(t,question);side(*this,false);}
    else banks(*this);
}
