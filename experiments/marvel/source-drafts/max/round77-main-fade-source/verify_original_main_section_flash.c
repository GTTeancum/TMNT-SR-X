/* Source arithmetic fixture only. Does not invoke Main, Fader, input,
 * a real Popup, accepted-save setter or writer. */
#include "marvel_original_main_section_flash.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void){
 MarvelOriginalMainSectionFlash a;
 assert(marvel_original_main_section_flash(0,0,true,3,&a)&&a.write&&a.visible&&a.timer==0);
 assert(marvel_original_main_section_flash(0,0.024f,true,3,&a)&&a.write&&!a.visible);
 assert(marvel_original_main_section_flash(0,0.048f,true,3,&a)&&a.write&&a.visible);
 assert(marvel_original_main_section_flash(0,0.24f,true,3,&a)&&a.write&&!a.visible);
 assert(marvel_original_main_section_flash(.1f,.2f,false,3,&a)&&!a.write&&a.timer==.1f);
 assert(marvel_original_main_section_flash(.1f,.2f,true,1,&a)&&!a.write&&a.timer==.1f);
 assert(!marvel_original_main_section_flash(NAN,0,true,3,&a));
 assert(!marvel_original_main_section_flash(0,-1,true,3,&a));
 unsigned diff=0;
 for(unsigned i=0;i<30000;++i){
  float t=(float)i*.00001f;assert(marvel_original_main_section_flash(0,t,true,3,&a));
  bool old=fmodf(t,.048f)<.024f&&t<.24f;diff+=(old!=a.visible);
 }
 /* Exact float boundary around original
  * widened double remainder. */
 float t=nextafterf(.048f,0);assert(marvel_original_main_section_flash(0,t,true,3,&a)&&!a.visible);
 assert(marvel_original_main_section_flash(0,.048f,true,3,&a)&&a.visible);
 printf("Original fade flash source arithmetic PASS (no source state or acceptance), 30000 samples legacy differences=%u\n",diff);
}
