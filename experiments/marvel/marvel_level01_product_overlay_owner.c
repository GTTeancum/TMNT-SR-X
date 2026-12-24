#include "marvel_level01_product_overlay_owner.h"
#include "marvel_stage01_class_local_scope.h"
#include <string.h>
static bool room(MarvelLevel01ProductOverlayOwner*o,const MarvelStage01RoomOwner*p)
{return o&&o->prepared&&p&&p==o->room&&!p->failed&&p->scene&&
    (o->class_scope?(p->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&!p->scene_id&&o->class_scope->proof&&
        &o->class_scope->proof->room==p&&o->class_scope->common&&o->class_scope->common->class_local_scene):
       (p->phase>=MARVEL_STAGE01_ROOM_STAGED&&p->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&p->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF));}
static bool guid_eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool priority(const Stage*s,const char*name)
{
    if(!s||!s->hdr||!s->priorities||!name)return false;
    size_t count=0;for(size_t i=0;i<s->hdr->priorityCount;i++){
        const char*n=marvel_draw_native_string(s,s->priorities[i].name);if(!n)return false;
        if(!strcmp(n,name))count++;
    }return count==1;
}
static bool actual(MarvelLevel01ProductOverlayOwner*o,const MarvelStage01RoomOwner*p,const MarvelLevel01ProductOverlay*x)
{
    if(!room(o,p)||!x||!x->inserted||!x->allocation||!x->native)return false;
    bool background=x==o->items;
    if((!background&&x!=o->items+1)||x->native!=(background?&p->scene->backgroundOverlay:&p->scene->foregroundOverlay)||
       !priority(p->stage,x->priority))return false;
    MarvelCookedGuid id;
    return o->ops.read_actual_overlay_guid(o->ops.ctx,p,x->native,x->allocation,&id)&&guid_eq(id,x->source_guid)&&
       !guid_eq(id,(MarvelCookedGuid){0})&&o->ops.owns_actual_insert(o->ops.ctx,p,x->native,x->source_name,x->priority,x->allocation,background);
}
bool marvel_level01_product_overlay_prepare(MarvelLevel01ProductOverlayOwner*o,MarvelStage01RoomOwner*p,MarvelLevel01ProductOverlayOps ops)
{
    if(!o||o->prepared||!p||p->phase!=MARVEL_STAGE01_ROOM_STAGED||!p->scene||!p->stage||
       !ops.read_actual_overlay_guid||!ops.owns_actual_insert||!ops.owns_actual_lifecycle||!ops.read_original_initial_ambient||
       !ops.record_original_overlay_invalidation||!ops.owns_actual_overlay_registry_clear||!ops.owns_actual_overlay_set_scene||!ops.read_actual_overlay_active||!ops.read_actual_visible_rect||!ops.owns_actual_focus)return false;
    *o=(MarvelLevel01ProductOverlayOwner){.room=p,.ops=ops,.items={
        {.native=&p->scene->backgroundOverlay,.source_name="OVERLAY_BackgroundColorOverlay",.priority="BackgroundFlash"},
        {.native=&p->scene->foregroundOverlay,.source_name="OVERLAY_ForegroundColorOverlay",.priority="AboveForegroundVFX"}},.prepared=true};
    return priority(p->stage,o->items[0].priority)&&priority(p->stage,o->items[1].priority);
}
bool marvel_level01_class_overlay_prepare(MarvelLevel01ProductOverlayOwner*o,const MarvelStage01ClassLocalScope*s,MarvelLevel01ProductOverlayOps ops)
{
    if(!o||o->prepared||!s||!s->proof||s->proof->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||
       s->proof->room.scene_id||!s->proof->room.scene||!s->proof->room.stage||!s->common||!s->common->class_local_scene||
       !ops.read_actual_overlay_guid||!ops.owns_actual_insert||!ops.owns_actual_lifecycle||!ops.read_original_initial_ambient||!ops.record_original_overlay_invalidation||
       !ops.owns_actual_overlay_registry_clear||!ops.owns_actual_overlay_set_scene||!ops.read_actual_overlay_active||!ops.read_actual_visible_rect||!ops.owns_actual_focus)return false;
    MarvelStage01RoomOwner*p=&s->proof->room;
    *o=(MarvelLevel01ProductOverlayOwner){.room=p,.class_scope=s,.ops=ops,.items={
        {.native=&p->scene->backgroundOverlay,.source_name="OVERLAY_BackgroundColorOverlay",.priority="BackgroundFlash"},
        {.native=&p->scene->foregroundOverlay,.source_name="OVERLAY_ForegroundColorOverlay",.priority="AboveForegroundVFX"}},.prepared=true};
    return room(o,p)&&priority(p->stage,o->items[0].priority)&&priority(p->stage,o->items[1].priority);
}
bool marvel_level01_product_overlay_insert(MarvelLevel01ProductOverlayOwner*o,bool background,uint64_t id)
{
    if(!o||!room(o,o->room)||(o->class_scope?(!o->class_scope->init_active||o->class_scope->reset_active||!gContextLoading):o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED)||!id||!o->registry||o->inserted>=2||o->registry_visits!=o->inserted||o->registry_clears||
       background!=(o->inserted==0)||(!background&&o->items[0].allocation==id))return false;
    MarvelLevel01ProductOverlay*x=o->items+(background?0:1);
    MarvelCookedGuid guid;
    if(x->inserted||!o->ops.read_actual_overlay_guid(o->ops.ctx,o->room,x->native,id,&guid)||
       guid_eq(guid,(MarvelCookedGuid){0})||(!background&&guid_eq(guid,o->items[0].source_guid))||!o->ops.owns_actual_insert(o->ops.ctx,o->room,x->native,x->source_name,x->priority,id,background))return false;
    /* Actual source Playfield.Init insert-at-zero sequence: background
     * first, then foreground. Native ColorOverlay storage is embedded
     * in actual Scene; no SceneObject or physical object is fabricated. */
    x->allocation=id;x->source_guid=guid;x->inserted=true;o->inserted++;return true;
}
bool marvel_level01_product_overlay_bind_registry(MarvelLevel01ProductOverlayOwner*o,MarvelStage01SourceRegistry*r)
{
    if(!o||!o->prepared||o->registry||!r||!r->prepared||r->failed||(r->class_proof!=(o->class_scope?o->class_scope->proof:NULL))||r->room!=o->room||!r->generation||o->inserted||o->registry_visits)return false;
    o->registry=r;o->registry_generation=r->generation;o->registry_visits=0;return true;
}
bool marvel_level01_product_overlay_clear_registry(void*u,const MarvelStage01SourceRegistry*r,uint64_t generation)
{
    MarvelLevel01ProductOverlayOwner*o=u;
    if(!o||!r||o->registry!=r||r->failed||(r->class_proof!=(o->class_scope?o->class_scope->proof:NULL))||r->room!=o->room||
       generation!=r->generation||generation<=o->registry_generation||o->registry_visits!=2||r->count||
       !o->ops.owns_actual_overlay_registry_clear(o->ops.ctx,r,o->registry_generation,generation))return false;
    for(size_t i=0;i<2;i++){
       if(o->items[i].registration_generation!=o->registry_generation)return false;o->items[i].registration_generation=0;
    }
    o->registry_generation=generation;o->registry_visits=0;o->registry_clears++;return true;
}
bool marvel_level01_product_overlay_set_scene(void*u,const MarvelStage01SourceRegistry*r,size_t order,uint64_t generation)
{
    MarvelLevel01ProductOverlayOwner*o=u;
    if(!o||!r||o->registry!=r||r->failed||(r->class_proof!=(o->class_scope?o->class_scope->proof:NULL))||r->room!=o->room||
       generation!=r->generation||generation!=o->registry_generation||order>=2||o->registry_visits>=2||
       order!=(o->registry_clears?o->registry_visits:1-o->registry_visits)||
       (!o->registry_clears&&o->inserted!=o->registry_visits+1))return false;
    MarvelLevel01ProductOverlay*x=o->items+(1-order);
    if(!actual(o,o->room,x)||x->registration_generation||
       !o->ops.owns_actual_overlay_set_scene(o->ops.ctx,r,x->native,x->allocation,x->source_guid,generation))return false;
    x->registration_generation=generation;o->registry_visits++;return true;
}
static bool registered(MarvelLevel01ProductOverlayOwner*o,const MarvelLevel01ProductOverlay*x)
{return o&&o->registry&&o->registry->room==o->room&&!o->registry->failed&&(o->registry->class_proof==(o->class_scope?o->class_scope->proof:NULL))&&
    o->registry->generation==o->registry_generation&&o->registry_visits==2&&x->registration_generation==o->registry_generation;}
static MarvelLevel01ProductOverlay*by_id(MarvelLevel01ProductOverlayOwner*o,uint64_t id)
{if(!o||!id)return NULL;for(size_t i=0;i<2;i++)if(o->items[i].allocation==id)return o->items+i;return NULL;}
bool marvel_level01_product_overlay_visit(MarvelLevel01ProductOverlayOwner*o,uint64_t id,MarvelLevel01BasicSourceVisit v)
{
    MarvelLevel01ProductOverlay*x=by_id(o,id);MarvelStage01RoomOwner*p=o?o->room:NULL;
    if(!actual(o,p,x)||!registered(o,x)||o->inserted!=2||(o->class_scope?(!gContextLoading||(!o->class_scope->init_active&&!o->class_scope->reset_active)):p->phase<MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED)||
       !o->ops.owns_actual_lifecycle(o->ops.ctx,p,id,v))return false;
    if(v==MARVEL_BASIC_SOURCE_INIT){
      if(x->initialized||(o->class_scope?(!o->class_scope->init_active||o->class_scope->reset_active):p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED))return false;x->initialized=x->has_focus=true;x->init_generation=o->registry_generation;return true;
    }
    if(v==MARVEL_BASIC_SOURCE_RESET){
      uint8_t rgba[4];if(!x->initialized||x->init_generation>=o->registry_generation||x->reset_generation>=o->registry_generation||x->reset_visits!=x->postreset_visits||!o->ops.read_original_initial_ambient(o->ops.ctx,p,id,rgba)||
         !o->ops.record_original_overlay_invalidation(o->ops.ctx,p,id,x->native)||!o->ops.read_actual_overlay_active(o->ops.ctx,p,id,&x->active))return false;
      /* Original ResetFlash: both timers/BlendDuration/Opacity/Duration
       * zero, both blend colors transparent. Source AmbientColor =
       * actual InitialAmbientColor; original output transparent. */
      memset(x->native,0,sizeof *x->native);
      memcpy(x==o->items?p->scene->backgroundAmbient:p->scene->foregroundAmbient,rgba,4);
      x->has_focus=x->reset=true;x->visibility_updated=false;x->reset_generation=o->registry_generation;x->reset_visits++;return true;
    }
    if(v==MARVEL_BASIC_SOURCE_POSTRESET){
        /* Inherited actual empty PostReset; distinct original visit. */
        if(!x->initialized||!x->reset||x->reset_generation!=o->registry_generation||x->postreset_visits+1!=x->reset_visits)return false;
        x->postreset_generation=o->registry_generation;x->postreset_visits++;return true;
    }
    if(v==MARVEL_BASIC_SOURCE_VISIBILITY){
        /* Source ColorOverlayGameObject inherits NeedsVisibilityCheck
         * exactly Active, GetVisibilityZone Rectangle.Empty, nullable
         * GetAudibilityZone absent. Actual current active logical source
         * member and source current camera decide visibility. Base
         * OnScreenVisibilityChanged first branch sees Active true and
         * returns; inactive source member skips Update entirely. */
        if(!x->reset||x->postreset_generation!=o->registry_generation||x->postreset_visits!=x->reset_visits||x->visibility_visits>=x->reset_visits)return false;
                bool active;if(!o->ops.read_actual_overlay_active(o->ops.ctx,p,id,&active)||active!=x->active)return false;
        if(active){
            bool visible;if(!o->ops.read_actual_visible_rect(o->ops.ctx,p->scene,(Rect){0,0,0,0},&visible))return false;
            x->visible=x->audible=visible;x->visibility_updated=true;
        }else x->visibility_updated=false;
        x->visibility_generation=o->registry_generation;x->visibility_visits++;return true;
    }
    return false;
}
bool marvel_level01_product_overlay_read(void*u,const MarvelStage01RoomOwner*p,MarvelStage01ProductFocusRef out[2])
{
    MarvelLevel01ProductOverlayOwner*o=u;if(!out||!room(o,p)||o->class_scope||o->inserted!=2)return false;
    for(size_t i=0;i<2;i++){
        MarvelLevel01ProductOverlay*x=o->items+(1-i);
        if(!actual(o,p,x)||!registered(o,x)||!x->initialized||!x->reset||x->postreset_generation!=o->registry_generation||x->reset_visits!=x->postreset_visits)return false;
        out[i]=(MarvelStage01ProductFocusRef){.room_generation=p->room_generation,.source_ordinal=SIZE_MAX,
            .native_overlay=x->native,.overlay_allocation=x->allocation,.overlay=true};
    }return true;
}
bool marvel_level01_product_overlay_owns(void*u,const MarvelStage01RoomOwner*p,const MarvelStage01ProductFocusRef*r)
{
    MarvelLevel01ProductOverlayOwner*o=u;MarvelLevel01ProductOverlay*x=r?by_id(o,r->overlay_allocation):NULL;
    return r&&o&&!o->class_scope&&actual(o,p,x)&&registered(o,x)&&x->initialized&&x->reset&&x->postreset_generation==o->registry_generation&&x->reset_visits==x->postreset_visits&&r->overlay&&!r->texture&&!r->dynamic&&!r->body&&!r->source&&!r->member&&!r->incarnation&&
       r->source_ordinal==SIZE_MAX&&r->room_generation==p->room_generation&&r->native_overlay==x->native;
}
bool marvel_level01_product_overlay_focus(void*u,MarvelStage01RoomOwner*p,const MarvelStage01ProductFocusRef*r,MarvelLevel01SourceFocusVisit v)
{
    MarvelLevel01ProductOverlayOwner*o=u;MarvelLevel01ProductOverlay*x=r?by_id(o,r->overlay_allocation):NULL;
    if(!marvel_level01_product_overlay_owns(o,p,r)||!o->ops.owns_actual_focus(o->ops.ctx,p,x->allocation,v))return false;
    switch(v){
    case MARVEL_SOURCE_FOCUS_LOSE:x->has_focus=false;x->lose_visits++;break;
    case MARVEL_SOURCE_FOCUS_REGAIN:x->has_focus=x->just_regained_focus=true;x->regain_visits++;break;
    case MARVEL_SOURCE_FOCUS_POST_REGAIN:if(!x->has_focus||!x->just_regained_focus||x->post_regain_visits>=x->regain_visits)return false;x->post_regain_visits++;break;
    default:return false;
    }
    return marvel_level01_product_overlay_owns(o,p,r);
}
bool marvel_level01_product_overlay_verify_focus(void*u,const MarvelStage01RoomOwner*p,const MarvelStage01ProductFocusRef*r,MarvelLevel01SourceFocusVisit v)
{
    MarvelLevel01ProductOverlayOwner*o=u;MarvelLevel01ProductOverlay*x=r?by_id(o,r->overlay_allocation):NULL;
    if(!marvel_level01_product_overlay_owns(o,p,r))return false;
    switch(v){
    case MARVEL_SOURCE_FOCUS_LOSE:return !x->has_focus&&x->lose_visits;
    case MARVEL_SOURCE_FOCUS_REGAIN:return x->has_focus&&x->just_regained_focus&&x->regain_visits;
    case MARVEL_SOURCE_FOCUS_POST_REGAIN:return x->has_focus&&x->just_regained_focus&&x->regain_visits==x->post_regain_visits;
    default:return false;
    }
}
