// The scene represents sources and power flow, not wiring, switching instructions or times.
#include "cue.h"
const V ash={.064,.11,.155},leaf={.49,1,.18},leafText={.71,.96,.49},ice={.5,.83,1},honey={1,.685,.31};
void tower(Renderer& R,V p,bool active){
 auto edge=[&](V a,V b,float w=.019){R.tube(p+a,p+b,w,Mat(titanium,.49),8);};
 for(int a:{1,-1})for(int b:{1,-1}){
  V v={.316f*a,0,.238f*b},w={.075f*a,1.66,.053f*b};
  R.box(p+v,V{.144,.11,.137},Mat(metal),.014);
  edge(v,w,.029f);
  for(int i=0;i<5;i++){
   float u=i*.20f,h=u+.20f;
   V s1=mix(v,w,u),s2=mix(v,w,h);
   edge(s1,s2*V{-1,1,1},.014f); edge(s1,s2*V{1,1,-1},.014f);
  }
 }
 for(int z=0;z<2;z++){
  float y=1.15f+z*.397f;
  for(int k:{1,-1}){
   edge(V{0,y-.09f,0},V{.51f*k,y,0});edge(V{.51f*k,y,0},V{0,y+.123f,0});
   for(int i=0;i<5;i++)R.rod(p+V{.471f*k,y-.035f*i,0},Y,.048,.028,Mat(graph,.33),12);
   V p1=p+V{.471f*k,y-.155f,0};
   R.dotglow(p1,active?aqua:metal*.063f,.042f);
   Track line(p1);line.curve(p1-Z*.32f-Y*.18f,p1-Z*.68f-Y*.16f,p1-Z*1.04f);
   R.cable(line.pts,.009f,Mat(metal,.13f,active?aqua*.17f:O));
  }
 }
}
void gen(Renderer& f,V p,bool active,float phase,float rate){
 f.box(p+Y*.105f,V{1.45,.21,.8},Mat(ash,.32),.04);
 for(int j:{-1,1})f.box(p+V{0,.062f,.403f*j},V{1.34,.048,.068},Mat(metal,.39),.009);
 f.box(p+V{-.475,.66,0},V{.452,.90,.716},Mat(graph,.33),.029);
 fan(f,p+V{-.471,.712,.387},.196f,phase,1,.37f*rate);
 for(int i=0;i<5;i++)f.box(p+V{-.469f,.295f+.047f*i,.364f},V{.358,.022,.044},Mat(titanium,.39),.005);
 f.rod(p+V{.4,.509,0},X,.25,.487,Mat(titanium,.31),32);
 for(int i=0;i<12;i++)f.rod(p+V{.24f+.032f*i,.51,0},X,.274,.021,Mat(ash,.2),26);
 f.box(p+V{.497,.87,0},V{.386,.284,.46},Mat(metal,.4f),.031);
 f.box(p+V{.5,.881,.243},V{.291,.11,.02},Mat(black),.006);
 f.box(p+V{.5,.881,.26},V{.224,.051,.014},lit(active?leaf:rate>.01f?gold:metal*.13f));
 f.box(p+V{-.025,.549,0},V{.465,.64,.594},Mat(V{.017,.124,.125},.39),.04);
 for(int j=0;j<4;j++){
  V v=p+V{-.19f+.103f*j,.86,0};f.rod(v,Y,.055,.21,Mat(titanium,.38));
  Track q(v+Y*.073f);q.curve(v+Y*.138f+Z*.271f,v+Z*.356f,v-Y*.178f+Z*.356f);
  f.cable(q.pts,.034,Mat(metal,.35));
 }
 f.rod(p+V{-.03f,1.205,-.143},X,.075,.61,Mat(titanium,.41));
 f.rod(p+V{.104f,1.06,-.143},Y,.036,.29,Mat(metal));
}
void cab(Renderer&f,V p,int kind,bool live,bool reserve){
 const float h=kind==0?1.22f:kind==1?1.56f:1.86f;
 const float w=kind==0?.69f:kind==1?.83f:.81f;
 f.box(p+Y*h*.5f,V{w,h,.746},Mat(ash,.32),.025f);
 for(int j:{-1,1}){
  f.box(p+V{j*(w*.5f-.033f),h*.5f,.381f},V{.06f,h,.071f},Mat(titanium,.53),.012f);
  f.box(p+V{0,h*.5f+j*(h*.5f-.044f),.38f},V{w,.088,.075},Mat(metal,.4),.014);
 }
 V val=(live?leaf:metal*.065f);
 if(kind==2) {
  for(int i=0;i<10;i++){
   V q=p+V{0,.17f+i*.167f,.405};
   f.box(q,V{.65,.149,.16},Mat(graph,.22),.014f);
   for(int k=0;k<5;k++){
    V a=q+V{-.236f+.097f*k,0,.087};
    f.box(a,V{.076,.106,.019},Mat(black,.2),.006);
    f.box(a+Y*.029f+Z*.011f,V{.058,.009,.007},Mat(titanium,.29));
    f.dotglow(a-Y*.025f+Z*.014f,leaf*(.42f+.7f*sq(sinf(f.t*3.74+i*k))),.008);
   }
   f.box(q+V{.236,.019,.083},V{.084,.021,.014},lit(val));
  }
 }else{
  for(int i=0;i<8;i++)f.box(p+V{0,.145f+i*.038f,.387},V{w-.193f,.026f,.038},Mat(black),.003f);
  f.box(p+V{0,h-.281f,.391},V{w-.214f,.235,.035},Mat(black),.007f);
  f.box(p+V{-.043f,h-.283f,.412},V{w-.383f,.128,.027},lit(val*.37f),.006f);
  for(int i=0;i<4;i++)f.dotglow(p+V{w*.5f-.161f,h-.331f+.029f*i,.419},val*.74f,.012f);
  if(kind==1){
   for(int j=0;j<4;j++){
    V a=p+V{0,.528f+j*.147f,.39};
    f.box(a,V{.658,.128,.046},Mat(graph,.28),.009f);
    f.box(a+Z*.027f,V{.56,.032,.023},lit(reserve?gold:mist*.19f));
   }
  }else{
   for(int j=0;j<3;j++)f.box(p+V{-.162f+j*.163f,.587,.39},V{.105,.19,.041},Mat(graph,.27),.009f);
  }
 }
 f.box(p+V{0,.044,.424},V{w-.126f,.018,.007},lit(val));
}
void Renderer::mainScene(){
 t=min(t,c::conclusion+.32f);
 const float failure=9.37f,ready=13.62f,sw=14.42f;
 bool mains=t<failure,battery=t>=failure&&t<sw,backup=t>=sw;
 float running=s(c::generator,c::generator+.90f,t),level=backup?1:0;
 cy=.481f;bg1=V{.002,.005,.009};bg2=V{.024,.059,.104};background();
 light(V{-2.5,2.8,1},mist*.65f,2.8f);light(V{.49,2.54,.44},mist*.67f,1.673f);light(V{2.72,2.59,1.17},aqua*.45f,1.49);
 exposure=.76f;glare=.07f;bloom=.296f;
 float orbit=1-sm(.004f,7.95f,t);
 V aim=V{-.07f,.62f,0};cam(aim+V{-1.35f*orbit,1.75f+.42f*orbit,8.53f},aim,33,0,.39f,0,0,-.04);
 V a={-3.423,0,0},b={-1.78,0,0},d={.099,0,0},e={1.76,0,0},l={3.4,0,0};
 // A single source is selected at a time. The rack and UPS output remain active.
 for(V p:{a,b,d,e,l}){
  float w=p.x==b.x?1.553f:1.16f;
  box(p-Y*.061f,V{w,.13,1.175f},Mat(ash,.41),.055);
  box(p-Y*.115f,V{w-.06f,.052,1.13f},Mat(metal,.41),.009f);
  line(p+V{-.38f,-.06,.588f},p+V{.38f,-.06,.588f},mist*.26f,.011f);
 }
 tower(*this,a,mains);gen(*this,b,backup,max(0.f,t-c::generator)*running*5.2f,running);
 cab(*this,d,0,!battery,false);cab(*this,e,1,true,battery);cab(*this,l,2,true,false);
 auto trace=[&](V p,V q,V col,bool on){
  V n=unit(q-p);float L=len(q-p);tube(p,q,.033f,Mat(graph,.21f,on?col*.59f:mist*.074f),12);
  if(!on)return;
  for(float x=frac(t*2.58f)*.367f;x<L;x+=.367f){
   V h=p+n*x;
   line(h,h-n*.08f,one*1.59f,-4.9f,1);
  }
 };
 // Two tracks meet under the distribution cabinet. The elevated utility track bypasses the generator bay.
 V g0=a+V{.067,1.503,0},g1=V{-.214,1.503,-.11};
 trace(g0,g1,aqua,mains);trace(g1,V{-.214f,1.204f,-.11f},aqua,mains);
 trace(b+V{.657,.444,.277},d+V{-.342f,.444,.277},leaf,backup);
 trace(d+V{.341,.44,.31},e+V{-.4,.44,.31},backup?leaf:aqua,!battery);
 trace(e+V{.4,.44,.31},l+V{-.4,.44,.31},leaf,true);
 if(battery)light(e+Y*.83f,gold,1.8f);
 auto tag=[&](V p,string text,V col,float h=.041f){auto u=project(p);label(text,u.x/W,.705f,h,1,col);};
 tag(a,"utility",mains?ice:honey);tag(b,"generator",backup?leafText:one,.038);tag(d,"panel",one,.039);tag(e,"ups",battery?honey:one,.042);tag(l,"equipment",leafText,.039);
 string h=mains?"online":t<c::bridge?"fail":t<c::generator?"bridge":t<ready?"start":t<sw?"ready":t<c::conclusion?"selected":"final";
 label(h,.5,.084f,.055f,1,mains?ice:battery?honey:leafText);
 label(t<18.86f?"footer":"checks",.5,.925f,.038,1,t<18.86f?V{.74,.818,.91}:one);
 // The strip is a supply-state indicator, not an oscilloscope or a time scale.
 label("load",.5,.822,.043f,1,leafText);
 for(float x : {.059f,.662f}){
  const float stop=x+.279f;
  for(int y=int(.82*H);y<=int(.825*H);y++)for(int i=int(x*W);i<int(stop*W);i++){
   float q=(float(i)/W-x)/.279f;
   beauty[y*W+i]=leaf*(.57f+.88f*gauss(12*(q-frac(t*.61f))));
  }
 }
}
