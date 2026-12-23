#include "marvel_grab_menu_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelCookedBytes key={(const uint8_t*)"Menu\\Project\\GrabReaction",25},source={b,(size_t)n};
 key.size=sizeof("Menu\\Project\\GrabReaction")-1;
 MarvelGrabMenuRuntime o={0};assert(marvel_grab_menu_runtime_load(&o,key,source,1));
 const Menu*first=&o.menu;const MarvelGrabRuntimeControl*control=&o.button;
 MarvelStage01GrabMenuLease l={0};assert(marvel_grab_menu_runtime_bind(&o,&l));
 assert(l.menu.actual_game_menu==first&&l.control.actual_menu_text_control==control);
 assert(!marvel_grab_menu_runtime_live(&o,true));
 assert(marvel_grab_menu_runtime_get(&o,key,1)==&o&&marvel_grab_menu_runtime_load(&o,key,source,1));
 assert(&o.menu==first&&&o.button==control);
 /* Original source context on this host test has no active Scene; do not
  * manufacture a native active collision manager for a passing receipt. */
 assert(marvel_grab_menu_runtime_init_reset(&o,NULL,NULL));
 assert(marvel_grab_menu_runtime_init_reset(&o,NULL,NULL)&&marvel_grab_menu_runtime_live(&o,true));
 assert(o.init_visits==2&&o.reset_visits==2&&o.button.parent==&o.group&&o.button.max_lines==INT_MAX);
 assert(marvel_cooked_string_equals(o.button.override_text,"[action=PlayerTeamSwap]"));
 printf("Actual typed cached native GrabReaction: real root/menu+same mutable ButtonToPress, two Init/Reset visits, authored markup unchanged; no active scene or font draw\n");
 marvel_grab_menu_runtime_release(&o);free(b);return 0;
}
