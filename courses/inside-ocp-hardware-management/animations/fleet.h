// Multi-rack views are scale changes. The final juxtaposition is a comparison.
void cabinet(Renderer& f,V p,int seed,float wake,bool fine=true){
    V c=p+Y*3.44f;
    f.box(c,{2.23,6.81,2.96},Mat(steelBlue,.286),.078);
    f.box(c+Z*1.451f,{2.089,6.635,.144},Mat(black,.27),.024);
    f.box(c+Y*3.395f,{2.266,.144,3.017},Mat(metal,.35),.055);
    for(int sign:{-1,1}){
        f.box(c+Y*.11f+X*1.068f*sign+Z*1.49f,{.105,6.566,.164},Mat(titanium,.383),.024);
        f.box(c+Y*3.311f*sign+Z*1.514f,{2.18,.198,.131},Mat(metal,.381),.027);
        f.box(c+X*.86f*sign+Y*3.311f+Z*1.58f,{.15,.062,.029},lit(ice*.83f));
        if(fine)for(int k=-4;k<=4;k++){
            f.box(c+X*1.12f*sign+Z*(k*.254f),{.023,6.457,.111},Mat(graph,.267));
        }
    }
    for(int j=0;j<16;j++){
      V q=p+V{0,.49+j*.396f,1.558};
      f.box(q,{1.953,.364,.132},Mat(metal,.221),.016);
      V point=q+Z*.073f;
      f.box(point,{1.67,.254,.045},Mat(rubber,.163),.012f);
      for(int side:{-1,1}) {
        f.box(point+X*side*.869f,{.063,.246,.051},Mat(silver,.32f));
        if(fine)for(int k=0;k<9;k++){
            f.box(point+X*side*(.36f+k*.052f)+Z*.027f,{.019,.198,.01},Mat(steelBlue,.369f));
        }
      }
      int hot=(seed*67+1)%16, rel=(seed*5+9)%16;
      float a=(hot==j||rel==j)?s((.02f+seed*.022f)+(hot==j?0:.22f),(.20f+seed*.022f)+(hot==j?0:.22f),wake):0.f;
      V lamp=point+Z*.037f;
      f.line(lamp-X*.218f,lamp+X*.218f,mix(ice*.41f,amber*1.68f,a),.052f+a*.047f);
      if(a>.001f) {
        f.line(lamp-X*.805f,lamp+X*.805f,amber*(.48f*a),.044f);
        f.dotglow(lamp,amber*(a*.526f),.39f);
      }
    }
}
void benchPair(Renderer&f,float t) {
    using namespace cue;
    float reset=sm(diagnose-.41f,records+.67f,t);
    float two=sm(compare-.50f,missing+.48f,t);
    float drift=sm(0.f,rows,t);
    V target=mix(dimmPoint-Y*.177f,V{0,.77,.04},reset)+X*(two*5.233f);
    float distance=m(5.31f,16.94f,reset)+8.47f*two;
    float angle=-.219f+.34f*reset+.105f*two-.202f*drift;
    stage(f,target,distance,angle,.771f+.017f*drift-.415f*two,.048f-.032f*two);
    board(f,O,0,0,1,t);
    if(two>.001f)board(f,X*10.466f,0,0,0,t,1);
    centered(f,"slot",-1.f,evidence,honey);
    centered(f,"why",evidence,records+.77f);
    centered(f,"logs",records+.77f,group,snow);
    centered(f,"debug",group,compare,mint);
    for(int j=0;j<=1;++j) {
        float x=j?.731f:.262f;
        labelAt(f,j?"b":"a",x,.252f,missing-.26f,rows,one,.045f);
        labelAt(f,j?"missing":"slot",x,.851f,missing+.43f,rows,honey,.047f);
    }
    centered(f,"memory",compare+.22f,rows,honey);
}
void wideFleet(Renderer&f,float t){
    using namespace cue;
    float pull=sm(rows-.36f,location+1.72f,t),orbiting=sm(rows,fmfm,t);
    float az=.17f-.437f*orbiting;
    stage(f,V{0,3.61,-1.21},17.74f+7.04f*pull,az,.083f+.283f*pull,.097f);
    float wake=sm(rows+.13f,location+1.25f,t);
    for(int j=-3;j<=3;j++)for(int k=0;k<2;k++){
        cabinet(f,V{j*2.796f,.024f,-k*5.33f},(j+3)*2+k,wake,!k);
    }
    centered(f,"many",rows,location);
    centered(f,"location",location,identity,honey);
    centered(f,"compare",identity,fmfm,snow);
    centered(f,"group",fmfm,recap,mint,.052);
}
void lastComparison(Renderer& f,float t){
    using namespace cue;
    float wide=sm(recap-.1f,decision+1.62f,t);
    V c=mix(V{-5.432,3.292,.08},V{0,3.24,0},wide);
    stage(f,c,m(16.214f,25.65f,wide),m(-.141f,.033f,wide),m(.596f,.279f,wide),.033f);
    // A presentation plinth raises the single device for comparison at different scales.
    V seat={-5.438,2.499,0};
    f.box(seat-Y*.139f,{9.26,.244,9.122},Mat(metal,.368f),.064f);
    f.box(seat-Y*.269f,{9.02,.157,8.96},Mat(steelBlue,.336f),.058f);
    f.line(seat+V{-4.48,-.193,4.562},seat+V{4.48,-.193,4.562},ice*.66f,.046f);
    f.box(seat-Y*1.301f,{6.73,2.397,2.74},Mat(steelBlue,.28f),.118f);
    board(f,seat,0,0,1,t);
    for(int k=0;k<2;k++)for(int i=-1;i<=1;i++){
        cabinet(f,V{5.274f+i*2.96f+.79f*k,0,-k*4.8f},5+i+2*k,1,!k);
    }
    centered(f,"memory",recap,decision,honey);
    labelAt(f,"one",.27,.154,decision+.79f,60,snow,.049);
    labelAt(f,"fleet",.711,.154,decision+.79f,60,mint,.049);
    labelAt(f,"debug",.27,.86,single-.52f,60,one,.048);
    labelAt(f,"fm1",.711,.857,many-.41f,60,one,.043f);
    labelAt(f,"fm2",.711,.924,many-.41f,60,one,.043f);
}
void Renderer::mainScene(){
    using namespace cue;
    t=min(t,hold);
    if(t<rows)benchPair(*this,t);
    else if(t<recap)wideFleet(*this,t);
    else lastComparison(*this,t);
    // Very short dimming at the two editorial cuts, with the text held outside.
    for(float k:{rows,recap})fade*=.34f+.66f*s(0.f,.199f,fabsf(t-k));
}
