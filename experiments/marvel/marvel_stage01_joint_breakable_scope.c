#include "marvel_stage01_joint_breakable_scope.h"
#include "marvel_level01_source_class_rng.h"
#include <string.h>
static bool fail(MarvelStage01JointBreakableScope*o){if(o)o->failed=true;return false;}
static bool zero(const MarvelCookedRoleField*f){return f&&f->kind==MARVEL_ROLE_GUID&&f->width==1&&!memcmp(f->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16);}
static bool source_sequence(void*u,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t gen)
{
    MarvelStage01JointBreakableScope*o=u;const MarvelStage01SpawnSequencePreflight*p=o?o->sequence:NULL;
    return o&&o->scope&&p&&p->accepted&&p->generation==gen&&raw.data==p->decoded.data&&raw.size==p->decoded.size&&
      marvel_native_spawn_sequence_live(&p->source)&&p->source.ops==&p->ops&&p->ops.owns_source(p->ops.ctx,key,raw,gen);
}
static bool rng(void*u,const Scene*s)
{MarvelStage01JointBreakableScope*o=u;return o&&o->scope&&s&&s==o->scope->proof->room.scene&&s->randomCtx&&marvel_level01_source_class_rng_owns(s->randomCtx,s);}
static bool authority(void*u,const MarvelStage01LiveCharacter*a,bool*out)
{
    MarvelStage01JointBreakableScope*o=u;MarvelCommonContext c;
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!o||!o->scope||!a||!out||a->source->type!=MARVEL_COOKED_STAGE_BREAKABLE||
       !marvel_stage01_product_common_read_context(o->scope->common,&c)||c.editor||c.network_connected||
       c.active_scene!=a->scene||!marvel_stage01_source_registry_find_body(&o->scope->registry,&a->native.common.obj,&r)||r->source!=a->source)return false;
    *out=true;return true;
}
static bool prepare_actual(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*p)
{
    MarvelStage01JointBreakableScope*o=u;
    if(!o||!o->prepared||o->scope||!s||!s->prepared||s->expected_class_count!=122||s->proof->plan.catalog!=o->visual->catalog||
       !p||!o->serial||*o->serial==UINT64_MAX)return fail(o);
    o->scope=s;MarvelStage01CommonRuntime*c=&s->common->common;
    if(!c->fx||!c->particles)return fail(o);
    MarvelNativeAttackOwner*a=&c->fx->attack;
    o->reset_ops=(MarvelStage01EnemyResetOps){.ctx=o,.owns_actual_source_rng=rng,.read_original_authority=authority};
    o->remaining=(MarvelStage01EagerRemainingServices){.ctx=&o->breakable,.visit=marvel_stage01_breakable_eager_visit,
       .read_class_bool=marvel_stage01_breakable_eager_bool,.special=marvel_stage01_breakable_eager_special};
    if(!marvel_stage01_eager_session_prepare(&o->eager,s->common,&s->registry,a,c->particles,a->source_generation,++*o->serial,
       o->sequence->decoded,o,source_sequence,&o->reset_ops,NULL,NULL,NULL,NULL,&o->remaining,o->mask,1,o->serial)||
       !marvel_stage01_breakable_eager_prepare(&o->breakable,&o->eager))return fail(o);
    return true;
}
static bool construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{MarvelStage01JointBreakableScope*o=u;return marvel_stage01_eager_batch_construct(&o->eager,p,i,r,out);}
static bool shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{MarvelStage01JointBreakableScope*o=u;return marvel_stage01_eager_batch_owns_shell(&o->eager,p,j,a,r,b);}
#define PHASE(name,func) static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b){MarvelStage01JointBreakableScope*o=u;return func(&o->eager,p,b);}
#define CHECK(name,func) static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b){MarvelStage01JointBreakableScope*o=u;return func(&o->eager,p,b);}
CHECK(owns_init,marvel_stage01_eager_batch_owns_init)
PHASE(init,marvel_stage01_eager_batch_init)
CHECK(verify_init,marvel_stage01_eager_batch_verify_init)
PHASE(reset,marvel_stage01_eager_batch_reset)
CHECK(verify_reset,marvel_stage01_eager_batch_verify_reset)
#undef PHASE
#undef CHECK
static bool post_reset(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointBreakableScope*o=u;
    if(!o||o->failed||o->scope!=s||o->breakable.count!=1||!o->breakable.rows[0].initialized||!o->breakable.rows[0].reset||
       o->breakable.rows[0].change_state_visits!=1)return fail(o);
    for(size_t i=0;i<412;++i)if(o->mask[i]){SceneObject*b=NULL;
      if(!marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||
         !marvel_stage01_eager_batch_verify_reset(&o->eager,s->proof,b)||!b->vt||!b->vt->postReset)return fail(o);
      b->vt->postReset(b,s->proof->room.scene);
      if(!o->breakable.rows[0].post_reset||o->eager.factory.characters[0].failed||
         !o->eager.factory.characters[0].post_reset_done)return fail(o);}
    return true;
}
static bool finish(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointBreakableScope*o=u;
    if(!o||o->failed||o->finished||o->scope!=s||!o->breakable.rows[0].post_reset||
       !marvel_stage01_source_registry_class_ready(&s->registry))return fail(o);
    o->finished=true;return true;
}
bool marvel_stage01_joint_breakable_scope_prepare(MarvelStage01JointBreakableScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,uint64_t*serial)
{
    if(!o||o->prepared||!v||!v->accepted||!p||!p->accepted||!serial)return false;
    const MarvelStage01TypedCatalog*c=v->catalog;size_t n=0;
    if(!c||c->object_count!=417)return false;
    for(size_t i=0;i<412;++i){size_t ordinal=v->receipts.profile.joins[i].source_ordinal;
      const MarvelStage01TypedActor*a=c->objects+ordinal;
      if(a->type!=MARVEL_COOKED_STAGE_BREAKABLE)continue;
      if(zero(marvel_stage01_typed_scalar(c,a,"Breakable","SpawnerHandle"))&&
         zero(marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","PickupToDropHandle"))&&
         zero(marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","TriggerHandle"))){
        if(ordinal!=256||!marvel_cooked_string_equals(a->common.name,"Garbage_011"))return fail(o);
        o->mask[i]=true;++n;
      }}
    if(n!=1)return fail(o);
    o->visual=v;o->sequence=p;o->serial=serial;
    o->extra=(MarvelStage01ClassBatchExtra){.ctx=o,.include_emitted=o->mask,.included_count=1,
      .construct=construct,.owns_shell=shell,.owns_init_context=owns_init,.original_init=init,.verify_init=verify_init,
      .original_reset=reset,.verify_reset=verify_reset};
    o->joint=(MarvelLevel01JointHeroClassInput){.ctx=o,.lifecycle_only=true,.extra=&o->extra,.prepare_actual_classes=prepare_actual,
      .post_reset_actual_classes=post_reset,.finish_actual_classes=finish};
    o->prepared=true;return true;
}
