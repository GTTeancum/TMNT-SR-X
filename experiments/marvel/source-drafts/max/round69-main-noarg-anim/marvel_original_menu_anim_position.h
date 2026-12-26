#ifndef MARVEL_ORIGINAL_MENU_ANIM_POSITION_H
#define MARVEL_ORIGINAL_MENU_ANIM_POSITION_H
#include <stdbool.h>
#include <math.h>
#include <stdint.h>
/* Actual original source Animator2d.Render(noargs) => numeric layerDepth0,
 * current identity scale/no rotation, ordinary menu source float pose.
 * Native physical target clips; no stock 400x240 pre-cull or pixel floor. */
static inline bool marvel_original_menu_anim_position(float x,float y,int32_t off_x,int32_t off_y,float depth,float*left,float*top){
 if(!left||!top||!isfinite(x)||!isfinite(y)||depth!=0.f)return false;
 float a=x+(float)off_x,b=y+(float)off_y;
 if(!isfinite(a)||!isfinite(b))return false;
 *left=a;*top=b;return true;
}
#endif
