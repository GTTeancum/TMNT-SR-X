#include "marvel_stage01_joint_eager_scope.h"
#include <string.h>
static bool fail(MarvelStage01JointEagerScope*o){if(o)o->failed=true;return false;}
static bool zero(const MarvelCookedRoleField*f)
{return f&&f->kind==MARVEL_ROLE_GUID&&f->width==1&&!memcmp(f->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16);}
static bool exact_mask(MarvelStage01JointEagerScope*o)
{
    const MarvelStage01TypedCatalog*c=o->visual->catalog;
    const MarvelProductLevelView*v=&o->visual->receipts.profile;
    if(!c||c->object_count!=417||!v->header||v->header->objectCount!=412||!v->joins)return false;
    size_t count=0;
    for(size_t i=0;i<412;++i){
      const MarvelProductActorJoin*j=v->joins+i;
      if(j->emitted_index!=i||j->source_ordinal>=417)return false;
      const MarvelStage01TypedActor*a=c->objects+j->source_ordinal;
      if(a->type!=MARVEL_COOKED_STAGE_ENEMY)continue;
      const MarvelCookedRoleField*sp=marvel_stage01_typed_scalar(c,a,"Enemy","SpawnerHandle"),
        *pu=marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","PickupToDropHandle"),
        *tr=marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","TriggerHandle"),
        *fly=marvel_stage01_typed_scalar(c,a,"Enemy","IsFlyingType"),
        *anim=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject","AnimationSet");
      if(!sp||!pu||!tr||!fly||fly->kind!=MARVEL_ROLE_BOOL||!anim||anim->kind!=MARVEL_ROLE_STRING)return false;
      if(zero(sp)&&zero(pu)&&zero(tr)&&!fly->value.flag&&marvel_cooked_string_equals(anim->value.text[0],"Animations\\Enemies\\Bug\\BugRank01")){
        o->mask[i]=true;++count;}
    }
    return count==56;
}
static bool source_sequence(void*u,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t gen)
{
    MarvelStage01JointEagerScope*o=u;const MarvelStage01SpawnSequencePreflight*p=o?o->sequence:NULL;
    return o&&o->scope&&p&&p->accepted&&p->generation==gen&&raw.data==p->decoded.data&&raw.size==p->decoded.size&&
      marvel_native_spawn_sequence_live(&p->source)&&p->source.ops==&p->ops&&p->ops.owns_source(p->ops.ctx,key,raw,gen);
}
static bool rng(void*u,const Scene*s)
{
    MarvelStage01JointEagerScope*o=u;
    return o&&o->scope&&s&&s==o->scope->proof->room.scene&&s->randomCtx&&
      marvel_level01_source_class_rng_owns(s->randomCtx,s);
}
static bool authority(void*u,const MarvelStage01LiveCharacter*a,bool*out)
{MarvelStage01JointEagerScope*o=u;return o&&o->scope&&marvel_stage01_eager_offline_authority(o->scope->common,a,out);}
static bool pit(void*u,MarvelStage01NativeCommonActor*a,bool enabled)
{
    MarvelStage01JointEagerScope*o=u;MarvelStage01CommonRuntimeActor*e=o&&o->scope&&a?marvel_stage01_common_runtime_actor(&o->scope->common->common,a->character):NULL;
    return e&&e->common==a&&e->eager&&e->eager->room==&o->scope->proof->room&&marvel_stage01_common_actor_set_can_treat_pit_like_floor(a,enabled);
}
static bool engine(void*u,int*w,int*h)
{
    MarvelStage01JointEagerScope*o=u;MarvelCommonContext x;
    if(!o||!o->scope||!w||!h||!marvel_stage01_product_common_read_context(o->scope->common,&x)||x.active_scene!=o->scope->proof->room.scene)return false;
    const float a=o->scope->common->common.settings.engine_typed.logical_resolution[0],b=o->scope->common->common.settings.engine_typed.logical_resolution[1];
    if(a!=480.f||b!=270.f)return false;*w=(int)a;*h=(int)b;return true;
}
/* Deliberately refused later PostReset providers. Full source wave groups
 * missing from this scope, so no source PostReset is claimed or executed. */
static bool no_difficulty(void*u,size_t*n,int*m,bool*c,int32_t*v){(void)u;(void)n;(void)m;(void)c;(void)v;return false;}
static bool no_authority(void*u,const SceneObject*b,bool*out){(void)u;(void)b;(void)out;return false;}
static bool no_active(void*u,SceneObject*b,bool active){(void)u;(void)b;(void)active;return false;}
static bool no_message(void*u,SceneObject*a,SceneObject*b,int32_t id){(void)u;(void)a;(void)b;(void)id;return false;}
static bool prepare_actual(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*pools)
{
    MarvelStage01JointEagerScope*o=u;
    if(!o||!o->prepared||o->scope||!s||!pools||!s->prepared||
       s->proof->plan.catalog!=o->visual->catalog||s->expected_class_count!=193)return fail(o);
    bool mask[412];size_t count=0;
    if(!marvel_stage01_eager_multi_mask(s->proof,mask,&count)||count!=56||memcmp(mask,o->mask,sizeof mask))return fail(o);
    o->scope=s;MarvelStage01CommonRuntime*c=&s->common->common;
    if(!c->fx||!c->particles||!o->serial||*o->serial==UINT64_MAX)return fail(o);
    MarvelNativeAttackOwner*a=&c->fx->attack;
    o->reset_ops=(MarvelStage01EnemyResetOps){o,rng,authority,pit};
    o->block_ops=(MarvelStage01ClassCamBlockOps){o,engine,no_difficulty,no_authority,no_active,no_message};
    uint64_t generation=a->source_generation,owner=++*o->serial;
    if(!marvel_stage01_eager_session_prepare(&o->eager,s->common,&s->registry,a,c->particles,generation,owner,
       o->sequence->decoded,o,source_sequence,&o->reset_ops,NULL,NULL,NULL,NULL,NULL,o->mask,56,o->serial)||
       !marvel_stage01_class_camblocks_prepare(&o->blocks,s,&o->block_ops))return fail(o);
    return true;
}
static bool selected(const SceneObject*b){return b&&b->kind==OBJ_CAMBLOCK;}
static bool construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{MarvelStage01JointEagerScope*o=u;return r->kind==LVL_OBJ_CAMBLOCK?marvel_stage01_class_camblocks_construct(&o->blocks,p,i,r,out):marvel_stage01_eager_batch_construct(&o->eager,p,i,r,out);}
static bool shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{MarvelStage01JointEagerScope*o=u;return selected(b)?marvel_stage01_class_camblocks_owns_shell(&o->blocks,p,j,a,r,b):marvel_stage01_eager_batch_owns_shell(&o->eager,p,j,a,r,b);}
static bool owns_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelStage01JointEagerScope*o=u;return selected(b)?marvel_stage01_class_camblocks_owns_init(&o->blocks,p,b):marvel_stage01_eager_batch_owns_init(&o->eager,p,b);}
static bool init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{MarvelStage01JointEagerScope*o=u;return selected(b)?marvel_stage01_class_camblocks_init(&o->blocks,p,b):marvel_stage01_eager_batch_init(&o->eager,p,b);}
static bool verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelStage01JointEagerScope*o=u;return selected(b)?marvel_stage01_class_camblocks_verify_init(&o->blocks,p,b):marvel_stage01_eager_batch_verify_init(&o->eager,p,b);}
static bool reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{MarvelStage01JointEagerScope*o=u;return selected(b)?marvel_stage01_class_camblocks_reset(&o->blocks,p,b):marvel_stage01_eager_batch_reset(&o->eager,p,b);}
static bool verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelStage01JointEagerScope*o=u;return selected(b)?marvel_stage01_class_camblocks_verify_reset(&o->blocks,p,b):marvel_stage01_eager_batch_verify_reset(&o->eager,p,b);}
static bool finish(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointEagerScope*o=u;
    if(!o||o->scope!=s||o->failed||o->finished||!marvel_stage01_source_registry_class_ready(&s->registry)||o->blocks.count!=16)return fail(o);
    for(size_t i=0;i<16;++i){SceneObject*b=&o->blocks.blocks[i].body.obj;
      if(!verify_reset(o,s->proof,b)||o->blocks.blocks[i].post_reset_done)return fail(o);
      ++o->blocks_verified;}
    for(size_t i=0;i<412;++i)if(o->mask[i]){
      SceneObject*b=NULL;
      if(!marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||!verify_reset(o,s->proof,b))return fail(o);
      ++o->enemies_verified;}
    o->finished=o->enemies_verified==56&&o->blocks_verified==16;
    return o->finished;
}
bool marvel_stage01_joint_eager_scope_prepare(MarvelStage01JointEagerScope*o,const MarvelLevel01VisualPackage*v,const MarvelStage01SpawnSequencePreflight*p,uint64_t*serial)
{
    if(!o||o->prepared||!v||!v->accepted||!p||!p->accepted||!serial)return false;
    o->visual=v;o->sequence=p;o->serial=serial;
    if(!exact_mask(o))return fail(o);
    o->extra=(MarvelStage01ClassBatchExtra){.ctx=o,.include_camblocks=true,.include_emitted=o->mask,.included_count=56,
      .construct=construct,.owns_shell=shell,.owns_init_context=owns_init,.original_init=init,.verify_init=verify_init,
      .original_reset=reset,.verify_reset=verify_reset};
    o->joint=(MarvelLevel01JointHeroClassInput){.ctx=o,.lifecycle_only=true,.extra=&o->extra,.prepare_actual_classes=prepare_actual,.finish_actual_classes=finish};
    o->prepared=true;return true;
}
