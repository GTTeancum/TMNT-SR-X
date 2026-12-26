#include "marvel_product_eula_popup_native.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void){
 MarvelProductEulaGeometry g;
 /* Source asset owner strict typed Popup and original English font metrics:
  * body zone45, title13, child22, text offset16, typed initial width264. */
 assert(marvel_product_eula_popup_native_geometry(480,270,264,264,108,0,8,22,45,13,16,22,&g));
 assert(g.wx==108&&g.wy==60&&g.width==264&&g.height==150&&g.body_height==115&&g.bx==108&&g.by==103&&g.ty==82&&g.sx==174&&g.sy==194&&g.spacing==132);
 assert(!marvel_product_eula_popup_native_geometry(480,270,264,0,108,0,8,22,45,13,16,22,&g));
 assert(!marvel_product_eula_popup_native_geometry(480,270,264,264,108,0,8,22,-1,13,16,22,&g));
 assert(!marvel_product_eula_popup_native_geometry(480,270,264,264,108,0,8,NAN,45,13,16,22,&g));
 puts("HOST actual Popup source geometry fixture: Info 108,60 264x150; title82/body103; options174,194 spacing132; invalid rejected, no actual popup/input");
 return 0;
}
