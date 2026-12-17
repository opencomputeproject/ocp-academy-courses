// A delivery and two rack studies. The academy audio is the master clock.
#include "snow.h"
#include "rackworld.h"
#include "arrival.h"
#include "plant.h"
#include "night.h"

void displayRack(Renderer& film, bool wide, float time, float arc, float close, float fitted) {
    float yaw = -.66f + 1.10f*arc;
    float radius = 5.70f - 3.45f*close;
    // Follow the narration up to the inset power shelves on slide 5.
    float lift = wide && time<18.f ? .66f*sm(11.9f,16.95f,time) : 0.f;
    V center = V{0,1.20f+lift,.08f + .51f*close};
    V eye = center + V{radius*sinf(yaw), .89f-.65f*close, radius*cosf(yaw)};
    film.cam(eye,center,37,0,2.2f,0,.205f,0);
    backdrop(film,O);
    film.light({-.9,2.17f,.77f},mist*.51f,1.32f);
    film.light({.81f,1.19f,-.77f},aqua*.63f,1.61f);
    film.light({.94f,1.21f,.7f},gold*.27f,.75f);
    film.copyShade=.96f;
    film.exposure=.86f;
    film.glare=.27f;
    film.bloom=.34f;
    specimen(film,O,wide,1,fitted);
    reflection(film,.18f,.72f);
    film.dust(280,.17f);
}
void Renderer::mainScene() {
    const V ice={.63,.83,1},lime={.68,.93,.38};
    auto caption = [&](const string& key,float from,float to,float y,float h,V color){
        title(key,from,to,.062f,y,h,0,0,color);
    };
    if(t<48){
        if(t<11.35f){
            arrival(*this,8.95f+t*.812f);
            text.clear();
            copyShade=.89f;
            caption("arrival",-.48f,7.69f,.402f,.042f,ice);
            caption("fit",3.23f,7.69f,.513f,.085f,one);
            caption("late",7.76f,11.31f,.45f,.068f,one);
            caption("dock2",7.95f,11.31f,.543f,.068f,one);
        } else if(t<23.75f){
            positioning(*this,.29f+(t-11.35f)*.415f);
            text.clear();
            copyShade=.955f;
            caption("early",11.37f,17.96f,.391f,.059f,one);
            caption("together2",12.28f,17.96f,.486f,.069f,lime);
            caption("clearance",18.1f,23.69f,.387f,.060f,one);
            caption("tested",19.43f,23.69f,.49f,.060f,ice);
            caption("support",21.33f,23.69f,.593f,.06f,lime);
        } else {
            float a=s(23.75f,45.29f,t);
            displayRack(*this,true,t,.96f-.86f*a,.13f+.11f*sin(a*pi),1.32f);
            caption("study",23.76f,36.83f,.297f,.038f,ice);
            caption("deployment",24.31f,36.83f,.403f,.059f,one);
            caption("upTo",29.74f,36.83f,.543f,.054f,ice);
            caption("percent",30.44f,36.83f,.664f,.126f,lime);
            caption("plan",36.9f,46,.398f,.064f,ice);
            caption("which",40.72f,46,.521f,.064f,one);
        }
    }else{
        float u=t-60.f;
        if(u<17.82f){
            float theta=sm(-1,19,u);
            displayRack(*this,true,u,theta,.07f+.68f*sm(10.3f,17.92f,u),.19f+1.09f*sm(1.15,6.05,u));
            caption("helios",59.43f,73.46f,.379f,.069f,one);
            caption("wide",64.48f,73.46f,.503f,.066f,lime);
            caption("shelves",73.52f,77.81f,.414f,.068f,one);
            caption("management",74.98f,77.81f,.523f,.047f,ice);
        }else if(u<31.29f){
            float move=sm(17.86,31.35,u);
            displayRack(*this,false,u,1-move,.91f*sm(20.31,25.03,u),.18f+1.13f*sm(24.79,27.68,u));
            caption("mgx2",77.84f,91.23f,.363f,.068f,one);
            caption("tray",80,91.23f,.472f,.058f,ice);
            caption("reach",87.31f,91.23f,.59f,.047f,lime);
        }else{
            alternatives(*this,1.84f+3.05f*sm(31.26,46.10,u));
            text.clear();
            label("wide",.307f,.903f,.041f,1,ice);
            label("mgx2",.695f,.903f,.041f,1,ice);
            title("roles",91.34f,95.42f,.5f,.102f,.052f);
            title("sources",95.48f,98.76f,.5f,.102f,.052f);
            title("service",98.81f,103.45f,.5f,.102f,.052f);
            title("market",103.58f,107.f,.5f,.102f,.049f,0,.5f,lime);
        }
    }
}
