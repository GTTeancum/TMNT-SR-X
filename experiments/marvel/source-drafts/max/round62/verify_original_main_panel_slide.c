#include "marvel_original_main_panel_slide.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static void eq(float x,float y){assert(fabsf(x-y)<=.00001f);}
int main(void){
 MarvelOriginalMainPanelSlide s={0};
 /* Pure arithmetic only: source authored .3 timer and synthetic
  * fixture widths/start for calculation; no menu/input/consent owner. */
 assert(marvel_original_main_panel_slide(.3f,0,480,0,false,&s));eq(s.position_x,480);eq(s.black_alpha,0);assert(!s.change_state);
 assert(marvel_original_main_panel_slide(.3f,.15f,480,0,false,&s));eq(s.position_x,240);eq(s.black_alpha,.25f);assert(!s.change_state);
 assert(marvel_original_main_panel_slide(.3f,.3f,480,0,false,&s));eq(s.position_x,0);eq(s.black_alpha,.5f);assert(!s.change_state&&s.remaining==0);
 assert(marvel_original_main_panel_slide(0,.001f,480,0,false,&s));eq(s.position_x,0);eq(s.black_alpha,.5f);assert(s.change_state&&s.remaining==0);
 assert(marvel_original_main_panel_slide(.3f,.15f,0,300,true,&s));eq(s.position_x,150);eq(s.black_alpha,.25f);assert(!s.change_state);
 assert(marvel_original_main_panel_slide(.3f,.4f,0,300,true,&s));eq(s.position_x,300);eq(s.black_alpha,0);assert(s.change_state);
 assert(!marvel_original_main_panel_slide(.3f,.1f,0,0,true,&s));
 assert(!marvel_original_main_panel_slide(.3f,.1f,480,300,false,&s));
 assert(!marvel_original_main_panel_slide(.31f,.1f,480,0,false,&s));
 assert(!marvel_original_main_panel_slide(-.01f,.1f,480,0,false,&s));
 assert(!marvel_original_main_panel_slide(.3f,-.1f,480,0,false,&s));
 assert(!marvel_original_main_panel_slide(.3f,NAN,480,0,false,&s));
 assert(!marvel_original_main_panel_slide(.3f,.1f,INFINITY,0,false,&s));
 assert(!marvel_original_main_panel_slide(.3f,.1f,480,0,false,NULL));
 puts("original source panel Sine/strict timer arithmetic 6+/8- PASS; no source action");
 return 0;
}
