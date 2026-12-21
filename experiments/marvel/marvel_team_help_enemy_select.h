#ifndef MARVEL_TEAM_HELP_ENEMY_SELECT_H
#define MARVEL_TEAM_HELP_ENEMY_SELECT_H

#include <float.h>
#include <math.h>
#include <stddef.h>
#include "marvel_partner_policy.h"

typedef struct MarvelTeamHelpEnemyPosition {
    float x, y, z;
} MarvelTeamHelpEnemyPosition;

typedef struct MarvelTeamHelpEnemyView {
    /* Borrow the genuine retained Enemy view from the owning Scene, in
     * first-query order. An authenticated empty view can have no backing. */
    const MarvelPartnerIdentity *ordered;
    size_t count;
} MarvelTeamHelpEnemyView;

typedef struct MarvelTeamHelpEnemyOps {
    void *ctx;
    bool (*read_active)(void *, MarvelPartnerIdentity, bool *);
    bool (*read_dead)(void *, MarvelPartnerIdentity, bool *);
    bool (*read_visible_on_screen)(void *, MarvelPartnerIdentity, bool *);
    bool (*read_position)(void *, MarvelPartnerIdentity, MarvelTeamHelpEnemyPosition *);
    bool (*read_facing)(void *, MarvelPartnerIdentity, MarvelPartnerIdentity, bool *);
} MarvelTeamHelpEnemyOps;

/* Retain the Scene's actual typed view and actor incarnations for this
 * synchronous query. Read live values through their owners. This may not
 * receive an arbitrary native enemy list, rebuild a view, or silently treat
 * unavailable evidence as a filtered candidate. Only success can publish to
 * out: zero then means a genuine no-target result. */
static inline bool marvel_team_help_select_enemy(const MarvelTeamHelpEnemyOps *o,
    const MarvelTeamHelpEnemyView *view, MarvelPartnerIdentity player,
    MarvelPartnerIdentity *out)
{
    if (!o || !out || !view || !player || (view->count && !view->ordered))
        return false;

    const size_t count = view->count;
    MarvelPartnerIdentity chosen = 0;
    float best = FLT_MAX;
    for (size_t i = 0; i < count; ++i) {
        const MarvelPartnerIdentity enemy = view->ordered[i];
        bool active, dead, visible, facing;
        if (!enemy || !o->read_active || !o->read_active(o->ctx, enemy, &active))
            return false;
        if (!active)
            continue;
        if (!o->read_dead || !o->read_dead(o->ctx, enemy, &dead))
            return false;
        if (dead)
            continue;
        if (!o->read_visible_on_screen ||
            !o->read_visible_on_screen(o->ctx, enemy, &visible))
            return false;
        if (!visible)
            continue;

        MarvelTeamHelpEnemyPosition source, target;
        if (!o->read_position || !o->read_position(o->ctx, player, &source) ||
            !o->read_position(o->ctx, enemy, &target))
            return false;

        /* FNA's subtract returns three stored float components, in order.
         * Retain those components across the independently live facing read. */
        const volatile float dx = source.x - target.x;
        const volatile float dy = source.y - target.y;
        const volatile float dz = source.z - target.z;
        if (!o->read_facing || !o->read_facing(o->ctx, player, enemy, &facing))
            return false;
        if (!(fabsf(dx) < 80.0f && fabsf(dy) < 32.0f && fabsf(dz) < 32.0f && facing))
            continue;

        /* Explicit intermediate stores keep multiply and add separate.
         * Require ordinary ordered floating-point comparisons (no fast math).
         * This does not establish equivalence of different host FP modes. */
        const volatile float xx = dx * dx;
        const volatile float yy = dy * dy;
        const volatile float xy = xx + yy;
        const volatile float zz = dz * dz;
        const float distance = xy + zz;
        if (distance < best) {
            best = distance;
            chosen = enemy;
        }
    }

    *out = chosen;
    return true;
}

#endif
