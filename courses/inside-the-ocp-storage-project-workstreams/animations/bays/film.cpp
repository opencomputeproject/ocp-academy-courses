#include "renderer.h"
#include "shared.h"
#include "studio.h"
#include "clock.h"
#include "drive.h"
#include "cue.h"
#include "instrument.h"
#include "platform.h"
#include "acoustics.h"
void Renderer::mainScene(){
 Time k={t,{0,cue::b,cue::c,cue::d,cue::e,cue::end},cue::scene};
 sequence(*this,k);
}
void Renderer::render(float T){
 for(float cut:cue::cuts){
  if(T<cut-.24f||T>cut+.145f)continue;
  float u=sm(cut-.24f,cut+.145f,T);
  drawShot(min(T,cut-.001f));auto left=output;
  drawShot(max(T,cut+.001f));
  for(size_t i=0;i<output.size();i++)output[i]=(unsigned char)(.5f+m(float(left[i]),float(output[i]),u));
  return;
 }
 drawShot(T);
}
#include "export.h"
