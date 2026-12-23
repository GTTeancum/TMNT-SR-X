#include "marvel_stage01_enemy_sequence_runtime.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01EnemySequenceRuntime*r){if(r)r->failed=true;return false;}
static bool source(void*ctx,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t gen)
{MarvelStage01EnemySequenceRuntime*r=ctx;return r&&!r->failed&&r->owns_source(r->source_ctx,k,b,gen);}
static MarvelStage01CommonRuntimeActor*actual(MarvelStage01EnemySequenceRuntime*r,const SceneObject*b,uint64_t gen)
{
    if(!r||!r->prepared||r->failed||!b||!gen||b->kind!=OBJ_ENEMY||!b->initialized)return NULL;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r->common,(const Character*)b);
    return e&&e->eager&&e->character&&b==&e->character->obj&&e->eager->source&&
       e->allocation_generation==gen&&e->common&&e->common->initialized&&e->common_ops.owns_actual_actor&&
       e->common_ops.owns_actual_actor(e->common_ops.ctx,e->common)?e:NULL;
}
static bool owns_actor(void*ctx,const SceneObject*b,uint64_t gen)
{return actual(ctx,b,gen)!=NULL;}
static MarvelStage01EnemySequenceEntry* find(MarvelStage01EnemySequenceRuntime*r,const MarvelStage01LiveCharacter*a)
{
    if(!r||!a)return NULL;
    for(size_t i=0;i<r->capacity;++i)if(r->entries[i].actor==a)return r->entries+i;
    return NULL;
}
static bool owns_ids(void*ctx,const SceneObject*b,uint64_t gen,const MarvelCookedGuid*ids,size_t count)
{
    MarvelStage01EnemySequenceRuntime*r=ctx;MarvelStage01CommonRuntimeActor*e=actual(r,b,gen);
    MarvelStage01EnemySequenceEntry*v=e?find(r,e->eager):NULL;
    return v&&v->prepared&&v->actor_generation==gen&&v->local_attack_source_bound&&
       v->source.count==count&&v->source.actor==e->eager->source&&v->local_attacks&&v->local_attacks->actor==e->eager&&
       marvel_stage01_enemy_spawn_sequence_input_matches(&v->source)&&
       (!count||(ids&&v->ids&&!memcmp(ids,v->ids,count*sizeof *ids)));
}
static bool invulnerable(void*ctx,SceneObject*b,uint64_t gen,bool value)
{
    MarvelStage01CommonRuntimeActor*e=actual(ctx,b,gen);
    if(!e)return false;
    /* Exact original DamageTaker.set_IsInvulnerable body is literal field
     * store. Actual native common Character owns this same DamageTaker. */
    e->character->isInvulnerable=value;return true;
}
static bool collision_mask(void*ctx,SceneObject*b,uint64_t gen,bool enabled)
{
    MarvelStage01CommonRuntimeActor*e=actual(ctx,b,gen);
    if(!e||!e->common->body_present)return false;
    /* Original RigidBody.set_CollisionMask is backing field store only. */
    if(enabled)e->character->collisionMask|=1u;else e->character->collisionMask&=~1u;
    return true;
}
static bool update_collisions(void*ctx,SceneObject*b,uint64_t gen,bool force)
{
    MarvelStage01EnemySequenceRuntime*r=ctx;MarvelStage01CommonRuntimeActor*e=actual(r,b,gen);
    if(!e||!e->common->body_present||!e->character->scene||!r->actor_ops||!r->actor_ops->set_body_position)return false;
    MarvelCommonContext current;
    if(!r->common->ops->read_context(r->common->ops->ctx,&current)||current.active_scene!=e->character->scene)return false;
    if(!force&&(!e->character->displacementEnabled||e->character->speed.z>0.f))return true;
    const MarvelStage01NativeContent*source=e->eager->room->plan->original;MarvelCookedHeight floor;
    if(!source||!source->has_collision||!marvel_cooked_get_height(&source->collision,source->height_rows,source->height_count,b->pos.x,b->pos.y,&floor))return false;
    float target=fmaxf(0.f,floor.height==32767?0.f:(float)floor.height);
    float z=fminf(b->pos.z,e->common->body_position.z);
    if(z<target){
        e->character->col.correction.z=z;Vec3 p=e->common->body_position;p.z=target;
        return r->actor_ops->set_body_position(r->actor_ops->ctx,e->common,p);
    }
    if(z==target)e->character->col.correction.z=-.001f;
    return true;
}
static bool play(void*ctx,SceneObject*b,uint64_t gen,MarvelCookedBytes key,bool force,float speed)
{
    MarvelStage01CommonRuntimeActor*e=actual(ctx,b,gen);char name[128];
    if(!e||!key.data||!key.size||key.size>=sizeof name||!isfinite(speed))return false;
    memcpy(name,key.data,key.size);name[key.size]=0;
    return marvel_stage01_common_actor_play(e->common,name,force,speed);
}
static bool has_shadow(void*ctx,SceneObject*b,uint64_t gen,bool*out)
{
    MarvelStage01CommonRuntimeActor*e=actual(ctx,b,gen);
    return e&&out&&e->common_ops.read_bool&&e->common_ops.read_bool(e->common_ops.ctx,e->common,MARVEL_COMMON_HAS_SHADOW,out);
}
static bool visible(void*ctx,SceneObject*b,uint64_t gen,bool*out)
{
    MarvelStage01CommonRuntimeActor*e=actual(ctx,b,gen);
    if(!e||!out)return false;
    *out=e->character->anim.visible;return true;
}
static bool toggle_shadow(void*ctx,SceneObject*b,uint64_t gen,bool v,bool source_force)
{
    MarvelStage01EnemySequenceRuntime*r=ctx;MarvelStage01CommonRuntimeActor*e=actual(r,b,gen);
    return e&&r->actor_ops&&r->actor_ops->toggle_shadow&&r->actor_ops->toggle_shadow(r->actor_ops->ctx,e->common,v,source_force);
}
static bool priority(void*ctx,SceneObject*b,uint64_t gen,MarvelCookedBytes key)
{
    MarvelStage01EnemySequenceRuntime*r=ctx;MarvelStage01CommonRuntimeActor*e=actual(r,b,gen);
    return e&&r->actor_ops&&r->actor_ops->set_render_priority&&r->actor_ops->set_render_priority(r->actor_ops->ctx,e->common,key);
}
static bool direct_shadow(void*ctx,MarvelStage01NativeCommonActor*a,bool v,bool force)
{return a&&marvel_stage01_common_runtime_toggle_shadow(ctx,a->character,v,force);}
static bool direct_priority(void*ctx,MarvelStage01NativeCommonActor*a,MarvelCookedBytes k)
{return a&&marvel_stage01_common_runtime_set_render_priority(ctx,a->character,k);}
static bool direct_body_position(void*ctx,MarvelStage01NativeCommonActor*a,Vec3 p)
{(void)ctx;return marvel_stage01_common_actor_set_body_position(a,p);}
bool marvel_stage01_enemy_sequence_prepare(MarvelStage01EnemySequenceRuntime*r,MarvelStage01CommonRuntime*c,
    MarvelStage01EagerEnemyRuntime*enemies,MarvelCookedBytes raw,uint64_t generation,uint64_t*serial,
    MarvelStage01EnemySequenceEntry*entries,size_t cap,const MarvelStage01EnemySequenceActorOps*ops,void*ctx,bool(*owns_source)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{
    if(!r||r->prepared||!c||!c->prepared||!enemies||!enemies->prepared||enemies->common!=c||
       !serial||!entries||!cap||!ctx||(ops&&(!ops->toggle_shadow||!ops->set_render_priority||!ops->set_body_position))||!owns_source||generation!=c->settings.source_generation)return false;
    for(size_t i=0;i<cap;++i)if(entries[i].actor||entries[i].ids||entries[i].prepared)return false;
    r->common=c;r->enemies=enemies;r->entries=entries;r->capacity=cap;r->serial=serial;r->source_ctx=ctx;r->owns_source=owns_source;
    r->direct_actor_ops=(MarvelStage01EnemySequenceActorOps){c,direct_shadow,direct_priority,direct_body_position};
    r->actor_ops=ops?ops:&r->direct_actor_ops;
    r->source_ops=(MarvelNativeSpawnSequenceOps){.ctx=r,.owns_source=source,.owns_actor=owns_actor,.owns_actor_ids=owns_ids,
        .set_invulnerable=invulnerable,.set_playfield_collision=collision_mask,.update_collisions=update_collisions,.play_animation=play,
        .get_has_shadow=has_shadow,.read_visible=visible,.toggle_shadow=toggle_shadow,.set_render_priority=priority};
    static const char key[]="SpawnSequences\\SpawnSequences";
    if(!marvel_native_spawn_sequence_prepare(&r->source,&r->source_ops,(MarvelCookedBytes){(const uint8_t*)key,sizeof key-1},raw,generation,serial))return fail(r);
    r->prepared=true;return true;
}
bool marvel_stage01_enemy_sequence_setup(MarvelStage01EnemySequenceRuntime*r,MarvelStage01SubtypeActor*s)
{
    if(!r||!r->prepared||r->failed||!s||!s->actor||!s->actor->source||!s->actor->join||find(r,s->actor))return fail(r);
    MarvelStage01LiveCharacter*a=s->actor;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r->common,&a->native.common);
    if(!e||!actual(r,&a->native.common.obj,e->allocation_generation))return fail(r);
    const MarvelStage01EnemyLocalAttacks*local=NULL;
    for(size_t i=0;i<r->enemies->capacity;++i){
        const MarvelStage01EagerEnemyEntry*v=r->enemies->entries+i;
        if(v->actor==a&&v->allocation_generation==e->allocation_generation&&v->attacks.configured){local=&v->attacks;break;}
    }
    if(!local)return fail(r);
    MarvelStage01EnemySequenceEntry*v=NULL;
    for(size_t i=0;i<r->capacity;++i)if(!r->entries[i].actor){v=r->entries+i;break;}
    if(!v)return fail(r);
    const MarvelCookedRoleField*n=marvel_stage01_typed_scalar(a->room->plan->catalog,a->source,"Enemy","SpawnSequences");
    if(!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count>SIZE_MAX/sizeof(MarvelCookedGuid))return fail(r);
    v->ids=n->value.count?calloc(n->value.count,sizeof *v->ids):NULL;
    if(n->value.count&&!v->ids)return fail(r);
    if(!marvel_stage01_enemy_spawn_sequence_input(a->room->plan->catalog,a->join->source_ordinal,v->ids,n->value.count,&v->source))return fail(r);
    v->actor=a;v->actor_generation=e->allocation_generation;v->local_attacks=local;
    /* Source local EnemyAttackID.set_Source stores actual Enemy/its local
     * attack settings owner. The ID's lookup is not forced until reached. */
    v->local_attack_source_bound=true;v->prepared=true;
    return (marvel_native_spawn_sequence_create(&r->source,&a->native.common.obj,e->allocation_generation,v->ids,
        v->source.count,r->serial,&v->player)&&marvel_native_spawn_sequence_player_live(&v->player))||fail(r);
}
const MarvelStage01EnemySequenceEntry*marvel_stage01_enemy_sequence_member(const MarvelStage01EnemySequenceRuntime*r,const MarvelStage01LiveCharacter*a)
{
    MarvelStage01EnemySequenceEntry*v=find((MarvelStage01EnemySequenceRuntime*)r,a);
    return v&&v->prepared&&v->local_attack_source_bound&&marvel_native_spawn_sequence_player_live(&v->player)?v:NULL;
}
bool marvel_stage01_enemy_sequence_reset_reached(MarvelStage01EnemySequenceRuntime*r,MarvelStage01LiveCharacter*a,MarvelStage01EnemySequenceResetVisit visit)
{
    if(visit<MARVEL_SEQUENCE_RESET_JUST_SPAWNED||visit>MARVEL_SEQUENCE_RESET_SOURCE_MESSAGE)return false;
    MarvelStage01EnemySequenceEntry*v=find(r,a);
    return (v&&v->prepared&&v->local_attack_source_bound&&marvel_native_spawn_sequence_reset_waiting(&v->player))||fail(r);
}

bool marvel_stage01_enemy_sequence_start_pre_spawn(MarvelStage01EnemySequenceRuntime*r,MarvelStage01LiveCharacter*a)
{
    MarvelStage01EnemySequenceEntry*v=find(r,a);
    return (v&&v->prepared&&v->local_attack_source_bound&&
       (!v->player.present||marvel_native_spawn_sequence_start_pre_spawn(&v->player)))||fail(r);
}
