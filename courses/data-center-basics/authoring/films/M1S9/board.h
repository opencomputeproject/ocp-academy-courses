// An explanatory cutaway of accelerator packages and nearby memory.
// A luminous route highlights data movement without asserting a specific fabric.
void accelerator(Renderer& f,V p,float glow){
    f.box(p,{.74,.066,.695},Mat(graph,.22f),.011f);
    f.box(p+Y*.046f,{.68,.037,.65},Mat(V{.012,.128,.105},.26f),.006);
    f.box(p+Y*.077f,{.55,.031,.525},Mat(titanium,.42f),.005);
    f.box(p+Y*.096f,{.511,.02,.49},Mat(rubber,.09f),.003f);
    f.box(p+Y*.112f,{.248,.021,.371},Mat(V{.035,.194,.225},.39,leaf*(.18f*glow)),.005);
    for(int i=0;i<7;i++)for(int j=0;j<11;j++){
        V pt=p+V{(i-3)*.031f,.125f,(j-5)*.031f};
        float u=.36f+.63f*gauss((sin(f.t*3.1f+i*.21f+j*.136f))*2.62f);
        f.box(pt,{.027f,.003f,.027f},Mat(V{.015f,.115f,.126f},.43f,leaf*(glow*u*.59f)));
    }
    for(int sign:{-1,1}){
        for(int i=0;i<4;i++){
            V q=p+V{.19f*sign,.123f,.103f*(i-1.5f)};
            f.box(q,{.091f,.027,.09f},Mat(black,.44,ice*(glow*.29f)),.003);
            f.line(q-X*.04f+Y*.014f,q+X*.04f+Y*.014f,ice*.54f,.0028f);
        }
        for(int k=0;k<23;k++){
            V q=p+V{.301f*sign,.075f,(k-11)*.019f};
            f.box(q,{.029,.014,.013},Mat(brass,.58));
            f.box(q-X*(.019f*sign),{.008,.015,.013},Mat(metal,.45));
        }
        for(int j:{-1,1})bolt(f,p+V{.334f*sign,.046f,.315f*j},Y,.017,Mat(silver,.42),0);
    }
}
void plateView(Renderer& f){
    float t=f.t;
    if(t<15.14f){
        float arc=sm(12.22f,15.71f,t);
        V point={0,.071f,0};
        f.cam(point+orbit(-.29f+.51f*arc,.79f+.284f*arc)*1.99f,point,34,0,1.14f,0,0,.12f);
        lightBox(f,point,.72f);
        accelerator(f,O,.91f);
        f.bloom=.216f;
        return;
    }
    float zoom=sm(14.12,18.54,t), push=sm(17.51,20.68,t);
    V focus={0,.093f,0};
    float elev=.66f+.41f*zoom-.25f*push;
    float pan=sm(15.78f,17.92f,t), leaving=sm(20.08f,21.12f,t);
    f.cam(focus+orbit(-.225f+.312f*zoom+.18f*push,elev)*(5.58f+.32f*zoom-.16f*push+2.86f*leaving),focus,34,0,2.15,0,pan*.137f,.062f);
    f.zoomBlur=.21f*leaving;
    lightBox(f,focus,1.48f);
    f.box({0,-.045,0},{2.437,.094,2.24},Mat(steelBlue,.35f),.023f);
    f.box({0,.013,0},{2.401,.043,2.20},Mat(V{.011,.059,.047},.18f),.009f);
    for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2) {
        V p={.525f*i,.066f,.476f*j};
        accelerator(f,p,.86f);
        for(int k=0;k<13;k++){
            V q=p+V{.416f*i,.017f,.056f*(k-6)};
            f.box(q,{.067,.083,.042},Mat(graph,.35),.004);
            f.box(q+Y*.043f,{.038,.006,.033},Mat(metal,.44));
        }
    }
    for(int k=0;k<13;k++)for(int sign:{-1,1}){
        float offset=(k-6)*.018f;
        f.box({.525f*sign+offset,.042,0},{.009,.005,.36},Mat(copper,.25));
        f.box({0,.042,.476f*sign+offset},{.38,.005,.009},Mat(copper,.25));
    }
    for(int k=0;k<4;k++){
        V c[4]={{-.525f,.049f,.476f},{-.525f,.049f,-.476f},{.525f,.049f,-.476f},{.525f,.049f,.476f}};
        V p=c[k],q=c[(k+1)%4];
        float progress=frac(t*1.30f+.13f*k);
        for(int j=-1;j<=1;j++){
            V n=cross(unit(q-p),Y)*(.043f*j);
            f.line(p+n,q+n,ice*.52f,.007f);
            f.line(mix(p,q,progress)+n,mix(p,q,min(1.f,progress+.068f))+n,ice*3,.011f);
        }
    }
    for(int j:{-1,1})for(int k=0;k<12;k++){
        V p={1.073f*j,.081f,.154f*(k-5.5f)};
        f.box(p,{.106,.083,.123},Mat(metal,.39),.004);
        f.box(p+Y*.039f,{.085,.016,.106},Mat(black,.16));
        f.rod(p+X*(j*.083f),Y,.016,.098f,Mat(titanium,.43),12);
    }
    // An adjacent, separately drawn storage block feeds the board.
    if(t>=15.79f){
        float up=sm(15.82f,17.41f,t);
        V p={-2.285f-1.57f*(1-up),-.16f,.14f};
        f.box(p,{.901f,.398f,1.52f},Mat(steelBlue,.24),.019f);
        for(int i=0;i<4;i++){
            V u=p+V{0,.21f,(i-1.5f)*.351f};
            f.box(u,{.852f,.103f,.323f},Mat(metal,.36f),.01f);
            f.box(u+Y*.054f,{.682f,.01f,.256f},Mat(rubber,.2f));
            for(int k=0;k<11;k++)f.box(u+Y*.063f+X*((k-5)*.056f),{.033,.009,.213},Mat(graph,.24));
            f.box(u+V{.373f,.062f,0},{.022f,.016f,.212f},lit(leaf*.86f));
        }
        for(int i=-1;i<=1;i++){
            V a=p+V{.455f,.109f,i*.113f},b=V{-1.21f,-.01f,.14f+i*.113f};
            f.line(a,b,ice*(up*.54f),-3,1);
            float phase=frac(t*1.59f+i*.25f);
            f.line(mix(a,b,phase),mix(a,b,min(1.f,phase+.22f)),ice*(2.15f*up),-4,1);
        }
        float x=f.project(p).x/f.W;
        copyLine(f,"stored",17.22f,20.31f,x,.818f,.050f,snow,.227f);
    }
    f.shade=.22f;f.bloom=.23f;
}
