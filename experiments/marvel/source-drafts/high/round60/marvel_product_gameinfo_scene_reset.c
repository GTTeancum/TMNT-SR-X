#include "marvel_product_gameinfo_scene_reset.h"
#include "marvel_gameinfo_scene_reset_order.h"
#include <limits.h>
static bool fail(MarvelProductGameInfoSceneResetOwner*o){if(o)o->failed=true;return false;}
static bool roots(const MarvelProductGameInfoSceneResetOwner*o)
{
 const MarvelProductSourceSingletons*g=o?o->gameinfo:NULL;
 const MarvelProductGlobalServices*s=g?g->globals:NULL;
 return o&&o->prepared&&!o->failed&&o->source&&g&&s&&s->constructed&&!s->failed&&
   s->source_singletons==g&&s->generation==o->generation&&
   marvel_product_source_game_info_owns(g,g->game_info)&&o->process&&o->process->prepared&&!o->process->failed&&
   o->process->globals==s&&o->process->generation==o->generation&&
   o->settings&&o->settings->prepared&&!o->settings->failed&&o->settings->globals==s&&
   o->settings->rows[1].identity==o->settings_identity&&o->settings_identity==s->ctor[MARVEL_CTOR_SETTINGS_SAVE_REQUEST]&&
   o->settings->load_receipt==s->ctor[MARVEL_CTOR_BLOCK_SAVE_LOAD]&&o->settings->settings_static_defaults&&
   o->phase&&o->camera;
}
static bool same_list(const MarvelGameInfoSceneResetCameraList*a,const MarvelGameInfoSceneResetCameraList*b)
{
 return a->actual_list==b->actual_list&&a->identity==b->identity&&a->count==b->count&&
    a->camera==b->camera&&a->member==b->member&&a->incarnation==b->incarnation;
}
static bool room(const MarvelProductGameInfoSceneResetOwner*o,const MarvelStage01RoomOwner*r)
{
 const MarvelStage01ProductRoomPhaseOwner*p=o?o->phase:NULL;
 const MarvelStage01ProductStageInfoOwner*i=p&&p->scene_info?p->scene_info->stage_room:NULL;
 return roots(o)&&p->prepared&&!p->failed&&p->room==r&&r&&!r->failed&&r->selection.original_story_handoff&&
   r->scene&&r->scene_id&&r->room_generation&&p->common&&!p->common->class_only&&!p->common->pre_context&&
   p->common->room==r&&p->common->active==r->scene&&p->registry&&p->registry->room==r&&!p->registry->class_proof&&
   i&&i->globals==o->gameinfo->globals&&i->stage&&i->stage->session&&&i->stage->session->room==r&&
   i->stage->contexts==p->common->contexts&&marvel_stage01_product_stage_info_owns_attached(i,r)&&
   o->camera->room==r&&o->camera->registry==p->registry&&o->camera->camera==r->camera;
}
static bool phase(const MarvelProductGameInfoSceneResetOwner*o,const MarvelStage01RoomOwner*r,unsigned v)
{
 const MarvelStage01ProductRoomPhaseOwner*p=o?o->phase:NULL;
 MarvelProductContextSnapshot s={0};
 if(!room(o,r)||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||p->phase_count!=MARVEL_ROOM_RESET_SCENE_INFO_AND_GAME_INFO||
    !v||v>2||v!=p->reset_visits+1||p->scene_info->scene_reset_visits!=v||p->scene_info->reset_visits!=v||
    p->scene_info->null_reset_visits||p->scene_info->stage_room->resets!=v||!marvel_stage01_product_room_phase_owns_context((void*)p,r))return false;
 const MarvelStage01ProductStageContextOwner*c=p->scene_info->stage_room->stage;
 return c->context&&c->ticket&&c->entering&&!c->failed&&c->contexts&&
   marvel_ny_native_context_loader_current(c->contexts,MARVEL_NY_NATIVE_STAGE,c->ticket,c->context)&&
   marvel_product_context_state_read(&o->process->source_context_state,&s)&&s.generation==o->generation&&
   s.handed_off&&s.postboot_bound&&s.postboot_kind==MARVEL_NY_NATIVE_STAGE&&s.loading&&s.worker_alive&&
   s.worker==c->contexts->loader_worker&&s.context==c->context&&s.ticket==c->ticket&&s.actual_source_object&&
   (!o->running||(o->context==s.context&&o->ticket==s.ticket&&o->room_generation==r->room_generation&&o->reset_visit==v));
}
static bool scope(const MarvelProductGameInfoSceneResetOwner*o)
{return o&&o->running&&phase(o,o->phase->room,o->reset_visit);}
bool marvel_product_gameinfo_scene_reset_prepare(MarvelProductGameInfoSceneResetOwner*o,MarvelProductSourceSingletons*g,
 MarvelProductProcessCtor*p,MarvelProductInitialSaveOwner*s,MarvelStage01ProductRoomPhaseOwner*r,MarvelStage01ProductCameraOwner*c,const MarvelProductGameInfoSceneResetOps*h)
{
 if(!o||o->prepared||o->failed||!g||!g->globals||!p||!s||!r||!c||!h||!h->ctx||
    !h->read_actual_game_cameras||!h->owns_actual_game_cameras||!h->owns_camera_disable_read)return false;
 uint64_t settings=0;
 if(!marvel_product_initial_save_read_settings(s,&settings)||!settings)return false;
 *o=(MarvelProductGameInfoSceneResetOwner){.source=h,.gameinfo=g,.process=p,.settings=s,.phase=r,.camera=c,
   .generation=g->generation,.settings_identity=settings,.prepared=true};
 return roots(o)||fail(o);
}
enum {GET_GAMEINFO=1,GET_EDITOR,GET_ACTIVE,GET_SETTINGS,STORE_SCENE,STORE_CAMERAS,CLEAR_CAMERAS};
bool marvel_product_gameinfo_scene_reset_owns_getter(const MarvelProductGameInfoSceneResetOwner*o)
{return scope(o)&&o->occurrence==GET_GAMEINFO;}
static bool get_gameinfo(void*u)
{
 MarvelProductGameInfoSceneResetOwner*o=u;uint64_t id=0;
 o->occurrence=GET_GAMEINFO;
 if(!scope(o)||!marvel_product_source_game_info_get(o->gameinfo,&id)||id!=o->gameinfo->game_info||!scope(o))return false;
 ++o->gameinfo_gets;return true;
}
static bool editor(void*u,bool*out)
{
 MarvelProductGameInfoSceneResetOwner*o=u;MarvelProductContextSnapshot s={0};
 uint64_t id=0;bool l=false,t=false,value=false;o->occurrence=GET_EDITOR;
 /* Actual retained ContextManager.Singleton and original EditorMode
    property from the same actual process source owner. */
 if(!out||!scope(o)||!marvel_product_process_context_read(o->process,&id,&l,&t)||!id||
    id!=o->gameinfo->context_manager||!o->gameinfo->ops->owns_actual_context_manager(o->gameinfo->ops->ctx,id)||
    !marvel_product_context_state_read(&o->process->source_context_state,&s)||s.manager!=id||
    !o->gameinfo->ops->read_actual_editor_mode(o->gameinfo->ops->ctx,&value)||value!=s.editor||!scope(o))return false;
 (void)l;(void)t;o->editor=value;*out=value;++o->editor_gets;return true;
}
static bool active(void*u)
{
 MarvelProductGameInfoSceneResetOwner*o=u;MarvelStage01Id id=0;o->occurrence=GET_ACTIVE;
 if(!scope(o)||!marvel_stage01_product_common_read_active(o->phase->common,&id)||id!=o->phase->room->scene_id||
    o->phase->common->active!=o->phase->room->scene||!scope(o))return false;
 ++o->active_gets;return true;
}
static bool settings(void*u,bool*out)
{
 MarvelProductGameInfoSceneResetOwner*o=u;o->occurrence=GET_SETTINGS;
 if(!out||!scope(o)||!marvel_product_initial_save_owns_fresh_settings(o->settings,o->settings_identity,o->generation))return false;
 /* #483 literal static source property. Read this same mutable original
    owner, never assume true from native or from fresh default. */
 o->shaking=o->settings->settings_shaking;*out=o->shaking;++o->settings_gets;return true;
}
static bool store_scene(void*u,bool disabled)
{
 MarvelProductGameInfoSceneResetOwner*o=u;o->occurrence=STORE_SCENE;
 if(!scope(o)||disabled==o->shaking)return false;
 /* #13137 first source field _disableCameraShake store before list. */
 o->phase->room->scene->disableCameraShake=disabled;++o->scene_stores;return true;
}
static bool camera_member(const MarvelProductGameInfoSceneResetOwner*o,const MarvelStage01RoomOwner*r,const MarvelGameInfoSceneResetCameraList*q)
{
 uint64_t native=0;SceneObject*actual=NULL;const MarvelStage01SourceRegistryRow*row=NULL;
 return room(o,r)&&q&&q->actual_list&&q->identity&&q->count==1&&q->camera==o->camera&&q->member==r->camera_id&&
   q->member&&q->incarnation&&o->camera->prepared&&!o->camera->failed&&o->camera->initialized&&o->camera->camera==r->camera&&r->camera&&
   r->camera->obj.active&&marvel_scene_identity_resolve(&r->identities,q->member,&actual)&&actual==&r->camera->obj&&
   sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,actual,&native)&&native==q->incarnation&&
   marvel_stage01_source_registry_find_body(o->phase->registry,actual,&row)&&row&&row->source==o->camera->source&&
   row->member_id==q->member&&!row->pending&&!row->external&&!row->pooled;
}
static bool list(MarvelProductGameInfoSceneResetOwner*o,MarvelGameInfoSceneResetCameraVisit p,MarvelGameInfoSceneResetCameraList*out)
{
 if(!scope(o)||!o->camera->reset_complete||o->camera->camera->productResetCount!=o->reset_visit||!o->source->read_actual_game_cameras(o->source->ctx,o,o->phase->room,p,out)||
    !camera_member(o,o->phase->room,out)||!o->source->owns_actual_game_cameras(o->source->ctx,o,o->phase->room,p,out)||!scope(o))return false;
 return !o->camera_source_ready||same_list(out,&o->last_list);
}
static bool store_cameras(void*u,bool disabled)
{
 MarvelProductGameInfoSceneResetOwner*o=u;MarvelGameInfoSceneResetCameraList q={0};o->occurrence=STORE_CAMERAS;
 if(!scope(o)||disabled==o->shaking||o->phase->room->scene->disableCameraShake!=disabled||
    !list(o,MARVEL_GAMEINFO_SHAKE_SET_LIST,&q))return false;
 /* #12886 is the camera's DISTINCT backing property, not the scene flag.
    Actual supported source GameCameras list has one independently proved
    physical source camera. No list inferred from authored ordinal. */
 o->last_list=q;o->camera_source_ready=true;o->camera_disabled=disabled;++o->camera_stores;return true;
}
static bool clear_cameras(void*u)
{
 MarvelProductGameInfoSceneResetOwner*o=u;MarvelGameInfoSceneResetCameraList q={0};o->occurrence=CLEAR_CAMERAS;
 if(!scope(o)||!o->camera_source_ready||!o->camera_disabled||!list(o,MARVEL_GAMEINFO_SHAKE_CLEAR_LIST,&q))return false;
 /* #13196 second enumeration; #12952 actual sole source camera
    ShakeOffset=Zero, then timer0. Preserve amplitude/rates. Native
    renderer-visible sole camera shake storage is the same Scene. */
 Scene*s=o->phase->room->scene;s->shakeOffsetX=0.f;s->shakeOffsetY=0.f;s->shakeTimer=0.f;
 ++o->clear_visits;o->last_clear_visit=o->reset_visit;return true;
}
bool marvel_product_gameinfo_scene_reset_visit(void*u,MarvelStage01RoomOwner*r,MarvelStage01RoomSourcePhase p)
{
 MarvelProductGameInfoSceneResetOwner*o=u;
 if(!o||!o->phase||p!=MARVEL_ROOM_RESET_SCENE_INFO_AND_GAME_INFO||o->running||o->occurrence||o->resets>=2||
    !phase(o,r,o->resets+1))return false;
 const MarvelStage01ProductStageContextOwner*c=o->phase->scene_info->stage_room->stage;
 if(o->resets&&(o->room_generation!=r->room_generation||o->context!=c->context||o->ticket!=c->ticket))return false;
 o->room_generation=r->room_generation;o->context=c->context;o->ticket=c->ticket;o->reset_visit=o->resets+1;o->running=true;
 const MarvelGameInfoSceneResetOrder order={o,get_gameinfo,editor,active,settings,store_scene,store_cameras,clear_cameras};
 bool ok=marvel_gameinfo_scene_reset_order(&order)&&scope(o);
 o->running=false;o->occurrence=0;
 if(!ok)return fail(o);if(o->editor)++o->editor_skips;++o->resets;return true;
}
bool marvel_product_gameinfo_scene_reset_verify(void*u,const MarvelStage01RoomOwner*r,MarvelStage01RoomSourcePhase p)
{
 const MarvelProductGameInfoSceneResetOwner*o=u;
 return o&&p==MARVEL_ROOM_RESET_SCENE_INFO_AND_GAME_INFO&&!o->running&&!o->occurrence&&
   o->resets&&o->reset_visit==o->resets&&phase(o,r,o->resets)&&
   o->room_generation==r->room_generation&&o->gameinfo_gets==o->resets&&o->editor_gets==o->resets&&o->editor_skips<=o->resets&&
   o->active_gets==o->resets-o->editor_skips&&o->settings_gets==o->active_gets&&
   o->scene_stores==o->active_gets&&o->camera_stores==o->active_gets&&
   (o->editor?o->editor_skips>0&&o->last_clear_visit!=o->resets:o->camera_source_ready&&camera_member(o,r,&o->last_list)&&
    o->camera_disabled==!o->shaking&&r->scene->disableCameraShake==o->camera_disabled&&
    (o->camera_disabled?(o->last_clear_visit==o->resets&&o->clear_visits&&r->scene->shakeTimer==0.f&&r->scene->shakeOffsetX==0.f&&r->scene->shakeOffsetY==0.f):o->last_clear_visit!=o->resets));
}
bool marvel_product_gameinfo_scene_reset_read_camera_disable(MarvelProductGameInfoSceneResetOwner*o,const MarvelStage01RoomOwner*r,
 const CameraObject*c,MarvelSceneIdentity id,bool*out)
{
 if(!out||!room(o,r)||o->running||!o->camera_source_ready||o->resets!=2||c!=r->camera||
    id!=r->camera_id||!camera_member(o,r,&o->last_list)||!o->source->owns_camera_disable_read(o->source->ctx,o,r,c,id))return false;
 *out=o->camera_disabled;return true;
}
