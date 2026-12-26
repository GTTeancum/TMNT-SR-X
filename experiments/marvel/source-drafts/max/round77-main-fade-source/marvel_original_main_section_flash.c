#include "marvel_original_main_section_flash.h"
#include <math.h>
bool marvel_original_main_section_flash(float timer,float dt,bool title_visible,unsigned next,MarvelOriginalMainSectionFlash*out){
 if(!out||!isfinite(timer)||!isfinite(dt)||timer<0||dt<0)return false;
 *out=(MarvelOriginalMainSectionFlash){.timer=timer};
 if(!title_visible||next!=3)return true;
 const float t=timer+dt;
 if(!isfinite(t))return false;
 /* Original IL0067 writes float, IL0078 conv.r8, rem double .048,
  * comparison against widened actual source float .024000000208616257;
  * timer cutoff is original single precision .23999999463558197. */
 out->timer=t;out->write=true;
 out->visible=fmod((double)t,0.048)<0.024000000208616257&&t<0.23999999463558197f;
 return true;
}
