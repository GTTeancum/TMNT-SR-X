#include "marvel_stage01_joint_boss_scope.h"
#include "marvel_level01_source_class_rng.h"
#include <string.h>
static bool fail(MarvelStage01JointBossScope*o){if(o)o->failed=true;return false;}
static void fault(void*u){fail(u);}
static bool source_sequence(void*u,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t gen)
{
    MarvelStage01JointBossScope*o=u;const MarvelStage01SpawnSequencePreflight*p=o?o->sequence:NULL;
    return o&&o->scope&&p&&p->accepted&&p->generation==gen&&raw.data==p->decoded.data&&raw.size==p->decoded.size&&
      marvel_native_spawn_sequence_live(&p->source)&&p->source.ops==&p->ops&&p->ops.owns_source(p->ops.ctx,key,raw,gen);
}
static bool rng(void*u,const Scene*s)
{
    MarvelStage01JointBossScope*o=u;
    return o&&o->scope&&s&&s==o->scope->proof->room.scene&&s->randomCtx&&marvel_level01_source_class_rng_owns(s->randomCtx,s);
}
static bool authority(void*u,const MarvelStage01LiveCharacter*a,bool*out)
{MarvelStage01JointBossScope*o=u;return o&&o->scope&&marvel_stage01_eager_offline_authority(o->scope->common,a,out);}
static bool pit(void*u,MarvelStage01NativeCommonActor*a,bool enabled)
{
    MarvelStage01JointBossScope*o=u;
    MarvelStage01CommonRuntimeActor*e=o&&o->scope&&a?marvel_stage01_common_runtime_actor(&o->scope->common->common,a->character):NULL;
    return e&&e->common==a&&e->eager&&e->eager->room==&o->scope->proof->room&&marvel_stage01_common_actor_set_can_treat_pit_like_floor(a,enabled);
}
static bool player_count(void*u,size_t*n)
{
    MarvelStage01JointBossScope*o=u;MarvelCommonContext c;
    if(!o||!o->scope||!n||!o->players.prepared||o->players.scope!=o->scope||!o->players.manager.id||
      !marvel_stage01_product_common_read_context(o->scope->common,&c)||c.active_scene!=o->scope->proof->room.scene||
      !marvel_source_players_class_empty(&o->players.manager,o->scope->token,&o->players))return false;
    *n=o->players.manager.count;return true;
}
static bool external_guid(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01JointBossScope*o=u;size_t players;
    return o&&out&&player_count(o,&players)&&!players&&
       marvel_stage01_instance_pool_runtime_class_no_extra_guids(&o->instances,id,out);
}
static bool active(void*u,SceneObject*b,bool v)
{
    MarvelStage01JointBossScope*o=u;
    return o&&o->scope&&marvel_stage01_eager_wave_enemy_set_active(&o->eager,o->scope->proof,b,v);
}
static bool set_audio(void*u,const char*key,float value)
{
    MarvelStage01JointBossScope*o=u;
    return o&&o->audio&&o->audio->set_original_audio_parameter&&key&&
       !strcmp(key,"BossEnraged")&&value==0.f&&o->boss.audio_write_in_flight&&o->audio->set_original_audio_parameter(o->audio->ctx,&o->boss,key,value);
}
static bool visit(void*u,MarvelStage01SubtypeActor*s,MarvelStage01SubtypeVisit v,float dt)
{
    MarvelStage01JointBossScope*o=u;
    if(s&&s->type==MARVEL_COOKED_STAGE_BEETLE)return marvel_stage01_boss_eager_visit(&o->boss,s,v,dt);
    return o&&o->extension_services&&o->extension_services->visit&&o->extension_services->visit(o->extension_services->ctx,s,v,dt);
}
static bool class_bool(void*u,const MarvelStage01SubtypeActor*s,MarvelStage01CommonBool k,bool*out)
{MarvelStage01JointBossScope*o=u;return o&&o->extension_services&&o->extension_services->read_class_bool&&o->extension_services->read_class_bool(o->extension_services->ctx,s,k,out);}
static bool special(void*u,MarvelStage01SubtypeActor*s,MarvelStage01CommonVisit v,float dt,bool flag)
{MarvelStage01JointBossScope*o=u;return o&&o->extension_services&&o->extension_services->special&&o->extension_services->special(o->extension_services->ctx,s,v,dt,flag);}
static bool send_registry(void*u,MarvelStage01SubtypeActor*s,SceneObject*b,int32_t id)
{MarvelStage01JointBossScope*o=u;return o&&o->extension_services&&o->extension_services->send_registry_message&&o->extension_services->send_registry_message(o->extension_services->ctx,s,b,id);}
static bool prepare_actual(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*p)
{
    MarvelStage01JointBossScope*o=u;
    if(!o||!o->prepared||o->scope||!s||!s->prepared||s->expected_class_count!=121+o->authored_count+o->additional_classes||
       s->proof->plan.catalog!=o->visual->catalog||!p||!o->serial||*o->serial==UINT64_MAX)return fail(o);
    o->scope=s;o->pools=p;
    if(!marvel_stage01_class_empty_players_prepare(&o->players,s,o->characters,o->player_ops,o->serial))return fail(o);
    MarvelStage01CommonRuntime*c=&s->common->common;MarvelNativeAttackOwner*a=c->fx?&c->fx->attack:NULL;
    if(!a||!c->particles||c->capacity<107)return fail(o);
    o->reset_ops=(MarvelStage01EnemyResetOps){o,rng,authority,pit};
    o->boss_ops=(MarvelStage01BossEagerOps){o,rng,authority,player_count,active,set_audio};
    o->instance_hooks=(MarvelStage01InstancePoolRuntimeHooks){.ctx=o,.external_guid_exists=external_guid,.fault=fault};
    const MarvelStage01LiveSpawnerOps*spawners=NULL;const MarvelStage01LivePickupOps*pickups=NULL;
    if(o->extension&&(!o->extension->prepare||!o->extension->bind||
       !o->extension->prepare(o->extension->ctx,s,&o->players,o->serial,&spawners,&pickups,&o->extension_services)||
       !o->extension_services||!spawners||!pickups))return fail(o);
    o->remaining=(MarvelStage01EagerRemainingServices){.ctx=o,.visit=visit,.read_class_bool=class_bool,.special=special,.send_registry_message=send_registry};
    if(!marvel_stage01_instance_pool_runtime_prepare_services(&o->instances,p,s->common,&s->registry,&o->eager.instances,
          o->instance_bindings,6,&o->instance_hooks,o->serial))return fail(o);
    const uint64_t generation=a->source_generation,owner=++*o->serial;
    if(!marvel_stage01_eager_session_prepare(&o->eager,s->common,&s->registry,a,c->particles,generation,owner,
       o->sequence->decoded,o,source_sequence,&o->reset_ops,NULL,spawners,pickups,&o->instances.services,&o->remaining,o->mask,o->authored_count,o->serial)||
       !marvel_stage01_instance_pool_runtime_bind_prepared(&o->instances,&o->eager.instance_registry)||
       !marvel_stage01_boss_eager_prepare(&o->boss,&o->eager,&o->boss_ops)||
       (o->extension&&!o->extension->bind(o->extension->ctx,&o->eager)))return fail(o);
    o->eager.instances.progress=o->progress;
    return true;
}
static bool construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{MarvelStage01JointBossScope*o=u;return marvel_stage01_eager_batch_construct(&o->eager,p,i,r,out);}
static bool shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{MarvelStage01JointBossScope*o=u;return marvel_stage01_eager_batch_owns_shell(&o->eager,p,j,a,r,b);}
#define PHASE(name,func) static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b){MarvelStage01JointBossScope*o=u;return func(&o->eager,p,b);}
#define CHECK(name,func) static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b){MarvelStage01JointBossScope*o=u;return func(&o->eager,p,b);}
CHECK(owns_init,marvel_stage01_eager_batch_owns_init)
PHASE(init,marvel_stage01_eager_batch_init)
CHECK(verify_init,marvel_stage01_eager_batch_verify_init)
PHASE(reset,marvel_stage01_eager_batch_reset)
CHECK(verify_reset,marvel_stage01_eager_batch_verify_reset)
#undef PHASE
#undef CHECK
static bool finish(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointBossScope*o=u;
    if(!o||o->failed||o->finished||o->scope!=s||!o->boss.reset||!o->boss.beam_init||!o->boss.enraged_init||
       !o->boss.outro_init||!o->boss.audio_written||!marvel_stage01_instanced_pool_boss_ready(&o->eager.instances,28)||
       !marvel_stage01_source_registry_class_ready(&s->registry))return fail(o);
    for(size_t i=0;i<412;++i)if(o->mask[i]){SceneObject*b=NULL;
      if(!marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||
         !marvel_stage01_eager_batch_verify_reset(&o->eager,s->proof,b))return fail(o);
      ++o->authored_verified;}
    for(size_t i=0;i<6;++i){const MarvelStage01InstancedPoolEntry*p=o->eager.instances.rows+i;
       for(size_t j=0;j<p->count;++j){const MarvelStage01InstancedBody*b=p->bodies[j];
          if(!b||!b->initialized||!b->disposed_recorded||!b->actor||b->actor->admitted||
             b->live_id||b->actor->native.common.scene||b->actor->native.common.obj.index!=-1||
             !marvel_stage01_live_character_pool_matches(b->actor))return fail(o);
          ++o->clone_verified;
       }}
    o->finished=o->authored_verified==o->authored_count&&o->clone_verified==100;
    return o->finished;
}
bool marvel_stage01_joint_boss_scope_prepare(MarvelStage01JointBossScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*characters,const MarvelSourcePlayerOps*player_ops,
    const MarvelStage01JointBossAudio*audio,uint64_t*serial)
{
    if(!o||o->prepared||!v||!v->accepted||!p||!p->accepted||!characters||!characters->sealed||
       characters->failed||characters->count!=15||!player_ops||!player_ops->owns_catalog||
       !player_ops->owns_catalog(player_ops->ctx,characters)||!audio||!audio->set_original_audio_parameter||!serial)return false;
    MarvelStage01BossPoolPlanRow plan[6];size_t total=0,n=0;
    if(!marvel_stage01_boss_pool_plan(v->catalog,28,plan,&total)||total!=100)return fail(o);
    for(size_t i=0;i<412;++i){size_t ordinal=v->receipts.profile.joins[i].source_ordinal;
       if(ordinal==28){o->mask[i]=true;++n;continue;}
       for(size_t j=0;j<6;++j)if(ordinal==plan[j].source_ordinal){o->mask[i]=true;++n;break;}}
    if(n!=7)return fail(o);
    o->authored_count=n;o->visual=v;o->sequence=p;o->characters=characters;o->player_ops=player_ops;o->audio=audio;o->serial=serial;
    o->extra=(MarvelStage01ClassBatchExtra){.ctx=o,.include_emitted=o->mask,.included_count=7,
      .construct=construct,.owns_shell=shell,.owns_init_context=owns_init,.original_init=init,.verify_init=verify_init,
      .original_reset=reset,.verify_reset=verify_reset};
    o->joint=(MarvelLevel01JointHeroClassInput){.ctx=o,.lifecycle_only=true,.extra=&o->extra,.prepare_actual_classes=prepare_actual,.finish_actual_classes=finish};
    o->prepared=true;return true;
}
