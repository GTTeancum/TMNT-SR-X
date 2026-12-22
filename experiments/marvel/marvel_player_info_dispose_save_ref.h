#ifndef MARVEL_PLAYER_INFO_DISPOSE_SAVE_REF_H
#define MARVEL_PLAYER_INFO_DISPOSE_SAVE_REF_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PLAYER_INFO_DISPOSE_SAVE_UNAVAILABLE,
    MARVEL_PLAYER_INFO_DISPOSE_SAVE_INCOMPLETE,
    MARVEL_PLAYER_INFO_DISPOSE_SAVE_CLEARED
} MarvelPlayerInfoDisposeSaveResult;

typedef struct {
    void *ctx;
    /* Borrow the actual retained PlayerInfo.Save reference cell, with
       the original owner retaining its genuine lifetime semantics. This
       is not the save object, any Heroes record, or registry membership. */
    bool (*borrow_original_save_reference)(void *, MarvelHeroIdentity participant,
                                            MarvelHeroIdentity **save_reference);
} MarvelPlayerInfoDisposeSaveOps;

/* Only the actual admitted PlayerInfo.Dispose(true) reference clear.
   Neither free the Save object nor clear the retained Heroes list,
   whose participant can remain reachable through an installed health
   adapter after unregister. File writers, unregister and later actor
   cleanup are not called here. Actual provider failures are incomplete
   and must not be replayed or treated as a completed disposal. */
static inline MarvelPlayerInfoDisposeSaveResult marvel_player_info_clear_disposing_save_ref(
    const MarvelPlayerInfoDisposeSaveOps *ops, MarvelHeroIdentity retained_participant)
{
    if (!ops || !retained_participant || !ops->borrow_original_save_reference)
        return MARVEL_PLAYER_INFO_DISPOSE_SAVE_UNAVAILABLE;

    MarvelHeroIdentity *save_reference = 0;
    if (!ops->borrow_original_save_reference(ops->ctx, retained_participant, &save_reference) ||
        !save_reference)
        return MARVEL_PLAYER_INFO_DISPOSE_SAVE_INCOMPLETE;

    *save_reference = 0;
    return MARVEL_PLAYER_INFO_DISPOSE_SAVE_CLEARED;
}

#endif
