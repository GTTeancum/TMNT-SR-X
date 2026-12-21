#ifndef MARVEL_TEAM_HELP_SPECIAL_GATE_H
#define MARVEL_TEAM_HELP_SPECIAL_GATE_H

#include "marvel_partner_policy.h"

typedef enum MarvelTeamHelpSpecialOutcome {
    MARVEL_TEAM_HELP_SPECIAL_UNAVAILABLE = 0,
    MARVEL_TEAM_HELP_SPECIAL_TARGET_REQUIRED,
    MARVEL_TEAM_HELP_SPECIAL_ATTEMPTED
} MarvelTeamHelpSpecialOutcome;

/* Callbacks are synchronous and operate on the live owning Player. Each
 * returns whether it carried out or read the original operation, not whether
 * the gameplay attempt succeeded. Success with identity zero represents an
 * authentic null where the original operation allows it. Never use zero to
 * disguise a failed lookup. */
/* The virtual lookup returns a short independent hold of the object it
 * actually selected. It must survive replacement of the actor's settings
 * attachment during the subsequent live read. It carries no activation state. */
typedef struct MarvelTeamHelpActionBorrow {
    MarvelPartnerIdentity settings; /* zero only for a genuine null result */
    void *hold;                     /* nonnull exactly for a held settings object */
} MarvelTeamHelpActionBorrow;

typedef struct MarvelTeamHelpSpecialOps {
    void *ctx;
    const MarvelPartnerOps *partner;
    bool (*find_enemy_in_front)(void *, MarvelPartnerIdentity, MarvelPartnerIdentity *);
    bool (*set_team_swap_target)(void *, MarvelPartnerIdentity, MarvelPartnerIdentity);
    bool (*read_secondary_player)(void *, MarvelPartnerIdentity, MarvelPartnerIdentity *);
    /* On return, any supplied hold transfers to this invocation even if
     * lookup failed. Release is bookkeeping only and must not run gameplay. */
    bool (*get_swap_action)(void *, MarvelPartnerIdentity, MarvelTeamHelp,
                            MarvelPartnerIdentity, MarvelTeamHelpActionBorrow *);
    bool (*read_requires_target)(void *, const MarvelTeamHelpActionBorrow *, bool *);
    void (*release_swap_action)(void *, void *);
    bool (*do_team_help)(void *, MarvelPartnerIdentity, MarvelTeamHelp);
    bool (*start_special)(void *, MarvelPartnerIdentity, bool);
} MarvelTeamHelpSpecialOps;

/* Call only immediately after the local Player's passive-action decision
 * returned reason 6 and consumed Special slot 2. The owner must retain the
 * initiating incarnation through the synchronous call. Do not repeat readiness
 * or costs here. UNAVAILABLE does not roll back or permit retry/fallback:
 * earlier original operations may already have had effects. */
static inline MarvelTeamHelpSpecialOutcome marvel_team_help_special_after_decision(
    const MarvelTeamHelpSpecialOps *o, MarvelPartnerIdentity actor)
{
    const MarvelTeamHelp reason = MARVEL_TEAM_TEAM_SPECIAL;
    const MarvelPartnerOps *p = o ? o->partner : 0;
    MarvelPartnerIdentity target = 0, reserve = 0;
    MarvelTeamHelpActionBorrow selected = {0};

    if (!actor || !p || !p->clear_back_buffer ||
        !p->clear_back_buffer(p->ctx, actor, 5))
        return MARVEL_TEAM_HELP_SPECIAL_UNAVAILABLE;
    if (!p->read_team_swap_target ||
        !p->read_team_swap_target(p->ctx, actor, &target))
        return MARVEL_TEAM_HELP_SPECIAL_UNAVAILABLE;
    if (!target) {
        if (!o->find_enemy_in_front || !o->set_team_swap_target ||
            !o->find_enemy_in_front(o->ctx, actor, &target) ||
            !o->set_team_swap_target(o->ctx, actor, target))
            return MARVEL_TEAM_HELP_SPECIAL_UNAVAILABLE;
    }

    if (!o->read_secondary_player ||
        !o->read_secondary_player(o->ctx, actor, &reserve) ||
        !p->read_team_swap_target(p->ctx, actor, &target) ||
        !reserve || !o->get_swap_action || !o->release_swap_action)
        return MARVEL_TEAM_HELP_SPECIAL_UNAVAILABLE;

    bool required = false;
    bool qualified = o->get_swap_action(o->ctx, reserve, reason, target, &selected) &&
                     (!!selected.settings == !!selected.hold) &&
                     p->read_team_swap_target(p->ctx, actor, &target);
    if (qualified && !target)
        qualified = selected.settings && o->read_requires_target &&
                    o->read_requires_target(o->ctx, &selected, &required);

    /* The original local's last use is here, before either activation
     * attempt. A genuine present target did not read RequiresTarget. */
    if (selected.hold)
        o->release_swap_action(o->ctx, selected.hold);
    if (!qualified)
        return MARVEL_TEAM_HELP_SPECIAL_UNAVAILABLE;
    if (required)
        return MARVEL_TEAM_HELP_SPECIAL_TARGET_REQUIRED;

    /* DoTeamHelp rereads its own target and reserve. No earlier identity or
     * selection is allowed to override those reads. On a normal return the
     * primary attempts its own special, regardless of the reserve's result. */
    if (!o->do_team_help || !o->do_team_help(o->ctx, actor, reason) ||
        !o->start_special || !o->start_special(o->ctx, actor, true))
        return MARVEL_TEAM_HELP_SPECIAL_UNAVAILABLE;
    return MARVEL_TEAM_HELP_SPECIAL_ATTEMPTED;
}

#endif
