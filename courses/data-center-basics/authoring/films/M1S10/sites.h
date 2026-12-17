// Equal-footing site studies. Each miniature has its own slab and no routes
// join them. Spoken cues illuminate the choices independently.
const V glass={.012,.103,.18},plate={.037,.088,.143},lumen={.22,.76,1.15};
void island(Renderer&f,V p,float highlight){
    f.box(p-Y*.167f,{2.95,.218,2.43},Mat(plate,.453),.048);
    f.box(p-Y*.087f,{2.961,.036,2.441},lit(mix(lumen*.43f,leaf*.95f,highlight)),.012);
    f.box(p-Y*.04f,{2.963,.08,2.443},Mat(graph,.075),.026);
    f.line(p+V{-1.347,-.09,1.225},p+V{1.347,-.09,1.225},mix(lumen,leaf,highlight)*(.4f+.8f*highlight),.021f);
    for(int j:{-1,1}){
        f.line(p+V{1.481f*j,-.09,1.13},p+V{1.481f*j,-.09,-1.13},mix(lumen,leaf,highlight)*(.4f+.75f*highlight),.021f);
    }
}
void building(Renderer&f,V p,float w,float d,float h,int nx,int ny,float litLevel){
    f.box(p+Y*(.5f*h),V{w,h,d},Mat(plate,.241),.026f);
    for(int j:{-1,1}){
        for(int side=0;side<2;side++){
            V hAxis=side?Z:X,toward=side?X:Z;
            float span=side?d:w,offset=side?w:d;
            int count=side?max(2,int(nx*d/w)):nx;
            V center=p+toward*(offset*.5f+.007f)*j;
            for(int y=0;y<ny;y++){
                V row=center+Y*(.097f+(h-.135f)*(y+.5f)/ny);
                for(int x=0;x<count;x++){
                    float k=r(5+y*7+x*31+side*3);
                    V spot=row+hAxis*((x+.5f-.5f*count)*span/count);
                    V emission=(k>.76f?gold*.46f:lumen)*(.25f+.57f*k)*litLevel;
                    f.panel(spot,hAxis*(.386f*span/count),Y*(.339f*(h-.135f)/ny),Mat(glass,.23f,emission));
                }
                if(ny>3)f.line(row-Y*(.48f*(h-.135f)/ny)-hAxis*span*.5f,row-Y*(.48f*(h-.135f)/ny)+hAxis*span*.5f,mist*.17f,.006f);
            }
        }
    }
    f.box(p+Y*h,V{w+.058f,.062f,d+.058f},Mat(metal,.36f),.015f);
    f.box(p+Y*(h+.034f),V{w-.071f,.046f,d-.071f},Mat(steelBlue,.25f),.018f);
}
void miniPlant(Renderer&f,V p,float shine){
    for(int i=0;i<3;i++){
        V u=p+V{.802f*(i-1),0,-.285f};
        building(f,u,.673f,1.335f,.84f,4,2,shine);
        for(int j=-2;j<=2;j++){
            V q=u+Z*(.239f*j)+Y*.966f;
            f.box(q,V{.52,.107,.216},Mat(silver,.227),.013f);
            for(int a:{-1,1}){
                V fan=q+X*(a*.117f)+Y*.057f;
                f.rod(fan,Y,.092f,.011f,Mat(rubber,.12f),16);
                f.rod(fan+Y*.014f,Y,.041f,.017f,Mat(metal,.21f),12);
            }
        }
        V front=u+Z*.902f;
        f.box(front+Y*.13f,{.64,.26,.313},Mat(steelBlue,.15f),.008f);
        for(int j=0;j<5;j++){
            V a=front+Z*.158f-X*(.223f-.11f*j);
            f.line(a+Y*.065f,a+Y*.182f,leaf*shine,.018f);
        }
        if(i){
            Track tr(u-X*.802f+Y*.951f);
            tr.curve(u+V{-.85,.0+1.94,0},u+V{.05,1.94,0},u+Y*.951f);
            pipe(f,tr,.020f,ice,shine*.77f,f.t*.26f);
        }
    }
}
void company(Renderer&f,V p,float shine){
    building(f,p+V{-.51,0,-.21},.951f,1.082f,2.22f,5,9,shine);
    building(f,p+V{.535,0,-.27},.808f,.93f,1.59f,4,6,shine);
    building(f,p+V{.35,0,.59},1.488f,.65f,.536f,8,2,shine);
    for(int i:{-1,1}){
        V q=p+V{-.54f+.216f*i,2.342,-.317};
        f.box(q,{.304,.215,.425},Mat(metal,.16f),.016f);
        for(int j=0;j<3;j++)f.box(q+V{0,.072f-.051f*j,.216},V{.254,.024,.015},Mat(graph,.14f));
    }
    f.rod(p+V{-.738,2.538,-.436},Y,.019f,.43f,Mat(silver),10);
    f.dotglow(p+V{-.738,2.76,-.436},amber*2.f,.058);
}
void wireless(Renderer&f,V p,float shine){
    p-=X*.27f;
    auto strut=[&](float y,int a){float k=.411f-.153f*y;return p+V{cosf(a*2.0944f)*k,y,sinf(a*2.0944f)*k};};
    for(int j=0;j<3;j++){
        for(int i=0;i<5;i++){
            float y=i*.391f;
            V lo=strut(y,j),hi=strut(y+.391f,j),other=strut(y,j+1),crossed=strut(y+.391f,j+1);
            f.tube(lo,hi,.034f,Mat(silver,.31),8);
            f.tube(lo,other,.027f,Mat(titanium,.33f),8);
            f.tube(lo,crossed,.015f,Mat(metal,.39f),8);
            f.tube(hi,other,.015f,Mat(metal,.39f),8);
        }
    }
    f.rod(p+Y*2.14f,Y,.044f,.873f,Mat(silver),12);
    f.rod(p+Y*2.501f,Y,.065f,.109f,lit(amber),12);
    f.dotglow(p+Y*2.575f,amber*2.1f,.085f);
    for(int j:{-1,1}){
        f.rod(p+V{.135f*j,2.119,0},X,.027f,.29f,Mat(metal),10);
        f.box(p+V{.285f*j,2.12,0},V{.124,.631,.183},Mat(silver,.23f),.018f);
        for(int k=0;k<3;k++){
            float rad=.24f+k*.154f;
            for(int i=0;i<12;i++){
                float a=(i-6)*.111f;
                auto pt=[&](float theta){return p+V{j*(.319f+cosf(theta)*rad),2.142f+sinf(theta)*rad,.1};};
                f.line(pt(a),pt(a+.111f),ice*shine*1.27f,.034f);
            }
        }
    }
    building(f,p+V{1.032,0,.375},.681,.926,.591,4,2,shine);
}
void factorySite(Renderer&f,V p,float shine){
    V origin=p+V{-.095,0,.071};
    building(f,origin,2.084f,1.474f,.704f,9,2,shine);
    for(int i=0;i<3;i++){
        V lo=origin+V{-.965f+i*.667f,.767,0},hi=lo+V{.628,.364,0};
        f.obox((lo+hi)*.5f,(hi-lo)*.54f,V{-.026,.059,0},Z*.774f,Mat(silver,.279),.016);
        f.box(hi-Y*.163f,{.034,.348,1.473},Mat(plate,.16f));
        for(int j:{-1,1}){
            V front=lo+Z*(.731f*j);
            f.face(front,front+X*.627f,hi+Z*(.731f*j),front,Mat(metal,.244f));
        }
    }
    for(int i=0;i<2;i++){
        float height=1.93f-i*.412f;
        V pos=p+V{.596f+i*.45f,0,-.75};
        f.tube(pos,pos+Y*height,.163f,Mat(silver,.25),18,true,.112);
        for(int j=0;j<2;j++)f.rod(pos+Y*(height-.134f-.21f*j),Y,.125f,.103f,Mat(oxide,.14f,amber*.148f),18);
        f.rod(pos+Y*height,Y,.11f,.043f,Mat(graph,.22),18);
    }
    for(int i=0;i<3;i++){
        f.box(origin+V{.452f*(i-1),.19,.765},V{.345,.373,.085},Mat(metal,.44f),.013f);
        for(int j=0;j<4;j++)f.box(origin+V{.452f*(i-1),.071f+.081f*j,.812},V{.309,.021,.015},Mat(graph));
    }
}
void examples(Renderer&f){
    using namespace clocked;
    float t=f.t;
    if(t<40.95f){
        float k=sm(aicc-.58,41.39,t);
        V focus=Y*1.283f;
        f.cam(focus+orbit(-.79f+1.18f*k,.18f+.088f*k)*m(6.16f,6.69f,k),focus,33,0,1.78f,0,.202f,.014f);
        lightBox(f,focus,1.61f,true);
        floorGrid(f,12,.70f);
        f.copyShade=.82f;
        island(f,Y*.292f,.6f);
        chassis(f,Y*.292f,0,.83f,true);
        copyLine(f,"ai",aicc-.33f,40.95,.374,.066f,one,.424f,.259f);
        copyLine(f,"word",aicc-.12f,40.95,.467,.055f,one,.424f,.259f);
        copyLine(f,"modular",39.23f,40.95,.604,.049f,mint,.424f,.259f);
        return;
    }
    float move=sm(40.68f,47.35f,t);
    float settle=sm(47.25f,50.43f,t);
    V aim=Y*.904f;
    float distance=m(14.48f,13.49f,move)+settle*.55f;
    f.cam(aim+orbit(-.103f+.162f*move-.059f*settle,.378f-.132f*move+.093f*settle)*distance,aim,35,0,1.2f,0,0,-.035f);
    lightBox(f,aim,3.97f);
    f.bg1=midnight*.32f;f.bg2=V{.017,.043,.08};f.background();
    f.bloom=.314f;
    for(int i=0;i<4;i++){
        float starts[]={42.34f,42.92f,43.66f,44.8f};
        float go=sm(40.94f+.121f*i,41.792f+.121f*i,t);
        float on=s(starts[i]-.165f,starts[i]+.15f,t);
        float pulse=on*s(starts[i]+1.052f,starts[i]+.31f,t);
        float highlight=on*.485f+.515f*pulse;
        V p=V{(i-1.5f)*3.471f,-6.5f*(1-go)+.171f*pulse,0};
        island(f,p,highlight);
        float glow=.402f+.197f*on+.621f*pulse;
        switch(i){
            case 0:miniPlant(f,p,glow);break;
            case 1:company(f,p,glow);break;
            case 2:wireless(f,p,glow);break;
            case 3:factorySite(f,p,glow);break;
        }
        float x=f.project(V{p.x,0,0}).x/f.W;
        copyLine(f,"site"+to_string(i),41.56f+.11f*i,60,.714f,.056f,mix(snow,mint,pulse),.196f,x);
    }
    copyLine(f,"continuum",40.64f,48.14f,.112f,.071f,one);
    copyLine(f,"choose",48.17f,60,.112f,.071f,one);
    copyLine(f,"criteria",49.96f,60,.861f,.053f,mint,.908f);
}
