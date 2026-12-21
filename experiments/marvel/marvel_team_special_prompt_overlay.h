#ifndef MARVEL_TEAM_SPECIAL_PROMPT_OVERLAY_H
#define MARVEL_TEAM_SPECIAL_PROMPT_OVERLAY_H
#include "animdata.h"
#include "marvel_pack_provenance.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    float team_hold_delay;
    float team_hold_duration;
} MarvelTeamPromptSettings;

typedef struct {
    MarvelPackLease pack_lease;
    uint64_t expected_manifest_key;
    uint32_t verified_clip_count;
    int32_t teamattack1; /* resolved by actual prep binder, not a local native name search */
    int32_t teamattack2;
} MarvelTeamPromptBinding;

typedef struct {
    bool special_held, special_already_released;
    /* Scene2d.Active.Players.Count: participant keys, not hero bodies.
     * Read via the live selected Scene view; if unavailable, don't tick as solo. */
    uint32_t scene_player_count, waiting_player_ids_count;
    float held_seconds, scene_freeze_duration;
    bool initiates_activation_freeze;
} MarvelTeamPromptRead;

typedef enum {
    MARVEL_TEAM_PROMPT_UNSUPPORTED = 0, /* invalid metadata, live state, or domain */
    MARVEL_TEAM_PROMPT_UNCHANGED,      /* valid source freeze branch, preserve frame/opacity */
    MARVEL_TEAM_PROMPT_HIDDEN,
    MARVEL_TEAM_PROMPT_ADVANCED,
    MARVEL_TEAM_PROMPT_UNBOUND,        /* missing/stale lease, wrong set, manifest or product */
    MARVEL_TEAM_PROMPT_READY           /* valid current read/admission, no tick implied */
} MarvelTeamPromptTickResult;

static inline bool marvel_team_prompt_clip_ok(const AnimSet *set, int32_t clip)
{
    if (clip < 0 || (uint32_t)clip >= set->hdr->animCount) return false;
    const TanmAnim *a = &set->anims[clip];
    return a->frameCount != 0 && a->firstFrame <= set->hdr->frameCount &&
        a->frameCount <= set->hdr->frameCount - a->firstFrame;
}

/* Called only on an accepted, parsed set. Ordinals come from the
 * typed source/full-set writer receipt, not a native name search. */
static inline bool marvel_team_prompt_exact_schedule(const AnimSet *set,
    uint32_t verified_clip_count, int32_t teamattack1, int32_t teamattack2)
{
    if (!set || !set->blob || (const void *)set->hdr != set->blob ||
        !set->anims || !set->frames || !set->strings ||
        verified_clip_count != 2 || set->hdr->animCount != 2 ||
        set->hdr->frameCount != 2 || teamattack1 != 0 || teamattack2 != 1)
        return false;

    static const char names[2][sizeof("Teamattack1")] = {"Teamattack1","Teamattack2"};
    for (uint32_t i = 0; i < 2; ++i) {
        const TanmAnim *clip = &set->anims[i];
        const TanmFrame *frame = &set->frames[i];
        if (clip->frameCount != 1 || clip->firstFrame != i ||
            (clip->flags & (TANM_ANIM_CYCLE_ON_LAST_FRAME | TANM_ANIM_FREEZE_ON_ALLOWED)) ||
            clip->name >= set->hdr->stringBytes ||
            sizeof(names[i]) > set->hdr->stringBytes - clip->name ||
            memcmp(set->strings + clip->name,names[i],sizeof(names[i])) != 0 ||
            (frame->flags & TANM_FRAME_FREEZABLE) ||
            frame->duration != 0.1f || frame->msgCount != 0)
            return false;
    }
    return true;
}

/* Use the same accepted pack before the Player constructs its dedicated
 * Animator. The producer still has to prove the chosen source rows and
 * loop configuration; these checks don't select a file or pin the DataSet. */
static inline MarvelTeamPromptTickResult marvel_team_prompt_admit_metadata(
    const MarvelTeamPromptBinding *binding, const AnimSet **out)
{
    if (!out)
        return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    *out = NULL;
    if (!binding || !binding->pack_lease.load_generation)
        return MARVEL_TEAM_PROMPT_UNBOUND;
#ifdef TMNX_MARVEL_PACK_PROVENANCE
    MarvelPackBorrow view;
    if (!marvelNativeBorrowPack(binding->pack_lease,&view) || !view.set ||
        view.verified_manifest_key != binding->expected_manifest_key ||
        view.resident_size < sizeof(TanmHeader))
        return MARVEL_TEAM_PROMPT_UNBOUND;
    if (!marvel_team_prompt_exact_schedule(view.set,binding->verified_clip_count,
                                           binding->teamattack1,binding->teamattack2))
        return MARVEL_TEAM_PROMPT_UNSUPPORTED;

    /* Synchronous loan only. The owner must separately retain the exact
     * metadata through animatorInit and every use. No sheet is required. */
    *out = view.set;
    return MARVEL_TEAM_PROMPT_READY;
#else
    return MARVEL_TEAM_PROMPT_UNBOUND;
#endif
}

static inline MarvelTeamPromptTickResult marvel_team_prompt_owning_pack(
    const Animator *a, const MarvelTeamPromptBinding *binding)
{
    if (!a)
        return MARVEL_TEAM_PROMPT_UNBOUND;
    const AnimSet *set;
    const MarvelTeamPromptTickResult admitted = marvel_team_prompt_admit_metadata(binding,&set);
    if (admitted != MARVEL_TEAM_PROMPT_READY)
        return admitted;
    if (a->set != set)
        return MARVEL_TEAM_PROMPT_UNBOUND;
    if (!marvel_team_prompt_clip_ok(set,a->anim) || a->frame != 0)
        return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    return MARVEL_TEAM_PROMPT_READY;
}

static inline MarvelTeamPromptTickResult marvel_team_prompt_post_tick_gate(
    const MarvelTeamPromptRead *live)
{
    if (!live || !isfinite(live->scene_freeze_duration))
        return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    /* Retail skips the whole prompt update during freeze or activation freeze. */
    return live->scene_freeze_duration > 0.0f || live->initiates_activation_freeze
        ? MARVEL_TEAM_PROMPT_UNCHANGED : MARVEL_TEAM_PROMPT_READY;
}

/* Both owners use this one sequence, after the freeze gate and after
 * authenticating the Animator, exact schedule and retained set. */
static inline MarvelTeamPromptTickResult marvel_team_prompt_step_admitted(
    Animator *owner_animator, uint8_t *owner_alpha, int32_t teamattack1, int32_t teamattack2,
    const MarvelTeamPromptRead *live, const MarvelTeamPromptSettings *settings, float dt)
{
    if (!owner_alpha || !isfinite(dt) || dt < 0.0f) return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    if (!live->special_held || live->special_already_released || live->scene_player_count <= 1) {
        owner_animator->visible = false; /* not Animator.Stop */
        animatorTick(owner_animator, dt);
        return MARVEL_TEAM_PROMPT_HIDDEN;
    }
    if (!settings || !isfinite(settings->team_hold_delay) ||
        !isfinite(settings->team_hold_duration) || settings->team_hold_duration <= 0.0f ||
        !isfinite(live->held_seconds))
        return MARVEL_TEAM_PROMPT_UNSUPPORTED;

    const bool solo_wait_id = live->waiting_player_ids_count <= 1;
    const char *requested = solo_wait_id ? "Teamattack1" : "Teamattack2";
    const AnimSet *set = owner_animator->set;
    const uint32_t name_off = set->anims[owner_animator->anim].name;
    if (name_off >= set->hdr->stringBytes ||
        !memchr(set->strings + name_off, 0, set->hdr->stringBytes - name_off))
        return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    const bool restart = strcmp(set->strings + name_off, requested) != 0 || !owner_animator->visible;
    if (restart) {
        const int32_t clip = solo_wait_id ? teamattack1 : teamattack2;
        owner_animator->visible = true;
        animatorSetAnim(owner_animator, clip);
        animatorReset(owner_animator);
    }
    float amount = (live->held_seconds - settings->team_hold_delay) / settings->team_hold_duration;
    if (amount < 0.0f) amount = 0.0f;
    if (amount > 1.0f) amount = 1.0f;
    *owner_alpha = (uint8_t)(amount * 255.0f); /* FNA Color float alpha truncates */
    animatorTick(owner_animator, dt);
    return MARVEL_TEAM_PROMPT_ADVANCED;
}

static inline MarvelTeamPromptTickResult marvel_team_prompt_after_player_post_tick(
    Animator *owner_animator, uint8_t *owner_alpha, const MarvelTeamPromptBinding *binding,
    const MarvelTeamPromptRead *live, const MarvelTeamPromptSettings *settings, float dt)
{
    const MarvelTeamPromptTickResult gate = marvel_team_prompt_post_tick_gate(live);
    if (gate != MARVEL_TEAM_PROMPT_READY) return gate;
    const MarvelTeamPromptTickResult admitted = marvel_team_prompt_owning_pack(owner_animator,binding);
    if (admitted != MARVEL_TEAM_PROMPT_READY) return admitted;
    return marvel_team_prompt_step_admitted(owner_animator,owner_alpha,binding->teamattack1,
                                           binding->teamattack2,live,settings,dt);
}

typedef struct {
    float x, y, z;
    float id_offset_x, id_offset_y, raw_spawn_id_seconds;
    bool facing_right;
} MarvelTeamPromptAnchor;
typedef struct {
    float world_x, world_y;
    uint32_t frame;
    uint8_t rgba[4];
} MarvelTeamPromptDraw;

/* Read the raw visibility of the same live Player-owned prompt that
 * supplies its Spawn ID offset. Caller attests the current owner/lifetime.
 * An unavailable sheet affects prompt drawing, not this offset. */
static inline MarvelTeamPromptTickResult marvel_team_prompt_visible_spawn_id_y_adjustment(
    const Animator *live_owner_prompt, float *out)
{
    if (!out) return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    if (!live_owner_prompt) return MARVEL_TEAM_PROMPT_UNBOUND;
    if (!live_owner_prompt->visible) {
        *out = 0.0f;
        return MARVEL_TEAM_PROMPT_HIDDEN;
    }
    *out = 10.0f;
    return MARVEL_TEAM_PROMPT_READY;
}

/* After genuine Player spawn ID overlay. Caller still supplies actual
 * renderer VisibleAndRendered/material/viewport guard and uses same owned
 * sheet; no processing of gameplay-held state from the draw path. */
static inline MarvelTeamPromptTickResult marvel_team_prompt_read_draw_admitted(
    const Animator *a, uint8_t owner_alpha,
    const MarvelTeamPromptAnchor *in, MarvelTeamPromptDraw *out)
{
    if (!a->visible) return MARVEL_TEAM_PROMPT_HIDDEN;
    if (!in || !out || !isfinite(in->raw_spawn_id_seconds)) return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    const float x = in->x + (in->facing_right ? in->id_offset_x : -in->id_offset_x);
    const float y = ((in->y - in->z) + in->id_offset_y) +
                    (in->raw_spawn_id_seconds > 0.0f ? -6.0f : 0.0f);
    if (!isfinite(x) || !isfinite(y)) return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    *out = (MarvelTeamPromptDraw){.world_x=x, .world_y=y, .frame=animatorFrame(a),
        .rgba={255u,255u,255u,owner_alpha}};
    return MARVEL_TEAM_PROMPT_READY;
}

static inline MarvelTeamPromptTickResult marvel_team_prompt_read_draw(
    const Animator *a, const MarvelTeamPromptBinding *binding, uint8_t owner_alpha,
    const MarvelTeamPromptAnchor *in, MarvelTeamPromptDraw *out)
{
    const MarvelTeamPromptTickResult admitted = marvel_team_prompt_owning_pack(a,binding);
    if (admitted != MARVEL_TEAM_PROMPT_READY) return admitted;
    return marvel_team_prompt_read_draw_admitted(a,owner_alpha,in,out);
}
#endif
