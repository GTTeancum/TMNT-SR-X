#include "marvel_source_collision_frame.h"
#include <math.h>
static bool visit(MarvelStage01CommonRuntime*r,Scene*s,const MarvelSourceCollisionFrameOps*o,
    MarvelSourceBodyFramePhase phase,float dt,const Rect*camera)
{
    MarvelSourceCollisionCache*c=r->collision_cache;
    for(size_t i=0;i<c->active.count;i++){
        const MarvelSourceCollisionBodyRef ref=c->active.rows[i];MarvelSourceCollisionBodyState state;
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
            if((state.mask&1u)&&!marvel_stage01_common_actor_flat_playfield(a,s->map)){
                if(!o->full_playfield||!o->full_playfield(o->ctx,s,actor,dt))return false;}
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
    if(c->need_test.count&&(!ops->body_collisions||!ops->body_collisions(ops->ctx,s,c,dt)))return false;
    return visit(r,s,ops,MARVEL_SOURCE_BODY_PLAYFIELD,dt,NULL)&&
        visit(r,s,ops,MARVEL_SOURCE_BODY_FALLTHRU,dt,NULL)&&
        visit(r,s,ops,MARVEL_SOURCE_BODY_LINK_OWNER_POSITION,dt,NULL)&&
        visit(r,s,ops,MARVEL_SOURCE_BODY_POST,dt,NULL);
}
