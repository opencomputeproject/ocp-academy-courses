#include "beats.h"
const V limeText={.7,.96,.41},iceText={.39,.85,1},sunText={1,.678,.323},lowText={.71,.80,.88},tealText={.32,.93,.83};
const V lineText={.36,.46,.55};
void writeAt(Renderer& R,string name,float x,float y,V color=one,float opacity=1,float align=0){
    if(opacity>.002f) R.label(name,x/1920.f,y/1080.f,masks.at(name).h/3240.f,opacity,color,align);
}
// Rounded, anti-aliased line in film coordinates.
void pen(Renderer& R,float x0,float y0,float x1,float y1,float width,V color,float alpha=1){
    float f=R.H/1080.f;
    x0*=f;x1*=f;y0*=f;y1*=f;width*=f*.5f;
    float dx=x1-x0,dy=y1-y0,q=1.f/(dx*dx+dy*dy+.00001f);
    int i0=max(0,int(min(x0,x1)-width-1)),i1=min(R.W-1,int(max(x0,x1)+width+1));
    int j0=max(0,int(min(y0,y1)-width-1)),j1=min(R.H-1,int(max(y0,y1)+width+1));
    for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
        float u=sat(((i-x0)*dx+(j-y0)*dy)*q);
        float a=sat(width+.5f-sqrtf(sq(i-x0-u*dx)+sq(j-y0-u*dy)));
        V& p=R.post[j*R.W+i];p=mix(p,color,a*alpha);
    }
}
float rise(float t){return sat((t-rising)/(peak-rising));}
float temperature(float u){
    // An illustrative series sampled once a minute, linearly interpolated.
    const float v[]={22,22,22.5,23,24,24.5,26,26.5,28,28.5,29};
    float x=sat(u)*10;int k=min(9,int(x));return m(v[k],v[k+1],x-k);
}
void timePlot(Renderer& R,float elapsed){
    const float x0=1218,x1=1590;
    for(int j=0;j<3;j++){
        V c=j==1?sunText:j==0?iceText:tealText;
        float y=365+j*151;
        writeAt(R,vector<string>{"rA","rB","rC"}[j],1135,y,c);
        pen(R,x0,y+34,x1,y+34,2.5,lineText,.50);
        for(int k=0;k<=10;k++){
            float x=m(x0,x1,k*.1f);
            pen(R,x,y+32,x,y+41,2.5,lineText,.80);
        }
        auto plotY=[&](float u){return j==1?y+10-(temperature(u)-22)*12.f:y;};
        for(int k=0;k<10;k++){
            float a=k*.1f,b=min(elapsed,a+.1f);if(b<=a)break;
            pen(R,m(x0,x1,a),plotY(a),m(x0,x1,b),plotY(b),6,c);
        }
        float x=m(x0,x1,elapsed),yp=plotY(elapsed);
        pen(R,x,yp,x,yp,20,c);
        writeAt(R,"deg"+to_string(j==1?int(temperature(elapsed)+.5f):j==0?21:23),1652,y,c);
    }
    writeAt(R,"starttemp",1214,467,sunText,s(.15f,.38f,elapsed));
    writeAt(R,"time0",1197,762,lowText);
    writeAt(R,"time10",1620,762,lowText,1,1);
    writeAt(R,"context",1135,898,one);
}
void overlay(Renderer& R){
    float t=R.t;
    float x=t>=callback?1040:1135;
    auto L=[&](string key,float y,V color=one,float op=1){writeAt(R,key,x,y,color,op);};
    auto header=[&](string small,string large){pen(R,x+1,115,x+74,115,7,limeText);L(small,172,limeText);L(large,255);};
    auto item=[&](string k,float y,V color,float op=1){pen(R,x+1,y,x+44,y,6,color,op);writeAt(R,k,x+80,y,color,op);};
    if(t>=callback){
        header("verify","both");
        L("same",343,lowText);L("compare",400,lowText);L("context",457,lowText);
        const int x[3]={1390,1587,1777};
        const string body[3][3]={{"before","temp29","priorJob"},{"after","temp22","job"},{"criteria","target","limit"}};
        for(int k=0;k<3;k++){
            writeAt(R,body[k][0],x[k],530,lowText,1,.5);
            writeAt(R,body[k][1],x[k],623,k==1?limeText:k==0?sunText:one,1,.5);
            writeAt(R,body[k][2],x[k],727,k==1?limeText:one,1,.5);
        }
        L("baseline",623);L("deadline",727);
        pen(R,1040,566,1850,566,2.5,lineText,.85);
        pen(R,1040,788,1850,788,2.5,lineText,.85);
        L("failed1",852,lowText);L("failed2",910,lowText);L("failed3",968,lowText);
    }else if(t<look){
        header("intro","dcim");L("full1",362,lowText);L("full2",419,lowText);
        item("eq",580,one,.70f+.30f*s(equipment-.21f,equipment+.12f,t));
        item("pow",695,limeText,.70f+.30f*s(power-.21f,power+.12f,t));
        item("cool",810,iceText,.70f+.30f*s(cooling-.21f,cooling+.12f,t));
    }else if(t<questions){
        header("read","title");timePlot(R,rise(t));
    }else if(t<confirm){
        header("doubt","why");
        item("sensorQ",440,one);
        item("loadQ",565,one,s(loadQ-.25f,loadQ+.14f,t));
        item("airQ",690,one,s(airQ-.25f,airQ+.14f,t));
        L("period",897,lowText);
    }else if(t<airCheck){
        header("issue","evidence");
        L("probe",409,lowText);L("sensorA",485,sunText);
        float a=s(jobCheck-.23f,jobCheck+.12f,t);
        L("demand",629,lowText,a);L("loadA",705,iceText,a);
        L("period",897,lowText);
    }else if(t<agreement){
        header("flow","return");
        item("coolflow",410,iceText);item("airflow",510,sunText);
        float a=s(airCheck+.45f,airCheck+1.05f,t);
        L("change1",677,one,a);L("change2",751,one,a);
        L("period",897,lowText);
    }else if(t<question){
        header("authorize","owner");
        L("authority1",421,one);L("authority2",498,one);
        L("author3",650,limeText);L("author4",727,limeText);
        L("period",897,lowText);
    }else{
        header("change","verify1");L("verify2",333);
        item("verify3",530,limeText);item("verify4",647,limeText);
        L("period",897,lowText);
    }
}
