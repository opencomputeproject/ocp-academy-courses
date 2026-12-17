// Illustrative open server viewed from the side. Drive bays are on the right.
// Camera pulls back to make room for the software diagram, then returns to the board.
void Renderer::mainScene(){
    float a=sm(1.05f,5.18f,t),b=sm(17.71f,20.94f,t);
    float el=.61f-.19f*a+.75f*b, az=.52f-.19f*a-.31f*b;
    float dist=5.32f+2.08f*a-1.94f*b;
    V target={0,.155f,0};
    V ray={cosf(el)*sinf(az),sinf(el),cosf(el)*cosf(az)};
    cam(target+ray*dist,target,34,0,1.15f,0,.169f-.414f*a+.408f*b,.0f+.188f*a-.188f*b);
    cx=.669f-.414f*a+.408f*b;cy=.5f+.188f*a-.188f*b;
    bg1=V{.0016f,.0044f,.012f};bg2=V{.019,.061,.113};
    background();
    light({-1.6,2.8,1.34},mist*.86f,1.84f);
    light({1.2,2.16,-1.35},aqua*.86f,1.65f);
    light({1.1,.77,1.25},gold*.21f,1.71f);
    exposure=.75f;bloom=.28f;glare=.22f;occlusion=.65f;
    const V cool={.012f,.55f,1.55f}, lime={.44f,1.07f,.08f}, honey={1.76f,.58f,.083f};
    const Mat teal(V{.008f,.106f,.097f},.142), deep(V{.008f,.025f,.047f},.17), alu(titanium,.45),wall(metal,.3),steel(silver,.44);
    float awake=s(17.11f,17.80f,t),busy=s(19.30f,20.74f,t);
    float cpu=s(21.62f,22.10f,t),ram=s(22.31f,22.72f,t),io=s(22.83f,23.21f,t),net=s(23.49f,24.02f,t);
    float pwr=s(24.59f,25.17f,t),heat=s(25.36f,26.10f,t);
    box({0,.028f,0},{2.78f,.063f,1.74f},alu,.012);
    box({-.31f,.069f,0},{1.92f,.038f,1.655f},teal,.008);
    for(int side:{-1,1}){
        float z=side*.854f;
        box({0,.163f,z},{2.81f,.265f,.037f},wall,.008);
        box({0,.292f,z},{2.81f,.024f,.05f},steel,.005);
        box({.04f,.178f,z+side*.017f},{2.63f,.122f,.025f},deep,.005);
        for(int j=0;j<32;j++)box({-1.19f+.076f*j,.173f,z+side*.034f},{.031,.089,.009},Mat(graph,.16));
        for(int j=0;j<8;j++)rod({-1.21f+.342f*j,.252f,z+.024f*side},Z,.012f,.013f,alu,8);
        box({1.382f,.168f,.899f*side},{.054,.29,.099},alu,.009);
    }
    // Copper traces and capacitors surrounding the two processor packages.
    for(int k=0;k<105;k++){
        float x=-.79f+1.36f*r(k),z=-.80f+1.56f*r(k+151);
        box({x,.091f,z},{r(k+401)*.38f,.004f,.007f},Mat(brass,.23));
        if(k%2==0)rod({x,.121f,z},Y,.019f,.056f,Mat(metal,.35),10);
    }
    for(int n:{-1,1}){
        float z=n*.408f;V c={-.004f,.159f,z};
        if(n==1)c.z=.395f;
        box(c,{.541f,.092f,.374f},deep,.012);
        box(c+Y*.047f,{.527f,.031f,.365f},Mat(copper,.56),.006);
        for(int j=0;j<25;j++)box(c+V{0,.122f,(j-12)*.0142f},{.511f,.127f,.0095f},Mat(metal,.237,honey*(heat*.074f)),.002);
        for(int j:{-1,1}){
            box(c+Z*(.194f*j),{.56f,.107f,.025f},wall,.006);
            for(int k:{-1,1})rod(c+Z*(.194f*j)+X*(k*.242f)+Y*.056f,Y,.017f,.019f,steel,10);
        }
        dotglow(c+Y*.20f,lime*cpu*.58f,.29f);
        // Memory banks run parallel to airflow through the heatsink fins.
        for(int side:{-1,1})for(int j=0;j<3;j++){
            float off=side*(.247f+j*.053f);
            V q=c+Z*off;
            box(q+Y*.04f,{.81f,.201f,.019f},teal,.002);
            box(q+Y*.142f,{.78f,.006f,.018f},Mat(black,.18,lime*(ram*.94f)));
            for(int k:{-1,1}){
                box(q+X*(.408f*k),{.037f,.135f,.026f},j%2?wall:steel,.004);
                for(int h=0;h<8;h++)box(q+V{(h-3.5f)*.096f,.038f,.013f*k},{.074,.112,.009},deep);
            }
        }
    }
    // Rear power supplies and network adapter.
    for(int n=0;n<2;n++){
        V p={-1.025f,.18f,-.611f+.349f*n};
        box(p,{.73f,.194f,.329f},wall,.008);
        for(int i=0;i<18;i++)box(p+V{(i-8.5f)*.031f,.099f,0},{.016f,.006f,.235f},deep);
        box(p+V{-.305f,.104f,0},{.050,.015,.24},lit(cool*(.41f+pwr)));
        box(p+V{-.370f,0,0},{.02,.135,.171},deep);
        line(p+V{-.26,.11,-.138},p+V{.29,.11,-.138},cool*pwr,.013f);
    }
    box({-1,.108,.398},{.762,.05,.806},teal);
    for(int j=0;j<4;j++){
        V p={-1.246f,.193f,.102f+.198f*j};
        box(p,{.323,.128,.162},steel,.006);
        box(p-X*.159f,{.02,.102,.139},deep);
        for(int i=0;i<6;i++)box(p+V{0,.067,(i-2.5f)*.019f},{.263,.007,.012},wall);
        box(p-X*.152f+Y*.074f,{.02,.012,.123},lit(lime*(.20f+net)));
    }
    box({-.887,.196,.402},{.296,.143,.37},deep);
    for(int i=0;i<14;i++)box({-.89f,.261f,.402f+(i-6.5f)*.023f},{.259,.08,.014},Mat(metal,.34,lime*(net*.29f)));
    // Fan wall perpendicular to the long axis.
    for(int i=0;i<6;i++){
        V p={.696f,.181f,(i-2.5f)*.275f};
        box(p,{.208,.25,.267},deep,.007);
        rod(p+X*.113f,X,.118,.018,Mat(rubber,.08),20);
        for(int j=0;j<7;j++){
            V d=spin(Y,X,j*tau/7+t*(5.0f+busy));
            obox(p+X*.126f+d*.077f,d*.034f,cross(X,d)*.019f,X*.005f,wall);
        }
        rod(p+X*.134f,X,.032,.021,alu,14);
        box(p+Y*.124f,{.16,.012,.151},wall,.003);
    }
    // Front storage caddies.
    for(int i=0;i<8;i++){
        V p={1.121f,.177f,(i-3.5f)*.207f};
        box(p,{.531f,.248f,.198f},wall,.007f);
        box(p+Y*.124f,{.421f,.015f,.156f},deep,.004);
        for(int k=0;k<9;k++)box(p+Y*.135f+X*((k-4)*.039f),{.017,.009,.134},Mat(metal,.31,lime*io*.37f));
        box(p+X*.266f,{.024,.224,.18},deep,.004);
        box(p+X*.279f,{.014,.176,.097},alu,.003);
        box(p+X*.241f+Y*.133f,{.028,.016,.126},lit(lime*(.25f+.58f*io)));
    }
    // Soft edge light indicates which host is being traced.
    line({-1.35f,.31f,.862f},{1.34f,.31f,.862f},cool*(.15f+.78f*awake),.008);
    if(t<5.6f){copyShade=.75f*(1-sm(.8f,3.19f,t));}
}
