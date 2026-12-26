#include "marvel_original_menu_anim_position.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 float x=0,y=0;
 assert(marvel_original_menu_anim_position(420.25f,250.5f,-8,3,0.f,&x,&y)&&x==412.25f&&y==253.5f);
 assert(marvel_original_menu_anim_position(-1.25f,-2.75f,2,-4,0.f,&x,&y)&&x==.75f&&y==-6.75f);
 assert(marvel_original_menu_anim_position(481.5f,271.25f,0,0,0.f,&x,&y)&&x==481.5f&&y==271.25f);
 assert(!marvel_original_menu_anim_position(2,3,0,0,1.f,&x,&y));
 assert(!marvel_original_menu_anim_position(2,3,0,0,.5f,&x,&y));
 assert(!marvel_original_menu_anim_position(NAN,3,0,0,0.f,&x,&y));
 assert(!marvel_original_menu_anim_position(2,INFINITY,0,0,0.f,&x,&y));
 assert(!marvel_original_menu_anim_position(2,3,0,0,0.f,NULL,&y));
 assert(!marvel_original_menu_anim_position(2,3,0,0,0.f,&x,NULL));
 puts("original noarg Animator fractional source placement/depth0 3 positive /6 negative PASS");
}
