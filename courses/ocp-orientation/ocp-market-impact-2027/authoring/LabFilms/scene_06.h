void regional(Renderer& f, float t) {
    float reveal = sm(11.25f,17.12f,t);
    float sweep = sm(6.2,28,t);
    float closer = sm(39.3,44.4,t);
    float angle = -.49f + .91f*sweep;
    float radius = 56 + 48*reveal + 5*sweep;
    V look = {0,3,0};
    f.cam(look+orbit(angle,.32f+.46f*sweep+.10f*closer)*radius,look,42,0,1.5,0,0,.043);
    lightBox(f,look,33);
    floorGrid(f,216,6);
    V sites[]={{-16,0,0},{16,0,0},{-32,0,-25},{1,0,-25},{33,0,-25},{0,0,25}};
    for(int i=0;i<6;i++){
        float rise=i==0?1:i==1?sm(6.81,8.70,t):sm(10.7+i*.74,12.7+i*.74,t);
        hall(f,sites[i],rise,.87f,i<2);
    }
    for(int i=0;i<6;i++)sites[i]+=Y*5.3f;
    auto link=[&](int i,int j,float start,float strength,V color){
        arc(f,sites[i],sites[j],9.64f,sm(start,start+1.61f,t),color,.438f*i+.086f*j,strength);
    };
    float backup = s(24.7,26.15,t);
    link(0,1,8.68,1-backup*.93f,ice);
    link(0,2,14.04,.74,ice);
    link(2,3,15.05,.71,ice);
    link(3,4,16.37,.76,ice);
    link(4,1,17.21,.81,ice);
    link(0,5,18.52,.89f+.56f*backup,leaf);
    link(5,1,19.76,.83f+.63f*backup,leaf);
    f.title("buildings",8.58,12.24,.5,.124,.056);
    f.title("region",17.29,21.79,.5,.1,.058);
    f.title("fiber",22.30,26.95,.235,.105,.043,0,.5,frostType);
    f.title("switch",23.50,26.95,.492,.105,.043);
    f.title("resilience",25.60,26.95,.754,.105,.043,0,.5,mintType);
    f.title("route",39.47,45,.5,.113,.054,0,.5,mintType);
}

void Renderer::mainScene() {
    t=min(t,43.93f);
    if (t<6.77f) {
        const float u=s(-1.f,7.5f,t);
        V target={0,1.29,.4};
        cam(target+orbit(-.51f+.8f*u,.053f+.25f*u)*(1.59f+4.8f*u),target,39,0,3.34,0,0,.082);
        lightBox(*this,target,1.44);
        floorGrid(*this,15,.6);
        for(int i=-3;i<=3;i++) chassis(*this,X*(i*.93f),0,.91f,abs(i)<2);
        title("cluster",3.32,6.66,.5,.111,.065);
    } else if(t<27.1f || t>39.32f) {
        regional(*this,t);
    } else {
        float zoom = sm(27.1,36.5,t);
        V target={.021,1.194,.68};
        cam(target+orbit(-.55+.93f*zoom,.17f+.17f*zoom)*(4.54f-2.52f*zoom),target,37,0,3,0,.198f,0);
        lightBox(*this,target,1.4,true);
        chassis(*this,O,0,.85f,true);
        for(int i=0;i<7;i++){
            V p={-.21f+.069f*i,1.294f,.71};
            V q={1.70f,1.972f-.083f*i,.712f};
            float extend=s(30.6f+.25f*i,32.45f+.31f*i,t);
            V color=i%3?ice:leaf;
            Track cablePath(p);
            cablePath.curve(p+Z*.47f,q-X*1.31f+Z*.59f,q,36);
            V end=cablePath.loc(extend);
            box(p,{.05,.042,.08},Mat(silver,.4));
            if(extend>.02f){
                Track litPath(p);
                for(int j=1;j<=31;j++)litPath.go(cablePath.loc(extend*j/31.f));
                pipe(*this,litPath,.0095f,color,.96f,.88f*t,false,10);
                dotglow(end,color*1.32f,-6);
            }
        }
        title("rack",27.12f,31.02f,.062,.458,.068,0,0,one);
        title("beyond",31.12,39.24,.062,.352,.066,0,0,one);
        title("optics",33.14,39.24,.062,.482,.045,0,0,frostType);
        title("switches",35.7,39.24,.062,.578,.045,0,0,mintType);
    }
}
