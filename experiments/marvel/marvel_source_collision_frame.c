#include "marvel_source_collision_frame.h"
#include "marvel_source_axis_playfield.h"
#include "marvel_source_gameobject_collision_cache.h"
#include <math.h>
static bool visit(MarvelStage01CommonRuntime*r,Scene*s,const MarvelSourceCollisionFrameOps*o,
    MarvelSourceBodyFramePhase phase,float dt,const Rect*camera)
{
    MarvelSourceCollisionCache*c=r->collision_cache;
    for(size_t i=0;i<c->active.count;i++){
        const MarvelSourceCollisionBodyRef ref=c->active.rows[i];MarvelSourceCollisionBodyState state;
        if(o->observe_body_phase)o->observe_body_phase(o->ctx,phase,&ref);
        if(!marvel_source_collision_cache_read(c,&ref,&state))return false;
        MarvelStage01CommonRuntimeActor*actor=marvel_stage01_common_runtime_collision_actor(r,&ref);
        if(!actor){
            if(!o->external_body_phase||!o->external_body_phase(o->ctx,s,&ref,phase,dt,camera))return false;
            continue;
        }
        MarvelStage01NativeCommonActor*a=actor->common;
        switch(phase){
        case MARVEL_SOURCE_BODY_DISPLACE:
            if(!marvel_stage01_common_actor_tick_body_displacement(a,dt,a->body_is_moved_by_tick))return false;
            break;
        case MARVEL_SOURCE_BODY_CAMERA:
            if(!camera||!marvel_stage01_common_actor_camera_collide(a,*camera))return false;
            break;
        case MARVEL_SOURCE_BODY_PLAYFIELD:
            if(state.mask&1u){
                MarvelSourceAxisResult v=marvel_stage01_common_actor_axis_playfield(a,&r->room->prepared.floor);
                if(v==MARVEL_SOURCE_AXIS_INVALID)return false; /* invalid or actual setter fault: no retry */
                if(v!=MARVEL_SOURCE_AXIS_ACCEPTED&&(!o->full_playfield||!o->full_playfield(o->ctx,s,actor,dt)))return false;
            }
            break;
        case MARVEL_SOURCE_BODY_LINKS:
            if(state.enabled&&actor->linked_body_children_count&&(!o->linked_children||!o->linked_children(o->ctx,actor,dt)))return false;
            break;
        case MARVEL_SOURCE_BODY_FALLTHRU:
            if(!marvel_stage01_common_actor_body_fallthrough_tick(a))return false;
            break;
        case MARVEL_SOURCE_BODY_LINK_OWNER_POSITION:
            if(!(state.mask&1u)&&state.enabled&&a->body_link_parent&&
               !marvel_stage01_common_actor_set_position(a,a->body_position))return false;
            break;
        case MARVEL_SOURCE_BODY_POST:
            if(!marvel_stage01_common_actor_body_post_tick(a,s->map))return false;
            break;
        }
    }
    return true;
}
typedef struct ActualCollisionFrame {MarvelStage01CommonRuntime *runtime;const Scene *scene;const MarvelSourceCollisionFrameOps *ops;} ActualCollisionFrame;
static bool actual_pose(void*u,const MarvelSourceCollisionBodyRef*ref,MarvelSourceBodyCollisionPose*out)
{
    ActualCollisionFrame*f=u;MarvelStage01CommonRuntimeActor*actor=marvel_stage01_common_runtime_collision_actor(f->runtime,ref);
    if(!actor)return f->ops->external_body_pose&&f->ops->external_body_pose(f->ops->ctx,f->scene,ref,out);
    MarvelStage01NativeCommonActor*a=actor->common;
    if(a->body_invalid_quadrant){
        if(!marvel_source_body_collision_quadrant(a->character->box,a->body_position,&a->body_quadrant_x,&a->body_quadrant_y))return false;
        a->body_invalid_quadrant=false;
    }
    *out=(MarvelSourceBodyCollisionPose){a->character->box,a->body_position,a->character->previousPos,a->body_quadrant_x,a->body_quadrant_y};return true;
}
static bool actual_commit(void*u,const MarvelSourceCollisionBodyRef*ref,Vec3 p)
{
    ActualCollisionFrame*f=u;MarvelStage01CommonRuntimeActor*actor=marvel_stage01_common_runtime_collision_actor(f->runtime,ref);
    if(!actor)return f->ops->external_body_commit&&f->ops->external_body_commit(f->ops->ctx,f->scene,ref,p);
    return marvel_stage01_common_actor_set_body_position(actor->common,p)&&marvel_stage01_common_actor_set_position(actor->common,p);
}
static bool actual_contact(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,bool*out)
{
    ActualCollisionFrame*f=u;return f->ops->source_on_collision&&f->ops->source_on_collision(f->ops->ctx,f->scene,a,b,out);
}
static bool actual_solve(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,Vec3*prior,
    Vec3 delta,bool y,bool*solved,Vec3*correction,uint32_t*contacts)
{
    ActualCollisionFrame*f=u;return f->ops->source_solve_collision&&f->ops->source_solve_collision(f->ops->ctx,f->scene,a,b,prior,delta,y,solved,correction,contacts);
}
static bool test_real_bodies(MarvelStage01CommonRuntime*r,Scene*s,const MarvelSourceCollisionFrameOps*ops,float dt)
{
    MarvelSourceCollisionCache*c=r->collision_cache;
    c->body_collision_tests=c->body_collision_count=0;
    MarvelSourceBodyCollisionStats local={0},*stats=ops->body_stats?ops->body_stats:&local;
    *stats=(MarvelSourceBodyCollisionStats){0};
    if(ops->body_collisions){
        /* Override must return actual original TestBodyCollisions counts,
         * not make a nonempty reached contact disappear. */
        if(!ops->body_stats||!ops->body_collisions(ops->ctx,s,c,dt))return false;
    }else{
        ActualCollisionFrame f={r,s,ops};
        const MarvelSourceBodyCollisionOps actual={&f,actual_pose,actual_commit,actual_contact,actual_solve};
        if(!marvel_source_body_collisions(c,&actual,stats))return false;
    }
    c->body_collision_tests=stats->tests;c->body_collision_count=stats->contacts;return true;
}
bool marvel_source_collision_frame_reset(MarvelStage01CommonRuntime*r,Scene*s,uint64_t gen,const MarvelSourceCollisionFrameOps*ops)
{
    MarvelSourceCollisionCache*c=r?r->collision_cache:NULL;
    MarvelSourceGameObjectCollisionCache*g=r?r->gameobject_collision_cache:NULL;
    MarvelCommonContext source;
    if(!r||!r->prepared||r->failed||!r->room||r->room->scene!=s||r->room->room_generation!=gen||
       !s||!s->map||!ops||!c||!g||g->bodies!=c||g->scene!=s||g->room_generation!=gen||
       !r->ops||!r->ops->read_context||!r->ops->read_context(r->ops->ctx,&source)||
       source.active_scene!=s||source.room_generation!=gen)return false;
    if(c->reset_visits==UINT64_MAX||g->reset_visits==UINT64_MAX)return false;
    bool ok=marvel_source_collision_cache_reset_body_lists(c,s,gen)&&
       marvel_source_gameobject_collision_reset_lists(g)&&marvel_source_collision_cache_reset_timing(c,s,gen);
    /* Exact source CollisionManager.Reset IL: only outside Editor calls
     * UpdateBodiesCache followed by TestBodyCollisions. No source
     * Camera, Playfield, Physics.Tick or attack cache update here. */
    if(ok&&!source.editor)ok=marvel_source_collision_cache_update(c,s,gen)&&test_real_bodies(r,s,ops,0.f);
    /* A rejected partial original Reset may not be replayed as a fresh
     * proof. Retire the real source scope or fix the owner and rebuild. */
    if(!ok){c->failed=true;g->failed=true;r->failed=true;}
    return ok;
}
bool marvel_source_collision_frame_tick(MarvelStage01CommonRuntime*r,Scene*s,uint64_t gen,float dt,const MarvelSourceCollisionFrameOps*ops)
{
    MarvelSourceCollisionCache*c=r?r->collision_cache:NULL;
    if(!r||!r->prepared||r->failed||!r->room||r->room->scene!=s||r->room->room_generation!=gen||
       !c||!c->prepared||c->failed||!s||!s->map||!ops||!ops->current_camera_bounds||!isfinite(dt)||dt<0||
       !marvel_source_collision_cache_update(c,s,gen))return false;
    /* Original source CollisionManager.Tick exact phase order. */
    Rect camera;bool enabled;
    if(!visit(r,s,ops,MARVEL_SOURCE_BODY_DISPLACE,dt,NULL)||
       !ops->current_camera_bounds(ops->ctx,s,&enabled,&camera)||
       (enabled&&!visit(r,s,ops,MARVEL_SOURCE_BODY_CAMERA,dt,&camera))||
       !visit(r,s,ops,MARVEL_SOURCE_BODY_PLAYFIELD,dt,NULL)||
       !visit(r,s,ops,MARVEL_SOURCE_BODY_LINKS,dt,NULL))return false;
    /* Original TestBodyCollisions also runs with no objects; direct
     * genuine empty cache has no interaction, otherwise exact live source
     * contact solver and original ordered cache are mandatory. */
    if(!test_real_bodies(r,s,ops,dt))return false;
    return visit(r,s,ops,MARVEL_SOURCE_BODY_PLAYFIELD,dt,NULL)&&
        visit(r,s,ops,MARVEL_SOURCE_BODY_FALLTHRU,dt,NULL)&&
        visit(r,s,ops,MARVEL_SOURCE_BODY_LINK_OWNER_POSITION,dt,NULL)&&
        visit(r,s,ops,MARVEL_SOURCE_BODY_POST,dt,NULL);
}
