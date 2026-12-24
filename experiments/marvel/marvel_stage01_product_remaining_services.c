#include "marvel_stage01_product_remaining_services.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductRemainingServices*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductRemainingServices*o)
{
    return o&&o->prepared&&!o->failed&&o->room&&!o->room->failed&&o->room->scene_id&&o->registry&&o->registry->room==o->room&&!o->registry->class_proof&&
       o->common&&o->common->room==o->room&&!o->common->class_only&&o->room->selection.original_story_handoff&&
       o->players&&!o->players->class_empty_only&&!o->players->failed&&
       o->hooks->owns_selected_players(o->hooks->ctx,o->room,o->players)&&
       o->room->phase>=MARVEL_STAGE01_ROOM_STAGED&&o->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED;
}
static MarvelStage01PickupEagerEntry*pickup_entry(MarvelStage01ProductRemainingServices*o,const MarvelStage01LivePickup*p)
{for(size_t i=0;o&&i<o->pickup.count;++i)if(o->pickup.entries[i].pickup==p)return o->pickup.entries+i;return NULL;}
static bool body_position(void*u,MarvelStage01LivePickup*p,Vec3 pos)
{
    MarvelStage01ProductRemainingServices*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
    if(!v||!v->body_constructed||!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z))return false;
    if(fabsf(pos.x-p->body_position.x)>0x1p-149f||fabsf(pos.y-p->body_position.y)>0x1p-149f)v->body_invalid=true;
    p->body_position=pos;return true;
}
static bool prediction(void*u,MarvelStage01LivePickup*p)
{MarvelStage01ProductRemainingServices*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
 if(!v||!v->body_constructed)return false;v->previous=v->intermediate=p->body_position;return true;}
static bool shadow_position(void*u,MarvelStage01LivePickup*p,Vec3 pos,float floor)
{MarvelStage01ProductRemainingServices*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
 if(!v||!p->has_shadow||!isfinite(floor))return false;v->shadow_position=pos;v->shadow_floor=floor;return true;}
static bool invalidate(void*u,MarvelStage01LivePickup*p)
{MarvelStage01ProductRemainingServices*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
 if(!v||!v->body_constructed)return false;v->body_invalid=true;
 return marvel_stage01_common_runtime_invalidate_game_object(&o->common->common,&p->native.obj);}
static bool bind_pickup(void*u,MarvelStage01LivePickup*p)
{return marvel_stage01_noncharacter_bind_pickup(&((MarvelStage01ProductRemainingServices*)u)->animation,p);}
static bool owns_pickup(void*u,const MarvelStage01LivePickup*p)
{return marvel_stage01_noncharacter_owns_pickup(&((MarvelStage01ProductRemainingServices*)u)->animation,p);}
static bool bind_spawner(void*u,MarvelStage01LiveSpawner*p)
{return marvel_stage01_noncharacter_bind_spawner(&((MarvelStage01ProductRemainingServices*)u)->animation,p);}
static bool owns_spawner(void*u,const MarvelStage01LiveSpawner*p)
{return marvel_stage01_noncharacter_owns_spawner(&((MarvelStage01ProductRemainingServices*)u)->animation,p);}

static bool cube_unlocked(void*u,const MarvelStage01LivePickup*p,bool*out)
{
    MarvelStage01ProductRemainingServices*o=u;
    if(!live(o)||!p||!out||p->room!=o->room||!p->join||o->players->count>MARVEL_SOURCE_MAX_PLAYERS)return false;
    *out=true;
    for(size_t i=0;i<o->players->count;++i){
        const MarvelSourcePlayer*player=o->players->rows+i;bool unlocked;
        if(!player->live||!player->id||!o->hooks->read_saved_cube_unlock(o->hooks->ctx,player,p,&unlocked))return false;
        if(!unlocked)*out=false;
    }
    return true;
}
static bool clear_link(void*u,MarvelStage01NonCharacterAnimatedEntry*e,SceneObject*b)
{MarvelStage01ProductRemainingServices*o=u;return live(o)&&o->hooks->clear_original_link(o->hooks->ctx,e,b);}
static bool can(void*u,const MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{MarvelStage01ProductRemainingServices*o=u;return live(o)&&o->hooks->message_can(o->hooks->ctx,e,a,s,k,t,d);}
static bool deliver(void*u,MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{MarvelStage01ProductRemainingServices*o=u;return live(o)&&o->hooks->message_deliver(o->hooks->ctx,e,a,s,k,t,d);}
static bool sound(void*u,const MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,const char*d)
{MarvelStage01ProductRemainingServices*o=u;return live(o)&&o->hooks->sound_qualify(o->hooks->ctx,e,a,s,d);}
static void animation_fault(void*u,const SceneObject*b,const char*d)
{MarvelStage01ProductRemainingServices*o=u;if(o){fail(o);o->hooks->fault(o->hooks->ctx,b,d);}}
static bool boss_rng(void*u,const Scene*s)
{MarvelStage01ProductRemainingServices*o=u;return live(o)&&s==o->room->scene&&o->hooks->owns_actual_source_rng(o->hooks->ctx,s);}
static bool boss_authority(void*u,const MarvelStage01LiveCharacter*a,bool*out)
{MarvelStage01ProductRemainingServices*o=u;return live(o)&&a&&a->room==o->room&&out&&o->hooks->read_original_authority(o->hooks->ctx,a,out);}
static bool boss_players(void*u,size_t*out)
{MarvelStage01ProductRemainingServices*o=u;if(!live(o)||!out||!o->players->count||o->players->count>4)return false;*out=o->players->count;return true;}
static bool boss_active(void*u,SceneObject*b,bool flag)
{
    MarvelStage01ProductRemainingServices*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!live(o)||!b||b->kind!=OBJ_ENEMY||!marvel_stage01_source_registry_find_body(o->registry,b,&r)||
       !r||!r->source||r->source->type!=MARVEL_COOKED_STAGE_ENEMY||r->pooled||r->external)return false;
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&o->common->common,(Character*)b);
    return a&&a->eager&&a->eager->source==r->source&&a->eager->room==o->room&&
       marvel_stage01_common_actor_set_active(a->common,flag);
}
static bool boss_audio(void*u,const char*key,float value)
{MarvelStage01ProductRemainingServices*o=u;return live(o)&&key&&!strcmp(key,"BossEnraged")&&value==0.f&&
    o->boss.audio_write_in_flight&&o->hooks->set_original_audio_parameter(o->hooks->ctx,&o->boss,key,value);}
static bool remaining_visit(void*u,MarvelStage01SubtypeActor*s,MarvelStage01SubtypeVisit v,float dt)
{
    MarvelStage01ProductRemainingServices*o=u;
    if(!live(o)||!o->bound||!s)return false;
    if(s->type==MARVEL_COOKED_STAGE_BEETLE)return marvel_stage01_boss_eager_visit(&o->boss,s,v,dt);
    return marvel_stage01_breakable_eager_visit(&o->breakable,s,v,dt);
}
static bool remaining_bool(void*u,const MarvelStage01SubtypeActor*s,MarvelStage01CommonBool k,bool*out)
{return marvel_stage01_breakable_eager_bool(&((MarvelStage01ProductRemainingServices*)u)->breakable,s,k,out);}
static bool remaining_special(void*u,MarvelStage01SubtypeActor*s,MarvelStage01CommonVisit v,float dt,bool flag)
{return marvel_stage01_breakable_eager_special(&((MarvelStage01ProductRemainingServices*)u)->breakable,s,v,dt,flag);}
static bool registry_message(void*u,MarvelStage01SubtypeActor*s,SceneObject*b,int32_t id)
{
    MarvelStage01ProductRemainingServices*o=u;const MarvelStage01SourceRegistryRow*r=NULL,*sender=NULL;
    if(!o||!s||!s->actor||!b||id!=10||!b->initialized||
       !marvel_stage01_source_registry_find_body(o->registry,b,&r)||!r||!r->source||
       !marvel_stage01_source_registry_find_body(o->registry,&s->actor->native.common.obj,&sender)||!sender||sender->source!=s->actor->source)return false;
    if(b->kind==OBJ_PICKUP)for(size_t i=0;i<o->pickup.count;++i){
        MarvelStage01LivePickup*p=o->pickup.entries[i].pickup;
        if(&p->native.obj==b)return marvel_stage01_pickup_eager_message(&o->pickup,p,&s->actor->native.common.obj,id,NULL);}
    /* Actual original Enemy chain #10 only inherited empty handler for
       these concrete targets. Proof requires exact actual receiver. */
    return b->kind==OBJ_ENEMY&&r->source->type==MARVEL_COOKED_STAGE_ENEMY;
}

bool marvel_stage01_product_remaining_prepare(MarvelStage01ProductRemainingServices*o,MarvelStage01ProductCommonOwner*c,
    MarvelStage01SourceRegistry*r,MarvelSourcePlayerManager*p,const MarvelStage01ProductRemainingHooks*h,uint64_t*serial)
{
    if(!o||o->prepared||!c||c->class_only||!r||r->class_proof||r->room!=c->room||!p||!h||!h->ctx||!h->owns_selected_players||
       !h->owns_actual_source_rng||!h->read_original_authority||!h->set_original_audio_parameter||!h->read_saved_cube_unlock||!h->clear_original_link||!h->message_can||!h->message_deliver||!h->sound_qualify||!h->fault||!serial)return false;
    o->room=r->room;o->registry=r;o->common=c;o->players=p;o->hooks=h;o->serial=serial;
    o->animation_hooks=(MarvelStage01NonCharacterAnimatedHooks){o,body_position,prediction,shadow_position,clear_link,can,deliver,sound,animation_fault};
    o->pickup_hooks=(MarvelStage01PickupEagerHooks){.ctx=o,.bind_animated=bind_pickup,.owns_animated=owns_pickup,.invalidate_original_body=invalidate,.read_actual_cube_all_unlocked=cube_unlocked};
    o->spawner_hooks=(MarvelStage01SpawnerEagerHooks){o,bind_spawner,owns_spawner};
    if(!marvel_stage01_noncharacter_animated_prepare(&o->animation,c,r,c->common.animations,o->animation_rows,20,serial,&o->animation_hooks)||
       !marvel_stage01_pickup_eager_prepare_product(&o->pickup,c,r,&o->pickup_hooks,serial)||
       !marvel_stage01_spawner_eager_prepare_product(&o->spawner,c,r,&o->spawner_hooks,serial))return fail(o);
    o->boss_ops=(MarvelStage01BossEagerOps){o,boss_rng,boss_authority,boss_players,boss_active,boss_audio};
    o->remaining=(MarvelStage01EagerRemainingServices){.ctx=o,.visit=remaining_visit,.read_class_bool=remaining_bool,.special=remaining_special,.send_registry_message=registry_message};
    o->prepared=true;return live(o)||fail(o);
}
bool marvel_stage01_product_remaining_bind(MarvelStage01ProductRemainingServices*o,MarvelStage01EagerSession*e)
{
    if(!live(o)||o->bound||!e||!e->prepared||e->scoped||e->registry!=o->registry||
       !marvel_stage01_breakable_eager_prepare(&o->breakable,e)||!marvel_stage01_boss_eager_prepare(&o->boss,e,&o->boss_ops))return fail(o);
    o->bound=true;return true;
}
