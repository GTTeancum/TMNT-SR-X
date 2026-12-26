#include "marvel_product_game_camera_list.h"
#include <limits.h>
static bool fail(MarvelProductGameCameraListOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductGameCameraListOwner*o)
{
 return o&&o->prepared&&!o->failed&&o->source&&o->globals&&o->globals->constructed&&!o->globals->failed&&
   o->stage&&o->stage->prepared&&!o->stage->failed&&o->stage->global==o->globals->data&&o->stage->session&&o->camera;
}
bool marvel_product_game_camera_list_prepare(MarvelProductGameCameraListOwner*o,MarvelProductGlobalServices*g,MarvelStage01ProductStageContextOwner*s,MarvelStage01ProductCameraOwner*c,const MarvelProductGameCameraListOps*h)
{
 if(!o||o->prepared||o->failed||!g||!s||!c||!h||!h->ctx||!h->owns_actual_constructor||
    !h->owns_actual_active_set||!h->clear_actual_targets_on_deactivate)return false;
 *o=(MarvelProductGameCameraListOwner){.source=h,.globals=g,.stage=s,.camera=c,.prepared=true};
 return live(o)||fail(o);
}
bool marvel_product_game_camera_list_construct(MarvelProductGameCameraListOwner*o,MarvelStage01RoomOwner*r)
{
 if(!live(o)||o->constructed||o->identity||r!=&o->stage->session->room||!r->scene||!r->room_generation||
    r->phase!=MARVEL_STAGE01_ROOM_STAGED||r->failed||r->scene->objectCount||!o->stage->entering||
    !o->source->owns_actual_constructor(o->source->ctx,r)||!marvel_product_global_services_identity_begin(o->globals))return false;
 bool ok=*o->globals->serial<UINT64_MAX;
 if(ok)o->identity=++*o->globals->serial;
 if(!marvel_product_global_services_identity_end(o->globals)||!ok)return fail(o);
 o->room=r;o->scene=r->scene;o->room_generation=r->room_generation;o->constructed=true;return true;
}
static bool member(const MarvelProductGameCameraListOwner*o,const MarvelStage01RoomOwner*r,const CameraObject*c,uint64_t*life)
{
 const MarvelStage01SourceRegistryRow*v=NULL;SceneObject*body=NULL;
 return live(o)&&o->constructed&&o->identity&&r&&o->room==r&&r==&o->stage->session->room&&
   o->scene==r->scene&&o->room_generation==r->room_generation&&!r->failed&&r->selection.original_story_handoff&&
   o->camera->initialized&&!o->camera->failed&&o->camera->room==r&&o->camera->camera==c&&r->camera==c&&
   r->camera_id==o->camera->member&&c&&c->obj.initialized&&
   marvel_scene_identity_resolve(&r->identities,r->camera_id,&body)&&body==&c->obj&&
   sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,body,life)&&*life&&
   marvel_stage01_source_registry_find_body(o->camera->registry,body,&v)&&v&&v->source==o->camera->source&&
   v->member_id==r->camera_id&&!v->external&&!v->pooled&&!v->pending&&
   o->stage->session->common&&o->stage->session->common->active==r->scene;
}
bool marvel_product_game_camera_list_set_active(void*u,const MarvelStage01RoomOwner*r,CameraObject*c,bool value)
{
 MarvelProductGameCameraListOwner*o=u;uint64_t life=0;
 if(!member(o,r,c,&life)||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||!c->productResetRunning||
    !o->camera->reset_entered||o->active_visits!=c->productResetCount||o->active_visits>=2||
    value!=c->obj.startActive||!o->source->owns_actual_active_set(o->source->ctx,r,c,o->active_visits+1,value))return false;
 /* #9421 base setter: current source CollisionManager invalidation
    BEFORE the actual _active field. #12917 then actual GameCameras. */
 sceneInvalidate(r->scene,&c->obj);
 if(r->membership.fault)return fail(o);
 c->obj.active=value;
 if(value){
    if(o->member_present){if(o->member!=r->camera_id||o->incarnation!=life)return fail(o);}
    else {o->member_present=true;o->member=r->camera_id;o->incarnation=life;
       ++o->adds;o->stage->source_adjust_cameras=true;}
 }else{
    /* Actual GameCamera2d.Targets.Clear before RemoveCamera, with
       independent original target list source provider. */
    if(!o->source->clear_actual_targets_on_deactivate(o->source->ctx,r,c))return fail(o);
    if(o->member_present&&(o->member!=r->camera_id||o->incarnation!=life))return fail(o);
    o->member_present=false;o->member=0;o->incarnation=0;++o->removes;
    o->stage->source_adjust_cameras=true;
 }
 ++o->active_visits;return true;
}
static bool reset_scope(const MarvelProductGameCameraListOwner*o,const MarvelProductGameInfoSceneResetOwner*g,
 const MarvelStage01RoomOwner*r,MarvelGameInfoSceneResetCameraVisit p)
{
 uint64_t life=0;
 return g&&g->running&&g->camera==o->camera&&g->phase&&g->phase->room==r&&g->reset_visit==o->active_visits&&
    (p==MARVEL_GAMEINFO_SHAKE_SET_LIST||p==MARVEL_GAMEINFO_SHAKE_CLEAR_LIST)&&
    member(o,r,o->camera->camera,&life)&&o->member_present&&o->member==r->camera_id&&o->incarnation==life&&
    o->camera->camera->obj.active&&o->adds==1&&!o->removes&&o->camera->camera->productResetCount==o->active_visits;
}
bool marvel_product_game_camera_list_read_for_reset(void*u,const MarvelProductGameInfoSceneResetOwner*g,const MarvelStage01RoomOwner*r,
 MarvelGameInfoSceneResetCameraVisit p,MarvelGameInfoSceneResetCameraList*out)
{
 MarvelProductGameCameraListOwner*o=u;
 if(!o||!out||!reset_scope(o,g,r,p))return false;
 *out=(MarvelGameInfoSceneResetCameraList){.actual_list=o,.identity=o->identity,.count=1,.camera=o->camera,.member=o->member,.incarnation=o->incarnation};return true;
}
bool marvel_product_game_camera_list_owns_for_reset(void*u,const MarvelProductGameInfoSceneResetOwner*g,const MarvelStage01RoomOwner*r,
 MarvelGameInfoSceneResetCameraVisit p,const MarvelGameInfoSceneResetCameraList*q)
{
 MarvelProductGameCameraListOwner*o=u;
 return o&&q&&reset_scope(o,g,r,p)&&q->actual_list==o&&q->identity==o->identity&&q->count==1&&
   q->camera==o->camera&&q->member==o->member&&q->incarnation==o->incarnation;
}
