#ifndef MARVEL_HERO_RECORD_CONSTRUCTOR_SEED_H
#define MARVEL_HERO_RECORD_CONSTRUCTOR_SEED_H

#include "marvel_fixed_hero_slot.h"

typedef struct {
    int32_t *hp;
    int32_t *maximum_hp;
    int32_t *character_index;
} MarvelHeroRecordConstructorCells;

typedef enum {
    MARVEL_HERO_RECORD_SEED_UNAVAILABLE,
    MARVEL_HERO_RECORD_SEED_INCOMPLETE,
    MARVEL_HERO_RECORD_SEED_WRITTEN
} MarvelHeroRecordSeedResult;

typedef struct {
    void *ctx;
    /* Actual distinct raw fields on this genuinely fresh GamePlayerHeroInfo,
       before any setup or publication. Keep the record/fields exclusively
       retained throughout; this cannot manufacture or presume freshness. */
    bool (*borrow_original_constructor_cells)(void *, MarvelHeroIdentity,
                                               MarvelHeroRecordConstructorCells *);
} MarvelHeroRecordSeedOps;

/* Only the original fresh GamePlayerHeroInfo raw sentinel seed. These
   unpublished fields are not assignments through character selection or
   health properties. No callback can observe intermediate field order.
   Do not run on an existing HeroInfo during reset or reselection. */
static inline MarvelHeroRecordSeedResult marvel_hero_record_seed_fresh_constructor(
    const MarvelHeroRecordSeedOps *ops, MarvelHeroIdentity fresh_record)
{
    if (!ops || !fresh_record || !ops->borrow_original_constructor_cells)
        return MARVEL_HERO_RECORD_SEED_UNAVAILABLE;

    MarvelHeroRecordConstructorCells cells = {0};
    if (!ops->borrow_original_constructor_cells(ops->ctx, fresh_record, &cells) ||
        !cells.hp || !cells.maximum_hp || !cells.character_index ||
        cells.hp == cells.maximum_hp || cells.hp == cells.character_index ||
        cells.maximum_hp == cells.character_index)
        return MARVEL_HERO_RECORD_SEED_INCOMPLETE;

    *cells.hp = INT32_MAX;
    *cells.maximum_hp = INT32_MAX;
    *cells.character_index = INT32_MAX;
    return MARVEL_HERO_RECORD_SEED_WRITTEN;
}

#endif
