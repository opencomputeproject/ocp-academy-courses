#include "beats.h"
const V limeText={.7,.96,.41},iceText={.39,.85,1},sunText={1,.678,.323},lowText={.71,.80,.88};
inline void writeAt(Renderer& R,string name,float x,float y,V color=one,float opacity=1,float align=0){
 if(opacity>.002f) R.label(name,x/1920.f,y/1080.f,masks.at(name).h/3240.f,opacity,color,align);
}
inline void overlay(Renderer& R){
    float t=R.t;
    int x=1330;
    auto L=[&](string key,float y,V color=one,float opacity=1){writeAt(R,key,x,y,color,opacity);};
    auto marker=[&](float y,V color,int kind){
        // Short label rules use film coordinates so a supersampled render stays sharp.
        float k=R.H/1080.f;
        for(int j=int((y-3)*k);j<int((y+3)*k);++j)
        for(int i=int(x*k);i<int((x+(kind?75:46))*k);++i)
            R.post[j*R.W+i]=color;
    };
    auto row=[&](string key,float y,V color){
        marker(y,color,0); writeAt(R,key,x+72,y,color);
    };
    marker(192,limeText,1);
    if(t<coil_start||t>=22.30f&&t<mixing_start){
        L("example",247,limeText);
        L("room",352);
        row("supply",545,iceText); row("exhaust",630,sunText);
        if(t>absorb_start && t<return_start){
            L("intake",780,lowText); L("exits",844,lowText);
        }else if(t>=22.30f){
            L("sends",780,lowText);L("returns",840,lowText);
        }else if(t>=return_start){
            L("rises",780,lowText);L("top",840,lowText);
        }
    }else if(t<outdoors_start){
        L("coil",247,limeText);
        L("cool",352);
        L("to",473,lowText);
        float q=s(13.35f,crac_start,t),p=s(15.95f,crah_start,t);
        L("crac",580,iceText,q);L("refrigerant",642,one,q);
        L("crah",766,iceText,p);L("water",828,one,p);
    }else if(t<22.30f){
        L("out",247,limeText);
        L("outside",352);L("roomAir",544,iceText);L("heatOut",621,sunText);
    }else{
        L("compare",247,limeText);
        if(t<containment_start){
            L("mix",353);row("supply",540,iceText);row("exhaust",625,sunText);
            float fade=s(26.45f,recirc_start,t);
            L("trapped",765,sunText,fade);L("inlet",830,sunText,fade);
        }else if(t<conditions_start){
            L("sealed",353);L("contained",426);
            row("supply",574,iceText);row("exhaust",657,sunText);
            L("guided",784,lowText);L("upwards",846,lowText);
        }else{
            L("same",353);L("none",425);
            L("verify",578,limeText);L("count1",673);L("count2",751);L("count3",829);
        }
    }
}
