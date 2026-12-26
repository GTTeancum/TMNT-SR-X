#include "marvel_product_prologue_roster.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_stage01_product_stage_challenges.h"
#include <limits.h>
static bool fail(MarvelProductPrologueRoster*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductPrologueRoster*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->stage&&o->singletons&&o->singletons->globals&&
 o->singletons->globals->source_singletons==o->singletons&&o->singletons->globals->data&&
 o->players==&o->singletons->globals->data->players;
}
static bool source(const MarvelProductPrologueRoster*o){
 if(!live(o)||!o->phase||!o->lock_held||!o->player||!o->save||o->complete||
 !o->stage->initialized||o->stage->reset||o->stage->phase!=MARVEL_PROLOGUE_STAGE_RESET||
 !o->stage->info||o->stage->info->base_reset!=1||o->stage->info->base_init!=1||
 o->stage->info->kind!=MARVEL_NY_NATIVE_PROLOGUE_STAGE||!o->stage->request||
 !o->stage->request->entry||!o->stage->request->entry->complete||o->stage->request->entry->save!=o->save||
 !o->stage->registry||o->stage->registry->current!=o->stage->info||
 o->stage->request->binding->app->globals!=o->singletons->globals||
 o->singletons->globals->data->current_stage!=o->stage->data||o->singletons->game_mode!=0||
 !marvel_product_source_game_info_owns(o->singletons,o->singletons->game_info)||
 !marvel_ny_native_context_loader_current(o->stage->request->binding->app->contexts,MARVEL_NY_NATIVE_PROLOGUE_STAGE,o->stage->info->ticket,o->stage->info->context)||
 o->players->failed||o->players->class_empty_only||o->players->count!=1||o->player!=o->players->rows||
 o->player->id!=o->save->owner||o->player->save!=o->save->id||!o->player->local||!o->player->live||
 o->player->initial_platform_player||o->player->started||o->player->hero_limit!=2)return false;
 return o->ops->owns_actual_before_reset(o->ops->ctx,o);
}
bool marvel_product_prologue_roster_owns_phase(const MarvelProductPrologueRoster*o,MarvelPrologueRosterPhase p,unsigned slot){
 return o&&o->phase==p&&o->slot==slot&&source(o);
}
bool marvel_product_prologue_roster_owns_start_visit(const MarvelProductPrologueRoster*o,const MarvelSourcePlayer*p,unsigned slot,bool level){
 if(!o||!p||p!=o->player||slot>=2||!source(o))return false;
 return level?o->phase==MARVEL_PROLOGUE_ROSTER_BASE_START_LEVEL&&o->slot==0&&o->starts==2:
 o->phase==MARVEL_PROLOGUE_ROSTER_HERO_START_GAME&&o->slot==slot&&o->starts==slot;
}
bool marvel_product_prologue_roster_owns_gameinfo_getter(const MarvelProductPrologueRoster*o){
 return o&&o->getter_live&&(o->phase==MARVEL_PROLOGUE_ROSTER_CURRENT_TEST||o->phase==MARVEL_PROLOGUE_ROSTER_CURRENT_READ)&&source(o);
}
bool marvel_product_prologue_roster_owns_player_getter(const MarvelProductPrologueRoster*o){
 return o&&o->getter_live&&(o->phase==MARVEL_PROLOGUE_ROSTER_LOCAL_HOST||o->phase==MARVEL_PROLOGUE_ROSTER_BASE_PLAYERS||o->phase==MARVEL_PROLOGUE_ROSTER_CHALLENGE_HOST)&&source(o);
}
bool marvel_product_prologue_roster_owns_character_getter(const MarvelProductPrologueRoster*o){
 return o&&o->getter_live&&o->slot<2&&(o->phase==MARVEL_PROLOGUE_ROSTER_LOOKUP||
 o->phase==MARVEL_PROLOGUE_ROSTER_CHARACTER_INFO_TEST||o->phase==MARVEL_PROLOGUE_ROSTER_CHARACTER_INFO_READ)&&source(o);
}
bool marvel_product_prologue_roster_prepare(MarvelProductPrologueRoster*o,const MarvelProductPrologueStageSource*s,MarvelProductSourceSingletons*g,const MarvelProductPrologueRosterOps*h){
 if(!o||o->prepared||!s||!g||!g->globals||!g->globals->data||!h||!h->ctx||!h->owns_actual_before_reset||
 !h->preflight||!h->read_actual_player_save||!h->hero_start_game||!h->player_start_level)return false;
 MarvelProductPrologueRoster q={.ops=h,.stage=s,.singletons=g,.players=&g->globals->data->players,.prepared=true};
 if(!live(&q))return false;*o=q;return true;
}
static bool gameinfo(MarvelProductPrologueRoster*o,MarvelPrologueRosterPhase phase){
 o->phase=phase;if(!source(o))return false;uint64_t actual=0;
 o->getter_live=true;bool ok=marvel_product_source_game_info_get(o->singletons,&actual)&&actual==o->singletons->game_info;
 o->getter_live=false;if(ok)++o->gameinfo_getters;return ok;
}
static bool players(MarvelProductPrologueRoster*o,MarvelPrologueRosterPhase phase){
 o->phase=phase;if(!source(o))return false;
 o->getter_live=true;bool ok=marvel_product_global_services_player_singleton(o->singletons->globals);
 o->getter_live=false;if(ok)++o->player_getters;return ok;
}
static bool characters(MarvelProductPrologueRoster*o,MarvelPrologueRosterPhase phase){
 o->phase=phase;if(!source(o))return false;
 o->getter_live=true;bool ok=marvel_product_global_services_character_singleton(o->singletons->globals);
 o->getter_live=false;if(ok)++o->character_getters;return ok;
}
/* #1105 original InvariantCultureIgnoreCase. This actual shipped canonical
   catalog is ASCII; fail closed on any non-ASCII input, never infer index
   from the preloader/pool order. */
static int ascii_equal(MarvelCookedBytes a,const char*b){
 if(!a.data||!b)return -1;size_t n=0;while(b[n])++n;bool equal=a.size==n;
 for(size_t j=0;j<a.size;++j){unsigned c=a.data[j];if(c>=128)return -1;
    if(j>=n)continue;unsigned d=(unsigned char)b[j];if(c>='A'&&c<='Z')c+=32;if(d>='A'&&d<='Z')d+=32;
    if(c!=d)equal=false;}
 return equal?1:0;
}
static const MarvelStage01CharacterInfo*lookup(MarvelProductPrologueRoster*o,const char*name,int32_t*index){
 if(!characters(o,MARVEL_PROLOGUE_ROSTER_LOOKUP))return NULL;
 const MarvelSourceCharacterCatalog*c=o->players->catalog;
 if(!c||!c->sealed||c->failed||c->count!=15)return NULL;
 for(size_t n=0;n<c->count;++n){
   const MarvelStage01CharacterInfo*r=c->rows[n];if(!r)return NULL;
   int eq=ascii_equal(r->internal_name,name);if(eq<0)return NULL;
   if(eq){*index=(int32_t)n;return r;}
 }
 return NULL;
}
static bool assign(MarvelProductPrologueRoster*o,unsigned slot,const char*name){
 o->slot=slot;int32_t index=-1;
 const MarvelStage01CharacterInfo*c=lookup(o,name,&index);
 if(!c||index<0||!source(o))return false;
 MarvelSourceHero*h=o->player->heroes+slot;
 /* #96 literal source CharacterIndex store precedes two genuine
    get_CharacterInfo #115 singleton visits; #119 MaxAmmo literal,
    #102 HP setter clamps to actual current MaxHP. */
 h->character_index=index;
 if(!characters(o,MARVEL_PROLOGUE_ROSTER_CHARACTER_INFO_TEST)||marvel_source_player_character(o->players,o->player,slot)!=c||
 !characters(o,MARVEL_PROLOGUE_ROSTER_CHARACTER_INFO_READ)||marvel_source_player_character(o->players,o->player,slot)!=c)return false;
 const MarvelCookedRoleField*f=marvel_stage01_character_info_field(c,"MaxAmmo");
 if(!f||f->kind!=MARVEL_ROLE_I32||f->width!=1||f->value.intv[0]<0||h->max_hp<0)return false;
 h->max_ammo=f->value.intv[0];h->hp=h->max_hp;
 o->phase=MARVEL_PROLOGUE_ROSTER_PALETTE;if(!source(o))return false;h->palette_index=1;
 return true;
}
static bool read_save(MarvelProductPrologueRoster*o){
 const MarvelSourceSaveGame*s=NULL;
 return source(o)&&o->ops->read_actual_player_save(o->ops->ctx,o,o->player,&s)&&s==o->save;
}
static bool run(MarvelProductPrologueRoster*o,const MarvelStageDataObject*d){
 MarvelProductGlobalServices*g=o->singletons->globals;MarvelProductSourceSingletons*s=o->singletons;
 o->phase=MARVEL_PROLOGUE_ROSTER_CURRENT_TEST;
 if(!source(o)||!o->ops->preflight(o->ops->ctx,o,o->player,o->save)||
 !gameinfo(o,MARVEL_PROLOGUE_ROSTER_CURRENT_TEST)||g->data->current_stage!=d||
 !gameinfo(o,MARVEL_PROLOGUE_ROSTER_CURRENT_READ)||g->data->current_stage!=d||
 !players(o,MARVEL_PROLOGUE_ROSTER_LOCAL_HOST))return false;
 /* Original #10301 first actual local player in Players list; preflight
    same exact single genuine physical PlayerInfo, not initial keyboard. */
 if(!o->player->heroes[0].id||!o->player->heroes[1].id||o->player->heroes[0].owner!=o->player->id||
 o->player->heroes[1].owner!=o->player->id||o->player->heroes[0].character_index!=-1||o->player->heroes[1].character_index!=-1||
 o->player->heroes[0].disabled||o->player->heroes[1].disabled||o->player->current_hero)return false;
 if(!assign(o,0,"Nova")||!assign(o,1,"PhylaVell"))return false;
 o->phase=MARVEL_PROLOGUE_ROSTER_DISABLE_SECOND;if(!source(o))return false;o->player->heroes[1].disabled=true;
 /* Actual #184 foreach Heroes.StartGame(PlayerInfo.Save), NOT #614. */
 o->phase=MARVEL_PROLOGUE_ROSTER_HERO_START_GAME;
 for(unsigned n=0;n<2;++n){o->slot=n;if(!read_save(o)||!o->ops->hero_start_game(o->ops->ctx,o,o->player,n,o->save)||o->player->started)return false;++o->starts;}
 /* Actual base #18664 TimeInStage store, then distinct singleton,
    current Players list and virtual StartLevel. */
 o->slot=0;o->phase=MARVEL_PROLOGUE_ROSTER_BASE_TIME;if(!source(o))return false;s->time_in_stage=0.f;
 if(!players(o,MARVEL_PROLOGUE_ROSTER_BASE_PLAYERS))return false;
 o->phase=MARVEL_PROLOGUE_ROSTER_BASE_START_LEVEL;
 if(!source(o)||!o->ops->player_start_level(o->ops->ctx,o,o->player)||o->player->started)return false;++o->start_levels;
 o->phase=MARVEL_PROLOGUE_ROSTER_COUNTERS;if(!source(o))return false;s->enemies_defeated=0;s->level_completion_info=NULL;
 /* Actual Prologue GameStageData has an empty authored Challenge list;
    #627 still reaches forward list enumeration, no child calls. */
 o->phase=MARVEL_PROLOGUE_ROSTER_RESET_CHALLENGES;
 MarvelStage01ProductChallengeOwner*c=g->stage_challenges;
 if(!source(o)||!c||!marvel_stage01_product_challenges_owns(c)||d->occurrence.row.challenge_count||c->reset_in_progress)return false;
 for(size_t i=0;i<c->count;++i)if(c->rows[i].stage==d)return false;
 ++o->challenge_resets;
 /* Original #184 later second LocalHostPlayer/Save getter remains
    reached even though the subsequent list has zero children. */
 if(!players(o,MARVEL_PROLOGUE_ROSTER_CHALLENGE_HOST)||!read_save(o))return false;
 return source(o)&&o->gameinfo_getters==2&&o->player_getters==3&&o->character_getters==6&&o->starts==2&&o->start_levels==1&&o->challenge_resets==1;
}
bool marvel_product_prologue_roster_visit(void*u,const MarvelStageDataObject*d){
 MarvelProductPrologueRoster*o=u;
 if(!live(o)||o->phase||o->complete||!d||o->stage->data!=d||!o->stage->request||!o->stage->request->entry||
 !o->stage->request->entry->story||!o->stage->request->entry->save||
 !o->players->source_player_lock||SDL_LockMutex(o->players->source_player_lock))return false;
 o->lock_held=true;o->player=o->stage->request->entry->story->title->player;o->save=o->stage->request->entry->save;
 const MarvelProductStageDataRuntimeRow*r=marvel_product_stage_data_runtime_find(o->singletons->globals->stage_data_runtime,d);
 bool ok=r&&r->is_prologue&&d->occurrence.row.game_stage&&marvel_cooked_string_equals(d->occurrence.row.name,"Prologue")&&run(o,d);
 o->phase=0;o->lock_held=false;o->getter_live=false;if(SDL_UnlockMutex(o->players->source_player_lock))ok=false;
 if(!ok)return fail(o);o->complete=true;return true;
}
#endif
