#include "marvel_stage01_joint_camera_cinematic_scope.h"
#include <string.h>
static bool fail(MarvelStage01JointCameraCinematicScope*o){if(o)o->failed=true;return false;}
static bool engine(void*u,int*w,int*h)
{
    MarvelStage01JointCameraCinematicScope*o=u;MarvelCommonContext c;
    if(!o||!o->boss.scope||!w||!h||!marvel_stage01_product_common_read_context(o->boss.scope->common,&c)||
       c.active_scene!=o->boss.scope->proof->room.scene)return false;
    const MarvelCookedBootEngineSettings*e=&o->boss.scope->common->common.settings.engine_typed;
    if(e->logical_resolution[0]!=480.f||e->logical_resolution[1]!=270.f)return false;
    *w=480;*h=270;return true;
}
/* Original full level wave group members are not in this explicitly
 * bounded scope. No actual CamBlock PostReset claim, never false success. */
static bool no_difficulty(void*u,size_t*n,int*m,bool*c,int32_t*v){(void)u;(void)n;(void)m;(void)c;(void)v;return false;}
static bool no_authority(void*u,const SceneObject*b,bool*v){(void)u;(void)b;(void)v;return false;}
static bool no_active(void*u,SceneObject*b,bool v){(void)u;(void)b;(void)v;return false;}
static bool no_message(void*u,SceneObject*a,SceneObject*b,int32_t m){(void)u;(void)a;(void)b;(void)m;return false;}
static bool renderer(void*u,const Scene*s,const MarvelCookedBootEngineSettings*e)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    return o&&o->renderer_lease&&marvel_level01_class_renderer_owns(o->renderer_lease,s,e)&&
       (!o->renderer||o->renderer->owns_actual_renderer(o->renderer->ctx,s,e));
}
static bool prepare_renderer(void*u,MarvelStage01ClassLocalScope*s,MarvelLevel01ClassRendererLease*r)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    if(!o||o->failed||o->renderer_lease||!r||r->scope!=s||o->boss.scope!=s)return fail(o);
    o->renderer_lease=r;
    return true;
}
static bool permission(void*u,SceneObject*b,MarvelSceneIdentity id)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    return o&&marvel_stage01_class_cinematic_allow_start_without_authority(&o->cinematics,b,id);
}
static bool prepare_actual(void*u,MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*p)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    if(!o||!o->prepared||o->failed||!o->boss.joint.prepare_actual_classes(&o->boss,s,p))return fail(o);
    o->block_ops=(MarvelStage01ClassCamBlockOps){o,engine,no_difficulty,no_authority,no_active,no_message};
    o->camera_hooks=(MarvelStage01ClassCameraRuntimeHooks){.ctx=o,.owns_actual_renderer=renderer,.allow_start_without_authority=permission};
    if(!marvel_stage01_class_camblocks_prepare(&o->blocks,s,&o->block_ops)||
       !marvel_stage01_class_camera_runtime_prepare(&o->camera,s,&o->blocks,&o->camera_hooks,o->target_rows,8,o->boss.serial))return fail(o);
    return true;
}
static bool prepare_cinematics(void*u,MarvelStage01ClassLocalScope*s,MarvelLevel01ClassBasicOwner*b)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    if(!o)return false;
    o->finish_step=101;
    if(o->failed||!b||o->boss.scope!=s)return fail(o);
    o->finish_step=102;
    if(!marvel_stage01_class_cinematic_assets_prepare(&o->assets,s->proof,o->files,o->boss.serial))return fail(o);
    o->finish_step=103;
    if(!marvel_stage01_class_cinematic_actual_owners_prepare(&o->cast_owners,s,&o->boss.eager,&o->boss.players,NULL))return fail(o);
    o->finish_step=104;
    if(!marvel_stage01_class_cinematic_runtime_prepare(&o->runtime,s,&o->assets,b,&o->boss.players.manager,&o->cast_owners.hooks,o->boss.serial))return fail(o);
    o->finish_step=105;
    if(!marvel_stage01_class_cinematics_prepare(&o->cinematics,s,&o->assets.writer,o->assets.programs,30,&o->runtime.ops))return fail(o);
    o->finish_step=0;return true;
}
static bool construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    switch(r->kind){
    case LVL_OBJ_CAMBLOCK:return marvel_stage01_class_camblocks_construct(&o->blocks,p,i,r,out);
    case LVL_OBJ_CAMERA:return marvel_stage01_class_camera_runtime_construct(&o->camera,p,i,r,out);
    case LVL_OBJ_CUTSCENE_PLAYER:return marvel_stage01_class_cinematic_construct(&o->cinematics,p,i,r,out);
    default:return o->boss.extra.construct(&o->boss,p,i,r,out);}
}
static bool shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    switch(b->kind){
    case OBJ_CAMBLOCK:return marvel_stage01_class_camblocks_owns_shell(&o->blocks,p,j,a,r,b);
    case OBJ_CAMERA:return marvel_stage01_class_camera_runtime_owns_shell(&o->camera,p,j,a,r,b);
    case OBJ_CUTSCENE:return marvel_stage01_class_cinematic_owns_shell(&o->cinematics,p,j,a,r,b);
    default:return o->boss.extra.owns_shell(&o->boss,p,j,a,r,b);}
}
#define PHASE(name,member,block,camera_func,cp,shape) \
static bool name(void*u,const MarvelStage01ClassAdmissionProof*p,shape SceneObject*b){ \
    MarvelStage01JointCameraCinematicScope*o=u;switch(b->kind){ \
    case OBJ_CAMBLOCK:return block(&o->blocks,p,b);case OBJ_CAMERA:return camera_func(&o->camera,p,b);case OBJ_CUTSCENE:return cp(&o->cinematics,p,b); \
    default:return o->boss.extra.member(&o->boss,p,b);}}
PHASE(owns_init,owns_init_context,marvel_stage01_class_camblocks_owns_init,marvel_stage01_class_camera_runtime_owns_init,marvel_stage01_class_cinematic_owns_init,const)
PHASE(init,original_init,marvel_stage01_class_camblocks_init,marvel_stage01_class_camera_runtime_init,marvel_stage01_class_cinematic_init,)
PHASE(verify_init,verify_init,marvel_stage01_class_camblocks_verify_init,marvel_stage01_class_camera_runtime_verify_init,marvel_stage01_class_cinematic_verify_init,const)
PHASE(reset,original_reset,marvel_stage01_class_camblocks_reset,marvel_stage01_class_camera_runtime_reset,marvel_stage01_class_cinematic_reset,)
PHASE(verify_reset,verify_reset,marvel_stage01_class_camblocks_verify_reset,marvel_stage01_class_camera_runtime_verify_reset,marvel_stage01_class_cinematic_verify_reset,const)
#undef PHASE
/* Source CP runtime is deliberately scoped to original loading
 * Init/Reset. Capture exact source live evidence before retiring the
 * Loading flag, never weaken that runtime gate for verification. */
static bool verify_before_loading_exit(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    if(!o||o->failed||o->verified_while_loading||s!=o->boss.scope||!s->entered_loading||!gContextLoading)return fail(o);
    o->finish_step=1;
    if(!o->boss.joint.finish_actual_classes(&o->boss,s))return fail(o);
    o->finish_step=2;
    if(!marvel_stage01_class_cinematic_runtime_verify_complete(&o->runtime,&o->cinematics,&o->cast_receipt)||
       !o->cast_receipt.exact_source_complete||o->cast_receipt.controllers!=30||o->cast_receipt.casts!=140||o->cast_receipt.source_reset_visits!=1)return fail(o);
    o->finish_step=3;
    if(!o->camera.reset||o->camera.starting_permission_visits!=1||o->blocks.count!=16||
       !marvel_stage01_class_camera_runtime_hero_ops(&o->camera))return fail(o);
    o->finish_step=4;
    for(size_t i=0;i<16;++i){if(!marvel_stage01_class_camblocks_verify_reset(&o->blocks,s->proof,&o->blocks.blocks[i].body.obj))return fail(o);
       ++o->blocks_verified;}
    o->finish_step=5;
    for(size_t i=0;i<412;++i)if(o->cinematics.include_emitted[i]){SceneObject*b=NULL;
       if(!marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||
          !marvel_stage01_class_cinematic_verify_reset(&o->cinematics,s->proof,b))return fail(o);
       ++o->controllers_verified;}
    o->verified_while_loading=o->controllers_verified==30&&o->blocks_verified==16;
    return o->verified_while_loading;
}
static bool finish(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointCameraCinematicScope*o=u;
    if(!o||o->failed||o->finished||s!=o->boss.scope||s->entered_loading||gContextLoading||
       !o->verified_while_loading||!o->boss.finished||!o->cast_receipt.exact_source_complete||
       !marvel_stage01_source_registry_class_ready(&s->registry))return fail(o);
    const unsigned source_visits=o->cast_receipt.source_reset_visits;
    if((source_visits!=1&&source_visits!=2)||o->camera.camera.camera.productResetCount!=source_visits||
       o->camera.starting_permission_visits!=source_visits||o->controllers_verified!=30||o->blocks_verified!=16)return fail(o);
    o->finish_step=6;
    /* Revalidate the actual member incarnation after leaving Loading,
     * without re-running the explicit Reset-only CP provider. */
    for(size_t i=0;i<412;++i)if(o->cinematics.include_emitted[i]){
       SceneObject*b=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
       if(!marvel_scene_identity_resolve(&s->proof->room.identities,s->proof->receipts[i].actor_id,&b)||!b||
          !marvel_stage01_source_registry_find_body(&s->registry,b,&r)||!r||r->source!=s->proof->plan.catalog->objects+s->proof->joins[i].source_ordinal||
           r->member_id!=s->proof->receipts[i].actor_id||!b->initialized||b->kind!=OBJ_CUTSCENE||
          ((const CutscenePlayer*)b)->authoredResolveCount!=1||((const CutscenePlayer*)b)->authoredResetCount!=source_visits)return fail(o);}
    o->finish_step=7;
    if(!marvel_stage01_class_camera_runtime_hero_ops(&o->camera))return fail(o);
    o->finished=true;return true;
}
bool marvel_stage01_joint_camera_cinematic_scope_prepare(MarvelStage01JointCameraCinematicScope*o,
    const MarvelLevel01VisualPackage*v,const MarvelStage01SpawnSequencePreflight*p,const MarvelSourceCharacterCatalog*characters,
    const MarvelSourcePlayerOps*players,const MarvelStage01JointBossAudio*audio,const MarvelCookedFileOps*files,
    const MarvelStage01JointCameraRenderer*render,uint64_t*serial)
{
    if(!o||o->prepared||!files||(render&&!render->owns_actual_renderer)||
       !marvel_stage01_joint_boss_scope_prepare(&o->boss,v,p,characters,players,audio,serial))return fail(o);
    o->files=files;o->renderer=render;o->boss.additional_classes=47;
    memcpy(o->mask,o->boss.mask,sizeof o->mask);size_t n=0;
    for(size_t i=0;i<412;++i){size_t ord=v->receipts.profile.joins[i].source_ordinal;
       if(v->catalog->objects[ord].type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER){
         if(o->mask[i])return fail(o);o->mask[i]=true;++n;}}
    if(n!=30)return fail(o);
    o->extra=(MarvelStage01ClassBatchExtra){.ctx=o,.include_camera=true,.include_camblocks=true,.include_emitted=o->mask,.included_count=37,
       .construct=construct,.owns_shell=shell,.owns_init_context=owns_init,.original_init=init,.verify_init=verify_init,.original_reset=reset,.verify_reset=verify_reset};
    o->joint=(MarvelLevel01JointHeroClassInput){.ctx=o,.lifecycle_only=true,.extra=&o->extra,.prepare_actual_classes=prepare_actual,
       .prepare_actual_cinematics=prepare_cinematics,.prepare_actual_renderer=prepare_renderer,.post_reset_actual_classes=verify_before_loading_exit,.finish_actual_classes=finish};
    o->prepared=true;return true;
}

bool marvel_stage01_joint_camera_expand_eager(MarvelStage01JointCameraCinematicScope*o,const bool mask[412],size_t count,const MarvelStage01JointBossAdditional*x)
{
    if(!o||!o->prepared||o->failed||o->boss.scope||!mask||!x||!x->prepare||!x->bind||count<7||count>244)return false;
    const MarvelStage01TypedCatalog*c=o->boss.visual->catalog;
    size_t n=0,cp=0;
    for(size_t i=0;i<412;++i){
      const MarvelStage01TypedActor*a=c->objects+o->boss.visual->receipts.profile.joins[i].source_ordinal;
      if(o->boss.mask[i]&&!mask[i])return fail(o);
      if(mask[i]){
        switch(a->type){
        case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_BEETLE:
        case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
        case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:
        case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:break;
        default:return fail(o);}
        ++n;
      }else if(a->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER)++cp;
    }
    if(n!=count||cp!=30)return fail(o);
    memcpy(o->boss.mask,mask,sizeof o->boss.mask);o->boss.authored_count=count;o->boss.extension=x;
    o->boss.extra.included_count=count;
    for(size_t i=0;i<412;++i)o->mask[i]=mask[i]||c->objects[o->boss.visual->receipts.profile.joins[i].source_ordinal].type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER;
    o->extra.included_count=count+30;return true;
}
