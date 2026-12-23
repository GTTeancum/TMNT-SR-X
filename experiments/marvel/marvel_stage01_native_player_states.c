#include "marvel_stage01_native_player_states.h"
#include <math.h>

static bool live(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o)
{
    return p && s && o && o->owns_live_body && p->c.scene==s &&
        p->c.obj.kind==OBJ_PLAYER && !p->c.obj.disposed && o->owns_live_body(o->ctx,p,s);
}
static bool body_enabled(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o,bool enabled)
{
    return live(p,s,o) && o->set_body_enabled && o->set_body_enabled(o->ctx,p,enabled) &&
        live(p,s,o) && p->c.bodyEnabled==enabled;
}
static bool explicit_invalidation(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o)
{
    return live(p,s,o) && o->invalidate_game_object && o->invalidate_rigid_body &&
        o->invalidate_game_object(o->ctx,p) && live(p,s,o) &&
        o->invalidate_rigid_body(o->ctx,p) && live(p,s,o);
}
static bool enabled_and_invalidate(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o,bool enabled)
{
    return body_enabled(p,s,o,enabled) && explicit_invalidation(p,s,o);
}
static bool request(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o,uint8_t state)
{
    return live(p,s,o) && o->request_source_state &&
        o->request_source_state(o->ctx,p,state) && live(p,s,o);
}
static bool authority(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o,bool *out)
{
    return out && live(p,s,o) && o->read_authority &&
        o->read_authority(o->ctx,p,out) && live(p,s,o);
}
static bool player_info(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o,
                        MarvelSceneIdentity *out)
{
    return out && live(p,s,o) && o->read_player_info &&
        o->read_player_info(o->ctx,p,out) && live(p,s,o);
}
bool marvel_stage01_native_select_start_state(Player *p,Scene *s,const MarvelStage01NativePlayerStateOps *o)
{
    bool editor=false;
    MarvelSceneIdentity seat=0;
    if (!live(p,s,o) || !o->read_editor || !o->read_editor(o->ctx,&editor) || !live(p,s,o))
        return false;
    if (editor) return request(p,s,o,MARVEL_NATIVE_SOURCE_IDLE);
    if (!player_info(p,s,o,&seat)) return false;
    if (!seat) return request(p,s,o,MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO);
    return request(p,s,o,p->currentCutscene ? MARVEL_NATIVE_SOURCE_CUTSCENE :
                                               MARVEL_NATIVE_SOURCE_IDLE);
}
bool marvel_stage01_native_cutscene_collisions(Player *p,Scene *s,
    const MarvelStage01NativePlayerStateOps *o,bool enabled)
{
    if (!live(p,s,o)) return false;
    p->cutsceneCollisionsEnabled=enabled;
    return p->c.state!=MARVEL_NATIVE_SOURCE_CUTSCENE ||
        p->c.bodyEnabled==enabled || enabled_and_invalidate(p,s,o,enabled);
}
bool marvel_stage01_native_player_wait_state(Player *p,Scene *s,
    const MarvelStage01NativePlayerStateOps *o,int step,float dt)
{
    (void)dt;
    if (!live(p,s,o) || p->c.state!=MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO)
        return false;
    switch(step) {
    case STEP_CONSTRUCTOR:
        return body_enabled(p,s,o,false);
    case STEP_TICK: {
        MarvelSceneIdentity seat=0;
        bool auth=false;
        if (!player_info(p,s,o,&seat)) return false;
        if (!seat) return true;
        if (!authority(p,s,o,&auth)) return false;
        return !auth || marvel_stage01_native_select_start_state(p,s,o);
    }
    case STEP_DESTRUCTOR:
        return p->c.nextState==MARVEL_NATIVE_SOURCE_CUTSCENE ||
               enabled_and_invalidate(p,s,o,true);
    case STEP_POSTTICK: return true; /* source method has no effect */
    default: return false;
    }
}
bool marvel_stage01_native_player_cutscene_state(Player *p,Scene *s,
    const MarvelStage01NativePlayerStateOps *o,int step,float dt)
{
    if (!live(p,s,o) || p->c.state!=MARVEL_NATIVE_SOURCE_CUTSCENE)
        return false;
    switch(step) {
    case STEP_CONSTRUCTOR: {
        bool auth=false;
        if (!authority(p,s,o,&auth)) return false;
        if (!auth && (!o->detect_original_cutscene_lock ||
            !o->detect_original_cutscene_lock(o->ctx,p) || !live(p,s,o))) return false;
        if (!enabled_and_invalidate(p,s,o,p->cutsceneCollisionsEnabled) ||
            !p->c.cls || !isfinite(p->c.cls->gravityAcceleration) ||
            !isfinite(p->c.cls->gravityMaxSpeed)) return false;
        /* Actual DamageTaker.CanBeHurt setter is plain storage. Source
         * Player gravity override only applies to air-grab states,
         * not state 1: ordinary current GameSettings native class inputs. */
        p->c.canBeHurt=false;
        p->c.accel=(Vec3){0,0,p->c.cls->gravityAcceleration};
        p->c.maxSpeed=(Vec3){0,0,p->c.cls->gravityMaxSpeed};
        p->c.speed=p->c.maxSpeed;
        p->c.localTimer=.1f;
        if (!o->play_original_idle || !o->play_original_idle(o->ctx,p) ||
            !live(p,s,o) || !authority(p,s,o,&auth))
            return false;
        return !auth || (o->set_force_network_sync &&
            o->set_force_network_sync(o->ctx,p,true) && live(p,s,o));
    }
    case STEP_TICK:
        if (!isfinite(dt) || dt<0.f) return false;
        if (p->c.bodyEnabled!=p->cutsceneCollisionsEnabled &&
            !enabled_and_invalidate(p,s,o,p->cutsceneCollisionsEnabled)) return false;
        if (p->currentCutscene) {
            p->c.localTimer=.1f;
            return true;
        }
        p->c.localTimer-=dt;
        return !(p->c.localTimer<=0.f) || request(p,s,o,MARVEL_NATIVE_SOURCE_IDLE); /* ordered expiry */
    case STEP_DESTRUCTOR:
        if (p->c.nextState==p->c.state) return true;
        /* Actual setter may itself reenable + invalidate. Then the
         * original destructor unconditionally calls Enabled and the
         * explicit pair again. Do not deduplicate repeated operations. */
        if (!marvel_stage01_native_cutscene_collisions(p,s,o,true) ||
            !enabled_and_invalidate(p,s,o,true)) return false;
        p->currentCutscene=NULL;
        p->c.canBeHurt=true;
        return true;
    case STEP_POSTTICK: return true; /* original no-effect step */
    default: return false;
    }
}
