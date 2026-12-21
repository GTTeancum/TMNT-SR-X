#ifndef MARVEL_TEAM_SPECIAL_ACTOR_FREEZE_H
#define MARVEL_TEAM_SPECIAL_ACTOR_FREEZE_H

#include <stdbool.h>
#include <stdint.h>

/* Borrow the actual retained local Player's cells. They are distinct and
 * nonaliasing; this view owns no fields, clock, Scene or animator. */
typedef struct {
    bool *can_hold, *requested, *active, *initiated;
    float *actor_timer;
} MarvelTeamActorFreezeFields;

/* Player.OnSpecialActivationFreezeStarted only: after the original claimant
 * or join was admitted. This neither selects a participant nor starts or
 * extends the Scene timer. Do not call from a READY/EXECUTE packet alone. */
static inline bool marvel_team_actor_freeze_started(const MarvelTeamActorFreezeFields *f)
{
    if (!f || !f->can_hold || !f->requested || !f->active || !f->initiated ||
        !f->actor_timer)
        return false;

    *f->can_hold = true;
    *f->requested = false;
    *f->active = true;
    *f->initiated = true;
    *f->actor_timer = 0.0f;
    return true;
}

typedef enum {
    MARVEL_TEAM_REACTION_UNAVAILABLE = 0,
    MARVEL_TEAM_REACTION_OBSERVED_NULL,
    MARVEL_TEAM_REACTION_OBSERVED_STATE
} MarvelTeamReactionObservation;

typedef enum {
    MARVEL_TEAM_FRAME_HOLD_INCOMPLETE = 0,
    MARVEL_TEAM_FRAME_HOLD_IGNORED,
    MARVEL_TEAM_FRAME_HOLD_ATTEMPT_INCOMPLETE,
    MARVEL_TEAM_FRAME_HOLD_PAUSED
} MarvelTeamFrameHoldResult;

typedef bool (*MarvelTeamPauseActor)(void *retained_actor, bool paused);

enum { MARVEL_TEAM_REACTION_HOLD_STATE = 6 };

/* The Type 1 Player receiver tail, after the real inherited handler and
 * typed CombatReaction decode. Only OBSERVED_STATE supplies the raw signed
 * ReactionState. A missing proof is not a null decode or a parse failure.
 * No retired actor, prompt animator, scene timer or raw input is read here.
 * pause_actor must invoke the same retained Player's virtual setter across
 * its actual components; false can leave effects and must not be retried. */
static inline MarvelTeamFrameHoldResult marvel_team_actor_frame_hold(
    const MarvelTeamActorFreezeFields *f, MarvelTeamReactionObservation observation,
    int32_t reaction, void *retained_actor, MarvelTeamPauseActor pause_actor)
{
    if (observation == MARVEL_TEAM_REACTION_OBSERVED_NULL)
        return MARVEL_TEAM_FRAME_HOLD_IGNORED;
    if (observation != MARVEL_TEAM_REACTION_OBSERVED_STATE)
        return MARVEL_TEAM_FRAME_HOLD_INCOMPLETE;
    if (reaction != MARVEL_TEAM_REACTION_HOLD_STATE)
        return MARVEL_TEAM_FRAME_HOLD_IGNORED;
    if (!f || !f->active)
        return MARVEL_TEAM_FRAME_HOLD_INCOMPLETE;
    if (!*f->active)
        return MARVEL_TEAM_FRAME_HOLD_IGNORED;
    if (!f->can_hold)
        return MARVEL_TEAM_FRAME_HOLD_INCOMPLETE;
    if (!*f->can_hold)
        return MARVEL_TEAM_FRAME_HOLD_IGNORED;
    if (!retained_actor || !pause_actor)
        return MARVEL_TEAM_FRAME_HOLD_INCOMPLETE;
    return pause_actor(retained_actor, true)
        ? MARVEL_TEAM_FRAME_HOLD_PAUSED : MARVEL_TEAM_FRAME_HOLD_ATTEMPT_INCOMPLETE;
}

/* Follow-on for #9623 only. Scope is the same retained Player and independent
 * Scene owner; never release or dispose the authored spark actor here. */
typedef struct {
    void *ctx;
    bool (*read_live_dim_duration)(void *, float *);
    bool (*set_current_scene_transparent)(void *);
    bool (*zero_actor_animation_offset)(void *, void *retained_actor);
    bool (*clear_actor_spark_reference)(void *, void *retained_actor);
} MarvelTeamActorFreezeStopOps;

typedef enum {
    MARVEL_TEAM_ACTOR_STOP_UNAVAILABLE = 0,
    MARVEL_TEAM_ACTOR_STOP_INCOMPLETE_AFTER_WRITES,
    MARVEL_TEAM_ACTOR_STOP_COMPLETE
} MarvelTeamActorFreezeStopResult;

/* Stop only after the original actor/Scene decision; no clock or request
 * policy here. Ready is distinct from the other retained actor cells.
 * The actor stays live; resolve its current Animator in the virtual pause
 * call and the actual current Scene only in the late ambient callback.
 * INCOMPLETE_AFTER_WRITES is not replayable and does not roll back cells. */
static inline MarvelTeamActorFreezeStopResult marvel_team_actor_freeze_stop(
    const MarvelTeamActorFreezeFields *f, bool *ready, void *retained_actor,
    MarvelTeamPauseActor pause_actor, const MarvelTeamActorFreezeStopOps *o)
{
    if (!f || !f->requested || !f->active || !f->initiated || !f->can_hold || !ready ||
        !retained_actor || !pause_actor || !o || !o->read_live_dim_duration ||
        !o->zero_actor_animation_offset || !o->clear_actor_spark_reference)
        return MARVEL_TEAM_ACTOR_STOP_UNAVAILABLE;

    *f->requested = false;
    *f->active = false;
    *f->initiated = false;
    *f->can_hold = false;
    *ready = false;

    float dim;
    if (!pause_actor(retained_actor, false) || !o->read_live_dim_duration(o->ctx, &dim))
        return MARVEL_TEAM_ACTOR_STOP_INCOMPLETE_AFTER_WRITES;
    if (dim > 0.0f &&
        (!o->set_current_scene_transparent || !o->set_current_scene_transparent(o->ctx)))
        return MARVEL_TEAM_ACTOR_STOP_INCOMPLETE_AFTER_WRITES;
    if (!o->zero_actor_animation_offset(o->ctx, retained_actor) ||
        !o->clear_actor_spark_reference(o->ctx, retained_actor))
        return MARVEL_TEAM_ACTOR_STOP_INCOMPLETE_AFTER_WRITES;
    return MARVEL_TEAM_ACTOR_STOP_COMPLETE;
}

/* Scoped Player.InitiateSpecialActivationFreeze (#9621), not the native
 * Scene tick. Opaque scene identity is a real retained active Scene lifetime. */
typedef struct {
    void *ctx;
    bool (*read_active_scene)(void *, uint64_t *);
    bool (*read_scene_duration)(void *, uint64_t scene, float *);
    bool (*read_team_duration)(void *, float *);
    bool (*write_scene_duration)(void *, uint64_t scene, float);
    bool (*request_again)(void *); /* actual Player.Request...; true may be a no-op */
} MarvelTeamFreezeClaimOps;

typedef enum {
    MARVEL_TEAM_FREEZE_CLAIM_UNAVAILABLE = 0,
    MARVEL_TEAM_FREEZE_CLAIM_ATTEMPT_INCOMPLETE,
    MARVEL_TEAM_FREEZE_CLAIM_RECONSIDERED,
    MARVEL_TEAM_FREEZE_CLAIM_STARTED
} MarvelTeamFreezeClaimResult;

static inline MarvelTeamFreezeClaimResult marvel_team_actor_freeze_claim(
    const MarvelTeamActorFreezeFields *f, const MarvelTeamFreezeClaimOps *o)
{
    uint64_t scene = 0;
    float remaining;
    if (!o || !o->read_active_scene || !o->read_scene_duration ||
        !o->read_active_scene(o->ctx, &scene) || !scene ||
        !o->read_scene_duration(o->ctx, scene, &remaining))
        return MARVEL_TEAM_FREEZE_CLAIM_UNAVAILABLE;

    /* Retail's branch above zero is unordered. Do not gain ownership on NaN. */
    if (!(remaining <= 0.0f)) {
        if (!o->request_again)
            return MARVEL_TEAM_FREEZE_CLAIM_UNAVAILABLE;
        return o->request_again(o->ctx) ? MARVEL_TEAM_FREEZE_CLAIM_RECONSIDERED
                                       : MARVEL_TEAM_FREEZE_CLAIM_ATTEMPT_INCOMPLETE;
    }
    if (!o->read_team_duration || !o->write_scene_duration ||
        !marvel_team_actor_freeze_started(f))
        return MARVEL_TEAM_FREEZE_CLAIM_UNAVAILABLE;

    /* Re-resolve the active Scene after the actor becomes active; retain
       that result across the independent live GameSettings duration read. */
    scene = 0;
    float duration;
    if (!o->read_active_scene(o->ctx, &scene) || !scene ||
        !o->read_team_duration(o->ctx, &duration) ||
        !o->write_scene_duration(o->ctx, scene, duration))
        return MARVEL_TEAM_FREEZE_CLAIM_ATTEMPT_INCOMPLETE;
    return MARVEL_TEAM_FREEZE_CLAIM_STARTED;
}

/* Exact early Player.TickFreezeFrame join, only after inherited TickFreezeFrame
 * and this Player's UpdateBackBuffers. This does not inspect or extend Scene
 * duration, including a frame whose active Scene timer just crossed zero.
 * The supplied fields are this same retained actor's distinct cells. */
static inline bool marvel_team_actor_freeze_join_after_input(
    const MarvelTeamActorFreezeFields *f)
{
    if (!f || !f->active)
        return false;
    if (*f->active)
        return true;
    if (!f->initiated)
        return false;
    if (*f->initiated)
        return true;
    if (!f->requested)
        return false;
    return !*f->requested || marvel_team_actor_freeze_started(f);
}

/* Exact late Player.TickFreezeFrame #9624 branch. Caller samples the active
 * Scene's remaining duration at the original late point, after the existing
 * per-actor presentation work. No read of actor flags when positive or
 * unordered. Pin this same actor and its fields through stop, virtual
 * unpause and the fresh request/claim; callbacks cannot retire or repurpose
 * it before return. False is incomplete and prior writes are not replayable. */
static inline bool marvel_team_actor_freeze_tail(
    float live_remaining, const MarvelTeamActorFreezeFields *f, bool *ready,
    void *retained_actor, MarvelTeamPauseActor pause_actor,
    const MarvelTeamActorFreezeStopOps *stop,
    const MarvelTeamFreezeClaimOps *claim)
{
    if (!(live_remaining <= 0.0f))
        return true;
    if (!f || !f->active)
        return false;
    if (*f->active &&
        marvel_team_actor_freeze_stop(f, ready, retained_actor, pause_actor, stop) !=
            MARVEL_TEAM_ACTOR_STOP_COMPLETE)
        return false;

    /* Do not cache the request ahead of stop: the virtual unpause can
       synchronously change this same retained actor's state. */
    if (!f->requested)
        return false;
    if (!*f->requested)
        return true;
    const MarvelTeamFreezeClaimResult result = marvel_team_actor_freeze_claim(f, claim);
    return result == MARVEL_TEAM_FREEZE_CLAIM_RECONSIDERED ||
           result == MARVEL_TEAM_FREEZE_CLAIM_STARTED;
}

#endif
