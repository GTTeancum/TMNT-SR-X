#include "marvel_stage01_joint_wave17_scope.h"
#include <string.h>
static bool fail(MarvelStage01JointWave17Scope*o){if(o)o->failed=true;return false;}
static bool selected(const SceneObject*b){return b&&b->kind==OBJ_CUTSCENE;}
static bool construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{
    MarvelStage01JointWave17Scope*o=u;
    return o->cinematic_mask[i]?marvel_stage01_class_cinematic_construct(&o->cinematics,p,i,r,out):
      o->eager.extra.construct(o->eager.extra.ctx,p,i,r,out);
}
static bool shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{
    MarvelStage01JointWave17Scope*o=u;
    return selected(b)?marvel_stage01_class_cinematic_owns_shell(&o->cinematics,p,j,a,r,b):
      o->eager.extra.owns_shell(o->eager.extra.ctx,p,j,a,r,b);
}
#define PHASE(name,member,cp) \
static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b){ \
    MarvelStage01JointWave17Scope*o=u;return selected(b)?cp(&o->cinematics,p,b):o->eager.extra.member(o->eager.extra.ctx,p,b);}
#define CHECK(name,member,cp) \
static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b){ \
    MarvelStage01JointWave17Scope*o=u;return selected(b)?cp(&o->cinematics,p,b):o->eager.extra.member(o->eager.extra.ctx,p,b);}
CHECK(owns_init,owns_init_context,marvel_stage01_class_cinematic_owns_init)
PHASE(init,original_init,marvel_stage01_class_cinematic_init)
CHECK(verify_init,verify_init,marvel_stage01_class_cinematic_verify_init)
PHASE(reset,original_reset,marvel_stage01_class_cinematic_reset)
CHECK(verify_reset,verify_reset,marvel_stage01_class_cinematic_verify_reset)
#undef CHECK
#undef PHASE
bool marvel_stage01_joint_wave17_prepare_actual(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*pools)
{
    MarvelStage01JointWave17Scope*o=u;
    return (o&&o->prepared&&!o->failed&&o->eager.joint.prepare_actual_classes(&o->eager,s,pools))||fail(o);
}
bool marvel_stage01_joint_wave17_prepare_cinematics(void*u,MarvelStage01ClassLocalScope*s,MarvelLevel01ClassBasicOwner*basic)
{
    MarvelStage01JointWave17Scope*o=u;
    if(!o||!o->prepared||o->failed||!basic||o->eager.scope!=s||
      !marvel_stage01_class_cinematic_assets_prepare(&o->cinematic_assets,s->proof,o->files,o->eager.serial)||
      !marvel_stage01_class_cinematic_runtime_prepare(&o->cinematic_runtime,s,&o->cinematic_assets,basic,NULL,NULL,o->eager.serial)||
      !marvel_stage01_class_cinematics_prepare_subset(&o->cinematics,s,&o->cinematic_assets.writer,
        o->cinematic_assets.programs,30,&o->cinematic_runtime.ops,o->cinematic_mask,3))return fail(o);
    return true;
}
static bool post_reset(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointWave17Scope*o=u;
    if(!o||o->failed||o->post_reset_done||o->eager.scope!=s||!o->eager.joint.finish_actual_classes(&o->eager,s)||
      !marvel_stage01_class_cinematics_verify(&o->cinematics))return fail(o);
    for(size_t i=0;i<412;++i)if(o->cinematic_mask[i]){
      SceneObject*b=NULL;
      if(!marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||
         !marvel_stage01_class_cinematic_verify_reset(&o->cinematics,s->proof,b))return fail(o);
      ++o->cp_verified;
    }
    if(o->request_enemy_post_reset){
      /* Original GameObjectLayer.Reset performs reverse Reset then
       * another reverse PostReset pass. All selected Enemy source
       * ordinals are higher than CamBlock17. Execute actual Enemy
       * PostReset in that relative source order, never before Reset. */
      for(size_t i=412;i-->0;)if(o->eager.mask[i]){
         SceneObject*b=NULL;
         if(s->proof->joins[i].source_ordinal<=17||
            !marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||
            !marvel_stage01_eager_batch_post_reset(&o->eager.eager,s->proof,b))return fail(o);
         ++o->enemy_post_reset_visits;
      }
      if(o->enemy_post_reset_visits!=56)return fail(o);
    }
    if(o->cp_verified!=3||!marvel_stage01_class_wave17_prepare(&o->wave,s,&o->eager.blocks,&o->eager.eager,&o->cinematics,o->hero_inputs)||
       !marvel_stage01_class_wave17_post_reset(&o->wave))return fail(o);
    o->post_reset_done=true;return true;
}
static bool finish(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointWave17Scope*o=u;
    if(!o||o->failed||!o->post_reset_done||o->finished||o->eager.scope!=s||!o->wave.done||
       o->wave.message_visits!=16||o->cp_verified!=3||!o->eager.finished)return fail(o);
    o->finished=true;return true;
}
bool marvel_stage01_joint_wave17_scope_prepare(MarvelStage01JointWave17Scope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelCookedFileOps*files,MarvelHeroClassInputs*hero,uint64_t*serial)
{
    if(!o||o->prepared||!files||!hero||!hero->prepared||hero->failed||
       !marvel_stage01_joint_eager_scope_prepare(&o->eager,v,p,serial))return fail(o);
    o->hero_inputs=hero;o->files=files;o->eager.additional_classes=3;
    memcpy(o->mask,o->eager.mask,sizeof o->mask);
    const MarvelProductLevelView*profile=&v->receipts.profile;size_t n=0;
    for(size_t i=0;i<412;++i){const MarvelProductActorJoin*j=profile->joins+i;
       if(j->source_ordinal==334||j->source_ordinal==338||j->source_ordinal==358){
           if(o->mask[i]||v->catalog->objects[j->source_ordinal].type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER)return fail(o);
           o->mask[i]=o->cinematic_mask[i]=true;++n;
       }
    }
    if(n!=3)return fail(o);
    o->extra=(MarvelStage01ClassBatchExtra){.ctx=o,.include_camblocks=true,.include_emitted=o->mask,.included_count=59,
      .construct=construct,.owns_shell=shell,.owns_init_context=owns_init,.original_init=init,.verify_init=verify_init,
      .original_reset=reset,.verify_reset=verify_reset};
    o->joint=(MarvelLevel01JointHeroClassInput){.ctx=o,.lifecycle_only=true,.extra=&o->extra,.prepare_actual_classes=marvel_stage01_joint_wave17_prepare_actual,.prepare_actual_cinematics=marvel_stage01_joint_wave17_prepare_cinematics,.post_reset_actual_classes=post_reset,.finish_actual_classes=finish};
    o->prepared=true;return true;
}
