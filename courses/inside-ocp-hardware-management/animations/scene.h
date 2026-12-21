// Studio colors, world axes and aperture follow the HBF / DC Basics renderer.
#include "cues.h"
const V leaf={.37f,1.05f,.083f}, ice={.107f,.69f,1.23f}, midnight={.003,.009,.022};
const V mint=V{184,240,112}/255.f, snow=V{159,222,255}/255.f, honey=V{255,201,102}/255.f;
const V steelBlue={.031,.066,.108},amber={1.36,.564,.022};
V orbit(float az,float el){return {sinf(az)*cosf(el),sinf(el),cosf(az)*cosf(el)};}
#include "studio.h"
#include "devices.h"
void stage(Renderer& f,V target,float d,float az,float el,float dy=.04f,float dx=0.f){
    f.cam(target+orbit(az,el)*d,target,34,0,2.14,0,dx,dy);
    lightBox(f,target,max(1.1f,d*.226f));
    f.exposure=.76f;f.bloom=.277f;f.glare=.167f;
    floorGrid(f,73,2.24);
}
// Onset and fade windows in narration time, independent of framerate.
float gate(float t,float a,float b,float fade=.32f){return s(a,a+fade,t)*s(b,b-fade,t);}
void labelAt(Renderer&f,string key,float x,float y,float a,float b,V ink=one,float h=.051f){
    f.label(key,x,y,h,gate(f.t,a,b),ink);
}
void centered(Renderer&f,string key,float a,float b,V ink=one,float h=.055f){
    labelAt(f,key,.5f,.097f,a,b,ink,h);
}
void travel(Renderer&f,V a,V b,float start,float end,V color,float thickness,float lift=0.f){
    float u=s(start,end,f.t),v=gate(f.t,start,end,.18f);
    if(v<.001f)return;
    auto pt=[&](float r){return mix(a,b,r)+Y*(lift*4*r*(1-r));};
    V pos=pt(u);
    for(int i=0;i<7;i++){
        float p=max(0.f,u-.022f*i);
        f.line(pt(p),pt(max(0.f,p-.022f)),color*((1.f-i*.126f)*v),thickness*(1.5f-i*.095f));
    }
    f.box(pos,V{2.5f,1.5f,1.5f}*thickness,lit(color*1.55f*v),thickness*.16f);
    f.dotglow(pos,color*v*.76f,thickness*3.4f);
}
#if FILM==1
#include "controller.h"
#elif FILM==2
#include "channels.h"
#else
#include "fleet.h"
#endif
