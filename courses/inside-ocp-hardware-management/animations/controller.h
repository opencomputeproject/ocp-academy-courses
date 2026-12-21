// Overview, open tray, compact card, package, and the two management paths.
void Renderer::mainScene(){
    using namespace cue;
    auto& f=*this; t=min(t,hold);
    const V seat={-9.17,.74,1.19};
    const V wideCenter={-2.75,.84,.54};
    float fly=sm(inside-1.03f,inside+1.96f,t);
    float tiltBoard=sm(inside+2.f,supports+2.96f,t);
    float sockets=sm(processors-1.14f,processors+1.07f,t);
    float swing=sm(look-.6f,look+1.31f,t);
    float moduleView=sm(card+.54f,cardName+.49f,t);
    float macro=sm(chip-.48f,chip+1.38f,t);
    float out=sm(inBand-1.19f,inBand+1.27f,t);
    float back=sm(standby+.24f,outBand+.14f,t);
    float end=sm(report+.46f,question+.73f,t);
    const V trayAt={-.03,.71,.39};
    V target=wideCenter;
    float dist=19.96f,az=-.151f+.092f*sm(0,request+2.1f,t),el=.335f,dy=.008f;
    auto go=[&](float progress,V p,float d,float a,float e,float y){
      target=mix(target,p,progress);
      dist=m(dist,d,progress);az=m(az,a,progress);el=m(el,e,progress);dy=m(dy,y,progress);
    };
    go(fly,trayAt,18.36,.189,.708,.027);
    go(tiltBoard,V{-.04,.571,1.01},14.64,.163,.407,.039);
    go(sockets,V{-1.46,.837,-.76},9.98,.12,.892,.085);
    go(swing,V{-.16,.669,.43},18.15,.167,.713,.009);
    go(moduleView,V{-4.085,.70,2.52},4.79,1.293,.376,.106);
    go(macro,bmc,2.337,1.432+.241*sm(nameBMC,openBMC+2.f,t),.171,.09);
    go(out,V{-3.179,.995,.808},7.82,1.149,.671,.112);
    go(back,wideCenter,20.32,-.073-.085*sm(outBand,reply,t),.368,.006);
    go(end,V{-.14,.716,.22},17.87,.164,.677,.018);
    stage(f,target,dist,az,el,dy,.092f*swing*(1.f-moduleView));
    float on=s(chip-.057f,chip+.68f,t),fault=s(report-.49f,report,t);
    float cpus=gate(t,processors-.38f,memory,.37f);
    float ram=gate(t,memory-.33f,look-.22f,.35);
    float glow=gate(t,look,chip+.17f,.52);
    board(f,O,cpus+gate(t,inBand-.55f,hostStall),on,ram,t,.18f+.82f*fault,glow);
    if(cpus>.001f)frameBox(f,secondHost,X*.661f,Z*.766f,ice*cpus*1.55f,.033f);
    if(ram>.001f)for(V p:{host,secondHost})for(int j:{-1,1})for(int i:{0,1}){
        V r=p+V{(.829+.221*i)*j,-.422,0};
        line(r-Z*1.314f,r+Z*1.314f,amber*(ram*1.89f),.041f);
    }
    float mount=gate(t,supports,processors-.52f,.41);
    if(mount>.001f)frameBox(f,V{-1.28,.275,.53},X*2.944f,Z*3.641f,ice*mount*1.47f,.029);
    // Management Ethernet plugs into the near edge of the compact module.
    box(seat-Y*.37f,{3.23,.74,2.186},Mat(steelBlue,.34f),.062f);
    box(seat-Y*.048f,{3.292,.111,2.279},Mat(metal,.35f),.039f);
    line(seat+V{-1.446,-.117,1.144},seat+V{1.446,-.117,1.144},ice*.5f,.022f);
    laptop(f,seat,amber,fault,fault);
    V from=seat+V{1.19,.121,.153},to=jack+Z*.257f;
    box(jack+Z*.092f,{.214,.169,.19},Mat(steelBlue,.35),.023f);
    rod(jack+Z*.229f,Z,.074,.116,Mat(graph,.25));
    auto net=[&](float x){
       V elbow={-5.42,.508,5.158};
       return (x<.66f)?
          bez(from,from+V{2.818,.28,0},elbow-X*1.522f,elbow,x/.66f):
          bez(elbow,elbow+X*.722f,to+Z*.752f,to,(x-.66f)/.34f);
    };
    vector<V> path;
    for(int k=0;k<=84;k++)path.push_back(net(k/84.f));
    cable(path,.061,Mat(steelBlue,.38f,ice*.126f),12);
    auto send=[&](float a,float b,bool reverse,V shade){
      float g=gate(t,a,b,.16f);
      if(g<=.001f)return;
      float u=s(a,b,t);
      for(int k=0;k<9;k++){
        float q=max(0.f,u-.013f*k),r=max(0.f,q-.014f);
        line(net(reverse?1.f-q:q),net(reverse?1.f-r:r),shade*(g*(1.88f-.19f*k)),.149f-.007f*k,1);
      }
      V head=net(reverse?1.f-u:u);
      rod(head,Y,.106,.149,lit(shade*g));
      dotglow(head,shade*g*.93f,.376,1);
    };
    send(request+.12f,inside-.59f,false,ice);
    send(outBand+.06f,outLabel-.01f,false,ice);
    send(reply-.06f,report,true,amber);
    V a=host+Z*.731f,v=bmc+X*.021f+Z*(-.199f);
    float pin=gate(t,inBand+.04f,hostStall,.46f);
    if(pin>.001f){
      for(int i=0;i<24;i++){
        auto arc=[&](float u){return mix(a,v,u)+Y*(.399f*4*u*(1-u));};
        line(arc(i/24.f),arc((i+1)/24.f),ice*pin*.8f,.031f);
      }
      travel(f,a,v,inBand+.45f,inLabel-.25f,ice,.095f,.399f);
    }
    float powered=s(standby,standby+.45f,t);
    if(powered>.001)line(bmc+Z*.21f,jack-Z*.441f,leaf*powered*.96f,.037f);
    centered(f,"warnings",-1,request,honey);
    centered(f,"request",request,inside,snow);
    for(int cycle=0;cycle<2;cycle++){
        float a=cycle?outBand-.39f:-1,b=cycle?report+.42f:inside-.78f;
        labelAt(f,"server",.636f,.896f,a,b,one,.043f);
        labelAt(f,"console",.182f,.797f,a,b,snow,.041f);
    }
    centered(f,"tray",inside, supports);
    centered(f,"floor",supports,processors,snow);
    centered(f,"cpu",processors,memory,snow);
    centered(f,"memory",memory,look,honey);
    // Track the edge of the actual card in screen space as the camera approaches.
    float tag=gate(t,look+.79f,card+.63f,.31f);
    if(tag>.002f){
       V anchor=bmc+V{-.083,.357,.182};
       P pt=project(anchor);
       float z=1.f/pt.d;
       V dot=anchor-rt*(z*.079f)+up*(z*.071f);
       V shoulder=dot-rt*(z*.05f);
       P edge=project(shoulder);
       f.label("dcs",edge.x/W-.016,edge.y/H,.043,tag,mint,1);
       pointerTip=pt; pointerElbow=project(dot); pointerStart=edge; pointerOpacity=tag;
    }
    centered(f,"left",look,cardName,mint);
    centered(f,"module",cardName,chip);
    labelAt(f,"dcs",.5,.210,cardName+.29f,chip,snow,.047);
    centered(f,"controller",chip,monitor);
    labelAt(f,"bmc",.5,.205,chip+.5f,monitor,mint,.052);
    centered(f,"monitor",monitor,openBMC,mint);
    centered(f,"firmware",openBMC,inBand);
    labelAt(f,"software",.5,.204,openBMC+.29f,inBand,mint,.047);
    centered(f,"internal",inBand+.14f,hostFail,snow);
    labelAt(f,"host",.715,.221,inBand+1.16f,hostFail,snow,.044);
    labelAt(f,"bmc",.291,.221,inBand+1.16f,standby+.98f,mint,.047);
    centered(f,"stall",hostFail,standby,honey);
    centered(f,"power",standby,outBand,mint);
    centered(f,"network",outBand,outLabel,snow);
    centered(f,"direct",outLabel,reply);
    centered(f,"response",reply,report,mint);
    centered(f,"warn",report,question,honey);
    centered(f,"which",question,70);
}
