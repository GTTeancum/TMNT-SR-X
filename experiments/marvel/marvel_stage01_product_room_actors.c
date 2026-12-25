#include "marvel_stage01_product_room_actors.h"
#include "marvel_stage01_native_scene_roles.h"
#include "marvel_stage01_native_sound_trigger.h"
#include <string.h>
static bool fail(MarvelStage01ProductRoomActors*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductRoomActors*o,const MarvelStage01RoomOwner*r)
{
    return o&&o->prepared&&!o->failed&&r&&o->room==r&&!r->failed&&r->phase>=MARVEL_STAGE01_ROOM_STAGED&&
       r->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&r->scene&&r->scene_id&&r->selection.original_story_handoff&&
       o->registry&&o->registry->room==r&&!o->registry->class_proof&&o->common&&o->common->room==r&&!o->common->class_only&&
       o->eager&&o->eager->prepared&&!o->eager->scoped&&!o->eager->failed&&o->eager->factory.room==r&&
       o->camera&&o->camera->room==r&&o->cinematics&&o->cinematics->room==r;
}
static bool current(MarvelStage01ProductRoomActors*o,const MarvelStage01RoomOwner*r)
{
    MarvelCommonContext c;
    return live(o,r)&&o->factory_bound&&r->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&
       marvel_stage01_product_common_read_context(o->common,&c)&&c.active_scene==r->scene&&c.room_generation==r->room_generation&&
       !c.editor&&!c.network_connected&&marvel_stage01_source_registry_active_scene(o->registry,r->scene);
}
static bool source_join(const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a)
{
    return r&&r->plan&&j&&j->emitted_index<412&&j==r->plan->joins+j->emitted_index&&j->source_ordinal<417&&
       a==r->plan->catalog->objects+j->source_ordinal&&!a->is_texture;
}
static const MarvelStage01TypedActor*source_member(MarvelStage01ProductRoomActors*o,const MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,const SceneObject*b)
{
    const MarvelStage01SourceRegistryRow*v=NULL;size_t i=j?j->emitted_index:SIZE_MAX;
    if(!current(o,r)||i>=r->receipt_count||!b||j->source_ordinal>=417||!source_join(r,j,r->plan->catalog->objects+j->source_ordinal)||
       !marvel_stage01_room_verify_actor_join((void*)r,r->scene,i,r->storage.receipts[i].admitted_row,b)||
       !marvel_stage01_source_registry_find_body(o->registry,b,&v)||!v||v->external||v->pooled||v->pending||
       v->member_id!=r->storage.receipts[i].actor_id||v->source!=r->plan->catalog->objects+j->source_ordinal)return NULL;
    return v->source;
}
static bool cp_shell(const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const SceneObject*b)
{
    const LvlHeader*h=r->plan->admission->admitted;const uint8_t*raw=(const uint8_t*)h;
    const LvlObject*row=(const LvlObject*)(raw+h->objectsOffset)+j->emitted_index;
    const CutscenePlayer*cp=(const CutscenePlayer*)b;
    if(row->kind!=LVL_OBJ_CUTSCENE_PLAYER||row->data<0||(uint32_t)row->data>=h->cutscenePlayerCount||
       !cp->sourceClassShell||cp->sourceClassInitAttempted||cp->scene!=r->scene||cp->authoredDriver||
       cp->authoredResolveCount||cp->authoredResetCount||cp->authoredDriverFailed)return false;
    const LvlCutscenePlayer*d=(const LvlCutscenePlayer*)(raw+h->cutscenePlayersOffset)+row->data;
    if(cp->data!=d||d->cutscene<0||(uint32_t)d->cutscene>=h->cutsceneCount)return false;
    const LvlCutscene*c=(const LvlCutscene*)(raw+h->cutscenesOffset)+d->cutscene;
    return cp->cs==c&&cp->castData==(const LvlCutsceneCast*)(raw+h->cutsceneCastsOffset)+c->firstCast&&
       cp->actionData==(const LvlCutsceneAction*)(raw+h->cutsceneActionsOffset)+c->firstAction&&
       cp->vos==(const LvlCutsceneVO*)(raw+h->cutsceneVOsOffset)&&cp->casts&&cp->actions;
}
static MarvelStage01LiveFactorySlot*factory_slot(MarvelStage01ProductRoomActors*o,const MarvelStage01ActorJoin*j,SceneObject*b)
{
    if(!o||!j||j->emitted_index>=o->eager->factory.slot_count)return NULL;
    MarvelStage01LiveFactorySlot*s=o->eager->factory.slots+j->emitted_index;
    return s->cls!=MARVEL_FACTORY_OTHER&&s->actor==b?s:NULL;
}
bool marvel_stage01_product_room_actors_prepare(MarvelStage01ProductRoomActors*o,MarvelStage01RoomOwner*r,MarvelStage01SourceRegistry*reg,
    MarvelStage01ProductCommonOwner*c,MarvelStage01EagerSession*e,MarvelStage01ProductCameraRuntime*camera,MarvelStage01ProductCinematicOwner*cp,
    const MarvelStage01ProductActorSourceOps*h)
{
    if(!o||o->prepared||!r||!reg||!c||!e||!camera||!cp||!h||!h->ctx||!h->owns_basic_shell||!h->init_basic||!h->reset_basic||
       !h->post_reset_basic||!h->verify_basic||!h->texture_visit||!h->visibility||!h->verify_visibility||!h->classify_dynamic_visibility||!h->visit_dynamic_visibility||
       r->phase!=MARVEL_STAGE01_ROOM_STAGED||r->scene->objectCount)return false;
    *o=(MarvelStage01ProductRoomActors){.room=r,.registry=reg,.common=c,.eager=e,.camera=camera,.cinematics=cp,.source=h,.prepared=true};
    return (live(o,r)&&e->factory.slot_count==412&&e->factory.character_count==224&&
       e->factory.pickup_count==9&&e->factory.spawner_count==11&&e->factory.particle_count==3)||fail(o);
}
bool marvel_stage01_product_room_actor_construct(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    const MarvelStage01TypedActor*a,const LvlObject*row,SceneObject**out)
{
    MarvelStage01ProductRoomActors*o=u;bool handled=false;
    if(!live(o,r)||r->phase!=MARVEL_STAGE01_ROOM_STAGED||!source_join(r,j,a)||!row||!out||
       !marvel_stage01_product_camera_runtime_construct(o->camera,r,j,a,row,out,&handled))return fail(o);
    if(handled)return true;
    return marvel_stage01_live_factory_construct(&o->eager->factory,r,j,a,row,out)||fail(o);
}
bool marvel_stage01_product_room_actor_qualify(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    const MarvelStage01TypedActor*a,const SceneObject*b)
{
    MarvelStage01ProductRoomActors*o=u;bool handled=false;
    if(!live(o,r)||!source_join(r,j,a)||!b||b->initialized||b->kind!=j->native_kind||
       !marvel_stage01_product_camera_runtime_qualify(o->camera,r,j,a,b,&handled))return fail(o);
    if(handled)return true;
    if(b->kind==OBJ_BASICANIM)return o->source->owns_basic_shell(o->source->ctx,r,j,b)||fail(o);
    if(b->kind==OBJ_CUTSCENE)return cp_shell(r,j,b)||fail(o);
    return marvel_stage01_live_factory_qualify(&o->eager->factory,r,j,a,b)||fail(o);
}
bool marvel_stage01_product_room_actors_bind(MarvelStage01ProductRoomActors*o)
{
    if(!o||!live(o,o->room)||o->factory_bound||o->room->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||
       !marvel_stage01_product_camera_runtime_bind(o->camera)||
       !marvel_stage01_product_reset_registry_prepare(&o->refresh,o->room,o->registry))return fail(o);
    o->factory_bound=true;return true;
}
bool marvel_stage01_product_room_actor_init(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    SceneObject*b,MarvelSceneIdentity id)
{
    MarvelStage01ProductRoomActors*o=u;const MarvelStage01TypedActor*a=source_member(o,r,j,b);bool handled=false;
    if(!a||b->initialized||id!=r->storage.receipts[j->emitted_index].actor_id||
       !marvel_stage01_product_camera_runtime_init(o->camera,r,j,b,id,&handled))return fail(o);
    if(handled)return true;
    switch(a->type){
    case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW:
        return o->source->init_basic(o->source->ctx,r,j,b)||fail(o);
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:
        return marvel_stage01_native_cutscene_node_member((MarvelStage01NativeCutsceneNode*)b,r->scene,&r->identities,id)&&
            marvel_stage01_native_cutscene_node_init((MarvelStage01NativeCutsceneNode*)b);
    case MARVEL_COOKED_STAGE_CURVE:
        return marvel_stage01_native_curve_member((MarvelStage01NativeCurve*)b,r->scene,&r->identities,id)&&
            marvel_stage01_native_curve_init((MarvelStage01NativeCurve*)b);
    case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_WAYPOINTS:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:
        return marvel_stage01_room_init_static_role(r,id,marvel_stage01_native_scene_role_base_init,r->scene)||fail(o);
    case MARVEL_COOKED_STAGE_SOUND_TRIGGER:
        return marvel_stage01_room_init_sound_trigger(r,id,marvel_stage01_native_sound_trigger_base_init,r->scene)||fail(o);
    default:return fail(o);
    }
}
static bool needs_visibility(const MarvelStage01TypedActor*a,const SceneObject*b)
{
    if(!a||!b||!b->active)return false;
    switch(a->type){
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:
    case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:case MARVEL_COOKED_STAGE_CAMERA_BLOCK:return false;
    default:return true;}
}
static bool character_type(MarvelCookedStageType t)
{
    return t==MARVEL_COOKED_STAGE_ENEMY||t==MARVEL_COOKED_STAGE_ENEMY_RUSHER||t==MARVEL_COOKED_STAGE_TROOPER_SHIELD||
       t==MARVEL_COOKED_STAGE_BEETLE||t==MARVEL_COOKED_STAGE_BREAKABLE||t==MARVEL_COOKED_STAGE_CUBE_BREAKABLE;
}
static bool basic_type(MarvelCookedStageType t){return t==MARVEL_COOKED_STAGE_BASIC_ANIMATED||t==MARVEL_COOKED_STAGE_BASIC_SHADOW;}
bool marvel_stage01_product_room_actor_qualify_visit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    const SceneObject*b,MarvelStage01SourceActorVisit v,bool*vt)
{
    MarvelStage01ProductRoomActors*o=u;const MarvelStage01TypedActor*a=source_member(o,r,j,b);
    if(!a||!vt||v>MARVEL_SOURCE_ACTOR_VISIBILITY)return fail(o);
    size_t i=j->emitted_index;*vt=false;
    if(v==MARVEL_SOURCE_ACTOR_INIT)return !o->init[i]&&!b->initialized;
    if(!o->init[i]||!b->initialized||b->disposed)return fail(o);
    if(v==MARVEL_SOURCE_ACTOR_RESET){
        if(o->reset[i])return fail(o);
        *vt=!basic_type(a->type)&&a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK;
        return !*vt||(b->vt&&b->vt->reset);
    }
    if(!o->reset[i])return fail(o);
    if(v==MARVEL_SOURCE_ACTOR_POSTRESET){
        if(o->post_reset[i])return fail(o);*vt=character_type(a->type);
        return !*vt||(b->vt&&b->vt->postReset);
    }
    return o->post_reset[i]&&!o->visibility[i];
}
bool marvel_stage01_product_room_actor_visit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    SceneObject*b,MarvelSceneIdentity id,MarvelStage01SourceActorVisit v,bool*handled)
{
    MarvelStage01ProductRoomActors*o=u;const MarvelStage01TypedActor*a=source_member(o,r,j,b);
    if(!a||!handled||id!=r->storage.receipts[j->emitted_index].actor_id||
       !marvel_stage01_product_camera_runtime_visit(o->camera,r,j,b,id,v,handled))return fail(o);
    if(*handled)return true;
    if(v==MARVEL_SOURCE_ACTOR_RESET&&basic_type(a->type)){
        *handled=true;return o->source->reset_basic(o->source->ctx,r,j,b)||fail(o);
    }
    if(v==MARVEL_SOURCE_ACTOR_POSTRESET&&basic_type(a->type)){
        *handled=true;return o->source->post_reset_basic(o->source->ctx,r,j,b)||fail(o);
    }
    if(v==MARVEL_SOURCE_ACTOR_VISIBILITY&&needs_visibility(a,b)){
        *handled=true;return o->source->visibility(o->source->ctx,r,j,b)||fail(o);
    }
    return true;
}
bool marvel_stage01_product_room_actor_empty_visit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    const SceneObject*b,MarvelStage01SourceActorVisit v)
{
    MarvelStage01ProductRoomActors*o=u;const MarvelStage01TypedActor*a=source_member(o,r,j,b);
    if(!a)return fail(o);
    if(v==MARVEL_SOURCE_ACTOR_VISIBILITY)return !needs_visibility(a,b);
    if(v!=MARVEL_SOURCE_ACTOR_POSTRESET)return fail(o);
    /* Exact source class inventory: inherited GameObject2d.PostReset
       literal return for all actual noncharacter/nonblock classes. */
    switch(a->type){
    case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:case MARVEL_COOKED_STAGE_WAYPOINTS:
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:
    case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW:case MARVEL_COOKED_STAGE_CURVE:
    case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:
    case MARVEL_COOKED_STAGE_SOUND_TRIGGER:case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:case MARVEL_COOKED_STAGE_PARTICLE_FX:
    case MARVEL_COOKED_STAGE_ROOM_EXIT:return true;
    default:return false;
    }
}
static bool pending_particle(const MarvelParticleFXNative*p,const Scene*s)
{
    if(!p||!marvel_particle_fx_native_is_live(p)||!p->native.obj.initialized||p->native.obj.disposed||!p->native.systemCount)return false;
    for(size_t i=0;i<p->native.systemCount;++i){const ParticleSystem*x=p->native.systems+i;
      if(x->scene!=s||x->emitterCount||x->particleCount||!x->marvelStartPending||x->marvelSourceFault)return false;}
    return true;
}
static bool verify_physical(MarvelStage01ProductRoomActors*o,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,
    const SceneObject*b,MarvelStage01SourceActorVisit v)
{
    MarvelStage01LiveFactorySlot*f=factory_slot(o,j,(SceneObject*)b);
    if(f){
        if(!f->source_init||!marvel_stage01_live_factory_qualify(&o->eager->factory,o->room,j,a,b))return false;
        switch(f->cls){
        case MARVEL_FACTORY_CHARACTER:{const MarvelStage01LiveCharacter*x=o->eager->factory.characters+f->index;
            return x->initialized&&!x->failed&&(v==MARVEL_SOURCE_ACTOR_INIT||
                (x->reset_done&&x->reset_visits==((o->room->repeated_reset_running||o->room->original_scene_reset_visits==2)?2u:1u)))&&
                (v!=MARVEL_SOURCE_ACTOR_POSTRESET||(x->post_reset_done&&x->post_reset_visit==x->reset_visits));}
        case MARVEL_FACTORY_PICKUP:{const MarvelStage01LivePickup*x=o->eager->factory.pickups+f->index;
            return x->initialized&&!x->failed&&(v==MARVEL_SOURCE_ACTOR_INIT||x->reset_done);}
        case MARVEL_FACTORY_SPAWNER:{const MarvelStage01LiveSpawner*x=o->eager->factory.spawners+f->index;
            return x->initialized&&!x->failed&&(v==MARVEL_SOURCE_ACTOR_INIT||x->reset_done);}
        case MARVEL_FACTORY_PARTICLE:return pending_particle(&o->eager->factory.particles[f->index].native,o->room->scene);
        default:return false;}
    }
    if(basic_type(a->type))return o->source->verify_basic(o->source->ctx,o->room,j,b,v);
    if(a->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK){
        for(size_t i=0;i<o->camera->blocks.count;++i){const MarvelStage01ClassCamBlock*x=o->camera->blocks.blocks+i;
           if(&x->body.obj==b)return x->source==a&&x->init_done&&(v==MARVEL_SOURCE_ACTOR_INIT||x->reset_done)&&
              (v!=MARVEL_SOURCE_ACTOR_POSTRESET||x->post_reset_done);}
        return false;
    }
    if(a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA)
        return b==&o->camera->camera.camera->obj&&marvel_stage01_product_camera_verify(&o->camera->camera,v!=MARVEL_SOURCE_ACTOR_INIT);
    if(a->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER){
        const CutscenePlayer*cp=(const CutscenePlayer*)b;
        if(!cp->sourceClassShell||!cp->sourceClassInitAttempted||!cp->authoredDriver||cp->authoredDriverFailed||cp->authoredResolveCount!=1||
           cp->authoredResetCount!=(v==MARVEL_SOURCE_ACTOR_INIT?0u:((o->room->repeated_reset_running||o->room->original_scene_reset_visits==2)?2u:1u)))return false;
        for(size_t i=0;i<o->cinematics->count;++i){const MarvelStage01ProductCinematicActor*x=o->cinematics->actors+i;
          if(x->driver.controller==cp)return x->driver.resolved&&!x->effects.failed&&!x->casts.failed&&
             (v==MARVEL_SOURCE_ACTOR_INIT||x->original_base_reset);}
        return false;
    }
    switch(a->type){
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:{const MarvelStage01NativeCutsceneNode*x=(const MarvelStage01NativeCutsceneNode*)b;return x->original_init_done&&!x->failed;}
    case MARVEL_COOKED_STAGE_CURVE:{const MarvelStage01NativeCurve*x=(const MarvelStage01NativeCurve*)b;return x->original_init_done&&!x->failed;}
    case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_WAYPOINTS:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:{
        const MarvelStage01NativeSceneRole*x=(const MarvelStage01NativeSceneRole*)b;return x->original_init_done&&!x->failed;}
    case MARVEL_COOKED_STAGE_SOUND_TRIGGER:{const MarvelStage01NativeSoundTrigger*x=(const MarvelStage01NativeSoundTrigger*)b;
        return x->original_init_done&&!x->failed&&x->rigid.constructed&&(v==MARVEL_SOURCE_ACTOR_INIT||(x->body_type==16&&x->body_mask==2&&!x->collide_with_tiles));}
    default:return false;}
}
bool marvel_stage01_product_room_actor_verify_visit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    const SceneObject*b,MarvelStage01SourceActorVisit v)
{
    MarvelStage01ProductRoomActors*o=u;const MarvelStage01TypedActor*a=source_member(o,r,j,b);
    if(!a||!b->initialized||b->disposed||v>MARVEL_SOURCE_ACTOR_VISIBILITY)return fail(o);
    size_t i=j->emitted_index;
    if(v==MARVEL_SOURCE_ACTOR_VISIBILITY){
        if(!o->post_reset[i]||o->visibility[i]||
           (needs_visibility(a,b)&&!o->source->verify_visibility(o->source->ctx,r,j,b)))return fail(o);
        o->visibility[i]=true;++o->visibility_count;return true;
    }
    if(!verify_physical(o,j,a,b,v))return fail(o);
    if(v==MARVEL_SOURCE_ACTOR_RESET&&a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA&&r->repeated_reset_running&&
       !marvel_stage01_product_camera_runtime_rebind_targets(o->camera))return fail(o);
    if(v==MARVEL_SOURCE_ACTOR_INIT){if(o->init[i])return fail(o);o->init[i]=true;++o->init_count;}
    else if(v==MARVEL_SOURCE_ACTOR_RESET){
        if(!o->init[i]||o->reset[i])return fail(o);
        if(!o->reset_count){if(o->reset_registry_generation&&o->reset_registry_generation!=o->registry->generation)return fail(o);
          o->reset_registry_generation=o->registry->generation;}
        if(o->reset_registry_generation!=o->registry->generation)return fail(o);
        o->reset[i]=true;++o->reset_count;if(o->reset_count==412)++o->reset_visits;
    }
    else{if(!o->reset[i]||o->post_reset[i])return fail(o);o->post_reset[i]=true;++o->post_reset_count;}
    return true;
}
bool marvel_stage01_product_room_actor_refresh(void*u,MarvelStage01RoomOwner*r,size_t ordinal,const MarvelStage01TypedActor*a,SceneObject*b,MarvelSceneIdentity id)
{MarvelStage01ProductRoomActors*o=u;return current(o,r)&&marvel_stage01_product_reset_registry_visit(&o->refresh,r,ordinal,a,b,id);}
bool marvel_stage01_product_room_actor_texture(void*u,MarvelStage01RoomOwner*r,size_t ordinal,const MarvelStage01TypedActor*a,MarvelStage01SourceActorVisit v)
{
    MarvelStage01ProductRoomActors*o=u;
    if(!current(o,r)||ordinal>=417||a!=r->plan->catalog->objects+ordinal||!a->is_texture||v>MARVEL_SOURCE_ACTOR_VISIBILITY||
       o->stage_texture[v]>=5||!o->source->texture_visit(o->source->ctx,r,ordinal,a,v))return fail(o);
    ++o->stage_texture[v];return true;
}
bool marvel_stage01_product_room_actor_classify_dynamic(void*u,MarvelStage01RoomOwner*r,SceneObject*b,uint64_t incarnation,bool*out)
{MarvelStage01ProductRoomActors*o=u;return current(o,r)&&o->source->classify_dynamic_visibility(o->source->ctx,r,b,incarnation,out);}
bool marvel_stage01_product_room_actor_dynamic_visibility(void*u,MarvelStage01RoomOwner*r,SceneObject*b,uint64_t incarnation)
{
    MarvelStage01ProductRoomActors*o=u;
    if(!current(o,r)||!o->source->visit_dynamic_visibility(o->source->ctx,r,b,incarnation))return fail(o);
    ++o->dynamic_count;return true;
}
bool marvel_stage01_product_room_actors_verify(MarvelStage01ProductRoomActors*o)
{
    if(!o||!current(o,o->room)||o->init_count!=412||o->reset_count!=412||o->post_reset_count!=412||o->visibility_count!=412||o->reset_visits!=((o->room->repeated_reset_running||o->room->original_scene_reset_visits==2)?2u:1u)||
       o->reset_registry_generation!=o->registry->generation||
       !marvel_stage01_product_reset_registry_complete(&o->refresh)||!marvel_stage01_live_factory_ready(&o->eager->factory)||
       !marvel_stage01_product_camera_runtime_verify(o->camera)||!marvel_stage01_product_cinematics_verify(o->cinematics,true))return false;
    for(size_t i=0;i<4;++i)if(o->stage_texture[i]!=5)return false;
    return true;
}

bool marvel_stage01_product_room_actors_begin_repeat(MarvelStage01ProductRoomActors*o,void*ctx,bool(*owns)(void*,const MarvelStage01RoomOwner*,unsigned))
{
    if(!o||!current(o,o->room)||!o->room->repeated_reset_running||o->room->original_scene_reset_visits!=1||
       o->reset_visits!=1||o->init_count!=412||o->reset_count!=412||o->post_reset_count!=412||o->visibility_count!=412||
       o->reset_registry_generation==o->registry->generation||!ctx||!owns||!owns(ctx,o->room,2))return false;
    for(size_t i=0;i<412;++i)if(!o->init[i]||!o->reset[i]||!o->post_reset[i]||!o->visibility[i])return false;
    for(size_t i=0;i<4;++i)if(o->stage_texture[i]!=5)return false;
    if(!marvel_stage01_product_reset_registry_begin_repeat(&o->refresh,ctx,owns))return fail(o);
    o->first_reset_count=o->reset_count;o->first_post_reset_count=o->post_reset_count;
    o->first_visibility_count=o->visibility_count;o->first_dynamic_count=o->dynamic_count;
    memset(o->reset,0,sizeof o->reset);memset(o->post_reset,0,sizeof o->post_reset);memset(o->visibility,0,sizeof o->visibility);
    o->reset_count=o->post_reset_count=o->visibility_count=o->dynamic_count=0;
    for(size_t i=1;i<4;++i)o->stage_texture[i]=0;
    o->reset_registry_generation=o->registry->generation;return true;
}
