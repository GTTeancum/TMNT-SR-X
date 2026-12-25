#include "marvel_stage01_product_actor_frame_router.h"
#include <string.h>
#include "marvel_stage01_product_collision_session.h"
static bool fail(MarvelStage01ProductActorFrameRouter*o)
{if(o){o->failed=true;if(o->room&&o->room->scene)o->room->membership.fault=true;}return false;}
static bool live(const MarvelStage01ProductActorFrameRouter*o,const Scene*s)
{
    return o&&o->prepared&&o->ready&&!o->failed&&o->frame&&o->frame->source==&o->ops&&
       o->frame->room==o->room&&o->room&&o->room->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&
       o->room->selection.original_story_handoff&&o->room->scene==s&&s&&s->started&&
       s->nativeMembership==&o->room->membership&&!s->nativeMembership->fault&&
       o->starting_wave.prepared&&!o->starting_wave.failed&&o->cinematic_frame.ready&&!o->cinematic_frame.failed;
}
static bool context(void*u,const MarvelStage01RoomOwner*r,MarvelStage01FrameContext*out)
{MarvelStage01ProductActorFrameRouter*o=u;return o&&r==o->room&&live(o,r->scene)&&o->other->read_source_context(o->other->ctx,r,out);}
static bool freeze(void*u,Scene*s,float dt,bool*out)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&o->other->tick_source_freeze_frame(o->other->ctx,s,dt,out);}
static bool phase(void*u,Scene*s,MarvelStage01FrameVisit v,float dt)
{
    MarvelStage01ProductActorFrameRouter*o=u;
    if(!live(o,s)||!o->collision||o->collision->room!=o->room||!marvel_stage01_original_frame_phase_current(o->frame,s,v,dt))return fail(o);
    if(v==MARVEL_FRAME_COLLISION_INVALIDATE_AND_BODY_TICK)return marvel_stage01_product_collision_body_tick(o->collision,dt)||fail(o);
    if(v==MARVEL_FRAME_ATTACK_BOX_COLLISION)return marvel_stage01_product_collision_attack_tick(o->collision,dt)||fail(o);
    return o->other->visit_source(o->other->ctx,s,v,dt);
}
static bool member(void*u,const Scene*s,const SceneObject*b,uint64_t id)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&o->other->owns_member(o->other->ctx,s,b,id);}
static bool predicates(void*u,const Scene*s,const SceneObject*b,MarvelStage01ActorFramePredicates*out)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&o->other->predicates(o->other->ctx,s,b,out);}
static bool layer(void*u,Scene*s,const MarvelStage01FrameActorRef**rows,size_t*count)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&o->other->read_original_layer(o->other->ctx,s,rows,count);}
static bool layer_release(void*u,Scene*s,const MarvelStage01FrameActorRef*rows,size_t count)
{MarvelStage01ProductActorFrameRouter*o=u;return o&&o->other&&o->other->release_original_layer(o->other->ctx,s,rows,count);}
static bool logical_member(void*u,const Scene*s,const MarvelStage01FrameActorRef*r,bool*i,bool*a,MarvelStage01ActorFramePredicates*p)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&o->other->read_logical_member(o->other->ctx,s,r,i,a,p);}
static bool logical_actor(void*u,Scene*s,const MarvelStage01FrameActorRef*r,MarvelStage01ActorFrameVisit v,float dt)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&marvel_stage01_original_frame_logical_current(o->frame,s,r,v)&&o->other->logical_actor_visit(o->other->ctx,s,r,v,dt);}
static bool logical_verify(void*u,const Scene*s,const MarvelStage01FrameActorRef*r,MarvelStage01ActorFrameVisit v)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&marvel_stage01_original_frame_logical_current(o->frame,s,r,v)&&o->other->logical_actor_verify(o->other->ctx,s,r,v);}
static bool post_allowed(void*u,const Scene*s)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&o->other->resume_post_allowed(o->other->ctx,s);}
static void fault(void*u)
{MarvelStage01ProductActorFrameRouter*o=u;if(o){fail(o);o->other->fault(o->other->ctx);}}
static bool actor(void*u,Scene*s,SceneObject*b,MarvelStage01ActorFrameVisit v,float dt)
{
    MarvelStage01ProductActorFrameRouter*o=u;
    if(!live(o,s)||!marvel_stage01_original_frame_actor_current(o->frame,s,b,v))return fail(o);
    if(v==MARVEL_ACTOR_FRAME_TICK){
        if(b==&o->starting_wave.block->obj){
            if(!marvel_stage01_original_starting_wave_actor_tick(&o->starting_wave,s,b,dt))return fail(o);
            ++o->completed_first_block_ticks;return true;
        }
        if(b==&o->starting_wave.camera->obj){
            if(!marvel_stage01_original_starting_wave_actor_tick(&o->starting_wave,s,b,dt))return fail(o);
            ++o->completed_source_camera_ticks;return true;
        }
        if(b->kind==OBJ_CUTSCENE){
            if(!marvel_stage01_product_cinematic_actor_tick(&o->cinematic_frame,s,b,v,dt))return fail(o);
            ++o->completed_cinematic_ticks;return true;
        }
    }
    return o->other->actor_visit(o->other->ctx,s,b,v,dt)||fail(o);
}
static bool verify(void*u,const Scene*s,const SceneObject*b,MarvelStage01ActorFrameVisit v)
{
    MarvelStage01ProductActorFrameRouter*o=u;
    if(!live(o,s)||!marvel_stage01_original_frame_actor_current(o->frame,s,b,v))return fail(o);
    if(v==MARVEL_ACTOR_FRAME_TICK){
        uint64_t stamp=o->frame->frames_completed+1;
        if(b==&o->starting_wave.block->obj)return o->starting_wave.last_block==stamp||fail(o);
        if(b==&o->starting_wave.camera->obj)return o->starting_wave.last_camera==stamp||fail(o);
        if(b->kind==OBJ_CUTSCENE){
            size_t n=0;
            for(size_t i=0;i<o->cinematics->count;++i){
                const MarvelStage01ProductCinematicActor*a=o->cinematics->actors+i;
                if(a->driver.controller&&b==&a->driver.controller->proxy.obj){
                    if(a->driver.controller->authoredDriverFailed||o->cinematic_stamps[i]!=stamp)return fail(o);
                    ++n;
                }
            }
            return n==1||fail(o);
        }
    }
    return o->other->actor_verify(o->other->ctx,s,b,v)||fail(o);
}
bool marvel_stage01_product_actor_frame_router_prepare(MarvelStage01ProductActorFrameRouter*o,MarvelStage01RoomOwner*r,
    MarvelStage01OriginalFrameOwner*frame,const MarvelStage01OriginalFrameOps*actual)
{
    if(!o||o->prepared||!r||r->failed||r->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF||!frame||frame->configured||
       !actual||!actual->ctx||!actual->read_source_context||!actual->tick_source_freeze_frame||!actual->visit_source||
       !actual->owns_member||!actual->predicates||!actual->actor_visit||!actual->actor_verify||!actual->read_original_layer||!actual->release_original_layer||!actual->read_logical_member||!actual->logical_actor_visit||!actual->logical_actor_verify||!actual->resume_post_allowed||!actual->fault)return false;
    o->room=r;o->frame=frame;o->other=actual;o->ops=(MarvelStage01OriginalFrameOps){.ctx=o,.read_source_context=context,
       .tick_source_freeze_frame=freeze,.visit_source=phase,.owns_member=member,.predicates=predicates,.actor_visit=actor,
       .actor_verify=verify,.read_original_layer=layer,.release_original_layer=layer_release,.read_logical_member=logical_member,.logical_actor_visit=logical_actor,.logical_actor_verify=logical_verify,.resume_post_allowed=post_allowed,.fault=fault};o->prepared=true;return true;
}
const MarvelStage01OriginalFrameOps*marvel_stage01_product_actor_frame_router_ops(const MarvelStage01ProductActorFrameRouter*o)
{return o&&o->prepared&&!o->failed?&o->ops:NULL;}
bool marvel_stage01_product_actor_frame_router_ready(MarvelStage01ProductActorFrameRouter*o,MarvelStage01ClassCamBlocks*b,
    MarvelStage01ProductCinematicOwner*c,MarvelStage01OriginalWaveOwner*w,const MarvelStage01OriginalStartingWaveOps*ops)
{
    if(!o||!o->prepared||o->ready||o->failed||!o->collision||o->collision->room!=o->room||!o->collision->reset_done||!b||b->proof||b->room!=o->room||
       !marvel_stage01_product_camblocks_verify(b,true)||!c||c->room!=o->room||!w||w->room!=o->room||
       o->frame->source!=&o->ops||o->frame->wave!=w||o->frame->room!=o->room)return fail(o);
    if(!marvel_stage01_product_cinematic_frame_prepare(&o->cinematic_frame,c,o->frame,o->cinematic_stamps,30)||
       !marvel_stage01_original_starting_wave_prepare(&o->starting_wave,o->frame,w,ops))return fail(o);
    bool found=false;
    for(size_t i=0;i<b->count;++i)if(&b->blocks[i].body==o->starting_wave.block){if(found||!b->blocks[i].post_reset_done)return fail(o);found=true;}
    if(!found)return fail(o);
    o->blocks=b;o->cinematics=c;o->ready=true;return true;
}
bool marvel_stage01_product_actor_frame_should_count_cinematic(void*u,Scene*s,SceneObject*b,bool*out)
{MarvelStage01ProductActorFrameRouter*o=u;return live(o,s)&&marvel_stage01_product_cinematic_should_count(&o->cinematic_frame,s,b,out);}
