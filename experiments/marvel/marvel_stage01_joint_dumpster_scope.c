#include "marvel_stage01_joint_dumpster_scope.h"
#include <stddef.h>
_Static_assert(offsetof(MarvelStage01JointDumpsterScope,remaining)==0,"same actual source class callbacks");
static bool dynamic_prepare(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid)
{
    MarvelStage01JointDumpsterScope*o=u;
    if(!o||!o->prepared||!s||s->expected_class_count!=(o->complete_authored?179u:178u)||s->proof->plan.catalog!=o->remaining.visual->catalog||
       !s->common->common.particles||!g||!guid)return false;
    bool ok=o->complete_authored?marvel_stage01_actor_particle_sources_prepare(&o->particle_sources,&o->dumpsters,&o->cube_sparks,
       s,g,guid,s->common->common.particles,o->extra_animations,o->actor,o->project,o->cube_actor,o->cube_project,o->remaining.serial,o->asset_ctx,o->owns_asset):
       marvel_stage01_dumpster_scene_prepare(&o->dumpsters,s,g,guid,s->common->common.particles,o->actor,o->project,o->remaining.serial,o->asset_ctx,o->owns_asset);
    if(!ok)return false;
    o->dumpsters.progress=o->progress;o->dumpsters.pool.guest_progress=o->progress;
    return true;
}
static bool dynamic_verify(void*u,const MarvelStage01ClassLocalScope*s,size_t*members,size_t*links)
{
    MarvelStage01JointDumpsterScope*o=u;
    if(!o||!o->prepared||s!=o->dumpsters.scope||s!=o->remaining.scope||!members||!links||
       !(o->complete_authored?marvel_stage01_actor_particle_sources_verify_initial(&o->particle_sources,&o->dynamic_members,&o->dynamic_links):
         marvel_stage01_dumpster_scene_verify(&o->dumpsters,&o->dynamic_members,&o->dynamic_links)))return false;
    *members=o->dynamic_members;*links=o->dynamic_links;return true;
}
static bool guid(void*u,MarvelCookedGuid id,bool*out)
{MarvelStage01JointDumpsterScope*o=u;return o&&o->prepared&&(o->complete_authored?marvel_stage01_actor_particle_sources_guid(&o->particle_sources,id,out):marvel_stage01_dumpster_scene_guid(&o->dumpsters,id,out));}
static bool can(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{MarvelStage01JointDumpsterScope*o=u;return o&&o->prepared&&(o->complete_authored?marvel_stage01_actor_particle_sources_can(&o->particle_sources,a,n,s,k,t,msg):marvel_stage01_dumpster_animation_can(&o->dumpsters,a,n,s,k,t,msg));}
static bool deliver(void*u,MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{MarvelStage01JointDumpsterScope*o=u;return o&&o->prepared&&(o->complete_authored?marvel_stage01_actor_particle_sources_deliver(&o->particle_sources,a,n,s,k,t,msg):marvel_stage01_dumpster_animation_deliver(&o->dumpsters,a,n,s,k,t,msg));}
static bool prepare_scope(MarvelStage01JointDumpsterScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial,
    MarvelCookedBytes actor,MarvelCookedBytes project,MarvelCookedBytes ca,MarvelCookedBytes cp,MarvelRetainedAnimOwner*extra,
    void*assets,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool complete)
{
    if(!o||o->prepared||!actor.data||!actor.size||!project.data||!project.size||!assets||!owns_asset||
       !(complete?marvel_stage01_joint_remaining_scope_prepare(&o->remaining,v,p,c,ops,serial):
         marvel_stage01_joint_remaining_dumpster_scope_prepare(&o->remaining,v,p,c,ops,serial)))return false;
    if(complete&&(!ca.data||!ca.size||!cp.data||!cp.size||!extra||!extra->accepted_manifest))return false;
    o->complete_authored=complete;o->cube_actor=ca;o->cube_project=cp;o->extra_animations=extra;o->actor=actor;o->project=project;o->asset_ctx=assets;o->owns_asset=owns_asset;
    /* Same underlying remaining owner is first field, no parallel class
     * factory or premature source Scene. */
    o->remaining.joint.ctx=o;
    o->remaining.joint.prepare_actual_dynamic=dynamic_prepare;
    o->remaining.joint.verify_actual_dynamic=dynamic_verify;
    o->remaining.joint.read_actual_dynamic_guid=guid;
    o->remaining.joint.animation_can=can;o->remaining.joint.animation_deliver=deliver;
    o->prepared=true;return true;
}

bool marvel_stage01_joint_dumpster_scope_prepare(MarvelStage01JointDumpsterScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial,
    MarvelCookedBytes actor,MarvelCookedBytes project,void*assets,bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{return prepare_scope(o,v,p,c,ops,serial,actor,project,(MarvelCookedBytes){0},(MarvelCookedBytes){0},NULL,assets,owns,false);}
bool marvel_stage01_joint_remaining_complete_prepare(MarvelStage01JointDumpsterScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*ops,uint64_t*serial,
    MarvelCookedBytes actor,MarvelCookedBytes project,MarvelCookedBytes ca,MarvelCookedBytes cp,MarvelRetainedAnimOwner*extra,
    void*assets,bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{return prepare_scope(o,v,p,c,ops,serial,actor,project,ca,cp,extra,assets,owns,true);}
