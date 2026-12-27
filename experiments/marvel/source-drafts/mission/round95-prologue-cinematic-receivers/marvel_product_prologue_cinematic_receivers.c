#include "marvel_product_prologue_cinematic_receivers.h"
#include "marvel_prologue_cinematic_identity.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <float.h>
#include <math.h>
#include <string.h>
static bool fail(MarvelPrologueCinematicReceivers*r){if(r)r->failed=true;return false;}
static bool selected(const MarvelPrologueCinematicReceivers*r){
 if(!r||!r->prepared||r->failed||!r->ops||!r->messages||!r->stage||!r->scene_owner||!r->identities||!r->bodies)return false;
 const MarvelProductPrologueStageSource*s=r->stage;const MarvelPrologueSceneOwner*o=r->scene_owner;
 if(!s->prepared||!s->constructed||!s->initialized||!s->reset||s->failed||s->uninitialized||!s->registry||s->registry->main_only||!s->info||s->info->kind!=MARVEL_NY_NATIVE_PROLOGUE_STAGE||!s->info->loaded||s->info->retired||
    !s->registry->app||s->registry->app->globals!=r->messages->globals||!o->prepared||!o->constructed||o->failed||o->diagnostic||o->diagnostic_content||o->stage_owner!=s||o->context!=s->info->context||o->ticket!=s->info->ticket||!o->scene_id||!o->layer||o->layer->failed||
    s->scene.scene_object!=o||s->scene.source_scene!=o->source_lifetime||s->scene.native_scene!=o->native_lifetime||!o->scene||r->identities->scene!=o->scene||!o->layer->serialized||!o->layer->registered||!o->layer->initialized||o->layer->diagnostic||o->layer->scene!=o->scene||r->bodies->failed)return false;
 MarvelProductPostbootRegistrySnapshot snap={0};Scene*active=NULL;
 return marvel_product_postboot_registry_read(s->registry,&snap)&&snap.loaded&&snap.kind==MARVEL_NY_NATIVE_PROLOGUE_STAGE&&snap.source.handed_off&&
   snap.source.context==s->info->context&&snap.source.ticket==s->info->ticket&&snap.source.actual_source_object==s->info->object&&!snap.source.worker&&!snap.source.worker_alive&&snap.source.loading_state!=0&&!snap.source.editor&&
   r->ops->owns_stage(r->ops->ctx,r)&&r->ops->read_active_scene(r->ops->ctx,r,&active)&&active==o->scene;
}
bool marvel_prologue_cinematic_receivers_prepare(MarvelPrologueCinematicReceivers*r,const MarvelPrologueCinematicReceiverOps*o,MarvelOriginalProductMessageSystem*m,const MarvelProductPrologueStageSource*s,MarvelPrologueSceneOwner*scene,const MarvelSceneIdentityOwner*ids,MarvelStage01NativeBodyOwner*b){
 if(!r||r->prepared||!o||!m||!s||!scene||!ids||!b||!o->owns_stage||!o->read_active_scene||!o->owns_camera_link||!o->owns_player_link||!o->owns_camera_release_getter||!o->player_base_message||!o->player_authority||!o->player_visible||!o->player_dead||!o->player_set_visible||!o->read_cutscene_controller_type||!o->controller_game_object||!o->controller_active||!o->controller_playing||!o->controller_send_lock)return false;
 *r=(MarvelPrologueCinematicReceivers){.ops=o,.messages=m,.stage=s,.scene_owner=scene,.identities=ids,.bodies=b,.prepared=true};
 return selected(r)||fail(r);
}
static bool delivery(const MarvelPrologueCinematicReceivers*r,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalGlobalMessage*q){
 return selected(r)&&q&&l&&l->game_object&&marvel_original_product_messages_owns_room_delivery(r->messages,q,l);
}
static bool scope(MarvelPrologueCinematicReceivers*r,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalGlobalMessage*q){
 if(!delivery(r,l,q)||r->inflight||r->listener)return false;r->inflight=q;r->listener=l;return true;
}
static bool finish(MarvelPrologueCinematicReceivers*r,bool ok){
 r->camera_releasing=NULL;r->listener=NULL;r->inflight=NULL;return ok||fail(r);
}
static bool release_owns(void*ctx,const MarvelProloguePhysicalCamera*c){
 MarvelPrologueCinematicReceivers*r=ctx;return r&&r->camera_releasing==c&&delivery(r,r->listener,r->inflight)&&r->inflight->id==16;
}
static bool release_get(void*ctx,const MarvelProloguePhysicalCamera*c,unsigned center_i,MarvelPrologueCameraGetter g){
 MarvelPrologueCinematicReceivers*r=ctx;return release_owns(r,c)&&r->ops->owns_camera_release_getter(r->ops->ctx,r,c,center_i,g);
}
static void mirror_camera(MarvelProloguePhysicalCamera*c,bool taken){
 c->motion_native.takenOver=taken;
 /* Mirror only selected same native current physical Camera, no source
    global Active camera fabrication or other camera movement. */
 if(c->layer->scene->camera==&c->motion_native)c->layer->scene->cameraInCutscene=c->native.cutscene!=NULL;
}
bool marvel_prologue_cinematic_camera_receive(MarvelPrologueCinematicReceivers*r,MarvelProloguePhysicalCamera*c,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalGlobalMessage*q){
 if(!r||!scope(r,l,q))return false;
 if(!marvel_prologue_cinematic_camera_owns(c)||c->layer!=r->scene_owner->layer||l->object!=&c->native.obj||l->identity!=c->data->incarnation||!r->ops->owns_camera_link(r->ops->ctx,r,l,c)||!c->ops->owns_source(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_MESSAGE,0))return finish(r,false);
 SceneObject*sender=(SceneObject*)q->room_cinematic_sender;const MarvelPrologueTutorial01*t=q->actual_origin;
 if(!t||!t->actor||t->layer!=c->layer||!c->ops->base_visit(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_MESSAGE,0,sender,(int)q->id,q))return finish(r,false);
 /* #4120 isinst ICutsceneController of actual sender, source #15 no
    geometry or path reset and no duplicate native stock message. */
 if(q->id==15){
    if(sender!=&t->actor->native.proxy.obj)return finish(r,false);
    c->native.cutscene=sender;mirror_camera(c,t->actor->authored.takeover);
 }else if(q->id==16){
    if(sender)return finish(r,false);
    if(c->native.cutscene){
       /* Exact old actual ICutsceneController property. Current narrow
          Tutorial01 provider refuses an unrelated retained controller. */
       if(c->native.cutscene!=&t->actor->native.proxy.obj)return finish(r,false);
       bool took;if(!c->ops->read_cutscene_takeover(c->ops->ctx,c,c->native.cutscene,&took))return finish(r,false);
       if(took){
          r->camera_releasing=c;const MarvelPrologueCameraReleaseOps o={r,release_owns,release_get};
          if(!marvel_prologue_cinematic_camera_release(c,&o))return finish(r,false);
       }
    }
    c->native.cutscene=NULL;mirror_camera(c,false);
 }else return finish(r,false);
 if(r->camera_deliveries==UINT64_MAX)return finish(r,false);++r->camera_deliveries;return finish(r,true);
}
static bool detect(MarvelPrologueCinematicReceivers*r,MarvelStage01DetachedBody*b){
 /* #9700 actual ActiveScene.GetGameObjectsOfType<ICutsceneController>,
    source cached forward list, no fabricated actual worker/actor. */
 const void*type=NULL;const MarvelPrologueSceneTypeCache*cache=NULL;
 if(!r->ops->read_cutscene_controller_type(r->ops->ctx,r,&type)||!type||
   !marvel_prologue_scene_query_type(r->scene_owner,type,&cache)||!cache||cache->actual_type!=type||!cache->updated||
   cache->objects.element_size!=sizeof(MarvelPrologueSceneObjectRef)||cache->objects.count>cache->objects.capacity||
   (cache->objects.count&&!cache->objects.rows))return false;
 for(size_t i=0;i<cache->objects.count;++i){
    const MarvelPrologueSceneObjectRef*ref=(const MarvelPrologueSceneObjectRef*)cache->objects.rows+i;
    SceneObject*obj=NULL;bool active,playing,lock;
    if(!ref->object||!ref->incarnation||!r->ops->controller_game_object(r->ops->ctx,r,ref,&obj)||!obj||obj!=ref->native||
       !r->ops->controller_active(r->ops->ctx,r,ref,obj,&active)||active!=obj->active)return false;
    if(!active)continue;
    const MarvelPrologueTutorial01*t=r->inflight->actual_origin;
    if(t&&t->actor&&obj==&t->actor->native.proxy.obj){
       /* Direct actual source #19758 query on the same currently sending
          program. No ambient true or stock iterator; foreign earlier
          controller rows still require their independent real interface. */
       if(ref->incarnation!=t->actor->incarnation||!marvel_prologue_tutorial01_is_playing(t,&playing))return false;
    }else if(!r->ops->controller_playing(r->ops->ctx,r,ref,&playing))return false;
    if(!playing)continue;
    if(!r->ops->controller_send_lock(r->ops->ctx,r,ref,&lock))return false;
    if(t&&t->actor&&obj==&t->actor->native.proxy.obj&&lock!=t->actor->authored.lock)return false;
    if(!lock)continue;
    MarvelSceneIdentity id;if(!marvel_prologue_cinematic_controller_identity(r->identities,obj,ref->incarnation,&id))return false;
    b->source_current_cutscene=id;b->player.currentCutscene=obj;return true;
 }
 b->source_current_cutscene=0;b->player.currentCutscene=NULL;return true;
}
bool marvel_prologue_cinematic_player_receive(MarvelPrologueCinematicReceivers*r,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalGlobalMessage*q){
 if(!r||!scope(r,l,q))return false;
 MarvelStage01DetachedBody*b=NULL;
 if(!marvel_stage01_native_materialized_body(r->bodies,l->object,&b)||!b||b->allocation_generation!=l->identity||b->phase!=MARVEL_NATIVE_BODY_READY||
    b->player.c.scene!=r->scene_owner->scene||b->player.c.obj.index<0||b->player.c.obj.index>=r->scene_owner->scene->objectCount||r->scene_owner->scene->objects[b->player.c.obj.index]!=&b->player.c.obj||!b->player.c.obj.initialized||b->player.c.obj.disposed||!r->ops->owns_player_link(r->ops->ctx,r,l,b))return finish(r,false);
 /* #9709 always invokes inherited Character.ProcessMessage first. */
 SceneObject*sender=(SceneObject*)q->room_cinematic_sender;
 if(!r->ops->player_base_message(r->ops->ctx,r,b,sender,q))return finish(r,false);
 if(q->id==15){
    bool authority;if(!r->ops->player_authority(r->ops->ctx,r,b,&authority)||(authority&&!detect(r,b)))return finish(r,false);
    if(q->room_cinematic_has_int){
       bool visible,dead=false;
       if(!r->ops->player_visible(r->ops->ctx,r,b,&visible)||(visible&&!r->ops->player_dead(r->ops->ctx,r,b,&dead)))return finish(r,false);
       /* IL #9709 0x113 -> 0x130: Visible && IS DEAD && value>0.
          Current actual Tutorial01 Int0 never hides. Do not skip reads. */
       b->source_hidden_by_cinematic=visible&&dead&&q->room_cinematic_int>0;
       if(b->source_hidden_by_cinematic&&(!r->ops->player_set_visible(r->ops->ctx,r,b,false)||b->player.c.visible))return finish(r,false);
    }
 }else if(q->id==16){
    b->source_current_cutscene=0;b->player.currentCutscene=NULL;
    if(b->source_hidden_by_cinematic){
       if(!r->ops->player_set_visible(r->ops->ctx,r,b,true)||!b->player.c.visible)return finish(r,false);
       b->source_hidden_by_cinematic=false;
    }
 }else return finish(r,false);
 if(r->player_deliveries==UINT64_MAX)return finish(r,false);++r->player_deliveries;return finish(r,true);
}
#endif
