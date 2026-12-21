#include "renderer.h"
#include "shared.h"
#include "studio.h"
#include "figures.h"
#include "cue.h"
void Renderer::mainScene(){
 Time k={t,{0,cue::b,cue::c,cue::d,cue::end},cue::scene};
 profiles(*this,k);
}
void Renderer::render(float T){drawShot(T);}
#include "export.h"
