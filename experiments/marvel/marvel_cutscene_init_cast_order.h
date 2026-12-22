#ifndef MARVEL_CUTSCENE_INIT_CAST_ORDER_H
#define MARVEL_CUTSCENE_INIT_CAST_ORDER_H

#include <stdbool.h>

typedef enum {
    MARVEL_CUTSCENE_INIT_ORDER_UNAVAILABLE,
    MARVEL_CUTSCENE_INIT_ORDER_INCOMPLETE,
    MARVEL_CUTSCENE_INIT_ORDER_COMPLETE
} MarvelCutsceneInitOrderResult;

typedef struct {
    void *ctx;
    /* The actual Init on the exact already-reached cast. */
    bool (*init_original_cast)(void *, void *cutscene, void *cast);
    /* Add that cast by its actual ID to the genuine casting map of this
     * same Cutscene, preserving original operand timing and map behavior.
     * No synthesized key, duplicate policy or scene name/actor lookup. */
    bool (*add_original_cast_by_id)(void *, void *cutscene, void *cast);
} MarvelCutsceneInitCastOps;

/* One already-reached real cast visit within Cutscene.Init. Its original
 * enumeration and reference lifetimes belong to the caller. The map add
 * follows the cast Init, not a separate pass over a snapshot. */
static inline MarvelCutsceneInitOrderResult marvel_cutscene_init_cast_visit(
    const MarvelCutsceneInitCastOps *ops, void *cutscene, void *cast)
{
    if (!ops || !cutscene || !cast || !ops->init_original_cast)
        return MARVEL_CUTSCENE_INIT_ORDER_UNAVAILABLE;
    if (!ops->init_original_cast(ops->ctx, cutscene, cast) ||
        !ops->add_original_cast_by_id ||
        !ops->add_original_cast_by_id(ops->ctx, cutscene, cast))
        return MARVEL_CUTSCENE_INIT_ORDER_INCOMPLETE;
    return MARVEL_CUTSCENE_INIT_ORDER_COMPLETE;
}

typedef struct {
    void *ctx;
    /* Real ordered pass: each cast Init and its original map add together.
     * Success means the entire original pass returned normally. */
    bool (*visit_original_cast_init_and_map_pass)(void *, void *cutscene);
    bool (*reset_original_cutscene)(void *, void *cutscene);
} MarvelCutsceneInitPassOps;

/* Only this admitted Cutscene.Init phase: original full cast pass, then
 * the real Reset on the same retained Cutscene. Do not infer any cast
 * found an actor, resolve active Scene here, or replace the actual map.
 * A failed attempted operation may already have effects; do not replay. */
static inline MarvelCutsceneInitOrderResult marvel_cutscene_init_cast_pass(
    const MarvelCutsceneInitPassOps *ops, void *cutscene)
{
    if (!ops || !cutscene || !ops->visit_original_cast_init_and_map_pass)
        return MARVEL_CUTSCENE_INIT_ORDER_UNAVAILABLE;
    if (!ops->visit_original_cast_init_and_map_pass(ops->ctx, cutscene) ||
        !ops->reset_original_cutscene ||
        !ops->reset_original_cutscene(ops->ctx, cutscene))
        return MARVEL_CUTSCENE_INIT_ORDER_INCOMPLETE;
    return MARVEL_CUTSCENE_INIT_ORDER_COMPLETE;
}

#endif
