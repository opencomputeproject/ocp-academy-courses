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
