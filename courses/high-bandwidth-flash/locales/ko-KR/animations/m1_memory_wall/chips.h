#pragma once

// Package-local coordinates: origin under the centre, pads facing down.
namespace chips {
const V substrate = {.008,.062,.069};
const V silicon = {.016,.044,.085};
const V cyan = {.024,.82,1.33};
const V lime = {.49,1.04,.025};
const V amberLed = {1.65,.55,.035};

// Small two-terminal ceramic passives. u points along the long side.
inline void passive(Renderer& f,V p,V u) {
    V v=cross(u,Y);
    f.obox(p+Y*.024f,u*.061f,Y*.024f,v*.029f,Mat(titanium,.38f));
    f.obox(p+Y*.027f,u*.038f,Y*.027f,v*.03f,Mat(V{.27,.143,.077},.17f));
}

inline void accelerator(Renderer& f,V p,float load) {
    load=sat(load);
    f.box(p+Y*.046f,{2.72,.092,2.72},Mat(black,.21f),.021f);
    f.box(p+Y*.095f,{2.76,.034,2.76},Mat(brass,.43f),.008f);
    f.box(p+Y*.158f,{2.8,.102,2.8},Mat(titanium,.42f),.028f);
    f.box(p+Y*.214f,{2.68,.042,2.68},Mat(substrate,.2f),.013f);
    f.box(p+Y*.257f,{2.22,.059,2.22},Mat(copper,.44f),.014f);
    f.box(p+Y*.296f,{2.17,.07,2.17},Mat(metal,.47f),.017f);
    f.box(p+Y*.335f,{2.07,.042,2.07},Mat(rubber,.14f),.01f);

    // Alternating banks of fan-out traces, edge contacts and decoupling caps.
    for(V u:{X,Z,-X,-Z}) {
        V v=cross(u,Y);
        for(int k=-13;k<=13;k++) {
            V a=p+v*(.083f*k);
            f.obox(a+u*1.345f+Y*.043f,v*.024f,Y*.036f,u*.034f,Mat(brass,.43f));
            f.panel(a+u*1.191f+Y*.237f,v*.009f,u*.099f,Mat(copper,.35f));
            if(k%3==0)passive(f,a+u*1.215f+Y*.236f,u);
            else f.panel(a+u*1.28f+Y*.24f,v*.018f,u*.023f,Mat(brass,.51f));
        }
        V pin=p+(u+v)*1.218f+Y*.238f;
        f.rod(pin,Y,.061f,.012f,Mat(brass,.51f),16);
        f.rod(pin+Y*.008f,Y,.032f,.006f,Mat(black,.12f),12);
        f.panel(p+u*1.086f+Y*.296f,v*.82f,Y*.009f,lit(cyan*(.12f+.64f*load)));
    }

    // Four compute quadrants share a narrow cross-shaped copper fabric.
    for(V u:{X,Z})for(int side:{-1,1})
        f.panel(p+Y*.359f+cross(u,Y)*(.02f*side),u*.982f,cross(u,Y)*.008f,Mat(brass,.4f));
    for(int i:{-1,1})for(int j:{-1,1}) {
        V q=p+V{.525f*i,.369f,.525f*j};
        f.box(q,{.955,.044,.955},Mat(silicon,.33f),.012f);
        for(int row=0;row<5;row++)for(int col=0;col<4;col++) {
            V tile=q+V{(.194f*col-.348f)*i,.026f,(row-2)*.176f};
            float power=.23f+.56f*r(17*(i+1)+104*(j+1)+4*row+col);
            Mat core(V{.012,.076,.125},.32f,cyan*(.026f+load*power));
            f.box(tile,{.173,.01,.156},core);
            f.panel(tile+Y*.006f+Z*.043f,X*.086f,Z*.006f,Mat(silicon,.23f));
            f.panel(tile+Y*.006f-X*.054f,X*.006f,Z*.077f,Mat(silicon,.23f));
        }
        for(int k=-3;k<=3;k++) {
            V cache=q+V{.38f*i,.027f,k*.126f};
            f.box(cache,{.111,.012,.103},Mat(metal,.31f,cyan*(.08f*load)));
            f.panel(cache+Y*.007f,X*.011f,Z*.051f,Mat(copper,.34f));
        }
    }
    f.box(p+Y*.373f,{.18,.049,.18},Mat(titanium,.45f),.01f);
    f.panel(p+Y*.399f,X*.064f,Z*.064f,lit(cyan*(.17f+1.6f*load)));
    f.dotglow(p+Y*.401f,cyan*(.3f*load),.31f);
}

inline void memoryStack(Renderer& f,V p,bool hbf,float spread,float active) {
    const int count=hbf?12:8;
    const V tint=hbf?lime:cyan;
    const float pitch=m(.1f,2.8f/count,sat(spread));
    active=sat(active);
    f.box(p+Y*.055f,{1.9,.11,1.9},Mat(graph,.34f),.024f);
    f.box(p+Y*.109f,{1.87,.03,1.87},Mat(brass,.44f),.009f);
    f.box(p+Y*.152f,{1.85,.074,1.85},Mat(titanium,.43f),.017f);
    f.box(p+Y*.189f,{1.79,.022,1.79},Mat(silicon,.26f),.006f);
    for(V u:{X,Z,-X,-Z}) {
        V v=cross(u,Y);
        for(int k=-7;k<=7;k++)
            f.obox(p+u*.943f+v*(.112f*k)+Y*.05f,u*.007f,v*.029f,Y*.025f,Mat(brass,.47f));
        f.panel(p+u*.926f+Y*.151f,v*.657f,Y*.012f,lit(tint*(.35f+active)));
    }

    // Keep the bumps attached to the underside of each die as the gap opens.
    for(int n=1;n<=count;n++) {
        V top=p+Y*(.2f+n*pitch);
        float signal=active*(.63f+.28f*r(n*19));
        Mat edge(tint*.086f,.24f,tint*(.18f+.87f*signal));
        f.box(top-Y*.052f,{1.72,.055,1.72},Mat(silicon,.35f),.012f);
        f.box(top-Y*.028f,{1.715,.019,1.715},edge,.005f);
        f.box(top-Y*.011f,{1.69,.022,1.69},Mat(metal,.4f),.006f);
        for(V u:{X,Z,-X,-Z}) {
            V v=cross(u,Y);
            for(int k=-4;k<=4;k++) {
                V tap=top+u*.772f+v*(k*.159f);
                f.obox(tap-Y*.089f,u*.032f,Y*.011f,v*.032f,Mat(brass,.47f));
                f.panel(tap+Y*.001f,u*.042f,v*.039f,Mat(brass,.54f));
            }
        }
        for(int i:{-1,1})for(int j:{-1,1}) {
            V bank=top+V{.349f*i,.001f,.349f*j};
            f.panel(bank,X*.322f,Z*.322f,Mat(silicon,.32f,tint*(.026f+.067f*signal)));
            for(int k=-2;k<=2;k++)
                f.panel(bank+X*(.12f*k)+Y*.001f,X*.051f,Z*.283f,
                        Mat(graph,.25f,tint*(.065f+.21f*signal)));
        }
    }
}

// Semicircular plated mounting cutout at the free end of the M.2 board.
inline void mountingSlot(Renderer& f,V p,Mat pcb) {
    const V center=p+X*1.8f;
    for(int side:{-1,1})
        f.panel(center+Y*.05f+Z*(.1515f*side),Y*.05f,Z*.0435f,pcb);
    auto arc=[](float t){return V{-cosf(t),0,sinf(t)};};
    auto rim=[](V v){return v*(.195f/max(-v.x,abs(v.z)));};
    for(int k=-10;k<10;k++) {
        V u=arc(k*pi/20),v=arc((k+1)*pi/20);
        V a=center+u*.108f,b=center+v*.108f;
        f.face(a,b,b+Y*.1f,a+Y*.1f,Mat(brass,.39f));
        for(float y:{0.f,.1f}) {
            V q=center+Y*y;
            f.face(q+u*.108f,q+v*.108f,q+v*.172f,q+u*.172f,Mat(brass,.48f));
            f.face(q+u*.172f,q+v*.172f,q+rim(v),q+rim(u),pcb);
        }
    }
}

inline void ssd(Renderer& f,V p,float active) {
    active=sat(active);
    Mat pcb(substrate,.16f);
    f.box(p+V{.0525,.05,0},{3.105,.1,1.55},pcb);
    for(int side:{-1,1})
        f.box(p+V{1.7025,.05,.485f*side},{.195,.1,.58},pcb);
    mountingSlot(f,p,pcb);
    f.box(p+V{-1.65,.05,-.1575},{.3,.1,1.175},pcb,.009f);
    f.box(p+V{-1.65,.05,.635},{.3,.1,.22},pcb,.009f);
    for(int k=0;k<25;k++) {
        float z=k<21?-.715f+.055f*k:.551f+(k-21)*.055f;
        V q=p+V{-1.656,.05,z};
        f.box(q,{.284,.108,.039},Mat(brass,.48f,amberLed*.076f));
        f.panel(q+V{.212,.052,0},X*.069f,Z*.006f,Mat(copper,.32f));
    }

    // Controller, two pairs of moulded flash packages and their escape traces.
    V ctrl=p+V{-.986,.173,0};
    f.box(ctrl,{.752,.146,.79},Mat(black,.24f),.023f);
    f.box(ctrl+Y*.094f,{.652,.066,.69},Mat(titanium,.36f),.013f);
    f.panel(ctrl+Y*.128f,X*.267f,Z*.284f,Mat(graph,.24f));
    for(int j:{-1,1}) {
        V row=p+Z*(.322f*j);
        for(int i=0;i<2;i++) {
            V nand=row+X*(-.005f+i*.999f);
            f.box(nand+Y*.12f,{.853,.04,.523},Mat(metal,.27f),.007f);
            f.box(nand+Y*.204f,{.909,.149,.553},Mat(black,.19f),.023f);
            f.rod(nand+V{-.36,.279,.185},Y,.031f,.004f,Mat(metal,.18f),12);
            for(int k=-2;k<=2;k++)
                f.panel(nand+V{-.514,.103,.074f*k},X*.103f,Z*.007f,Mat(copper,.36f));
        }
        for(int i=0;i<8;i++)passive(f,p+V{-1.32f+.193f*i,.101,.684f*j},X);
        for(int k=-4;k<=4;k++)
            f.obox(ctrl+V{.072f*k,-.044,.409f*j},X*.017f,Y*.024f,Z*.047f,Mat(brass,.43f));
    }
    for(int i=0;i<3;i++) {
        V q=p+V{.987f+.166f*i,.129,.693};
        f.box(q,{.124,.056,.083},Mat(graph,.2f),.008f);
        V led=q+Y*.032f;
        f.box(led,{.086,.018,.056},lit(amberLed*(.32f+active*(1.6f-.4f*i))));
        f.dotglow(led+Y*.01f,amberLed*(.15f+.48f*active),.091f);
    }
}

} // namespace chips
