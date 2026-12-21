#ifndef MARVEL_TEAM_SPECIAL_ACTOR_FROZEN_ART_H
#define MARVEL_TEAM_SPECIAL_ACTOR_FROZEN_ART_H

#include "marvel_team_special_actor_freeze.h"

typedef enum {
    MARVEL_FROZEN_ART_TINT,
    MARVEL_FROZEN_ART_BODY_OVERLAY,
    MARVEL_FROZEN_ART_EQUIPMENT_OVERLAY,
    MARVEL_FROZEN_ART_MAIN_ANIMATOR,
    MARVEL_FROZEN_ART_BODY_SHADOW,
    MARVEL_FROZEN_ART_EQUIPMENT_SHADOW
} MarvelFrozenArtPart;

typedef struct {
    void *ctx;
    /* Sample the real actor component at this call in source order.
     * true plus zero is actual null, not unavailable. Retain the returned
     * object across its distinct virtual tick. */
    bool (*read_part)(void *, MarvelFrozenArtPart, uint64_t *);
    bool (*tick_part)(void *, MarvelFrozenArtPart, uint64_t, float);
    /* Real OfType<OverlayComponent> enumeration/tick/finally disposal;
     * no synthetic renderer entries or deduplication of actual list items. */
    bool (*tick_additional_overlays)(void *, float);
} MarvelFrozenArtOps;

/* Internal dispatch helper; the ordered pass validates ops before calling. */
static inline bool marvel_team_frozen_art_part(
    const MarvelFrozenArtOps *o, MarvelFrozenArtPart part, bool optional, float dt)
{
    uint64_t object = 0;
    if (!o->read_part(o->ctx, part, &object))
        return false;
    if (!object)
        return optional;
    return o->tick_part(o->ctx, part, object, dt);
}

/* Scoped #9624 initial visual branch, after actual freeze join/early HUD
 * access. This sees one retained actor; no actor ticking, clock handoff,
 * pause or prompt operations here. False may follow partial art ticks. */
static inline bool marvel_team_actor_tick_frozen_art(
    const MarvelTeamActorFreezeFields *f, const MarvelFrozenArtOps *o, float dt)
{
    if (!f || !f->active)
        return false;
    if (!*f->active)
        return true;
    if (!o || !o->read_part || !o->tick_part || !o->tick_additional_overlays)
        return false;
    return marvel_team_frozen_art_part(o, MARVEL_FROZEN_ART_TINT, false, dt) &&
           marvel_team_frozen_art_part(o, MARVEL_FROZEN_ART_BODY_OVERLAY, true, dt) &&
           marvel_team_frozen_art_part(o, MARVEL_FROZEN_ART_EQUIPMENT_OVERLAY, true, dt) &&
           o->tick_additional_overlays(o->ctx, dt) &&
           marvel_team_frozen_art_part(o, MARVEL_FROZEN_ART_MAIN_ANIMATOR, false, dt) &&
           marvel_team_frozen_art_part(o, MARVEL_FROZEN_ART_BODY_SHADOW, false, dt) &&
           marvel_team_frozen_art_part(o, MARVEL_FROZEN_ART_EQUIPMENT_SHADOW, true, dt);
}

/* The second active visual arm of #9624. These are actual live providers;
 * no prepared camera color, fixed asset key, prompt or prior Scene sample. */
typedef struct {
    void *ctx;
    bool (*read_main_finished)(void *, bool *);
    bool (*read_actor_paused)(void *, bool *);
    MarvelTeamPauseActor pause_actor;
    bool (*read_dim_duration)(void *, float *);
    bool (*read_team_freeze_duration)(void *, float *);
    bool (*read_active_scene)(void *, uint64_t *);
    bool (*read_dim_opacity)(void *, float *);
    bool (*set_scene_black_alpha)(void *, uint64_t, float);
    bool (*read_spark_reference)(void *, uint64_t *);
    bool (*spark_is_active)(void *, uint64_t, bool *);
    bool (*tick_spark)(void *, uint64_t, float);
} MarvelFrozenArtFinishOps;

/* Called after the separately ordered first art pass; reread actor active.
 * Keep actor/current retained receivers live. No Scene timer update or
 * integer color conversion here. False may follow original partial effects. */
static inline bool marvel_team_actor_finish_frozen_art(
    const MarvelTeamActorFreezeFields *f, void *retained_actor,
    const MarvelFrozenArtFinishOps *o, float dt)
{
    if (!f || !f->active)
        return false;
    if (!*f->active)
        return true;
    if (!retained_actor || !o || !o->read_main_finished ||
        !f->actor_timer || !o->read_dim_duration || !o->read_spark_reference)
        return false;

    bool finished;
    if (!o->read_main_finished(o->ctx, &finished))
        return false;
    if (finished) {
        bool paused;
        if (!o->read_actor_paused || !o->read_actor_paused(o->ctx, &paused))
            return false;
        if (!paused && (!o->pause_actor || !o->pause_actor(retained_actor, true)))
            return false;
    }
    *f->actor_timer += dt;

    float dim;
    if (!o->read_dim_duration(o->ctx, &dim))
        return false;
    if (dim > 0.0f) {
        /* The comparison samples actor time before live settings; the
         * selected arithmetic branch reads actor time again. */
        const float comparison_time = *f->actor_timer;
        float total;
        if (!o->read_team_freeze_duration || !o->read_team_freeze_duration(o->ctx, &total))
            return false;
        float ramp;
        if (comparison_time < total / 2.0f)
            ramp = *f->actor_timer / dim;
        else {
            if (!o->read_team_freeze_duration(o->ctx, &total))
                return false;
            ramp = (total - *f->actor_timer) / dim;
        }
        /* ParisMath.Clamp with ordered outside tests; NaN stays NaN. */
        const float limited = ramp < 0.0f ? 0.0f : ramp > 1.0f ? 1.0f : ramp;
        uint64_t scene = 0;
        float opacity;
        if (!o->read_active_scene || !o->read_dim_opacity || !o->set_scene_black_alpha ||
            !o->read_active_scene(o->ctx, &scene) || !scene ||
            !o->read_dim_opacity(o->ctx, &opacity) ||
            !o->set_scene_black_alpha(o->ctx, scene, limited * opacity))
            return false;
    }

    uint64_t spark = 0;
    if (!o->read_spark_reference(o->ctx, &spark))
        return false;
    if (!spark)
        return true;
    bool active;
    if (!o->spark_is_active || !o->read_spark_reference(o->ctx, &spark) || !spark ||
        !o->spark_is_active(o->ctx, spark, &active))
        return false;
    if (!active)
        return true;
    return o->tick_spark && o->read_spark_reference(o->ctx, &spark) && spark &&
           o->tick_spark(o->ctx, spark, dt);
}

#endif
