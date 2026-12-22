#ifndef MARVEL_NATIVE_PARTICIPANT_START_LEVEL_H
#define MARVEL_NATIVE_PARTICIPANT_START_LEVEL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PARTICIPANT_LEVEL_PREFIX_UNAVAILABLE,
    MARVEL_PARTICIPANT_LEVEL_PREFIX_INCOMPLETE,
    MARVEL_PARTICIPANT_LEVEL_PREFIX_COMPLETE
} MarvelNativeParticipantLevelPrefixResult;

typedef struct {
    void *ctx;
    bool (*inherited_start_level)(void *, MarvelHeroIdentity participant);
    bool (*read_heroes)(void *, MarvelHeroIdentity participant, MarvelHeroIdentity *list);
    /* Actual retained list enumerator; false transfers no cursor, success
       publishes a nonzero cursor and requires exactly one Dispose attempt. */
    bool (*begin)(void *, MarvelHeroIdentity list, MarvelHeroIdentity *cursor);
    bool (*move_next)(void *, MarvelHeroIdentity cursor, bool *);
    bool (*read_current)(void *, MarvelHeroIdentity cursor, MarvelHeroIdentity *hero);
    bool (*dispose)(void *, MarvelHeroIdentity cursor);
    /* Actual per-row GamePlayerHeroInfo.StartLevel. It decides the
       local-owner gate itself, so this list visit must not prefilter. */
    bool (*start_hero_level)(void *, MarvelHeroIdentity hero);
} MarvelNativeParticipantLevelPrefixOps;

/* Exact prefix only of GamePlayerInfo.StartLevel: inherited method,
   actual ordered Heroes enumerator and one actual child visit per item.
   Keep participant and its actual list alive through enumerator acquisition
   and the lexical visit, and each observed hero through its actual call.
   COMPLETE ends before the separate GameMode/score/stats/network tail.
   Never replay INCOMPLETE or dispatch a fallback. No scene/room reset. */
static inline MarvelNativeParticipantLevelPrefixResult marvel_native_participant_start_level_prefix(
    const MarvelNativeParticipantLevelPrefixOps *ops, MarvelHeroIdentity participant)
{
    if (!ops || !participant || !ops->inherited_start_level || !ops->read_heroes ||
        !ops->begin || !ops->move_next || !ops->read_current || !ops->dispose)
        return MARVEL_PARTICIPANT_LEVEL_PREFIX_UNAVAILABLE;
    if (!ops->inherited_start_level(ops->ctx, participant))
        return MARVEL_PARTICIPANT_LEVEL_PREFIX_INCOMPLETE;
    MarvelHeroIdentity list = 0, cursor = 0;
    if (!ops->read_heroes(ops->ctx, participant, &list) || !list ||
        !ops->begin(ops->ctx, list, &cursor) || !cursor)
        return MARVEL_PARTICIPANT_LEVEL_PREFIX_INCOMPLETE;

    bool finished = false;
    for (;;) {
        bool have = false;
        if (!ops->move_next(ops->ctx, cursor, &have))
            break;
        if (!have) {
            finished = true;
            break;
        }
        MarvelHeroIdentity hero = 0;
        if (!ops->read_current(ops->ctx, cursor, &hero) || !hero ||
            !ops->start_hero_level || !ops->start_hero_level(ops->ctx, hero))
            break;
    }
    const bool disposed = ops->dispose(ops->ctx, cursor);
    return finished && disposed ? MARVEL_PARTICIPANT_LEVEL_PREFIX_COMPLETE
                                : MARVEL_PARTICIPANT_LEVEL_PREFIX_INCOMPLETE;
}

#endif
