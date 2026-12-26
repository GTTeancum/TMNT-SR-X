#include "marvel_original_main_panel_slide.h"
#include <math.h>
bool marvel_original_main_panel_slide(float remaining,float dt,float start_x,float width,bool closing,MarvelOriginalMainPanelSlide*out){
 if(!out||!isfinite(remaining)||remaining<0.f||remaining>.3f||!isfinite(dt)||dt<0.f||
    !isfinite(start_x)||!isfinite(width)||(closing?width<=0.f:width!=0.f))return false;
 /* #1877 timer subtract and t = float(1 - timer/.3), then Clamp.
  * #12214/12217/12218 original easing 2,2 dispatches #12230 Sine.
  * Source converts (sin(t*float(pi)-float(pi/2))+1) to float before
  * /2, widens that float for double interpolation, then narrows. */
 float timer=remaining-dt,t=1.f-timer/.3f;
 if(t<0.f)t=0.f;else if(t>1.f)t=1.f;
 float eased=(float)(sin((double)t*3.1415927410125732-1.5707963705062866)+1.0)/2.f;
 double alpha_from=closing?.5:0.,alpha_to=closing?0.:.5;
 float x=(float)((double)start_x+((double)width-(double)start_x)*(double)eased);
 float a=(float)(alpha_from+(alpha_to-alpha_from)*(double)eased);
 if(!isfinite(x)||!isfinite(a)||a<0.f||a>.5f)return false;
 /* Original branch strictly timer < 0. At exactly zero still
  * sets position/color and remains in state9 until subsequent tick. */
 *out=(MarvelOriginalMainPanelSlide){.remaining=timer<0.f?0.f:timer,.position_x=x,.black_alpha=a,.change_state=timer<0.f};
 return true;
}
