#ifndef MARVEL_PARTICIPANT_ACTOR_TEMPLATE_H
#define MARVEL_PARTICIPANT_ACTOR_TEMPLATE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PARTICIPANT_TEMPLATE_UNAVAILABLE,
    MARVEL_PARTICIPANT_TEMPLATE_EMPTY,
    MARVEL_PARTICIPANT_TEMPLATE_SELECTED
} MarvelParticipantTemplateResult;

typedef struct {
    void *ctx;
    /* Actual GetReadyHeroCount and HeroLimit operands for this original
       visit. Provider owns the relative getter order within the pair. */
    bool (*read_ready_operands)(void *, MarvelHeroIdentity, int32_t *, int32_t *);
    bool (*read_live_roster_count)(void *, MarvelHeroIdentity, int32_t *);
    /* Original fixed Heroes[index].CharacterInfo resolution, not selected
       hero or seat-body presence. True with zero means genuine missing
       CharacterInfo, never lookup/provider failure. */
    bool (*read_fixed_character_info)(void *, MarvelHeroIdentity, uint8_t, MarvelHeroIdentity *);
    bool (*read_character_actor_template)(void *, MarvelHeroIdentity, MarvelHeroIdentity *);
    /* Actual GameSettings.PlayerDefaultActorTemplate, only for the
       requested index outside the real retained roster count. */
    bool (*read_authored_default_template)(void *, MarvelHeroIdentity *);
} MarvelParticipantTemplateOps;

/* One original GetActorTemplate visit for the genuine physical U1 index.
   Keep the actual participant and any returned CharacterInfo alive through
   their real accesses. Do not reuse the outer spawn's visit for AddPlayer,
   treat the token as loaded content, or use the default for an in-roster
   miss. Template readers report genuine empty by true with zero. Output
   is unchanged on unavailable, zero on genuine empty. */
static inline MarvelParticipantTemplateResult marvel_participant_actor_template(
    const MarvelParticipantTemplateOps *ops, MarvelHeroIdentity participant,
    uint8_t fixed_index, MarvelHeroIdentity *out_template)
{
    int32_t ready = 0, limit = 0;
    if (!ops || !participant || !out_template || !ops->read_ready_operands ||
        !ops->read_ready_operands(ops->ctx, participant, &ready, &limit) ||
        ready < 0 || limit < 0)
        return MARVEL_PARTICIPANT_TEMPLATE_UNAVAILABLE;
    if (ready < limit) {
        *out_template = 0;
        return MARVEL_PARTICIPANT_TEMPLATE_EMPTY;
    }

    int32_t count = 0;
    if (!ops->read_live_roster_count ||
        !ops->read_live_roster_count(ops->ctx, participant, &count) || count < 0)
        return MARVEL_PARTICIPANT_TEMPLATE_UNAVAILABLE;

    MarvelHeroIdentity template_id = 0;
    if ((int32_t)fixed_index < count) {
        MarvelHeroIdentity info = 0;
        if (!ops->read_fixed_character_info ||
            !ops->read_fixed_character_info(ops->ctx, participant, fixed_index, &info))
            return MARVEL_PARTICIPANT_TEMPLATE_UNAVAILABLE;
        if (info && (!ops->read_character_actor_template ||
                     !ops->read_character_actor_template(ops->ctx, info, &template_id)))
            return MARVEL_PARTICIPANT_TEMPLATE_UNAVAILABLE;
    } else if (!ops->read_authored_default_template ||
               !ops->read_authored_default_template(ops->ctx, &template_id)) {
        return MARVEL_PARTICIPANT_TEMPLATE_UNAVAILABLE;
    }

    *out_template = template_id;
    return template_id ? MARVEL_PARTICIPANT_TEMPLATE_SELECTED : MARVEL_PARTICIPANT_TEMPLATE_EMPTY;
}

#endif
