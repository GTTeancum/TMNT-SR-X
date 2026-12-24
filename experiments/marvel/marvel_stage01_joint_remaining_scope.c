#include "marvel_stage01_joint_remaining_scope.h"
#include <math.h>
#include <float.h>
#include <string.h>
static bool fail(MarvelStage01JointRemainingScope*o){if(o)o->failed=true;return false;}
static bool source_sequence(void*u,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t gen)
{
    MarvelStage01JointRemainingScope*o=u;const MarvelStage01SpawnSequencePreflight*p=o?o->sequence:NULL;
    return o&&o->scope&&p&&p->accepted&&p->generation==gen&&raw.data==p->decoded.data&&raw.size==p->decoded.size&&
      marvel_native_spawn_sequence_live(&p->source)&&p->source.ops==&p->ops&&p->ops.owns_source(p->ops.ctx,key,raw,gen);
}
static bool rng(void*u,const Scene*s)
{
    MarvelStage01JointRemainingScope*o=u;
    return o&&o->scope&&s&&s==o->scope->proof->room.scene&&s->randomCtx&&marvel_level01_source_class_rng_owns(s->randomCtx,s);
}
static bool authority(void*u,const MarvelStage01LiveCharacter*a,bool*out)
{MarvelStage01JointRemainingScope*o=u;return o&&o->scope&&marvel_stage01_eager_offline_authority(o->scope->common,a,out);}
static bool pit(void*u,MarvelStage01NativeCommonActor*a,bool enabled)
{
    MarvelStage01JointRemainingScope*o=u;
    MarvelStage01CommonRuntimeActor*e=o&&o->scope&&a?marvel_stage01_common_runtime_actor(&o->scope->common->common,a->character):NULL;
    return e&&e->common==a&&e->eager&&e->eager->room==&o->scope->proof->room&&marvel_stage01_common_actor_set_can_treat_pit_like_floor(a,enabled);
}

static MarvelStage01PickupEagerEntry*pickup_entry(MarvelStage01JointRemainingScope*o,const MarvelStage01LivePickup*p)
{for(size_t i=0;o&&i<o->pickup.count;++i)if(o->pickup.entries[i].pickup==p)return o->pickup.entries+i;return NULL;}
static bool body_position(void*u,MarvelStage01LivePickup*p,Vec3 pos)
{
    MarvelStage01JointRemainingScope*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
    if(!v||!v->body_constructed||!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z))return false;
    if(fabsf(pos.x-p->body_position.x)>0x1p-149f||fabsf(pos.y-p->body_position.y)>0x1p-149f)v->body_invalid=true;
    p->body_position=pos;return true;
}
static bool prediction(void*u,MarvelStage01LivePickup*p)
{MarvelStage01JointRemainingScope*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
 if(!v||!v->body_constructed)return false;v->previous=v->intermediate=p->body_position;return true;}
static bool shadow_position(void*u,MarvelStage01LivePickup*p,Vec3 pos,float floor)
{MarvelStage01JointRemainingScope*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
 if(!v||!p->has_shadow||!isfinite(floor))return false;v->shadow_position=pos;v->shadow_floor=floor;return true;}
static bool invalidate(void*u,MarvelStage01LivePickup*p)
{MarvelStage01JointRemainingScope*o=u;MarvelStage01PickupEagerEntry*v=pickup_entry(o,p);
 if(!v||!v->body_constructed)return false;v->body_invalid=true;sceneInvalidate(p->native.scene,&p->native.obj);return true;}
static bool bind_pickup(void*u,MarvelStage01LivePickup*p)
{return marvel_stage01_noncharacter_bind_pickup(&((MarvelStage01JointRemainingScope*)u)->animation,p);}
static bool owns_pickup(void*u,const MarvelStage01LivePickup*p)
{return marvel_stage01_noncharacter_owns_pickup(&((MarvelStage01JointRemainingScope*)u)->animation,p);}
static bool bind_spawner(void*u,MarvelStage01LiveSpawner*p)
{return marvel_stage01_noncharacter_bind_spawner(&((MarvelStage01JointRemainingScope*)u)->animation,p);}
static bool owns_spawner(void*u,const MarvelStage01LiveSpawner*p)
{return marvel_stage01_noncharacter_owns_spawner(&((MarvelStage01JointRemainingScope*)u)->animation,p);}
static bool empty_players(void*u,bool*out)
{
    MarvelStage01JointRemainingScope*o=u;
    if(!o||!out||!o->actual_players||!o->actual_players->prepared||!marvel_source_players_class_empty(&o->actual_players->manager,o->scope->token,o->actual_players))return false;
    *out=o->actual_players->manager.count==0;return *out;
}
static void animation_fault(void*u,const SceneObject*b,const char*reason)
{(void)b;(void)reason;fail(u);}
static bool reject_link(void*u,MarvelStage01NonCharacterAnimatedEntry*e,SceneObject*b)
{(void)u;(void)e;(void)b;return false;}
static bool reject_can(void*u,const MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{
    MarvelStage01JointRemainingScope*o=u;
    return o&&o->additional_animation_ctx&&o->additional_message_can&&o->additional_message_can(o->additional_animation_ctx,e,a,s,k,t,d);
}
static bool reject_deliver(void*u,MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{
    MarvelStage01JointRemainingScope*o=u;
    return o&&o->additional_animation_ctx&&o->additional_message_deliver&&o->additional_message_deliver(o->additional_animation_ctx,e,a,s,k,t,d);
}
/* Initial selected noncharacter Idle source frames have no messages;
 * overlays are source stopped. Any later reached sound still refuses
 * until actual audio owner binds. */
static bool reject_sound(void*u,const MarvelStage01NonCharacterAnimatedEntry*e,const Animator*a,const AnimSet*s,const char*d)
{(void)u;(void)e;(void)a;(void)s;(void)d;return false;}
static bool remaining_visit(void*u,MarvelStage01SubtypeActor*s,MarvelStage01SubtypeVisit v,float dt)
{return marvel_stage01_breakable_eager_visit(&((MarvelStage01JointRemainingScope*)u)->breakable,s,v,dt);}
static bool remaining_bool(void*u,const MarvelStage01SubtypeActor*s,MarvelStage01CommonBool k,bool*out)
{return marvel_stage01_breakable_eager_bool(&((MarvelStage01JointRemainingScope*)u)->breakable,s,k,out);}
static bool remaining_special(void*u,MarvelStage01SubtypeActor*s,MarvelStage01CommonVisit v,float dt,bool flag)
{return marvel_stage01_breakable_eager_special(&((MarvelStage01JointRemainingScope*)u)->breakable,s,v,dt,flag);}
static bool registry_message(void*u,MarvelStage01SubtypeActor*s,SceneObject*b,int32_t id)
{
    MarvelStage01JointRemainingScope*o=u;const MarvelStage01SourceRegistryRow*r=NULL,*sender=NULL;
    if(!o||!s||!s->actor||!b||id!=10||!b->initialized||
       !marvel_stage01_source_registry_find_body(&o->scope->registry,b,&r)||!r||!r->source||
       !marvel_stage01_source_registry_find_body(&o->scope->registry,&s->actor->native.common.obj,&sender)||!sender||sender->source!=s->actor->source)return false;
    if(b->kind==OBJ_PICKUP)for(size_t i=0;i<o->pickup.count;++i){
        MarvelStage01LivePickup*p=o->pickup.entries[i].pickup;
        if(&p->native.obj==b)return marvel_stage01_pickup_eager_message(&o->pickup,p,&s->actor->native.common.obj,id,NULL);}
    /* Actual original Enemy chain #10 only inherited empty handler for
       these concrete targets. Proof requires exact actual receiver. */
    return b->kind==OBJ_ENEMY&&r->source->type==MARVEL_COOKED_STAGE_ENEMY;
}
bool marvel_stage01_remaining_services_prepare(MarvelStage01JointRemainingScope*o,MarvelStage01ClassLocalScope*s,
    const MarvelStage01ClassEmptyPlayers*players,uint64_t*serial)
{
    if(!o||o->scope||o->failed||!s||!s->prepared||!players||!players->prepared||players->scope!=s||!serial||*serial==UINT64_MAX)return fail(o);
    o->scope=s;o->actual_players=players;o->serial=serial;
    MarvelStage01CommonRuntime*c=&s->common->common;
    if(!c->fx||!c->particles)return fail(o);
    o->animation_hooks=(MarvelStage01NonCharacterAnimatedHooks){o,body_position,prediction,shadow_position,reject_link,reject_can,reject_deliver,reject_sound,animation_fault};
    o->pickup_hooks=(MarvelStage01PickupEagerHooks){o,bind_pickup,owns_pickup,invalidate,empty_players};
    o->spawner_hooks=(MarvelStage01SpawnerEagerHooks){o,bind_spawner,owns_spawner};
    if(!marvel_stage01_noncharacter_animated_prepare(&o->animation,s->common,&s->registry,c->animations,o->animation_rows,20,o->serial,&o->animation_hooks)||
       !marvel_stage01_pickup_eager_prepare(&o->pickup,s,&o->pickup_hooks,o->serial)||
       !marvel_stage01_spawner_eager_prepare(&o->spawner,s,&o->spawner_hooks,o->serial))return fail(o);
    o->remaining=(MarvelStage01EagerRemainingServices){.ctx=o,.visit=remaining_visit,.read_class_bool=remaining_bool,.special=remaining_special,.send_registry_message=registry_message};
    return true;
}
bool marvel_stage01_remaining_services_bind(MarvelStage01JointRemainingScope*o,MarvelStage01EagerSession*e)
{
    return o&&o->scope&&!o->failed&&e&&e->prepared&&e->registry==&o->scope->registry&&
      marvel_stage01_breakable_eager_prepare(&o->breakable,e);
}
static bool prepare_actual(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*p)
{
    MarvelStage01JointRemainingScope*o=u;
    if(!o||!o->prepared||o->scope||!s||!s->prepared||s->expected_class_count!=121+o->count||s->proof->plan.catalog!=o->visual->catalog||
       !p||!o->serial||*o->serial==UINT64_MAX||
       !marvel_stage01_class_empty_players_prepare(&o->players,s,o->characters,o->player_ops,o->serial)||
       !marvel_stage01_remaining_services_prepare(o,s,&o->players,o->serial))return fail(o);
    MarvelNativeAttackOwner*a=&s->common->common.fx->attack;
    o->reset_ops=(MarvelStage01EnemyResetOps){o,rng,authority,pit};
    if(!marvel_stage01_eager_session_prepare(&o->eager,s->common,&s->registry,a,s->common->common.particles,a->source_generation,++*o->serial,
       o->sequence->decoded,o,source_sequence,&o->reset_ops,NULL,&o->spawner.ops,&o->pickup.ops,NULL,&o->remaining,o->mask,o->count,o->serial)||
       !marvel_stage01_remaining_services_bind(o,&o->eager))return fail(o);
    return true;
}
static bool construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{MarvelStage01JointRemainingScope*o=u;return marvel_stage01_eager_batch_construct(&o->eager,p,i,r,out);}
static bool shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{MarvelStage01JointRemainingScope*o=u;return marvel_stage01_eager_batch_owns_shell(&o->eager,p,j,a,r,b);}
#define PHASE(name,func) static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b){MarvelStage01JointRemainingScope*o=u;return func(&o->eager,p,b);}
#define CHECK(name,func) static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b){MarvelStage01JointRemainingScope*o=u;return func(&o->eager,p,b);}
CHECK(owns_init,marvel_stage01_eager_batch_owns_init)
PHASE(init,marvel_stage01_eager_batch_init)
CHECK(verify_init,marvel_stage01_eager_batch_verify_init)
PHASE(reset,marvel_stage01_eager_batch_reset)
CHECK(verify_reset,marvel_stage01_eager_batch_verify_reset)
#undef PHASE
#undef CHECK

static bool finish(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointRemainingScope*o=u;
    if(!o||o->failed||o->finished||o->scope!=s||o->breakable.count!=(o->without_custom_breakable?8u:(o->without_cube_breakable?12u:13u))||o->pickup.count!=9||o->spawner.count!=11||o->animation.count!=20||
       !marvel_stage01_source_registry_class_ready(&s->registry))return fail(o);
    for(size_t i=0;i<412;++i)if(o->mask[i]){
       SceneObject*b=NULL;
       if(!marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||
          !marvel_stage01_eager_batch_verify_reset(&o->eager,s->proof,b))return fail(o);
       ++o->verified;
    }
    return o->finished=o->verified==o->count;
}
static bool nonzero_guid(const MarvelCookedRoleField*f,bool*out)
{
    if(!f||!out||f->kind!=MARVEL_ROLE_GUID||f->width!=1)return false;
    *out=memcmp(f->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16)!=0;return true;
}
static bool scope_prepare(MarvelStage01JointRemainingScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial,bool bounded,bool no_cube)
{
    if(!o||o->prepared||!v||!v->accepted||!p||!p->accepted||!c||!ops||!serial)return false;
    const MarvelStage01TypedCatalog*catalog=v->catalog;
    if(!catalog||catalog->object_count!=417)return false;
    size_t e=0,b=0,pick=0,spawn=0;
    o->without_custom_breakable=bounded;o->without_cube_breakable=no_cube;
    for(size_t i=0;i<412;++i){
      size_t ordinal=v->receipts.profile.joins[i].source_ordinal;
      if(ordinal>=catalog->object_count)return fail(o);
      const MarvelStage01TypedActor*a=catalog->objects+ordinal;
      bool selected=false;
      switch(a->type){
      case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:{
        bool sp,pk,tr;
        if(!nonzero_guid(marvel_stage01_typed_scalar(catalog,a,"Enemy","SpawnerHandle"),&sp)||
           !nonzero_guid(marvel_stage01_typed_scalar(catalog,a,"NonPlayerCharacter","PickupToDropHandle"),&pk)||
           !nonzero_guid(marvel_stage01_typed_scalar(catalog,a,"NonPlayerCharacter","TriggerHandle"),&tr))return fail(o);
        selected=sp||pk||tr||ordinal==189||ordinal==269;
        if(bounded&&(ordinal==29||ordinal==280||ordinal==189||ordinal==269))selected=false;
        if(selected)++e;break;}
      case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
        selected=(!bounded||(ordinal!=188&&ordinal!=240&&ordinal!=242&&ordinal!=260&&ordinal!=357))&&(!no_cube||ordinal!=357);
        if(selected)++b;break;
      case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:selected=true;++pick;break;
      case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:selected=true;++spawn;break;
      default:break;}
      if(selected){o->mask[i]=true;++o->count;}
    }
    if(e!=(bounded?21u:25u)||b!=(bounded?8u:(no_cube?12u:13u))||pick!=9||spawn!=11||o->count!=(bounded?49u:(no_cube?57u:58u)))return fail(o);
    o->visual=v;o->sequence=p;o->characters=c;o->player_ops=ops;o->serial=serial;
    o->extra=(MarvelStage01ClassBatchExtra){.ctx=o,.include_emitted=o->mask,.included_count=o->count,
      .construct=construct,.owns_shell=shell,.owns_init_context=owns_init,.original_init=init,.verify_init=verify_init,
      .original_reset=reset,.verify_reset=verify_reset};
    o->joint=(MarvelLevel01JointHeroClassInput){.ctx=o,.lifecycle_only=true,.extra=&o->extra,.prepare_actual_classes=prepare_actual,.finish_actual_classes=finish};
    o->prepared=true;return true;
}

bool marvel_stage01_joint_remaining_scope_prepare(MarvelStage01JointRemainingScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial)
{return scope_prepare(o,v,p,c,ops,serial,false,false);}
bool marvel_stage01_joint_remaining_no_custom_scope_prepare(MarvelStage01JointRemainingScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial)
{return scope_prepare(o,v,p,c,ops,serial,true,false);}

bool marvel_stage01_joint_remaining_dumpster_scope_prepare(MarvelStage01JointRemainingScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial)
{return scope_prepare(o,v,p,c,ops,serial,false,true);}
