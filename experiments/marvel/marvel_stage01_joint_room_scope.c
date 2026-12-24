#include "marvel_stage01_joint_room_scope.h"
#include <stddef.h>
_Static_assert(offsetof(MarvelStage01JointRoomScope,camera)==0,"same retained source camera callbacks");
static bool prepare_extra(void*u,MarvelStage01ClassLocalScope*s,const MarvelStage01ClassEmptyPlayers*p,uint64_t*serial,
    const MarvelStage01LiveSpawnerOps**spawner,const MarvelStage01LivePickupOps**pickup,const MarvelStage01EagerRemainingServices**remaining)
{
    MarvelStage01JointRoomScope*o=u;
    if(!o||!o->prepared||!s||s->expected_class_count!=(o->complete_authored?412u:411u)||!p||!spawner||!pickup||!remaining||
       !marvel_stage01_remaining_services_prepare(&o->remaining,s,p,serial))return false;
    *spawner=&o->remaining.spawner.ops;*pickup=&o->remaining.pickup.ops;*remaining=&o->remaining.remaining;
    return true;
}
static bool bind_extra(void*u,MarvelStage01EagerSession*e)
{
    MarvelStage01JointRoomScope*o=u;
    return o&&o->prepared&&e==&o->camera.boss.eager&&e->factory.character_count==(o->complete_authored?224u:223u)&&e->factory.spawner_count==11&&e->factory.pickup_count==9&&
       marvel_stage01_remaining_services_bind(&o->remaining,e);
}
static bool dynamic_prepare(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid)
{
    MarvelStage01JointRoomScope*o=u;
    if(!o||!o->prepared||!s||s->expected_class_count!=(o->complete_authored?412u:411u)||s->proof->plan.catalog!=o->camera.boss.visual->catalog||
       !s->common->common.particles||!g||!guid)return false;
    bool ok=o->complete_authored?marvel_stage01_actor_particle_sources_prepare(&o->particle_sources,&o->dumpsters,&o->cube_sparks,
       s,g,guid,s->common->common.particles,o->extra_animations,o->actor,o->project,o->cube_actor,o->cube_project,o->camera.boss.serial,o->asset_ctx,o->owns_asset):
       marvel_stage01_dumpster_scene_prepare(&o->dumpsters,s,g,guid,s->common->common.particles,o->actor,o->project,o->camera.boss.serial,o->asset_ctx,o->owns_asset);
    if(!ok)return false;
    o->dumpsters.progress=o->progress;o->dumpsters.pool.guest_progress=o->progress;return true;
}
static bool dynamic_verify(void*u,const MarvelStage01ClassLocalScope*s,size_t*members,size_t*links)
{
    MarvelStage01JointRoomScope*o=u;
    if(!o||!o->prepared||s!=o->dumpsters.scope||s!=o->remaining.scope||s!=o->camera.boss.scope||!members||!links||
       o->remaining.breakable.count!=(o->complete_authored?13u:12u)||o->remaining.pickup.count!=9||o->remaining.spawner.count!=11||o->remaining.animation.count!=20||
       !(o->complete_authored?marvel_stage01_actor_particle_sources_verify_initial(&o->particle_sources,&o->dynamic_members,&o->dynamic_links):
         marvel_stage01_dumpster_scene_verify(&o->dumpsters,&o->dynamic_members,&o->dynamic_links)))return false;
    *members=o->dynamic_members;*links=o->dynamic_links;return true;
}
static bool guid(void*u,MarvelCookedGuid id,bool*out)
{MarvelStage01JointRoomScope*o=u;return o&&o->prepared&&(o->complete_authored?marvel_stage01_actor_particle_sources_guid(&o->particle_sources,id,out):marvel_stage01_dumpster_scene_guid(&o->dumpsters,id,out));}
static bool can(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{MarvelStage01JointRoomScope*o=u;return o&&o->prepared&&(o->complete_authored?marvel_stage01_actor_particle_sources_can(&o->particle_sources,a,n,s,k,t,msg):marvel_stage01_dumpster_animation_can(&o->dumpsters,a,n,s,k,t,msg));}
static bool deliver(void*u,MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{MarvelStage01JointRoomScope*o=u;return o&&o->prepared&&(o->complete_authored?marvel_stage01_actor_particle_sources_deliver(&o->particle_sources,a,n,s,k,t,msg):marvel_stage01_dumpster_animation_deliver(&o->dumpsters,a,n,s,k,t,msg));}
static bool prepare_room(MarvelStage01JointRoomScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*players,
    const MarvelStage01JointBossAudio*audio,const MarvelCookedFileOps*files,const MarvelStage01JointCameraRenderer*r,uint64_t*serial,
    MarvelCookedBytes actor,MarvelCookedBytes project,MarvelCookedBytes ca,MarvelCookedBytes cp,MarvelRetainedAnimOwner*extra,
    void*assets,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool complete)
{
    if(!o||o->prepared||!actor.data||!actor.size||!project.data||!project.size||!assets||!owns_asset||
       !marvel_stage01_joint_camera_cinematic_scope_prepare(&o->camera,v,p,c,players,audio,files,r,serial))return false;
    bool mask[412]={0};size_t enemy=0,boss=0,b=0,pk=0,sp=0,omitted=0,n=0;
    const MarvelStage01TypedCatalog*catalog=v->catalog;
    if(!catalog||catalog->object_count!=417)return false;
    for(size_t i=0;i<412;++i){
      size_t ordinal=v->receipts.profile.joins[i].source_ordinal;bool selected=false;
      if(ordinal>=catalog->object_count)return false;
      switch(catalog->objects[ordinal].type){
      case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:selected=true;++enemy;break;
      case MARVEL_COOKED_STAGE_BEETLE:if(ordinal!=28)return false;selected=true;++boss;break;
      case MARVEL_COOKED_STAGE_BREAKABLE:selected=true;++b;break;
      case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:if(ordinal!=357)return false;if(complete){selected=true;++b;}else ++omitted;break;
      case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:selected=true;++pk;break;
      case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:selected=true;++sp;break;
      default:break;}
      if(selected){mask[i]=true;++n;}
    }
    if(enemy!=210||boss!=1||b!=(complete?13u:12u)||pk!=9||sp!=11||omitted!=(complete?0u:1u)||n!=(complete?244u:243u))return false;
    o->extension=(MarvelStage01JointBossAdditional){o,prepare_extra,bind_extra};
    if(!marvel_stage01_joint_camera_expand_eager(&o->camera,mask,n,&o->extension))return false;
    if(complete&&(!ca.data||!ca.size||!cp.data||!cp.size||!extra||!extra->accepted_manifest))return false;
    o->complete_authored=complete;o->cube_actor=ca;o->cube_project=cp;o->extra_animations=extra;o->actor=actor;o->project=project;o->asset_ctx=assets;o->owns_asset=owns_asset;
    /* Prefix camera callbacks share actual Boss Eager/PlayerManager with
     * all source classes, rather than composing separately allocated
     * diagnostics. Dynamic source handler uses the same Scene/global
     * dictionary/GUID owner and actual class source registry. */
    o->camera.joint.ctx=o;o->camera.joint.prepare_actual_dynamic=dynamic_prepare;o->camera.joint.verify_actual_dynamic=dynamic_verify;
    o->camera.joint.read_actual_dynamic_guid=guid;o->camera.joint.animation_can=can;o->camera.joint.animation_deliver=deliver;
    o->prepared=true;return true;
}

bool marvel_stage01_joint_room_scope_prepare(MarvelStage01JointRoomScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*players,
    const MarvelStage01JointBossAudio*audio,const MarvelCookedFileOps*files,const MarvelStage01JointCameraRenderer*r,uint64_t*serial,
    MarvelCookedBytes actor,MarvelCookedBytes project,void*assets,bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{return prepare_room(o,v,p,c,players,audio,files,r,serial,actor,project,(MarvelCookedBytes){0},(MarvelCookedBytes){0},NULL,assets,owns,false);}
bool marvel_stage01_joint_room_complete_prepare(MarvelStage01JointRoomScope*o,const MarvelLevel01VisualPackage*v,
    const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*c,const MarvelSourcePlayerOps*players,
    const MarvelStage01JointBossAudio*audio,const MarvelCookedFileOps*files,const MarvelStage01JointCameraRenderer*r,uint64_t*serial,
    MarvelCookedBytes actor,MarvelCookedBytes project,MarvelCookedBytes ca,MarvelCookedBytes cp,MarvelRetainedAnimOwner*extra,
    void*assets,bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{return prepare_room(o,v,p,c,players,audio,files,r,serial,actor,project,ca,cp,extra,assets,owns,true);}
