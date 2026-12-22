#ifndef MARVEL_CHARACTER_CATALOG_CONSTRUCTOR_ORDER_H
#define MARVEL_CHARACTER_CATALOG_CONSTRUCTOR_ORDER_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHARACTER_CATALOG_CONSTRUCT_UNAVAILABLE,
    MARVEL_CHARACTER_CATALOG_CONSTRUCT_INCOMPLETE,
    MARVEL_CHARACTER_CATALOG_CONSTRUCT_PASS_RETURNED
} MarvelCharacterCatalogConstructResult;

typedef struct {
    void *ctx;
    /* Actual original catalog-constructor populate pass in its genuine
       content context. The real provider owns traversal, load, admission
       and actual retained list; this is not a file scan alternative. */
    bool (*populate_original_loaded_rows)(void *, MarvelHeroIdentity manager);
    /* Actual original List.Sort on this same manager's genuine list
       with the actual ListPriority-only comparer. Preserve its own
       sorting semantics, not a native replacement or tiebreak. */
    bool (*sort_original_character_list)(void *, MarvelHeroIdentity manager);
} MarvelCharacterCatalogConstructOps;

/* One already-admitted successful-domain CharacterManager constructor
   slice: genuine populate pass before original owned list sort. Retain
   the real manager/list context through both operations. This does not
   publish a manager, guarantee tied order, export a snapshot, perform
   Setup/preloading, or claim overall constructor completion. Incomplete
   may follow provider effects and must not be replayed. */
static inline MarvelCharacterCatalogConstructResult marvel_character_catalog_constructor_order(
    const MarvelCharacterCatalogConstructOps *ops, MarvelHeroIdentity manager)
{
    if (!ops || !manager || !ops->populate_original_loaded_rows ||
        !ops->sort_original_character_list)
        return MARVEL_CHARACTER_CATALOG_CONSTRUCT_UNAVAILABLE;
    if (!ops->populate_original_loaded_rows(ops->ctx, manager) ||
        !ops->sort_original_character_list(ops->ctx, manager))
        return MARVEL_CHARACTER_CATALOG_CONSTRUCT_INCOMPLETE;
    return MARVEL_CHARACTER_CATALOG_CONSTRUCT_PASS_RETURNED;
}

#endif
