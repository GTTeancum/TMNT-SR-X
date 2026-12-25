#include "marvel_stage01_product_collision_session.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductCollisionSession*o){if(o)o->failed=true;return false;}
static bool prepared(const MarvelStage01ProductCollisionSession*o)
{
    return o&&o->prepared&&!o->failed&&o->room&&!o->room->failed&&o->room->phase>=MARVEL_STAGE01_ROOM_STAGED&&
       o->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&o->room->scene_id&&o->room->selection.original_story_handoff&&
       o->registry&&o->registry->room==o->room&&!o->registry->class_proof&&o->common&&o->common->room==o->room&&!o->common->class_only&&
       o->common->common.gameobject_collision_cache==&o->logical.cache&&o->common->common.collision_cache==&o->bodies.cache&&
       o->room->scene&&o->room->scene->nativeMembership==&o->room->membership&&
       o->room->membership.originalInvalidationOps==&o->logical.native&&!o->room->membership.fault&&
       o->sound&&o->sound->body_lifecycle==&o->triggers.lifecycle;
}
static bool current(const MarvelStage01ProductCollisionSession*o,const Scene*s)
{
    MarvelCommonContext c;
    return prepared(o)&&o->room->scene==s&&marvel_stage01_product_common_read_context(o->common,&c)&&!c.editor&&
       !c.network_connected&&c.active_scene==s&&c.room_generation==o->room->room_generation&&
       marvel_stage01_source_registry_active_scene(o->registry,s);
}
static bool dynamic_life(void*u,const SceneObject*b,uint64_t*out)
{
    MarvelStage01ProductCollisionSession*o=u;
    if(!prepared(o)||!b||!out)return false;
    if(b->kind==OBJ_PLAYER||b->kind==OBJ_ENEMY||b->kind==OBJ_BREAKABLE){
        MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&o->common->common,(const Character*)b);
        if(!a||!a->common||!a->allocation_generation||!marvel_stage01_common_actor_is_live(a->common)||
           !(a->hero||(a->eager&&a->eager->pool_allocated)))return false;
        *out=a->allocation_generation;return true;
    }
    return o->source->read_dynamic_allocation(o->source->ctx,b,out)&&*out;
}
static bool row(const MarvelStage01ProductCollisionSession*o,const MarvelSourceGameObjectRef*r,const MarvelStage01SourceRegistryRow**out)
{
    if(!o||!r||!out||!r->physical||r->texture||!r->lifetime||r->room_generation!=o->room->room_generation)return false;
    const MarvelStage01SourceRegistryRow*v=NULL;
    if(marvel_stage01_source_registry_find_body(o->registry,r->physical,&v)&&v&&!v->pending&&v->member_id){
        if(v->external||v->pooled){uint64_t life;if(!dynamic_life((void*)o,r->physical,&life)||life!=r->lifetime)return false;}
        else{uint64_t life=0;if(!sceneNativeMembershipRead(o->room->scene->nativeMembership,o->room->scene,r->physical,&life)||life!=r->lifetime)return false;}
        *out=v;return true;
    }
    /* Original pending logical GameObject invalidation can survive
       physical withdrawal. Live source allocation (not guessed pointer)
       or actual inserted layer overlay must independently be proved. */
    uint64_t life=0;
    if(!o->source->read_dynamic_allocation(o->source->ctx,r->physical,&life)||life!=r->lifetime)return false;
    if(r->physical->index>=0&&!o->source->owns_inserted_overlay(o->source->ctx,r))return false;
    *out=NULL;return true;
}
static bool physical(void*u,const MarvelSourceGameObjectRef*r,MarvelSourceGameObjectState*out)
{
    MarvelStage01ProductCollisionSession*o=u;const MarvelStage01SourceRegistryRow*v=NULL;
    if(!o||!current(o,o->room->scene)||!r||!out||!row(o,r,&v))return false;
    SceneObject*b=r->physical;MarvelSourceGameObjectState x={.active=b->active,.is_player=b->kind==OBJ_PLAYER};
    if(!o->source->read_original_object_flags(o->source->ctx,r,&x.authority,&x.local_players_authoritative,&x.has_dynamic_boxes))return false;
    if(b->kind==OBJ_PLAYER||b->kind==OBJ_ENEMY||b->kind==OBJ_BREAKABLE){
        MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&o->common->common,(Character*)b);
        if(!a||!a->common||!marvel_stage01_common_actor_is_live(a->common)||!a->allocation_generation)return false;
        x.has_body=a->common->body_present;
        if(x.has_body)x.body=(MarvelSourceCollisionBodyRef){a->common,b,a->allocation_generation};
    }else if(b->kind==OBJ_PICKUP){
        for(size_t i=0;i<o->bodies.pickup_count;++i){
            const MarvelStage01PickupCollisionEntry*p=o->bodies.pickup+i;
            if(p->pickup&&&p->pickup->native.obj==b){
               if(x.has_body||!p->prepared||!p->body||!p->allocation||!p->pickup->body_present)return false;
               x.has_body=true;x.body=(MarvelSourceCollisionBodyRef){p->body,b,p->allocation};
            }
        }
        if(!x.has_body)return false;
    }else if(b->kind==OBJ_MARVEL_SOUND_TRIGGER){
        for(size_t i=0;i<o->triggers.count;++i){
            MarvelStage01NativeSoundTrigger*t=o->triggers.rows[i];
            if(t&&&t->obj==b){
               if(x.has_body||!t->rigid.constructed||!t->rigid.allocation)return false;
               x.has_body=true;x.body=(MarvelSourceCollisionBodyRef){&t->rigid,b,t->rigid.allocation};
            }
        }
        if(!x.has_body)return false;
    }else if(v&&v->source){
        switch(v->source->type){
        case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:
        case MARVEL_COOKED_STAGE_CAMERA_BLOCK:case MARVEL_COOKED_STAGE_CUTSCENE_NODE:
        case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:
        case MARVEL_COOKED_STAGE_WAYPOINTS:case MARVEL_COOKED_STAGE_CURVE:
        case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW:
        case MARVEL_COOKED_STAGE_PARTICLE_FX:case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:break;
        default:return false;}
    }else if(b->kind!=OBJ_PARTICLEFX&&b->kind!=OBJ_FX&&
            !o->source->owns_inserted_overlay(o->source->ctx,r))return false;
    *out=x;return true;
}
static bool texture_active(void*u,const MarvelSourceGameObjectRef*r,bool*active,bool*authority)
{
    MarvelStage01ProductCollisionSession*o=u;
    if(!o||!current(o,o->room->scene)||!r||r->physical||!r->texture||r->texture_ordinal>=417||
       r->texture!=o->room->plan->catalog->objects+r->texture_ordinal||!r->texture->is_texture||!active||!authority||
       !o->registry->owns_static_texture(o->registry->texture_ctx,o->room,r->texture_ordinal,r->texture))return false;
    bool local,dynamic;
    if(!o->source->read_original_object_flags(o->source->ctx,r,authority,&local,&dynamic)||dynamic)return false;
    return o->source->read_texture_active(o->source->ctx,r,active);
}
static bool default_type(void*u,const MarvelSourceGameObjectRef*r,bool attack,uint32_t*out)
{
    MarvelStage01ProductCollisionSession*o=u;
    if(!o||!current(o,o->room->scene)||!r||!out)return false;
    if(r->texture){bool a,b;if(!texture_active(o,r,&a,&b))return false;*out=0;return true;}
    return o->source->default_type(o->source->ctx,r,attack,out);
}
static bool box_count(void*u,const MarvelSourceGameObjectRef*r,bool attack,size_t*out)
{
    MarvelStage01ProductCollisionSession*o=u;
    if(!o||!current(o,o->room->scene)||!r||!out)return false;
    if(r->texture){bool a,b;if(!texture_active(o,r,&a,&b))return false;*out=0;return true;}
    return o->source->box_count(o->source->ctx,r,attack,out);
}
static bool box_type(void*u,const MarvelSourceGameObjectRef*r,bool attack,size_t i,uint32_t*out)
{MarvelStage01ProductCollisionSession*o=u;return o&&current(o,o->room->scene)&&r&&!r->texture&&o->source->box_type(o->source->ctx,r,attack,i,out);}
static bool box_empty(void*u,const MarvelSourceGameObjectRef*r,bool attack,size_t i,bool original_true,bool*out)
{MarvelStage01ProductCollisionSession*o=u;return o&&current(o,o->room->scene)&&r&&!r->texture&&o->source->box_empty(o->source->ctx,r,attack,i,original_true,out);}
static bool direct_message(void*u,Scene*s,SceneObject*from,SceneObject*to,int32_t id)
{
    MarvelStage01ProductCollisionSession*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    return current(o,s)&&from&&from->kind==OBJ_MARVEL_SOUND_TRIGGER&&to&&to->initialized&&!to->disposed&&id==11&&
       marvel_stage01_source_registry_find_body(o->registry,from,&r)&&r&&r->source&&r->source->type==MARVEL_COOKED_STAGE_SOUND_TRIGGER&&
       o->source->send_original_to(o->source->ctx,s,from,to,id);
}
static bool camera_bounds(void*u,const Scene*s,bool*out,Rect*box)
{
    MarvelStage01ProductCollisionSession*o=u;Rect screen;bool permit,force;
    if(!current(o,s)||!out||!box||!o->camera->targets_bound||
       !marvel_stage01_product_camera_collision_bounds(&o->camera->targets,s,&screen,box,&permit,&force))return false;
    *out=permit&&!s->camera->takenOver;return true;
}
static bool body_pose(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyCollisionPose*out)
{MarvelStage01ProductCollisionSession*o=u;return current(o,s)&&marvel_stage01_collision_domain_pickup_pose(&o->bodies,s,r,out);}
static bool body_commit(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*r,Vec3 v)
{MarvelStage01ProductCollisionSession*o=u;return current(o,s)&&marvel_stage01_collision_domain_pickup_commit(&o->bodies,s,r,v);}
static bool body_phase(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyFramePhase p,float dt,const Rect*b)
{MarvelStage01ProductCollisionSession*o=u;return current(o,s)&&marvel_stage01_collision_domain_pickup_phase(&o->bodies,s,r,p,dt,b);}
static bool body_collision(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,bool*out)
{MarvelStage01ProductCollisionSession*o=u;return current(o,s)&&marvel_stage01_collision_domain_on_collision(&o->bodies,s,a,b,out);}
static bool body_solve(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,
    Vec3*p,Vec3 d,bool y,bool*out,Vec3*correction,uint32_t*contacts)
{MarvelStage01ProductCollisionSession*o=u;return current(o,s)&&marvel_stage01_collision_domain_solve_collision(&o->bodies,s,a,b,p,d,y,out,correction,contacts);}
static bool full_playfield(void*u,const Scene*s,MarvelStage01CommonRuntimeActor*a,float dt)
{MarvelStage01ProductCollisionSession*o=u;return current(o,s)&&o->source->full_playfield&&o->source->full_playfield(o->source->ctx,s,a,dt);}
static bool links(void*u,MarvelStage01CommonRuntimeActor*a,float dt)
{MarvelStage01ProductCollisionSession*o=u;return current(o,o->room->scene)&&o->source->linked_children&&o->source->linked_children(o->source->ctx,a,dt);}
bool marvel_stage01_product_collision_prepare(MarvelStage01ProductCollisionSession*o,MarvelStage01RoomOwner*r,MarvelStage01SourceRegistry*reg,
    MarvelStage01ProductCommonOwner*c,MarvelStage01PickupEagerRuntime*p,MarvelStage01ProductCameraRuntime*camera,MarvelStage01SoundOps*sound,
    const MarvelStage01ProductCollisionSourceOps*src,const MarvelStage01CollisionDomainHooks*hooks,uint64_t*serial)
{
    if(!o||o->prepared||!r||r->phase!=MARVEL_STAGE01_ROOM_STAGED||!reg||reg->room!=r||reg->class_proof||
       !c||c->room!=r||c->class_only||!p||p->room!=r||p->scope||!camera||camera->room!=r||!sound||
       sound!=r->storage.sound_ops||sound->body_lifecycle!=&o->triggers.lifecycle||!serial||!src||!src->ctx||
       !src->read_dynamic_allocation||!src->read_original_object_flags||!src->owns_inserted_overlay||!src->read_texture_active||!src->default_type||
       !src->box_count||!src->box_type||!src->box_empty||!src->send_original_to||!src->test_original_attack_contacts||
       c->common.capacity>SIZE_MAX-12)return false;
    o->room=r;o->registry=reg;o->common=c;o->pickup=p;o->camera=camera;o->sound=sound;o->source=src;o->serial=serial;
    o->logical_ops=(MarvelSourceGameObjectCacheOps){.ctx=o,.read_actual_allocation_lifetime=dynamic_life,.read_physical=physical,
       .read_texture_active_authority=texture_active,.default_type=default_type,.box_count=box_count,.box_type=box_type,.box_empty=box_empty};
    if(!marvel_stage01_logical_invalidation_prepare(&o->logical,c,reg,&o->logical_ops,reg->capacity)||
       !marvel_stage01_collision_domain_prepare(&o->bodies,&c->common,p,c->common.capacity+12,hooks)||
       !marvel_stage01_pickup_eager_bind_collision_domain(p,&o->bodies)||
       !marvel_stage01_sound_trigger_body_prepare(&o->triggers,c,reg,&o->bodies,serial,o,direct_message))return fail(o);
    o->frame=(MarvelSourceCollisionFrameOps){.ctx=o,.current_camera_bounds=camera_bounds,.external_body_pose=body_pose,.external_body_commit=body_commit,
       .external_body_phase=body_phase,.source_on_collision=body_collision,.source_solve_collision=body_solve,.full_playfield=full_playfield,
       .linked_children=links,.body_stats=&o->stats};
    o->prepared=true;return prepared(o)||fail(o);
}
static bool owns_overlay(void*u,const MarvelStage01SourceRegistry*r,const ColorOverlay*n,uint64_t a)
{MarvelStage01ProductCollisionSession*o=u;return prepared(o)&&r==o->registry&&o->overlay_registry&&
    marvel_stage01_logical_overlay_owns_registered(o->overlay_registry,r,n,a);}
static bool overlay_active_authority(void*u,const MarvelStage01SourceRegistry*r,const ColorOverlay*n,uint64_t a,bool*active,bool*authority)
{
    MarvelStage01ProductCollisionSession*o=u;
    MarvelSourceGameObjectRef v={.overlay=(ColorOverlay*)n,.lifetime=a,.room_generation=r->room->room_generation};
    bool local=false,dynamic=false;
    return owns_overlay(u,r,n,a)&&active&&authority&&
       marvel_stage01_logical_overlay_read_active(o->overlay_registry,r->room,a,active)&&
       o->source->read_original_object_flags(o->source->ctx,&v,authority,&local,&dynamic)&&!dynamic;
}
bool marvel_stage01_product_collision_bind_overlays(MarvelStage01ProductCollisionSession*o,MarvelStage01LogicalOverlayRegistry*logical)
{
    if(!prepared(o)||o->overlay_registry||!logical||logical->registry!=o->registry||!logical->prepared||logical->failed)return false;
    o->overlay_registry=logical;o->overlay_ops=(MarvelSourceOverlayCollisionOps){o,owns_overlay,overlay_active_authority};
    return marvel_source_gameobject_collision_bind_overlays(&o->logical.cache,&o->overlay_ops)||fail(o);
}
bool marvel_stage01_product_collision_overlay(void*u,const MarvelStage01RoomOwner*r,uint64_t a,const ColorOverlay*n)
{
    MarvelStage01ProductCollisionSession*o=u;bool disable;
    return o&&r==o->room&&current(o,r->scene)&&owns_overlay(o,o->registry,n,a)&&
       marvel_stage01_product_common_read_disable_invalidation(o->common,&disable)&&
       marvel_source_gameobject_invalidate_overlay(&o->logical.cache,(ColorOverlay*)n,a,disable);
}
bool marvel_stage01_product_collision_texture(void*u,const MarvelStage01RoomOwner*r,size_t ordinal)
{MarvelStage01ProductCollisionSession*o=u;return o&&r==o->room&&current(o,r->scene)&&marvel_stage01_logical_invalidation_texture_original(&o->logical,ordinal);}
static bool equal_ref(MarvelSourceCollisionBodyRef a,MarvelSourceCollisionBodyRef b)
{return a.actual_body==b.actual_body&&a.object==b.object&&a.allocation==b.allocation;}
static bool pending_body(MarvelStage01ProductCollisionSession*o,MarvelSourceCollisionBodyRef r)
{
    const MarvelSourceCollisionList*l=&o->bodies.cache.invalidated;size_t hits=0;MarvelSourceCollisionBodyState state;
    for(size_t i=0;i<l->count;++i)if(equal_ref(l->rows[i],r))++hits;
    if(hits!=1||!marvel_source_collision_cache_read(&o->bodies.cache,&r,&state)||state.owner_scene!=o->room->scene)return false;
    ++o->body_count;if(state.enabled){++o->active_count;if(state.mask)++o->need_test_count;}return true;
}
bool marvel_stage01_product_collision_reset_visit(MarvelStage01ProductCollisionSession*o,void*ctx,
   bool(*owns)(void*,const Scene*,uint64_t,uint64_t))
{
    const bool again=o&&o->room&&o->room->repeated_reset_running;
    const uint64_t visit=again?2u:1u;
    if(!o||!current(o,o->room->scene)||o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||o->reset_done!=again||!ctx||!owns||
       o->reset_visits!=visit-1||!owns(ctx,o->room->scene,o->room->room_generation,visit)||
       !marvel_stage01_source_registry_ready(o->registry)||o->logical.cache.reset_only||!o->overlay_registry||o->logical.texture_visits!=5u*visit||
       o->bodies.pickup_count!=9||o->triggers.count!=3||o->bodies.cache.reset_visits!=visit-1||
       (!again&&(o->bodies.cache.update_visits||o->bodies.cache.active.count||o->bodies.cache.need_test.count))||
       (again&&(!o->original_reset.prepared||o->original_reset.source_ctx!=ctx||o->original_reset.owns_reached_reset!=owns)))return fail(o);
    const MarvelSourceGameObjectList*l=&o->logical.cache.invalidated;
    /* All actual authored + currently registered native source births
       must have exact pending original GameObject invalidation. Real
       separately inserted source layer overlays are separately proved. */
    for(size_t i=0;i<o->registry->count;++i){
        const MarvelStage01SourceRegistryRow*r=o->registry->rows+i;size_t hits=0;
        for(size_t j=0;j<l->count;++j){const MarvelSourceGameObjectRef*v=l->rows+j;
           if((r->texture&&v->texture==r->source&&!v->physical)||(!r->texture&&r->body&&v->physical==r->body&&!v->texture))++hits;}
        if(hits!=1)return fail(o);
    }
    size_t overlay_count=0;
    for(size_t i=0;i<l->count;++i){const MarvelSourceGameObjectRef*v=l->rows+i;bool known=false;
        if(v->overlay){
            if(v->physical||v->texture||!owns_overlay(o,o->registry,v->overlay,v->lifetime))return fail(o);
            ++overlay_count;continue;
        }
        for(size_t j=0;j<o->registry->count;++j){const MarvelStage01SourceRegistryRow*r=o->registry->rows+j;
          if((r->texture&&v->texture==r->source)||(!r->texture&&r->body&&v->physical==r->body)){known=true;break;}}
        if(!known&&!o->source->owns_inserted_overlay(o->source->ctx,v)){
          uint64_t life=0;
          if(!again||!v->physical||v->texture||!dynamic_life(o,v->physical,&life)||life!=v->lifetime)return fail(o);
        }
    }
    if(overlay_count!=2)return fail(o);
    o->logical_pending=l->count;o->body_count=o->active_count=o->need_test_count=0;
    MarvelStage01CommonRuntime*c=&o->common->common;
    for(size_t i=0;i<c->capacity;++i){
        MarvelStage01CommonRuntimeActor*a=c->actors+i;
        if(!a->registered||!a->character||!a->common||!a->common->body_present||a->character->scene!=o->room->scene)continue;
        if(!pending_body(o,(MarvelSourceCollisionBodyRef){a->common,&a->character->obj,a->allocation_generation}))return fail(o);
    }
    for(size_t i=0;i<o->bodies.pickup_count;++i){
        MarvelStage01PickupCollisionEntry*p=o->bodies.pickup+i;
        if(!p->prepared||!p->pickup||!pending_body(o,(MarvelSourceCollisionBodyRef){p->body,&p->pickup->native.obj,p->allocation}))return fail(o);
    }
    for(size_t i=0;i<o->triggers.count;++i){
        MarvelStage01NativeSoundTrigger*t=o->triggers.rows[i];
        if(!t||!pending_body(o,(MarvelSourceCollisionBodyRef){&t->rigid,&t->obj,t->rigid.allocation}))return fail(o);
    }
    MarvelSourceCollisionCache*b=&o->bodies.cache;
    if(o->body_count<236||(!again&&b->invalidated.count!=o->body_count)||
       (!again&&!marvel_stage01_collision_reset_prepare(&o->original_reset,c,o->room->scene,o->room->room_generation,&o->frame,ctx,owns))||
       !marvel_stage01_collision_reset_visit(&o->original_reset,o->room->scene,o->room->room_generation,visit,&o->reset_receipt)||
       b->reset_visits!=visit||o->logical.cache.reset_visits!=visit||
       !o->reset_receipt.completed||o->reset_receipt.tests!=o->stats.tests||o->reset_receipt.contacts!=o->stats.contacts||
       (!again&&(b->update_visits!=1||b->invalidated.count||b->active.count!=o->active_count||
        b->need_test.count!=o->need_test_count||o->logical.cache.update_visits||o->logical.cache.invalidated.count!=o->logical_pending)))return fail(o);
    o->active_count=o->reset_receipt.active;o->need_test_count=o->reset_receipt.need_test;
    o->reset_generation=o->room->room_generation;o->reset_done=true;++o->reset_visits;return true;
}
bool marvel_stage01_product_collision_body_tick(MarvelStage01ProductCollisionSession*o,float dt)
{
    if(!o||!current(o,o->room->scene)||o->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||!o->reset_done||o->reset_visits!=2||
       o->reset_generation!=o->room->room_generation||!isfinite(dt)||dt<0||
       !marvel_source_collision_frame_tick(&o->common->common,o->room->scene,o->room->room_generation,dt,&o->frame))return fail(o);
    ++o->tick_visits;return true;
}
bool marvel_stage01_product_collision_attack_tick(MarvelStage01ProductCollisionSession*o,float dt)
{
    if(!o||!current(o,o->room->scene)||o->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||!o->reset_done||o->reset_visits!=2||
       o->attack_visits>=o->tick_visits||!isfinite(dt)||dt<0||!marvel_source_gameobject_update_attack_cache(&o->logical.cache)||
       !o->source->test_original_attack_contacts(o->source->ctx,o->room->scene,&o->logical.cache,dt))return fail(o);
    ++o->attack_visits;return true;
}
