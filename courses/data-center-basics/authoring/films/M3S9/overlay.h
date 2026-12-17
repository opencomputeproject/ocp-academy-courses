#include "beats.h"
// Compose the meters and unscaled text after cinematic tone mapping.
// The amounts and change windows follow the approved allocation example.
inline float ramp(float t,float start,float end){return sat((t-start)/(end-start));}
inline void overlay(Renderer& R){
    float t=min(R.t,decision_start),a=ramp(t,demand_start,demand_end),b=ramp(t,limit_start,limit_end);
    float k=R.H/1080.f;
    const V mint={.65,.92,.39},sky={.365,.82,1},ice={.77,.86,.94},amber={1,.685,.345},muted={.145,.215,.287};
    float cap=s(limit_end,limit_end+.24f,t);
    float hold=s(decision_start-.42f,decision_start,t);
    auto label=[&](string key,float x,float y,V color,float opacity=1,float align=0.f){
        if(opacity<=.001)return;
        R.label(key,x/1920.f,y/1080.f,masks.at(key).h/3240.f,opacity,color,align);
    };
    auto stroke=[&](float x,float y,float x1,float y1,float radius,V color,float opacity=1){
        float dx=x1-x,dy=y1-y;
        for(int j=max(0,int((min(y,y1)-radius-2)*k));j<min(R.H,int((max(y,y1)+radius+2)*k));++j)
         for(int i=max(0,int((min(x,x1)-radius-2)*k));i<min(R.W,int((max(x,x1)+radius+2)*k));++i){
            float u=i/k-x,v=j/k-y;
            float q=sat((u*dx+v*dy)/(dx*dx+dy*dy+.00001f));
            float d=sqrtf(sq(u-q*dx)+sq(v-q*dy));
            V& pix=R.post[j*R.W+i];
            pix=mix(pix,color,opacity*sat((radius-d)*k+.5f));
        }
    };
    const int left=1034,right=1801;
    stroke(left+1,138,left+48,138,3.2,mint);
    label("eg",left+73,138,mint);
    label("head",left-4,217-9*cap,one,s(.45f,.0f,cap));
    label("done",left-4,217+9*(1-cap),one,s(.5f,1.f,cap));
    float val[]={25+12.5f*(a+b),30+25*a+27*b,35+30*a+35*b};
    V colors[]={mint,sky,amber};
    string names[]={"space","power","cooling"};
    for(int i=0;i<3;i++){
        float y=333+i*148;
        V col=colors[i];
        label(names[i],left,y,i==2?mix(one,amber,cap):one);
        label("v"+to_string(int(floorf(val[i]+.5f))),right,y,col,1,1);
        float yc=y+53,wt=(right-left),stop=wt*val[i]/100;
        int segments=i==0?8:1;
        float gap=i==0?17:0;
        for(int j=0;j<segments;++j){
            float start=wt*j/segments+gap*.5f;
            float end=wt*(j+1)/segments-gap*.5f;
            float edge=min(end,stop);
            stroke(left+start+3,yc,left+end-3,yc,9,muted);
            if(edge>start+6)stroke(left+start+3,yc,left+edge-3,yc,9,col);
        }
        if(i>0)stroke(right+4,yc-16,right+4,yc+16,2.35,i==2?mix(ice,amber,cap):ice);
    }
    label("network",left,778,ice);
    // A relative history trace, never a bandwidth allocation or a capacity limit.
    float from=left+326,base=808,prev=base;
    for(int j=0;j<=152;j++){
        float x=m(from,right,j/152.f),u=t-6.0f*(1.f-j/152.f);
        float h=12+17*s(4.5f,6.4f,u)+12*s(10.22f,11.97f,u);
        float y=base-h*(1+.21f*sinf(6*u)+.19f*cosf(11*u)+.11f*sinf(21*u));
        stroke(x,base,x,y,1.95,sky,.12f);
        if(j)stroke(x-(right-from)/152,prev,x,y,2.5,sky,.96);
        prev=y;
    }
    stroke(right,prev,right,prev,6.7,sky);
    stroke(left,861,right,861,1.1,muted);
    float third=s(6.6f,7.1f,t),fourth=s(11.70f,12.16f,t);
    label("two",left,931,ice,s(.42f,0.f,third));
    label("three",left,931,ice,s(.50f,1.f,third)*s(.45f,0.f,fourth));
    label("four",left,931,mint,s(.50f,1.f,fourth)*s(.45f,0.f,hold));
    hold=s(.5f,1.f,hold);
    if(hold>.001){
        for(int x:{left+7,left+25})stroke(x,917,x,945,5.5,amber,hold);
        label("hold",left+59,931,amber,hold);
    }
}
