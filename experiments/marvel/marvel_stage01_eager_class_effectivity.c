#include "marvel_stage01_eager_class_effectivity.h"
#include <string.h>
static bool fail(MarvelStage01EagerClassEffectivity*o){if(o)o->failed=true;return false;}
static bool path_live(const MarvelStage01EagerClassEffectivity*o)
{
    if(!o||!o->prepared||o->failed||!o->common||!o->common->prepared||o->common->room!=o->room||
       !o->room||!o->room->scene||o->room->scene->nativeMembership!=&o->room->membership||o->room->membership.fault)return false;
    /* In class-only diagnostic no stock frame/collision/AI can be called.
     * In actual production room, only admitted original frame owner is
     * allowed. Never claim source equivalents for inactive stock fields. */
    return (o->room->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&!o->room->scene->started)||
        (o->room->membership.originalFrameOps!=NULL&&o->room->membership.originalWaveOps!=NULL);
}
static bool source_class(const MarvelStage01EagerClassEffectivity*o,const MarvelStage01SubtypeActor*s)
{
    if(!path_live(o)||!s||!s->actor||!s->actor->source||!s->actor->join||!s->actor->native_row||
       s->actor->room!=o->room||s->type!=s->actor->source->type||!marvel_stage01_source_class_state_count(s->type))return false;
    const MarvelStage01LiveCharacter*a=s->actor;const MarvelStage01TypedCatalog*c=o->room->plan->catalog;
    if(a->join->source_ordinal>=c->object_count||a->source!=c->objects+a->join->source_ordinal||
       s->fields!=c->fields+a->source->first_field||s->field_count!=a->source->field_count||
       memcmp(a->source->common.id.identity,a->join->source_guid.identity,16))return false;
    if(a->pool_allocated)
        return a->pool_proof&&a->pool_proof->owns_original_allocation&&a->pool_proof->owns_original_allocation(a->pool_proof->ctx,a);
    return !memcmp(a->instance_guid.identity,a->source->common.id.identity,16);
}
static MarvelStage01EagerClassEffectivityEntry*entry(const MarvelStage01EagerClassEffectivity*o,const MarvelStage01SubtypeActor*s)
{
    if(!o||!s)return NULL;
    for(size_t i=0;i<o->capacity;++i)if(o->entries[i].subtype==s)return o->entries+i;
    return NULL;
}
bool marvel_stage01_eager_class_effectivity_prepare(MarvelStage01EagerClassEffectivity*o,MarvelStage01CommonRuntime*c,
    MarvelStage01EagerEnemyRuntime*enemy,const MarvelStage01RoomOwner*r,MarvelStage01EagerClassEffectivityEntry*entries,size_t cap,uint64_t*serial)
{
    if(!o||o->prepared||!c||!c->prepared||!enemy||!enemy->prepared||enemy->common!=c||!r||c->room!=r||!entries||!cap||!serial)return false;
    for(size_t i=0;i<cap;++i)if(entries[i].actor||entries[i].identity)return false;
    *o=(MarvelStage01EagerClassEffectivity){c,enemy,r,entries,cap,serial,true,false};return path_live(o);
}
bool marvel_stage01_eager_class_initial_inputs(void*ctx,MarvelStage01SubtypeActor*s,MarvelStage01NativeCharClassInputs*out)
{
    MarvelStage01EagerClassEffectivity*o=ctx;
    if(!out||!source_class(o,s)||entry(o,s)||*o->serial==UINT64_MAX)return fail(o);
    MarvelStage01EagerClassEffectivityEntry*v=NULL;
    for(size_t i=0;i<o->capacity;++i)if(!o->entries[i].actor){v=o->entries+i;break;}
    if(!v)return fail(o);
    v->subtype=s;v->actor=s->actor;v->source=s->actor->source;v->identity=++*o->serial;
    /* Real original non-Player Character constructor: CanGrab starts
     * false; Enemy.LoadAttacks later runs SetupCanGrab from exact source. */
    if(!marvel_stage01_original_initial_class_inputs(&o->common->settings,v->identity,false,true,&v->input))return fail(o);
    *out=v->input;return true;
}
bool marvel_stage01_eager_class_owns_effectivity(void*ctx,const MarvelStage01SubtypeActor*s)
{
    MarvelStage01EagerClassEffectivity*o=ctx;MarvelStage01EagerClassEffectivityEntry*v=entry(o,s);
    if(!v||!v->identity||!source_class(o,s)||v->actor!=s->actor||v->source!=s->actor->source||
       s->inputs.game_settings_owner!=v->input.game_settings_owner||s->inputs.globals!=v->input.globals)return false;
    const MarvelStage01NativeCharClassExtras*x=&s->inputs.extras,*y=&v->input.extras;
    return x->original_class_owner==y->original_class_owner&&x->own_gravity==y->own_gravity&&x->can_grab==y->can_grab&&
       x->ignore_auto_scroll_without_vehicle==y->ignore_auto_scroll_without_vehicle&&x->juggle_hit_limit==y->juggle_hit_limit&&
       x->hit_spark_wall_offset_z==y->hit_spark_wall_offset_z&&x->grab_reach[0]==y->grab_reach[0]&&x->grab_reach[1]==y->grab_reach[1]&&
       x->grab_zone[0]==y->grab_zone[0]&&x->grab_zone[1]==y->grab_zone[1]&&x->height==y->height&&
       x->vehicle_starting_type==y->vehicle_starting_type&&x->vehicle_run_start.size==y->vehicle_run_start.size&&
       x->vehicle_run.size==y->vehicle_run.size&&x->vehicle_run_to_idle.size==y->vehicle_run_to_idle.size;

}
bool marvel_stage01_eager_class_register_state(void*ctx,MarvelStage01SubtypeActor*s,unsigned index,const char*name)
{
    MarvelStage01EagerClassEffectivity*o=ctx;MarvelStage01EagerClassEffectivityEntry*v=entry(o,s);
    const char*actual=s?marvel_stage01_source_class_state_name(s->type,index):NULL;
    if(!v||!marvel_stage01_eager_class_owns_effectivity(o,s)||!actual||!name||strcmp(actual,name)||
        index>=36||index!=v->state_count||v->states[index])return fail(o);
    if(s->actor->join->native_kind==OBJ_ENEMY&&!marvel_stage01_eager_enemy_register_main_state(o->enemy,s,index,name))return fail(o);
    v->states[index]=actual;++v->state_count;return true;
}
