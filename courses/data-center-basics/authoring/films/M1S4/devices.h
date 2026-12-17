// The home laptop and site equipment are separated by the internet path. Their screen
// details use emissive geometry in the same 3D coordinate frame.
void page(Renderer &f,V p,float w,float h,bool open){
    V paper={.92,.979,1.0},navy={.011,.044,.086};
    f.box(p,V{w,h,.015},Mat(paper,.03f,paper*.46f),.006f);
    auto print=[&](float x,float y,float a,float b,V col) {
        f.panel(p+V{x*w,y*h,.012f},X*(a*w*.5f),Y*(b*h*.5f),lit(col));
    };
    if(!open){
        print(.374,.406,.25,.188,ice*.37f);
        V right=p+V{.5f*w,.50f*h,.015f};
        f.flat(right,right-X*w*.25f,right-Y*h*.188f,right,navy);
        print(-.129,.211,.505,.057,navy);
        for(int i=0;i<5;i++)print(i==4?-.15:0,.068f-i*.109f,i==4?.46:.76,.029f,i==4?leaf*.71f:glass);
    }else{
        print(-.087,.378,.661,.055,navy);
        for(int i=0;i<3;i++)print(i==2?-.111:0,.276f-.054f*i,i==2?.615:.834,.016f,glass);
        print(0,-.044,.83,.287,V{.347,.57,.78});
        for(int i=0;i<9;i++){
            float a=.061f+.016f*i+.034f*sinf(i*1.71f);
            V position=p+V{(-.334f+.0835f*i)*w,(-.15f+.5f*a)*h,.018f};
            f.panel(position,X*.027f*w,Y*(.5f*a*h),lit(i>=6?V{.099,.43,.022}:navy));
        }
        for(int i=0;i<4;i++)print(i==3?-.135:0,-.252f-i*.046f,i==3?.562:.834,.016f,glass);
    }
}
void laptop(Renderer&f,V p){
    float t=f.t;
    bool opened=t>=11.48f;
    V desk=p+Y*.096f+Z*.056f;
    f.box(desk,V{2.38,.133,1.625},Mat(titanium,.47f),.043f);
    f.box(desk-Y*.059f,V{2.32,.057,1.53},Mat(steelBlue,.34f),.023f);
    V keys=desk+Y*.068f-Z*.205f;
    f.box(keys,{2.182,.013,.812},Mat(graph,.27f),.005f);
    for(int r=0;r<5;r++)for(int i=-7;i<=7;i++){
        if(r==4&&abs(i)<3&&i!=0)continue;
        V center=keys+X*(.143f*i)+Z*(.152f*(r-2))+Y*.014f;
        f.box(center,V{r==4&&i==0?.697:.126,.034,.124},Mat(black,.134f),.007f);
        f.box(center+Y*.018f+Z*.021f,V{.036,.003,.008},lit(mist*.286f));
    }
    f.box(desk+Z*.491f+Y*.07f,V{.862,.009,.433},Mat(steelBlue,.16f));
    f.box(desk+Z*.491f+Y*.075f,V{.85,.008,.421},Mat(titanium,.29f));
    for(int j:{-1,1})f.rod(desk+X*(j*.798f)-Z*.689f+Y*.084f,X,.061f,.416f,Mat(black,.259f));
    V screen=p+V{0,.90,-.654};
    f.box(screen,{2.39,1.474,.103},Mat(metal,.459f),.027f);
    f.box(screen+Z*.048f,{2.342,1.43,.032},Mat(rubber,.156f),.015f);
    V face=screen+Z*.071f;
    f.panel(face,X*1.123f,Y*.654f,Mat(steelBlue,.036f,V{.002,.012,.035}));
    f.rod(face+Y*.688f,Z,.012,.012,lit(ice*.58f),14);
    f.box(face+Y*.583f+Z*.009f,V{2.24,.139,.011f},lit(V{.064,.142,.247}));
    for(int i=0;i<3;i++)f.rod(face+V{-1.033f+.082f*i,.582,.018},Z,.018f,.007,lit(i==0?amber:i==1?leaf:ice),18);
    // Two small profile icons represent shared access.
    for(int j=0;j<2;j++){
        V u=face+V{.876f+j*.136f,.581,.021f};
        f.rod(u,Z,.055f,.008f,lit(j?leaf*.54f:ice*.57f),24);
        f.rod(u+Z*.007f+Y*.016f,Z,.0175f,.006f,lit(steelBlue*.62f),16);
        f.rod(u+Z*.007f-Y*.024f,Z,.024f,.006f,lit(steelBlue*.62f),18);
    }
    if(!opened){
        float click=s(1.53,1.69,t)*s(1.96,1.69,t);
        V pos=face-Y*.065f+Z*.042f;
        float k=1-.116f*click;
        page(f,pos,.635f*k,.837f*k,false);
        V cursor=pos+V{.764,-.451,.078}-V{.582,-.391,0}*sm(.43f,1.49f,t);
        if(t<1.98f){
            float z=(1-.167f*click)*.24f;
            V mid=cursor+V{.39,-.58,0}*z;
            f.flat(cursor,cursor+V{.842,-.607,0}*z,mid,cursor+V{.096,-.976,0}*z,leaf*.93f);
            f.line(mid,cursor+V{.598,-.944,0}*z,leaf*1.62f,.016f);
        }
        if(t>1.71f){
            float prog=s(1.71f,2.24f,t);
            for(int k=0;k<32;k++){
                auto ring=[&](float a){return pos+V{cosf(a)*.503f,sinf(a)*.503f,.017f};};
                if(t<2.24f)f.line(ring(k*tau/32),ring((k+1)*tau/32),ice*prog*(1-prog)*4,-4.f);
            }
            for(int k=-1;k<=1;k++)f.dotglow(pos+V{.098f*k,-.484,.021},ice*(.65f+.61f*sinf(5*t-k)),.031);
        }
    }else{
        float reveal=sm(11.45f,11.99f,t);
        f.box(face+V{-.847,-.074,.022},V{.458,1.106,.013},lit(steelBlue*.36f));
        for(int i=0;i<6;i++){
            V a=face+V{-.853,.381f-.146f*i,.044};
            f.box(a,V{.394,.118,.015},lit(i==0?glass*.8f:graph));
            f.box(a+V{-.126,0,.009},V{.052,.066,.004},lit(i==0?leaf:ice*.37f));
            f.box(a+V{.043,0,.009},V{.18,.013,.004},lit(mist*.55f));
        }
        page(f,face+V{.271,-.064,.047},.77f+.05f*reveal,.907f+.151f*reveal,true);
    }
}
void switches(Renderer& f,V p){
    for(int k=0;k<3;k++){
        V u=p+Y*(.253f+.382f*k);
        f.box(u,V{2.077,.357,1.22},Mat(steelBlue,.27f),.021f);
        f.box(u+Z*.612f,V{2.057,.336,.049},Mat(metal,.43f),.011f);
        for(int a:{-1,1}){
            f.box(u+X*(a*1.057f)+Z*.597f,V{.084,.339,.077},Mat(titanium,.441f),.007f);
            for(int j:{-1,1})bolt(f,u+X*(a*1.057f)+Z*.647f+Y*(.114f*j),Z,.019f);
        }
        for(int i=0;i<11;i++){
            V spot=u+V{-.864f+i*.172f,.008,.652};
            f.box(spot,{.145,.164,.047},Mat(black,.16f),.004f);
            f.box(spot+Z*.024f,V{.127,.121,.011},Mat(rubber,.033f));
            for(int j=0;j<6;j++)f.box(spot+V{-.053f+j*.021f,-.052,.034},V{.009,.02,.01},Mat(brass));
            f.box(spot+V{.046,.115,.006},V{.036,.016,.012},lit((i%4?leaf:ice)*(.68f+.39f*sinf(f.t*6+i*k))));
        }
        if(k==0)continue;
        for(int i=0;i<3;i++){
            float x=-.864f+.172f*(i+(k==2?0:5));
            V front=u+V{x,0,.725};
            V color=i==2?leaf:ice;
            f.box(front,V{.124,.138,.183},Mat(black,.18f),.013f);
            f.box(front+Z*.085f,V{.119,.111,.046},Mat(metal,.23f),.007f);
            Track jumper(front+Z*.109f);
            jumper.curve(front+V{0,0,.41},front+V{0,-.383,.41},front+V{0,-.383,.043});
            f.cable(jumper.pts,.023,Mat(glass,.34,color*.3f));
        }
    }
    for(int x=-13;x<=13;x++)f.box(p+V{.061f*x,1.197,.011},V{.031,.01,.57},Mat(black));
}
void processor(Renderer& f,V p){
    V u=p+Y*.432f;
    f.box(u,{2.085,.771,1.463},Mat(steelBlue,.298f),.031f);
    f.box(u+Z*.752f,{2.117,.811,.121},Mat(titanium,.36f),.014f);
    for(int i=-1;i<=1;i++)fan(f,u+V{.635f*i,.018,.831},.277f,f.t*3.28f,1);
    f.box(p+Y*.874f,{2.034,.083,1.395},Mat(V{.009,.079,.066},.182f),.012f);
    V die=p+Y*.983f;
    f.box(die,{.888,.095,.868},Mat(black,.16f),.011);
    f.box(die+Y*.082f,{.722,.094,.718},Mat(brass,.43f),.02);
    f.box(die+Y*.141f,{.632,.042,.638},Mat(metal,.17f,ice*.116f),.014);
    float pulse=s(6.23f,6.88f,f.t)*s(8.6f,8.03f,f.t);
    for(int j:{-1,1}){
        for(int k:{-1,1})f.box(die+V{j*.147f,.169,k*.147f},V{.277,.034,.275},Mat(steelBlue,.34,ice*(.15f+.72f*pulse)),.006);
        for(int i=-9;i<=9;i++){
            V a=die+V{.04f*i,-.026,.419f*j};
            f.box(a,V{.019,.037,.13},Mat(brass));
            f.box(die+V{.42f*j,-.026,.04f*i},V{.138,.037,.019},Mat(brass));
            V b=a+Z*(.23f*j);
            f.line(a,b,ice*(.14f+.56f*pulse),.008);
        }
        for(int k=0;k<4;k++){
            V m=die+V{(.586f+.114f*k)*j,.088f,.003};
            f.box(m,V{.039,.318,1.041},Mat(graph,.19f),.005f);
            f.box(m+Y*.168f,V{.064,.033,1.078},Mat(metal,.319f,leaf*.119f),.006);
            for(int v=0;v<7;v++)f.box(m+V{.023f*j,0,-.411f+.137f*v},V{.019,.159,.097},Mat(rubber,.14f));
        }
    }
    f.dotglow(die+Y*.214f,ice*pulse*.26f,.451f);
}
void arrayStore(Renderer&f,V p){
    f.box(p+Y*.771f,V{2.063,1.454,1.39},Mat(steelBlue,.211f),.044f);
    for(int i:{-1,1})f.box(p+V{i*1.017f,.782,.702},V{.104,1.455,.139},Mat(titanium,.363f),.013f);
    for(int row=0;row<4;row++)for(int col=0;col<4;col++){
        float reading=s(8.23,8.56,f.t)*s(10.16f,9.89f,f.t)*(row==2&&col==1);
        V u=p+V{(col-1.5f)*.472f,.247f+row*.344f,.736f};
        f.box(u,{.444,.306,.125},Mat(metal,.231f,leaf*(.38f*reading)),.014f);
        f.box(u+Z*.062f,{.392,.251,.037},Mat(black,.131f),.009f);
        for(int j=-2;j<=2;j++)f.box(u+V{-.038f,.037f*j,.083},V{.248,.017,.015},Mat(steelBlue,.18f,leaf*reading*.54f));
        f.box(u+V{.149,0,.092},V{.076,.236,.054},Mat(titanium,.267f),.009f);
        V lamp=u+V{.147,.071,.127};
        f.box(lamp,V{.043,.047,.015},lit((row%2?ice:leaf)*(.554f+reading)));
        f.dotglow(lamp,leaf*(.27f+reading),.033f+reading*.044f);
    }
    for(int i=-11;i<=11;i++)f.box(p+V{.071f*i,1.498,.02},V{.034,.017,.658},Mat(black,.162f));
}
