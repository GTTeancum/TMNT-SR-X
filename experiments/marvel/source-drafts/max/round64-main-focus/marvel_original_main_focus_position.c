#include "marvel_original_main_focus_position.h"
#include <math.h>
bool marvel_original_main_focus_position(const bool*hidden,size_t count,int32_t base,int32_t selected,int32_t shown,const float offset[2],const float arrow[2],const float cursor[2],const float position[2],MarvelOriginalMainFocusPosition*out){
 if(!out||!hidden||!count||count>MARVEL_MAIN_FOCUS_MAX_ITEMS||base<0||(size_t)base>=count||selected<0||(size_t)selected>=count||shown<0||shown>MARVEL_MAIN_FOCUS_MAX_ITEMS||!offset||!arrow||!cursor||!position)return false;
 MarvelOriginalMainFocusPosition result={0};float p[2];
 for(unsigned k=0;k<2;k++){
  if(!isfinite(offset[k])||!isfinite(arrow[k])||!isfinite(cursor[k])||!isfinite(position[k]))return false;
  p[k]=-((float)base*offset[k]);if(!isfinite(p[k]))return false;
 }
 /* Actual source assigns Position2D before Hidden test; even hidden
  * rows preceding actual BasePosition advance the running position. */
 for(size_t i=0;i<count;i++){
  for(unsigned k=0;k<2;k++)result.items[i][k]=p[k];
  if(!hidden[i]||i<(size_t)base)for(unsigned k=0;k<2;k++){p[k]+=offset[k];if(!isfinite(p[k]))return false;}
 }
 float visible_limit=(float)(shown?shown:(int32_t)count);
 result.arrow_down[0]=visible_limit*offset[0]+arrow[0];
 result.arrow_down[1]=visible_limit*offset[1]-arrow[1];/* actual source no raw/animated scroll arrow: height0 */
 result.arrow_up[0]=arrow[0];result.arrow_up[1]=arrow[1];
 for(unsigned k=0;k<2;k++){
  result.cursor[k]=(cursor[k]+position[k])+result.items[selected][k];
  if(!isfinite(result.cursor[k])||!isfinite(result.arrow_down[k])||!isfinite(result.arrow_up[k]))return false;
 }
 *out=result;return true;
}
