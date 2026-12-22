#ifndef MARVEL_PARTICIPANT_CONSTRUCTOR_ROSTER_H
#define MARVEL_PARTICIPANT_CONSTRUCTOR_ROSTER_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PARTICIPANT_CONSTRUCTOR_UNAVAILABLE,
    MARVEL_PARTICIPANT_CONSTRUCTOR_INCOMPLETE,
    MARVEL_PARTICIPANT_CONSTRUCTOR_ROSTER_BASE_COMPLETE
} MarvelParticipantConstructorRosterResult;

typedef struct {
    void *ctx;
    /* Original empty Heroes list setup on this actual fresh GamePlayerInfo.
       It is the real owner's list, not shared storage or a stock roster.
       Provider owns genuine list creation, field and lifetime. */
    bool (*prepare_original_empty_heroes)(void *, MarvelHeroIdentity participant);
    /* Actual inherited PlayerInfo constructor on the same receiver, with
       its genuine original operands. */
    bool (*call_original_player_info_constructor)(void *, MarvelHeroIdentity participant);
} MarvelParticipantConstructorRosterOps;

/* Original GamePlayerInfo private constructor slice: fresh owned empty
   Heroes list setup precedes the inherited PlayerInfo constructor.
   Require the genuine new unpublished participant throughout. Completion
   says only these operations returned, not that the participant is
   registered, ready, or fully constructed. Actual Reset owns later
   roster population; no extra slots or duplicate allocation here.
   INCOMPLETE may follow original effects and must not be replayed. */
static inline MarvelParticipantConstructorRosterResult marvel_participant_construct_roster_before_base(
    const MarvelParticipantConstructorRosterOps *ops, MarvelHeroIdentity participant)
{
    if (!ops || !participant || !ops->prepare_original_empty_heroes ||
        !ops->call_original_player_info_constructor)
        return MARVEL_PARTICIPANT_CONSTRUCTOR_UNAVAILABLE;
    if (!ops->prepare_original_empty_heroes(ops->ctx, participant) ||
        !ops->call_original_player_info_constructor(ops->ctx, participant))
        return MARVEL_PARTICIPANT_CONSTRUCTOR_INCOMPLETE;
    return MARVEL_PARTICIPANT_CONSTRUCTOR_ROSTER_BASE_COMPLETE;
}

#endif
