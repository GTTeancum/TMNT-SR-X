#ifndef MARVEL_HERO_RECORD_CONSTRUCTOR_OWNER_H
#define MARVEL_HERO_RECORD_CONSTRUCTOR_OWNER_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_HERO_RECORD_OWNER_UNAVAILABLE,
    MARVEL_HERO_RECORD_OWNER_INCOMPLETE,
    MARVEL_HERO_RECORD_OWNER_ASSIGNED
} MarvelHeroRecordOwnerResult;

typedef struct {
    void *ctx;
    /* Actual Owner reference cell on the genuine unpublished fresh
       GamePlayerHeroInfo. Provider owns the reference lifetime and keeps
       this distinct original record/field alive through the assignment. */
    bool (*borrow_original_constructor_owner)(void *, MarvelHeroIdentity fresh_record,
                                               MarvelHeroIdentity **owner_field);
} MarvelHeroRecordOwnerOps;

/* Original fresh GamePlayerHeroInfo Owner binding only. Use the actual
   nonnull participant constructor argument, never a manager registration,
   a seat number, or a later active actor's PlayerInfo. This is not record
   allocation, reset, publication or rebinding an existing hero. No claim
   about relative constructor store order or other initial values.
   Failure after attempting the real provider may not be replayed. */
static inline MarvelHeroRecordOwnerResult marvel_hero_record_assign_constructor_owner(
    const MarvelHeroRecordOwnerOps *ops, MarvelHeroIdentity fresh_record,
    MarvelHeroIdentity original_participant)
{
    if (!ops || !fresh_record || !original_participant ||
        !ops->borrow_original_constructor_owner)
        return MARVEL_HERO_RECORD_OWNER_UNAVAILABLE;

    MarvelHeroIdentity *owner_field = 0;
    if (!ops->borrow_original_constructor_owner(ops->ctx, fresh_record, &owner_field) ||
        !owner_field)
        return MARVEL_HERO_RECORD_OWNER_INCOMPLETE;

    *owner_field = original_participant;
    return MARVEL_HERO_RECORD_OWNER_ASSIGNED;
}

#endif
