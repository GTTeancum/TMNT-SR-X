#ifndef MARVEL_ENEMY_SPAWN_LEGACY_RECIPE_H
#define MARVEL_ENEMY_SPAWN_LEGACY_RECIPE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_LEGACY_RECIPE_UNAVAILABLE,
    MARVEL_LEGACY_RECIPE_INCOMPLETE,
    MARVEL_LEGACY_RECIPE_EMPTY,
    MARVEL_LEGACY_RECIPE_PROMOTED
} MarvelEnemyLegacyRecipeResult;

typedef struct {
    void *ctx;
    /* Observe the original test of this Enemy's actual legacy reference.
     * Zero means the real authored non-empty test is false, not inferred
     * from raw pointer/GUID bits. Positive is a retained authored reference,
     * not a resolved recipe instance. */
    bool (*read_original_singular_recipe)(void *, uint64_t enemy, uint64_t *);
    /* Append to this Enemy's actual existing typed recipe list after its
     * authored entries, retaining duplicates and order. */
    bool (*append_original_recipe)(void *, uint64_t enemy, uint64_t recipe);
    /* Actual original clear of the singular field after successful append. */
    bool (*clear_original_singular_recipe)(void *, uint64_t enemy);
} MarvelEnemyLegacyRecipeOps;

/* Only the genuine Enemy.Init SetupSpawnSequence legacy-reference
 * promotion, not loading/lookup/recipe execution or a second Init.
 * Keep this Enemy, its actual recipe list and the incoming reference
 * retained through the original visit. Do not retry after partial effects
 * or substitute a default recipe when the reference is empty. */
static inline MarvelEnemyLegacyRecipeResult marvel_enemy_promote_legacy_recipe(
    const MarvelEnemyLegacyRecipeOps *ops, uint64_t enemy)
{
    uint64_t recipe;
    if (!ops || !enemy || !ops->read_original_singular_recipe ||
        !ops->read_original_singular_recipe(ops->ctx, enemy, &recipe))
        return MARVEL_LEGACY_RECIPE_UNAVAILABLE;
    if (!recipe)
        return MARVEL_LEGACY_RECIPE_EMPTY;
    if (!ops->append_original_recipe || !ops->clear_original_singular_recipe)
        return MARVEL_LEGACY_RECIPE_UNAVAILABLE;
    if (!ops->append_original_recipe(ops->ctx, enemy, recipe) ||
        !ops->clear_original_singular_recipe(ops->ctx, enemy))
        return MARVEL_LEGACY_RECIPE_INCOMPLETE;
    return MARVEL_LEGACY_RECIPE_PROMOTED;
}

#endif
