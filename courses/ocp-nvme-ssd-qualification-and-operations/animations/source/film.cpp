#include "renderer.h"
#include "shared.h"
#include "studio.h"
#include "model.h"
#include "hardware.h"
#include "figures.h"
#include "operations.h"
#include "change.h"
#include "cue.h"
void Renderer::mainScene(){
 Time k={t,{0,cue::b,cue::c,cue::d,cue::end},cue::scene};
 switch(cue::scene){
 case 0: intro(*this,k);break;
 case 1: profiles(*this,k);break;
 case 2: latency(*this,k);break;
 case 3: snapshot(*this,k);break;
 case 4: transfer(*this,k);break;
 case 5: attest(*this,k);break;
 default:stage(*this,-.47f,.77f,4.97f);drive(Rig(*this),t>0?10:0,.67);break;
 }
}
void Renderer::render(float T){
 for(float cut:cue::cuts){
  if(T<cut-.251f||T>cut+.186f)continue;
  float u=sm(cut-.251f,cut+.186f,T);
  drawShot(min(T,cut-.001f));auto left=output;
  drawShot(max(T,cut+.001f));
  for(size_t i=0;i<output.size();i++)output[i]=(unsigned char)(.5f+m(float(left[i]),float(output[i]),u));
  return;
 }
 drawShot(T);
}
#include "export.h"
