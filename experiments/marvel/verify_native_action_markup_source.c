/* Actual authored source projection. This test does not manufacture a live
 * user controller, effective remap state or native button draws. */
#include "marvel_native_action_markup.h"
#include "marvel_stage01_grab_reaction_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes grab=file(argv[1]),input=file(argv[2]);MarvelStage01GrabReactionMenu m={0};
 assert(marvel_stage01_grab_menu_read(B("Menu\\Project\\GrabReaction"),grab,&m));
 MarvelCookedBytes id;size_t consumed;
 assert(marvel_native_action_markup_token(m.override_string,0,&id,&consumed)&&consumed==m.override_string.size);
 assert(marvel_cooked_string_equals(id,"PlayerTeamSwap"));
 MarvelCookedPlayerInputAction actions[128];MarvelCookedPlayerInputData data[1024];MarvelCookedPlayerInputDirection dirs[32];
 MarvelCookedPlayerInputCatalog c={.actions=actions,.inputs=data,.directions=dirs,.action_capacity=128,.input_capacity=1024,.direction_capacity=32};
 assert(marvel_cooked_player_input_catalog_read(input,&c,NULL));
 const MarvelCookedPlayerInputAction*a=NULL;
 for(size_t i=0;i<c.action_count;i++)if(marvel_cooked_string_equals(c.actions[i].name,"PlayerTeamSwap"))a=c.actions+i;
 assert(a&&a->input_count==3&&a->first_input<c.input_count);
 /* Pure normal-source projection test using actual authored list rows.
  * The control family0 descriptor here is diagnostic, not actual live
  * current user input state or original effective remap proof. */
 MarvelOriginalEffectiveAction observation={.action_id=id,.inputs=data+a->first_input,.input_count=a->input_count,
   .controller=1,.source_generation=1,.controller_type=0,.button_family=0,.forced_button_family=10,.actual_is_controller=true};
 MarvelOriginalActionCombo combo;assert(marvel_native_action_combo_select(&observation,&combo));
 assert(combo.count==1&&combo.ids[0]==8&&combo.family==0);
 assert(!strcmp(marvel_controller_source_key(combo.ids[0],combo.family,false),"Global\\Controller\\Windows\\ButtonLT"));
 printf("Actual GrabReaction typed markup and Player input source rows: first authored normal-controller button ID8, original family0 texture key, no live action/controller/native draw proof\n");
 free((void*)grab.data);free((void*)input.data);return 0;
}
