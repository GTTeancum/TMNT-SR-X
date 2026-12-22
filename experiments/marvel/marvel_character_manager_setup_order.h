#ifndef MARVEL_CHARACTER_MANAGER_SETUP_ORDER_H
#define MARVEL_CHARACTER_MANAGER_SETUP_ORDER_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHARACTER_MANAGER_SETUP_UNAVAILABLE,
    MARVEL_CHARACTER_MANAGER_SETUP_INCOMPLETE,
    MARVEL_CHARACTER_MANAGER_SETUP_ORDER_COMPLETE
} MarvelCharacterManagerSetupResult;

typedef struct {
    void *ctx;
    /* Real ordered CharacterInfo.Init pass for this genuine manager and
       its actual Setup content context. Preserve its actual list and
       enumeration behavior; do not sort, filter or rebuild a catalog. */
    bool (*init_original_ordered_characters)(void *, MarvelHeroIdentity manager);
    /* Actual PreloadActors operation for that same manager once the
       source Init pass returned. Preserve real template/pool ownership
       and original operand reads, not a file-list or cast proxy. */
    bool (*preload_original_actors)(void *, MarvelHeroIdentity manager);
} MarvelCharacterManagerSetupOps;

/* The actual already-admitted CharacterManager.Setup sequence only.
   Retain the true same manager across both synchronous operations. Not
   lazy construction, metadata observation, editor gating or another
   preload pass. Do not replay a partial original Init or preload. */
static inline MarvelCharacterManagerSetupResult marvel_character_manager_setup_order(
    const MarvelCharacterManagerSetupOps *ops, MarvelHeroIdentity manager)
{
    if (!ops || !manager || !ops->init_original_ordered_characters ||
        !ops->preload_original_actors)
        return MARVEL_CHARACTER_MANAGER_SETUP_UNAVAILABLE;

    if (!ops->init_original_ordered_characters(ops->ctx, manager) ||
        !ops->preload_original_actors(ops->ctx, manager))
        return MARVEL_CHARACTER_MANAGER_SETUP_INCOMPLETE;
    return MARVEL_CHARACTER_MANAGER_SETUP_ORDER_COMPLETE;
}

#endif
