#include "marvel_stage01_eager_one_preflight.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
typedef struct {
    const MarvelStage01EagerOneInput *in;
    MarvelStage01EagerOneRecord *out;
    Scene scene;StageCamera camera;CollisionMap map;
    MarvelStage01ClassAdmissionProof proof;
    MarvelStage01ClassLocalScope local;
    MarvelStage01ProductCommonOwner common;
    MarvelProductCommonHooks hooks;
    MarvelStage01CommonRuntimeActor *common_storage;
    MarvelProductCommonLink *links;
    bool mask[412];size_t count,link_capacity;
    MarvelStage01SourceRegistryRow registry_rows[432];
    MarvelSourceNewGuidOwner guid;MarvelLevel01SourceClassRng rng;
    MarvelStage01EagerSession session;
    MarvelStage01EnemyResetOps reset_ops;
    uint64_t native_serial,member_serial,source_generation;
    bool source_preparing;
} Scope;
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static void progress(Scope*s,uint32_t step){s->out->step=step;if(s->in->progress)s->in->progress[0]=step;}
static bool trouble(Scope*s,const char*why)
{if(s&&!s->out->failure[0]&&why)snprintf(s->out->failure,sizeof s->out->failure,"%s",why);return false;}
static void common_fault(void*u,const SceneObject*b,const char*why){(void)b;(void)trouble(u,why);}
static bool globals(const void*u,MarvelCookedBytes eng,MarvelCookedBytes game,uint64_t gen)
{
    const Scope*s=u;const MarvelStage01SourceAdmission*a=s?s->in->stage->source:NULL;
    const MarvelNativeAttackOwner*attack=s?marvel_attack_fx_runtime_attack_owner(s->in->attack_fx):NULL;
    return s&&s->source_preparing&&a&&a->admitted&&attack&&marvel_native_attack_owner_still_live(attack)&&
       gen==s->source_generation&&gen==attack->source_generation&&eq(game,attack->settings_source)&&
       a->visits[MARVEL_SOURCE_ENGINE].typed&&a->visits[MARVEL_SOURCE_GAME].typed&&eq(eng,a->visits[MARVEL_SOURCE_ENGINE].decoded)&&eq(game,a->visits[MARVEL_SOURCE_GAME].decoded);
}
static bool guid_exists(void*u,MarvelCookedGuid id,bool*out)
{
    Scope*s=u;return s&&s->source_preparing&&marvel_stage01_source_registry_guid_exists(&s->local.registry,id,out);
}
static bool owns_texture(void*u,const MarvelStage01RoomOwner*r,size_t ordinal,const MarvelStage01TypedActor*a)
{
    Scope*s=u;const MarvelLevel01VisualPackage*k=s?s->in->visual:NULL;
    if(!s||r!=&s->proof.room||!k||!k->accepted||ordinal>=k->catalog->object_count||a!=k->catalog->objects+ordinal||!a->is_texture)return false;
    size_t found=0;for(size_t j=0;j<k->append_count;++j){const MarvelStage01StageAppend*x=k->appends+j;
      if(x->source_ordinal==ordinal){if(x->role!=MARVEL_STAGE_SPRITE||x->index>=s->in->stage->stage.hdr->spriteCount||memcmp(x->guid.identity,a->common.id.identity,16))return false;++found;}}
    return found==1;
}
static bool source_sequence(void*u,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t gen)
{
    Scope*s=u;const MarvelStage01SpawnSequencePreflight*p=s?s->in->spawn:NULL;
    return s&&s->source_preparing&&p&&p->accepted&&gen==s->source_generation&&gen==p->generation&&eq(raw,p->decoded)&&
       marvel_native_spawn_sequence_live(&p->source)&&p->source.ops==&p->ops&&p->ops.owns_source(p->ops.ctx,key,raw,gen);
}
static bool rng(void*u,const Scene*s)
{Scope*x=u;return x&&marvel_level01_source_class_rng_owns(&x->rng,s);}
static bool authority(void*u,const MarvelStage01LiveCharacter*a,bool*out)
{Scope*s=u;return s&&marvel_stage01_eager_offline_authority(&s->common,a,out);}
static bool pit(void*u,MarvelStage01NativeCommonActor*a,bool enabled)
{
    Scope*s=u;MarvelStage01CommonRuntimeActor*e=s&&a?marvel_stage01_common_runtime_actor(&s->common.common,a->character):NULL;
    return e&&e->common==a&&e->eager&&e->eager->room==&s->proof.room&&marvel_stage01_common_actor_set_can_treat_pit_like_floor(a,enabled);
}
static bool prepare(Scope*s)
{
    const MarvelStage01EagerOneInput*i=s->in;const Stage*stage=&i->stage->stage;
    const MarvelNativeAttackOwner*a=marvel_attack_fx_runtime_attack_owner(i->attack_fx);
    const MarvelStage01TypedCatalog*c=i->visual->catalog;const MarvelStage01TypedActor*seed=c->objects+15;
    if(!a||a!=&i->attack_fx->attack||!a->source_generation||!marvel_native_attack_owner_still_live(a)||
      i->particles->owner->source_generation!=a->source_generation||i->spawn->generation!=a->source_generation||
      seed->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA)return trouble(s,"actual shared global generation/camera");
    s->source_generation=a->source_generation;s->source_preparing=true;s->map=stageCollisionMap(stage);
    cameraInit(&s->camera,stage->path,stage->hdr->pathCount,(float)(stage->hdr->hmWidth*stage->hdr->hmTileSize),(float)(stage->hdr->hmHeight*stage->hdr->hmTileSize),seed->common.x,seed->common.y);
    sceneInit(&s->scene,&s->camera,&s->map,&a->list);
    const MarvelProductLevelView*v=&i->visual->receipts.profile;
    if(!marvel_stage01_class_proof_prepare(&s->proof,c,&i->stage->source->original,v->header,i->actual_level_extent,stage,i->stage->adopted_bytes,i->stage->static_sheets,&s->scene,a,i->durable_serial,&s->native_serial,&s->member_serial))return trouble(s,"actual paired native class proof");
    progress(s,2);
    if(!(i->full_grounded_bug_scope?marvel_stage01_eager_multi_mask(&s->proof,s->mask,&s->count):
        marvel_stage01_eager_class_first_enemy_mask(&s->proof,s->mask,&s->count))||!s->count)return trouble(s,"actual source selector");
    s->link_capacity=s->count*32+96;
    s->common_storage=calloc(s->count,sizeof*s->common_storage);s->links=calloc(s->link_capacity,sizeof*s->links);
    if(!s->common_storage||!s->links)return trouble(s,"actual class scope allocation");
    s->out->common_storage_bytes=s->count*sizeof*s->common_storage;s->out->link_storage_bytes=s->link_capacity*sizeof*s->links;
    s->hooks=(MarvelProductCommonHooks){.ctx=s,.fault=common_fault};
    if(!marvel_stage01_product_common_prepare_class_only(&s->common,i->stage->source->visits[MARVEL_SOURCE_ENGINE].decoded,i->stage->source->visits[MARVEL_SOURCE_GAME].decoded,s,globals,&s->hooks,i->attack_fx,i->particles->owner,i->animations,s->common_storage,s->count,i->durable_serial,s->links,s->link_capacity))return trouble(s,"actual common class runtime");
    if(!marvel_stage01_class_local_scope_prepare(&s->local,&s->proof,&s->common,s->registry_rows,432,s->count,i->durable_serial,s,owns_texture))return trouble(s,"actual source local Active scope");
    progress(s,3);
    s->guid=(MarvelSourceNewGuidOwner){s->local.token,i->durable_serial,s,guid_exists};
    s->reset_ops=(MarvelStage01EnemyResetOps){s,rng,authority,pit};
    if(*i->durable_serial==UINT64_MAX)return false;
    uint64_t owner=++*i->durable_serial;
    if(!marvel_stage01_eager_session_prepare(&s->session,&s->common,&s->local.registry,&i->attack_fx->attack,i->particles->owner,s->source_generation,owner,
       i->spawn->decoded,s,source_sequence,&s->reset_ops,NULL,NULL,NULL,NULL,NULL,s->mask,s->count,i->durable_serial))return trouble(s,"actual scoped eager dispatcher");
    return true;
}
bool marvel_stage01_eager_one_preflight(MarvelStage01EagerOneRecord*out,const MarvelStage01EagerOneInput*i)
{
    if(!out||out->step||!i||!i->stage||!i->stage->loaded||!i->stage->source||!i->visual||!i->visual->accepted||
       i->visual->source!=i->stage->source||!i->actual_level_extent||!i->attack_fx||!i->particles||!i->particles->owner||
       !i->particles->pool_live||!i->animations||!i->spawn||!i->spawn->accepted||!i->durable_serial)return false;
    Scope*s=calloc(1,sizeof*s);if(!s)return false;s->in=i;s->out=out;progress(s,1);
    if(!prepare(s))goto fail;
    out->physical_actor_bytes=s->session.source_actor_bytes;progress(s,4);
    bool ok=marvel_stage01_eager_session_run_local(&out->actor,&s->session,&s->local,&s->rng,&s->guid);
    out->random_draws=s->rng.draws;out->source_message_links=(uint32_t)s->common.link_count;
    if(!ok||!out->actor.accepted||s->rng.failed)goto fail;
    progress(s,5);
    if(!marvel_level01_source_class_rng_retire(&s->rng)||!marvel_stage01_eager_session_retire_local(&s->session,&s->local))goto fail;
    s->source_preparing=false;out->retired=true;out->accepted=true;progress(s,6);free(s->common_storage);free(s->links);free(s);return true;
fail:
    if(!out->failure[0])trouble(s,"actual eager source class gate");
    if(s->local.entered_loading)marvel_stage01_class_local_scope_restore_loading(&s->local);
    out->pinned_failure=s;return false;
}
