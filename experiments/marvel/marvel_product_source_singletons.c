#include "marvel_product_source_singletons.h"
static bool live(const MarvelProductSourceSingletons*s){return s&&s->prepared&&!s->failed&&s->globals&&s->globals->prepared&&!s->globals->failed&&
 s->ops&&s->generation==s->globals->generation&&s->serial==s->globals->serial&&s->ops->owns_actual_application(s->ops->ctx,s->generation);}
static bool fail(MarvelProductSourceSingletons*s){if(s)s->failed=true;return false;}
static bool alloc(MarvelProductSourceSingletons*s,uint64_t*id){
 if(!live(s)||!id||*id)return false;
 if(!marvel_product_global_services_identity_begin(s->globals))return false;
 bool ok=*s->serial<UINT64_MAX;if(ok)*id=++*s->serial;
 return marvel_product_global_services_identity_end(s->globals)&&ok;
}
bool marvel_product_source_singletons_prepare(MarvelProductSourceSingletons*s,const MarvelProductSourceSingletonOps*o,MarvelProductGlobalServices*g){
 if(!s||s->prepared||s->failed||!o||!g||!g->prepared||g->failed||!g->serial||!o->owns_actual_application||
 !o->owns_player_manager_type||!o->owns_character_manager_getter||!o->owns_player_manager_getter||!o->owns_game_info_getter||
 !o->read_actual_editor_mode||!o->owns_actual_gameinfo_mutation||!o->owns_actual_context_manager)return false;
 *s=(MarvelProductSourceSingletons){.ops=o,.globals=g,.generation=g->generation,.serial=g->serial,.prepared=true};return live(s);
}
bool marvel_product_source_player_singleton(void*u,uint64_t*out){
 MarvelProductSourceSingletons*s=u;if(!live(s)||!out||!s->globals->constructed||!s->ops->owns_player_manager_type(s->ops->ctx)||
 !s->ops->owns_player_manager_getter(s->ops->ctx))return false;
 /* Actual source ctor/publication. GlobalServices immediately runs the
  * exact native PlayerManager ctor, then actual four SaveGame Init. */
 if(!s->player&&!alloc(s,&s->player))return fail(s);
 if(s->globals->data->players_constructed&&s->globals->data->player_manager!=s->player)return fail(s);
 *out=s->player;return true;
}
bool marvel_product_source_character_singleton(void*u,uint64_t*out){
 MarvelProductSourceSingletons*s=u;if(!live(s)||!out||!s->globals->constructed||!s->ops->owns_character_manager_getter(s->ops->ctx))return false;
 if(!s->character&&!alloc(s,&s->character))return fail(s);
 if(s->globals->data->characters_loaded&&s->globals->data->character_manager!=s->character)return fail(s);
 *out=s->character;return true;
}
bool marvel_product_source_character_construct_owns(void*u,uint64_t id){
 MarvelProductSourceSingletons*s=u;return live(s)&&s->character==id&&id&&
 !s->globals->data->characters_loaded&&s->ops->owns_character_manager_getter(s->ops->ctx);
}
bool marvel_product_source_character_init(void*u,uint64_t id,uint64_t*out){
 MarvelProductSourceSingletons*s=u;bool editor=true;
 if(!live(s)||!out||s->character_initialized||id!=s->character||!id||
 !marvel_product_global_services_step_current(s->globals,MARVEL_GLOBAL_CHARACTER_MANAGER)||
 !s->ops->read_actual_editor_mode(s->ops->ctx,&editor)||editor||
 !marvel_stage01_product_global_owns_catalog(s->globals->data,&s->globals->data->catalog))return fail(s);
 /* Original CharacterManager.Init only calls Setup in editor. Product
  * noneditor source leaves actual separate custom worker untouched. */
 s->character_initialized=true;*out=id;return true;
}
bool marvel_product_source_character_owns_init(void*u,uint64_t id,uint64_t receipt){
 MarvelProductSourceSingletons*s=u;return live(s)&&s->character_initialized&&id&&id==s->character&&receipt==id&&
 marvel_stage01_product_global_owns_catalog(s->globals->data,&s->globals->data->catalog);
}
bool marvel_product_source_game_info_get(MarvelProductSourceSingletons*s,uint64_t*out){
 if(!live(s)||!out||!s->ops->owns_game_info_getter(s->ops->ctx))return false;
 if(!s->game_info){if(!alloc(s,&s->game_info))return fail(s);
    /* Original GameInfoBase ctor difficulty=1; GameInfo ctor
     * MainMenuSaveState255, _arcadeContinuesLeft=1, new empty FX list,
     * source GameMode field CLR0. */
    s->difficulty=1;s->main_menu_save_state=255;s->arcade_continues_left=1;}
 *out=s->game_info;return true;
}
bool marvel_product_source_game_info_init(MarvelProductSourceSingletons*s,uint64_t*out){
 if(!live(s)||s->game_info_initialized||!marvel_product_global_services_step_current(s->globals,MARVEL_GLOBAL_GAMEINFO_INIT)||
 !marvel_product_source_game_info_get(s,out))return fail(s);
 s->game_info_initialized=true;return true; /* literal original GameInfo.Init ret */
}
bool marvel_product_source_game_info_owns(const MarvelProductSourceSingletons*s,uint64_t id){return live(s)&&id&&id==s->game_info&&s->game_info_initialized;}
bool marvel_product_source_game_info_mode(void*u,unsigned*out){
 MarvelProductSourceSingletons*s=u;uint64_t id;if(!out||!marvel_product_source_game_info_get(s,&id))return false;*out=s->game_mode;return true;
}
bool marvel_product_source_game_info_difficulty(void*u,unsigned*out){
 MarvelProductSourceSingletons*s=u;uint64_t id;if(!out||!marvel_product_source_game_info_get(s,&id))return false;*out=s->difficulty;return true;
}
bool marvel_product_source_game_info_main_save_state(void*u,unsigned*out){
 MarvelProductSourceSingletons*s=u;uint64_t id;if(!out||!marvel_product_source_game_info_get(s,&id))return false;*out=s->main_menu_save_state;return true;
}
bool marvel_product_source_game_info_set(MarvelProductSourceSingletons*s,unsigned property,unsigned value){
 if(!live(s)||!s->game_info||!s->ops->owns_actual_gameinfo_mutation(s->ops->ctx,property,value))return false;
 switch(property){case 0:s->game_mode=value;return true;case 1:s->difficulty=value;return true;case 2:s->main_menu_save_state=value;return true;default:return false;}
}
bool marvel_product_source_preloaded_names(MarvelProductSourceSingletons*s,uint64_t context,uint64_t*out){
 if(!live(s)||!context||!out||s->preloaded_names_initialized||!marvel_product_global_services_step_current(s->globals,MARVEL_GLOBAL_PRELOADED_NAMES)||
 !s->ops->owns_actual_context_manager(s->ops->ctx,context)||!alloc(s,&s->names))return fail(s);
 /* Original ParisPreloadedGlobalAssets getter constructs actual empty
  * dictionary and ToDictionary selectors; no authored entries. */
 s->context_manager=context;s->preloaded_names_initialized=true;*out=s->names;return true;
}
bool marvel_product_source_preloaded_names_owns(void*u,uint64_t*out){
 MarvelProductSourceSingletons*s=u;if(!live(s)||!out||!s->preloaded_names_initialized||!s->names||s->preloaded_names_count||
 !s->ops->owns_actual_context_manager(s->ops->ctx,s->context_manager))return false;
 *out=s->names;return true;
}
