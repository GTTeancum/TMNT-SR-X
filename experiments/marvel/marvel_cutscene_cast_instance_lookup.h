#ifndef MARVEL_CUTSCENE_CAST_INSTANCE_LOOKUP_H
#define MARVEL_CUTSCENE_CAST_INSTANCE_LOOKUP_H

#include <stdbool.h>

typedef enum {
    MARVEL_CUTSCENE_CAST_LOOKUP_UNAVAILABLE,
    MARVEL_CUTSCENE_CAST_LOOKUP_NOT_ADMITTED,
    MARVEL_CUTSCENE_CAST_LOOKUP_BORROWED
} MarvelCutsceneCastLookupResult;

typedef struct {
    void *ctx;
    /* Visit actual Cutscene.GetCastInstance on exactly this Cutscene with
     * the original Cast ID operand. The opaque operand is a provider-held
     * view of the real argument, not a native slot, invented key or actor
     * identifier. Success fills the actual original return. */
    bool (*visit_original_cast_lookup)(void *, void *cutscene,
                                       const void *original_cast_id_operand,
                                       void **actual_cast_instance);
} MarvelCutsceneCastLookupOps;

/* Positive returned cast instance only, for the real already-reached
 * original casting-map lookup. The caller/provider retains the actual
 * Cutscene and Cast ID argument through this visit and any returned
 * cast through its real original consumer. No actor lookup, native
 * factory binding or fallback; a returned cast is not a Scene actor.
 * Missing/ambiguous keys, null returns and unqualified results are
 * outside the positive subset, not evidence of a known-null actor.
 * A nonadmitted result follows an attempted visit: do not replay.
 * Only BORROWED writes the caller-owned disjoint output. */
static inline MarvelCutsceneCastLookupResult marvel_cutscene_borrow_original_cast_instance(
    const MarvelCutsceneCastLookupOps *ops, void *cutscene,
    const void *original_cast_id_operand, void **out_cast)
{
    if (!ops || !ops->visit_original_cast_lookup || !cutscene ||
        !original_cast_id_operand || !out_cast)
        return MARVEL_CUTSCENE_CAST_LOOKUP_UNAVAILABLE;

    void *actual_cast = 0;
    if (!ops->visit_original_cast_lookup(ops->ctx, cutscene,
                                          original_cast_id_operand, &actual_cast) ||
        !actual_cast)
        return MARVEL_CUTSCENE_CAST_LOOKUP_NOT_ADMITTED;
    *out_cast = actual_cast;
    return MARVEL_CUTSCENE_CAST_LOOKUP_BORROWED;
}

#endif
