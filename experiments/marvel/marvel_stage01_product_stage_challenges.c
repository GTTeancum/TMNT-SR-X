#include "marvel_stage01_product_stage_challenges.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelStage01ProductChallengeOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductChallengeOwner*o)
{return o&&o->prepared&&!o->failed&&o->source&&o->globals&&o->globals->constructed&&!o->globals->failed&&
   o->globals->data&&o->generation==o->globals->generation;}
static bool guid_zero(MarvelCookedGuid g){for(size_t i=0;i<16;++i)if(g.identity[i])return false;return true;}
static bool guid_same(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size;}
bool marvel_stage01_product_challenges_prepare(MarvelStage01ProductChallengeOwner*o,MarvelProductGlobalServices*g,const MarvelStage01ProductChallengeOps*h)
{
 if(!o||o->prepared||!g||!g->constructed||g->failed||!h||!h->ctx||!h->new_actual_constructor_guid||!h->owns_actual_reset_stage||
    !h->read_actual_local_host_save||!h->owns_actual_host_save||!h->check_actual_save_completion||!h->unlock_actual_cube_reward||
    g->data->stage_loaded)return false;
 *o=(MarvelStage01ProductChallengeOwner){.source=h,.globals=g,.generation=g->generation,.prepared=true};return true;
}
typedef struct Capture {MarvelStage01ProductChallengeOwner*o;size_t stage,child,count;} Capture;
static bool source_child(void*u,size_t stage,size_t ordinal,const MarvelCookedStageChallenge*c)
{
 Capture*q=u;MarvelStage01ProductChallengeOwner*o=q->o;const MarvelStageDataObject*d=marvel_stage_data_catalog_at(o->catalog,stage);
 if(!live(o)||!d||!c||q->stage!=stage||q->child!=ordinal||ordinal>=d->occurrence.row.challenge_count||q->count>=o->capacity||
    c->kind>MARVEL_STAGE_CHALLENGE_PERFORM_HIT||guid_zero(c->id)||!marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_STAGE_LIST))return false;
 MarvelCookedGuid constructor={0};uint64_t allocation=0;
 /* ChallengeInfo ctor #535 first generates Guid.NewGuid, constructs its
    localized ID properties; typed source fields then replace authored id
    and final source title IDs. Never change an authored challenge GUID. */
 if(!o->source->new_actual_constructor_guid(o->source->ctx,stage,ordinal,&constructor)||guid_zero(constructor)||
    (constructor.identity[6]>>4)!=4||(constructor.identity[8]>>6)!=2||
    !marvel_product_global_services_identity_begin(o->globals))return false;
 bool have=*o->globals->serial!=UINT64_MAX;if(have)allocation=++*o->globals->serial;
 if(!marvel_product_global_services_identity_end(o->globals)||!have)return false;
 for(size_t i=0;i<q->count;++i)if(guid_same(o->rows[i].constructor_guid,constructor))return false;
 MarvelStage01ProductChallenge*r=o->rows+q->count++;
 *r=(MarvelStage01ProductChallenge){.stage=d,.source=*c,.constructor_guid=constructor,.allocation=allocation,.ordinal=ordinal,.count=c->count};
 /* Actual source ctor defaults used by these concrete overrides;
    tracked native collection counts start empty, never derived from
    unrelated enemy/pickup state. */
 if(c->kind==MARVEL_STAGE_CHALLENGE_MULTI_HIT||c->kind==MARVEL_STAGE_CHALLENGE_PERFORM_HIT)r->last_damage=-1;
 if(c->kind==MARVEL_STAGE_CHALLENGE_SPECIAL_ATTACK)r->last_special=-1;
 ++q->child;return true;
}
static bool source_stage(void*u,size_t ordinal,const MarvelCookedStageRow*r)
{
 Capture*q=u;MarvelStage01ProductChallengeOwner*o=q->o;
 const MarvelStageDataObject*s=marvel_stage_data_catalog_at(o->catalog,ordinal);
 if(!s||!r||q->stage!=ordinal||s->occurrence.source_ordinal!=ordinal||s->occurrence.row.challenge_count!=r->challenge_count||
    q->child!=r->challenge_count||!same(s->occurrence.row.name,r->name)||!same(s->occurrence.row.rooms,r->rooms)||
    s->occurrence.row.index!=r->index)return false;
 ++q->stage;q->child=0;return true;
}
bool marvel_stage01_product_challenges_capture(MarvelStage01ProductChallengeOwner*o)
{
 if(!live(o)||o->captured||o->rows||!o->globals->data->stage_loaded||
    !marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_STAGE_LIST))return fail(o);
 o->catalog=&o->globals->data->stage_catalog;
 if(!o->catalog->live||!same(o->catalog->source,o->globals->data->stage_source))return fail(o);
 size_t cap=0;for(size_t i=0;i<o->catalog->count;++i){const MarvelStageDataObject*d=marvel_stage_data_catalog_at(o->catalog,i);
    if(!d||d->occurrence.row.challenge_count>SIZE_MAX-cap)return fail(o);cap+=d->occurrence.row.challenge_count;}
 if(!cap||cap>SIZE_MAX/sizeof *o->rows)return fail(o);
 o->rows=calloc(cap,sizeof *o->rows);if(!o->rows)return fail(o);o->capacity=cap;
 Capture q={.o=o};MarvelCookedStageListOps ops={.ctx=&q,.challenge=source_child,.stage=source_stage};
 if(marvel_cooked_stage_list_read(o->catalog->source,&ops,NULL)!=MARVEL_STAGE_LIST_OK||
    q.count!=cap||q.stage!=o->catalog->count||q.child){free(o->rows);o->rows=NULL;return fail(o);}
 o->count=q.count;o->stage_generation=o->catalog->generation;o->stage_load_visits=1;o->captured=true;return marvel_stage01_product_challenges_owns(o)||fail(o);
}
bool marvel_stage01_product_challenges_owns(const MarvelStage01ProductChallengeOwner*o)
{
 if(!live(o)||!o->captured||o->stage_load_visits!=1||o->catalog!=&o->globals->data->stage_catalog||!o->catalog->live||
    o->catalog->generation!=o->stage_generation||!o->rows||o->count!=o->capacity)return false;
 size_t at=0;for(size_t i=0;i<o->catalog->count;++i){const MarvelStageDataObject*d=marvel_stage_data_catalog_at(o->catalog,i);
    if(!d)return false;
    for(size_t j=0;j<d->occurrence.row.challenge_count;++j){
       if(at>=o->count||o->rows[at].stage!=d||o->rows[at].ordinal!=j||!o->rows[at].allocation||
          guid_zero(o->rows[at].constructor_guid)||guid_zero(o->rows[at].source.id))return false;
       ++at;}
 }return at==o->count;
}
static bool reset(MarvelStage01ProductChallenge*r)
{
 if(r->source.kind==MARVEL_STAGE_CHALLENGE_BREAKABLE_DEATH&&r->source.target_count){
    if(r->source.target_count>INT32_MAX)return false;r->count=(int32_t)r->source.target_count;}
 /* Original ChallengeInfo.Reset #541 and each actual subclass Reset
    (MethodDef1284..1380): source count, completed/failed, path and
    tracked collection clears; damage/special instance IDs reset -1. */
 r->completed=false;r->remaining=r->count;r->failed=false;
 switch(r->source.kind){
 case MARVEL_STAGE_CHALLENGE_BREAKABLE_SPAWNER:case MARVEL_STAGE_CHALLENGE_DRONE_DETECT:break;
 case MARVEL_STAGE_CHALLENGE_PATH_SELECTION:r->went_desired_path=false;break;
 case MARVEL_STAGE_CHALLENGE_AVOID_ATTACK:case MARVEL_STAGE_CHALLENGE_BREAKABLE_DEATH:
 case MARVEL_STAGE_CHALLENGE_DEFEAT_ENEMIES:case MARVEL_STAGE_CHALLENGE_TOSSED_IN_PIT:r->tracked_count=0;break;
 case MARVEL_STAGE_CHALLENGE_MULTI_HIT:r->last_damage=-1;r->tracked_count=0;break;
 case MARVEL_STAGE_CHALLENGE_SPECIAL_ATTACK:r->last_special=-1;r->tracked_count=0;break;
 case MARVEL_STAGE_CHALLENGE_PERFORM_HIT:r->last_damage=-1;break;
 default:return false;}
 ++r->reset_visits;return true;
}
bool marvel_stage01_product_challenges_reset_stage(MarvelStage01ProductChallengeOwner*o,const MarvelStage01ProductStageContextOwner*s)
{
 unsigned mode=UINT_MAX;
 if(!marvel_stage01_product_challenges_owns(o)||!s||!s->prepared||s->failed||!s->entering||s->global!=o->globals->data||
    !s->global->story||s->global->story!=s->story||!s->global->current_stage||
    !o->source->owns_actual_reset_stage(o->source->ctx,s)||
    !s->global->ops->read_actual_game_mode(s->global->ops->ctx,&mode)||mode!=0)return fail(o);
 const MarvelStageDataObject*d=s->global->current_stage;const MarvelSourcePlayerManager*m=&s->global->players;
 if(m->class_empty_only||!s->context||!s->ticket||!marvel_ny_native_context_owns(s->contexts,MARVEL_NY_STORY_STAGE,s->ticket,s->context))return fail(o);
 size_t n=0;for(size_t i=0;i<o->count;++i)if(o->rows[i].stage==d){if(!reset(o->rows+i))return fail(o);++n;}
 if(n!=d->occurrence.row.challenge_count)return fail(o);
 /* Original OnBeforeResetStage #184 Story branch:
    ResetChallenges first; then actual LocalHostPlayer?.Save as SaveGame.
    Missing/no-host skip is only from the actual source getter. */
 const MarvelSourceSaveGame*save=NULL;
 if(!o->source->read_actual_local_host_save(o->source->ctx,m,&save))return fail(o);
 if(save){
    if(save->stages!=o->catalog||!o->source->owns_actual_host_save(o->source->ctx,m,save))return fail(o);
    for(size_t i=0;i<o->count;++i){MarvelStage01ProductChallenge*r=o->rows+i;if(r->stage!=d)continue;
       bool completed=false;if(!o->source->check_actual_save_completion(o->source->ctx,save,d,r->source.id,&completed))return fail(o);
       ++r->save_check_visits;
       /* Actual source CheckAlreadyCompleted #543: prior completion
          sets completed and remaining, then UnlockCosmicCube. */
       if(completed){r->completed=true;r->remaining=0;
          if(!o->source->unlock_actual_cube_reward(o->source->ctx,save,r->source.cosmic_cube_reward))return fail(o);}
    }
 }
 ++o->reset_stage_visits;return true;
}
