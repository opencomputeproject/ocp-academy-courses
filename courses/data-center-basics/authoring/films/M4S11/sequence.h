// A diagrammatic overlay of six work groups travelling over three rack fronts.
// These are logical workloads. Equipment and physical connections stay put.
static constexpr float dx=.89f;
static const V cerulean={.045f,.52f,1.04f}, leaf={.42f,.92f,.066f};
void hostRack(Renderer& f,int n,float power){
    const V base={(n-1)*dx,0,0};
    const Mat dark(black,.12), rail(metal,.43), steel(titanium,.32), matte(V{.015,.032,.07},.16);
    auto part=[&](V p,V dim,Mat material,float chamfer=.001f){f.box(p+base,dim,material,chamfer);};
    part(V{0,1.21,0},V{.757f,2.22f,1.08f},dark,.014f);
    for(int side:{-1,1}){
        float x=.37f*side;
        for(int end:{-1,1}){
            part(V{x,1.20f,end*.564f},V{.04f,2.28f,.072f},rail,.008f);
            f.rod(base+V{x,.046f,end*.554f},Y,.032f,.081f,steel);
            f.rod(base+V{x,.014f,end*.554f},Y,.036f,.015f,dark);
        }
        part(V{x,1.20f,.61f},V{.017f,2.14f,.023f},matte,.003f);
        for(int i=0;i<38;i++){
            float y=.169f+.0557f*i;
            part(V{x,y,.627f},V{.012,.018,.007},dark);
            if(!(i%3))part(V{x+.018f*side,y,.602f},V{.007,.006,.012},steel);
            for(int j=0;j<2;j++)part(V{x+side*.011f,y+j*.014f,.19f},V{.011,.005,.6},matte);
        }
        f.line(base+V{x,.14f,.625f},base+V{x,2.24f,.625f},cerulean*(.38f*power),.005f);
    }
    for(int i:{0,1}){
        float y=.095f+2.211f*i;
        part(V{0,y,0},V{.784f,.098f,1.236f},rail,.01f);
        part(V{0,y,.621f},V{.744f,.087f,.042f},matte,.007f);
        for(int j=0;j<14;j++)part(V{-.277f+j*.009f,y,.645f},V{.005,.031,.004},rail);
        part(V{.19f,y,.645f},V{.218,.014,.006},lit(cerulean*power*1.3f));
        f.dotglow(base+V{.172f,y,.651f},cerulean*power*.35f,.037f);
    }
    for(int i=0;i<12;i++){
        float y=.238f+.175f*i;
        part(V{0,y,.57f},V{.68,.167,.14},matte,.006);
        part(V{0,y,.637f},V{.648,.152,.019},dark,.004);
        for(int j:{-1,1}){
            part(V{j*.311f,y,.662f},V{.017,.122,.042},steel,.004);
            for(int k:{-1,1})part(V{j*.311f,y+.056f*k,.656f},V{.02,.012,.059},rail);
        }
        for(int k=0;k<6;k++){
            float x=-.246f+.098f*k;
            part(V{x,y,.649f},V{.091,.125,.022},rail,.003f);
            for(int l=0;l<7;l++)part(V{x,y-.031f+.0128f*l,.660f},V{.082,.009,.004},dark);
            for(int l=0;l<3;l++){
                V pos={x-.027f+.019f*l,y-.047f,.665f};
                float p=power*(.32f+.61f*s(.29f,.60f,sin(3.5f*f.t+r(234*n+7*i+19*k+l)*tau)));
                part(pos,V{.011f,.007f,.004f},lit((l==2?leaf:cerulean)*p));
            }
        }
    }
}
void Renderer::mainScene(){
    float arc=sm(-1,7.9,t);
    V center={0,1.20f,.28f};
    float theta=-.53f+.76f*arc, d=5.69f-.53f*arc;
    cam(center+V{d*sinf(theta),1.31f-.88f*arc,d*cosf(theta)},center,37,0,1.7,0,.209f,-.005f);
    cx=.681;cy=.41;bg1=V{.0013,.0036,.012f};bg2=V{.017,.064,.121};background();
    light({1.59,2.56f,1.16},mist*.69f,1.36f);
    light({-1.62,1.94f,1.13},V{.135,.37,1.03},1.28);
    light({-.404f,.88f,2.45f},mist*.23f,1.65);
    studio(*this,O,.23f);
    for(int i=-14;i<=14;i++){
        float z=i*dx*.5f;
        box(V{z,.0007,2},{.004,.001,12},lit(mist*.049f));
        box(V{0,.0007,z},{14,.001,.004},lit(mist*.049f));
    }
    for(int n=0;n<3;n++){
        float power=(n==2?1-s(3.96f,4.62f,t):1.0f);
        hostRack(*this,n,power);
    }
    // Workload markers, glowing green on the face plane. Keep a constant count.
    auto group=[&](V p,float a){
        V q=p+V{0,0,.706f};
        box(q,{.496f,.131f,.014f},Mat(V{.016f,.062f,.036f},.055f,leaf*.13f*a),.006f);
        for(int j=0;j<9;j++){
            V w=q+V{(j-4)*.052f,0,.012f};
            box(w,{.043f,.093f,.007f},lit(leaf*(1.27f*a)),.003f);
        }
        dotglow(q+Z*.02f,leaf*.18f*a,.219f);
    };
    float a=.08+.92*s(-.32,.46,t);
    for(auto p:{V{-dx,.588,0},V{-dx,1.288,0},V{0,.938,0},V{0,1.638,0}})group(p,a);
    for(int k=0;k<2;k++){
        float progress=sm(1.35f+1.07f*k,3.08f+1.63f*k,t);
        V p0={dx,(k==0?1.638f:.588f),0},p1={k==0?-dx:0,(k==0?1.988f:1.288f),0};
        auto at=[&](float u){return mix(p0,p1,u)+V{0,.106f,.226f}*sinf(pi*u);};
        if(progress>.001&&progress<.997){
            for(int j=0;j<33;j++){
                float u=max(0.f,progress-.011f*j);
                if(u>0)line(at(u)+Z*.70f,at(u-.011f)+Z*.70f,leaf*(.58f-.017f*j),.023f);
            }
        }
        group(at(progress),a);
    }
    reflection(*this,.134f,.631f);
    copyShade=.86;exposure=.72;bloom=.29;glare=.31;occlusion=.56;
}
