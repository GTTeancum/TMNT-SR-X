#include "marvel_stage01_class_camera_runtime.h"
#include "cutscene.h"
#include <string.h>
static bool fail(MarvelStage01ClassCameraRuntime*r){if(r)r->failed=true;return false;}
static bool live(const MarvelStage01ClassCameraRuntime*r,const MarvelStage01ClassAdmissionProof*p){
 return r&&r->prepared&&!r->failed&&!r->retired&&r->scope&&r->scope->prepared&&!r->scope->failed&&p==r->scope->proof&&
  p&&p->prepared&&!p->failed&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&r->camera.scope==r->scope&&
  r->camera.ops==&r->camera_ops&&r->base.camera_class==&r->camera&&r->messages.camera==&r->camera;
}
static bool links(void*u,CameraObject*a,MarvelSceneIdentity id,int32_t msg){
 MarvelStage01ClassCameraRuntime*r=u;
 return r&&live(r,r->scope->proof)&&marvel_stage01_class_camera_message_link(&r->messages,a,id,msg);
}
static bool base_reset(void*u,CameraObject*a,Scene*s,MarvelStage01ClassCameraState*out){
 MarvelStage01ClassCameraRuntime*r=u;
 return r&&live(r,r->scope->proof)&&r->initialized&&marvel_stage01_class_camera_messages_ready(&r->messages)&&
  marvel_stage01_class_camera_base_reset(&r->base,a,s,out);
}
static bool base_owns(void*u,const CameraObject*a,const Scene*s,const MarvelStage01ClassCameraState*out){
 MarvelStage01ClassCameraRuntime*r=u;
 return r&&live(r,r->scope->proof)&&r->initialized&&marvel_stage01_class_camera_messages_ready(&r->messages)&&
  marvel_stage01_class_camera_base_owns(&r->base,a,s,out);
}
static bool allow_start(void*u,SceneObject*o,MarvelSceneIdentity member){
 MarvelStage01ClassCameraRuntime*r=u;const MarvelStage01SourceRegistryRow*row=NULL;SceneObject*actual=NULL;
 if(!r||!live(r,r->scope->proof)||!r->initialized||!r->camera.reset_entered||!r->base.reset_done||!o||!member||
  !r->hooks->allow_start_without_authority||!marvel_stage01_source_registry_find_body(&r->scope->registry,o,&row)||
  !row||row->member_id!=member||row->external||row->pooled||row->pending||!row->source||
  row->source->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER||o->kind!=OBJ_CUTSCENE||!o->initialized||
  !marvel_scene_identity_resolve(&r->scope->proof->room.identities,member,&actual)||actual!=o)return fail(r);
 /* Actual Stage01 SetupStartingCutscene source group184 contains the
  * original Intro controller ordinal74, verified by Mission camera.
  * Authenticate identity independently before invoking the actual Max
  * source controller setter. Permission must never Start gameplay here. */
 const MarvelStage01TypedCatalog*c=r->scope->proof->plan.catalog;
 if(c->object_count!=417||row->source!=c->objects+74||!marvel_cooked_string_equals(row->source->common.name,"IntroCutscene")||
  r->starting_permission_visits!=r->camera.camera.productResetCount)return fail(r);
 CutscenePlayer*cp=(CutscenePlayer*)o;
 if(cp->scene!=r->scope->proof->room.scene||!cp->authoredDriver||cp->authoredResolveCount!=1||cp->authoredResetCount!=r->camera.camera.productResetCount+1||cutscenePlayerAuthoredFailed(cp)||cutscenePlayerIsPlaying(cp)||
  !r->hooks->allow_start_without_authority(r->hooks->ctx,o,member)||cutscenePlayerIsPlaying(cp)||cutscenePlayerAuthoredFailed(cp))return fail(r);
 ++r->starting_permission_visits;return true;
}
static bool read_target_camera(void*u,const MarvelStage01ClassLocalScope*s,const CameraObject*a,MarvelClassCameraState*out){
 MarvelStage01ClassCameraRuntime*r=u;
 return r&&live(r,r->scope->proof)&&r->initialized&&r->camera.reset_complete&&
  marvel_class_camera_target_state_read(&r->camera,s,a,out);
}
static bool update_target_camera(void*u,const MarvelStage01ClassLocalScope*s,CameraObject*a,float dt){
 MarvelStage01ClassCameraRuntime*r=u;
 return r&&live(r,r->scope->proof)&&s==r->scope&&a==&r->camera.camera&&r->reset&&dt==0.f&&
  r->hooks->update_original_position&&r->hooks->update_original_position(r->hooks->ctx,s,a,dt);
}
bool marvel_stage01_class_camera_runtime_prepare(MarvelStage01ClassCameraRuntime*r,MarvelStage01ClassLocalScope*s,
 MarvelStage01ClassCamBlocks*b,const MarvelStage01ClassCameraRuntimeHooks*h,MarvelClassCameraTarget*rows,size_t cap,uint64_t*serial){
 if(!r||r->prepared||!s||!s->prepared||s->init_active||!s->proof||!s->common||!b||!b->prepared||b->proof!=s->proof||
  !h||!h->ctx||!h->owns_actual_renderer||!h->allow_start_without_authority||!rows||!cap||!serial)return false;
 for(size_t i=0;i<cap;i++)if(rows[i].body||rows[i].member||rows[i].allocation||rows[i].incarnation)return false;
 r->scope=s;r->hooks=h;r->target_rows=rows;r->target_capacity=cap;r->serial=serial;
 r->camera_ops=(MarvelStage01ClassCameraOps){.ctx=r,.link_original_camera=links,.reset_original_base=base_reset,
    .owns_original_base_reset=base_owns,.allow_start_without_authority=allow_start};
 r->target_ops=(MarvelClassCameraTargetOps){.ctx=r,.read_actual_camera=read_target_camera,.update_original_position=update_target_camera};
 if(!marvel_stage01_class_camera_prepare(&r->camera,s,b,&r->camera_ops)||
  !marvel_stage01_class_camera_base_prepare(&r->base,&r->camera,h->ctx,h->owns_actual_renderer,serial)||
  !marvel_stage01_class_camera_messages_prepare(&r->messages,&r->camera,serial))return fail(r);
 r->prepared=true;return live(r,s->proof);
}
bool marvel_stage01_class_camera_runtime_construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*row,SceneObject**out){
 MarvelStage01ClassCameraRuntime*r=u;return live(r,p)&&marvel_stage01_class_camera_construct(&r->camera,p,i,row,out);
}
bool marvel_stage01_class_camera_runtime_owns_shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*row,const SceneObject*o){
 MarvelStage01ClassCameraRuntime*r=u;return live(r,p)&&marvel_stage01_class_camera_owns_shell(&r->camera,p,j,a,row,o);
}
bool marvel_stage01_class_camera_runtime_owns_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*o){
 MarvelStage01ClassCameraRuntime*r=u;return live(r,p)&&marvel_stage01_class_camera_owns_init(&r->camera,p,o);
}
bool marvel_stage01_class_camera_runtime_init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*o){
 MarvelStage01ClassCameraRuntime*r=u;
 if(!live(r,p)||r->initialized||!marvel_stage01_class_camera_init(&r->camera,p,o)||!marvel_stage01_class_camera_messages_ready(&r->messages))return fail(r);
 r->initialized=true;return marvel_stage01_class_camera_runtime_verify_init(r,p,o)||fail(r);
}
bool marvel_stage01_class_camera_runtime_verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*o){
 MarvelStage01ClassCameraRuntime*r=u;
 return live(r,p)&&r->initialized&&marvel_stage01_class_camera_verify_init(&r->camera,p,o)&&marvel_stage01_class_camera_messages_ready(&r->messages);
}
bool marvel_stage01_class_camera_runtime_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*o){
 MarvelStage01ClassCameraRuntime*r=u;
 if(!marvel_stage01_class_camera_runtime_verify_init(r,p,o))return fail(r);
 /* Original Scene.Reset removed old non-saveable pooled actors first.
  * This no-participant scope requires their actual RemoveTarget visits
  * completed; do not discard surviving source targets to fake readiness. */
 bool again=r->reset;
 uint64_t prior=r->camera.camera.productResetCount;
 if(again){
  if(!prior||!r->targets.prepared||r->targets.failed||r->targets.count||
     r->targets.reset_generation!=r->camera.state.reset_generation||r->base.reset_visits!=prior||
     r->starting_permission_visits!=prior)return fail(r);
 }else if(prior||r->targets.prepared)return fail(r);
 if(!marvel_stage01_class_camera_reset(&r->camera,p,o)||!r->base.reset_done||
    r->base.reset_visits!=prior+1||r->starting_permission_visits!=prior+1||
    r->camera.camera.productResetCount!=prior+1)return fail(r);
 if(again){
  /* Same real source target list, cleared by original GameCamera2d.Reset.
   * Rebind exact actual current Reset incarnation; retain historical visits
   * and existing storage. No second Target array or stale prior authority. */
  for(size_t i=0;i<r->targets.capacity;i++)if(r->targets.targets[i].body||r->targets.targets[i].member||
      r->targets.targets[i].allocation||r->targets.targets[i].incarnation)return fail(r);
  r->targets.reset_generation=r->camera.state.reset_generation;
 }else if(!marvel_class_camera_targets_prepare(&r->targets,r->scope,&r->target_ops,r->target_rows,r->target_capacity)||r->targets.count)return fail(r);
 r->reset=true;return marvel_stage01_class_camera_runtime_verify_reset(r,p,o)||fail(r);
}
bool marvel_stage01_class_camera_runtime_verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*o){
 MarvelStage01ClassCameraRuntime*r=u;MarvelStage01ClassCameraFaderReceipt f;
 return marvel_stage01_class_camera_runtime_verify_init(r,p,o)&&r->reset&&r->base.reset_visits==r->camera.camera.productResetCount&&r->starting_permission_visits==r->base.reset_visits&&r->targets.prepared&&!r->targets.failed&&
  marvel_stage01_class_camera_verify_reset(&r->camera,p,o)&&
  marvel_stage01_class_camera_base_read_fader(&r->base,p->room.scene,&f)&&f.intensity==(r->base.reset_visits==1?1.f:0.f)&&f.state==(r->base.reset_visits==1?FADER_FADED_OUT:FADER_FADED_IN)&&
  r->targets.camera==&r->camera.camera&&r->targets.reset_generation==r->camera.state.reset_generation;
}
const MarvelClassHeroActualCameraOps *marvel_stage01_class_camera_runtime_hero_ops(MarvelStage01ClassCameraRuntime*r){
 return r&&marvel_stage01_class_camera_runtime_verify_reset(r,r->scope->proof,&r->camera.camera.obj)?&r->targets.hero:NULL;
}
bool marvel_stage01_class_camera_runtime_remove_target(MarvelStage01ClassCameraRuntime*r,MarvelStage01DetachedBody*b){
 return r&&live(r,r->scope->proof)&&r->reset&&marvel_class_camera_remove_target(&r->targets,b);
}
bool marvel_stage01_class_camera_runtime_fader(const MarvelStage01ClassCameraRuntime*r,MarvelStage01ClassCameraFaderReceipt*out){
 return r&&live(r,r->scope->proof)&&r->reset&&marvel_stage01_class_camera_base_read_fader(&r->base,r->scope->proof->room.scene,out);
}
bool marvel_stage01_class_camera_runtime_unlink(MarvelStage01ClassCameraRuntime*r){
 if(!r||!live(r,r->scope->proof)||!r->initialized||r->targets.count||!marvel_stage01_class_camera_messages_ready(&r->messages)||
  !marvel_stage01_class_camera_messages_unlink(&r->messages))return fail(r);
 r->retired=true;return true;
}
