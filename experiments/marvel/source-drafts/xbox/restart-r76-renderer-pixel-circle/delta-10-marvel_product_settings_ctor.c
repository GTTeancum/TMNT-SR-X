#include "marvel_product_settings_ctor.h"
#include "cooked_game_settings.h"
#include <string.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_process_ctor.h"
#endif
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool fail(MarvelProductSettingsCtor*s){if(s)s->failed=true;return false;}
static bool live(const MarvelProductSettingsCtor*s){
 return s&&s->prepared&&!s->failed&&s->globals&&s->globals->prepared&&!s->globals->failed&&s->globals->generation==s->generation&&
  s->serial==s->globals->serial&&s->globals->ops->owns_epoch(s->globals->ops->ctx,s->generation);
}
static bool owns(const MarvelProductSettingsCtor*s,const char*k,MarvelCookedBytes b){
 return live(s)&&marvel_stage01_product_global_content_owns(s->globals->content,key(k),b,s->generation);
}
typedef struct {MarvelCookedBytes value;unsigned count;} SourceDefault;
static bool source_context(void*u,const MarvelCookedGlobalField*f){
 SourceDefault*d=u;if(!f||!f->name)return false;
 if(f->list||strcmp(f->name,"GameContextMainMenu"))return true;
 if(f->kind!=MARVEL_GLOBAL_STRING||!f->u.text[0].data||!f->u.text[0].size||d->count++)return false;
 d->value=f->u.text[0];return true;
}
static bool read_default(MarvelCookedBytes game,MarvelCookedBytes*out){
 SourceDefault d={0};MarvelCookedGameSettingsOps ops={.ctx=&d,.field=source_context};
 if(marvel_cooked_game_settings_read(game,&ops,NULL,NULL)!=MARVEL_GAME_SETTINGS_OK||d.count!=1)return false;
 *out=d.value;return true;
}
bool marvel_product_settings_ctor_prepare(MarvelProductSettingsCtor*s,MarvelProductGlobalServices*g){
 if(!s||s->prepared||!g||!g->prepared||g->constructor_live||g->constructed||!g->content||!g->serial)return false;
 *s=(MarvelProductSettingsCtor){.globals=g,.generation=g->generation,.serial=g->serial,.prepared=true};return live(s);
}
bool marvel_product_settings_ctor_supports(MarvelProductCtorStep v){
 return v==MARVEL_CTOR_ENGINE_SETTINGS||v==MARVEL_CTOR_GAME_SETTINGS||v==MARVEL_CTOR_MENU_SETTINGS||v==MARVEL_CTOR_CUTSCENE_DEFAULT_CONTEXT;
}
bool marvel_product_settings_ctor_visit(void*u,MarvelProductCtorStep v,MarvelCookedBytes b,uint64_t*out){
 MarvelProductSettingsCtor*s=u;if(!live(s)||!out||*out||*s->serial==UINT64_MAX||!marvel_product_settings_ctor_supports(v)||
  !marvel_product_global_services_ctor_current(s->globals,v))return false;
 MarvelStage01ProductGlobalData*d=s->globals->data;
 switch(v){
 case MARVEL_CTOR_ENGINE_SETTINGS:
  if(s->engine_id||!same(b,s->globals->engine)||!owns(s,"Global/EngineSettings",b)||!marvel_cooked_boot_engine_settings(b,&s->engine))return fail(s);
  s->engine_source=b;*out=s->engine_id=++*s->serial;return true;
 case MARVEL_CTOR_GAME_SETTINGS:
  if(!s->engine_id||s->game_id||!d||!d->prepared||d->failed||!same(s->engine_source,d->engine_source)||
   !same(b,d->game_source)||!same(b,s->globals->game)||!owns(s,"Global/GameSettings",b))return fail(s);
  s->game_source=b;*out=s->game_id=++*s->serial;return true;
 case MARVEL_CTOR_MENU_SETTINGS:
  if(!s->game_id||s->menu_id||!d||!same(b,d->menu_source)||!owns(s,"Global/MenuSettings",b))return fail(s);
  s->menu_source=b;*out=s->menu_id=++*s->serial;return true;
 case MARVEL_CTOR_CUTSCENE_DEFAULT_CONTEXT:
  if(!s->menu_id||s->cutscene_default_id||b.data||b.size||!read_default(s->game_source,&s->default_context))return fail(s);
  *out=s->cutscene_default_id=++*s->serial;return true;
 default:return false;
 }
}
bool marvel_product_settings_ctor_owns(void*u,MarvelProductCtorStep v,uint64_t id){
 MarvelProductSettingsCtor*s=u;if(!live(s)||!id)return false;MarvelStage01ProductGlobalData*d=s->globals->data;
 switch(v){
 case MARVEL_CTOR_ENGINE_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(s->globals->binary_process&&s->globals->ctor[v]&&
    (!s->globals->binary_process->engine_create_or_load_complete||!s->engine_filename||strcmp(s->engine_filename,"EngineSettings")||!s->engine_game_loaded))return false;
#endif
  return id==s->engine_id&&same(s->engine_source,s->globals->engine)&&owns(s,"Global/EngineSettings",s->engine_source);
 case MARVEL_CTOR_GAME_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(s->globals->binary_process&&s->globals->ctor[v]&&
    (!s->globals->binary_process->game_create_or_load_complete||!s->game_filename||strcmp(s->game_filename,"GameSettings")||
     !s->game_game_loaded||!s->game_enemy_death_animation))return false;
#endif
  return id==s->game_id&&d&&d->prepared&&!d->failed&&same(s->game_source,d->game_source)&&owns(s,"Global/GameSettings",s->game_source);
 case MARVEL_CTOR_MENU_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(s->globals->binary_process&&s->globals->ctor[v]&&
    (!s->globals->binary_process->menu_create_or_load_complete||!s->menu_filename||strcmp(s->menu_filename,"MenuSettings")||!s->menu_game_loaded))return false;
#endif
  return id==s->menu_id&&d&&same(s->menu_source,d->menu_source)&&owns(s,"Global/MenuSettings",s->menu_source);
 case MARVEL_CTOR_CUTSCENE_DEFAULT_CONTEXT:{
  MarvelCookedBytes b={0};return id==s->cutscene_default_id&&owns(s,"Global/GameSettings",s->game_source)&&read_default(s->game_source,&b)&&same(b,s->default_context);
 }
 default:return false;
 }
}
bool marvel_product_settings_ctor_default_context(const MarvelProductSettingsCtor*s,MarvelCookedBytes*out){
 if(!s||!out||!marvel_product_settings_ctor_owns((void*)s,MARVEL_CTOR_CUTSCENE_DEFAULT_CONTEXT,s->cutscene_default_id))return false;
 *out=s->default_context;return true;
}
