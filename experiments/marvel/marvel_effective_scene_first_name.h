#ifndef MARVEL_EFFECTIVE_SCENE_FIRST_NAME_H
#define MARVEL_EFFECTIVE_SCENE_FIRST_NAME_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    const uint16_t *units;
    size_t count;
    bool observed_nonnull;
} MarvelEffectiveSceneName;

typedef enum {
    MARVEL_SCENE_FIRST_NAME_UNAVAILABLE,
    MARVEL_SCENE_FIRST_NAME_NO_MATCH,
    MARVEL_SCENE_FIRST_NAME_MATCH
} MarvelSceneFirstNameResult;

static inline bool marvel_effective_scene_name_observed(
    const MarvelEffectiveSceneName *name)
{
    return name->observed_nonnull && name->count <= SIZE_MAX/sizeof(*name->units) &&
           (!name->count || name->units);
}

/* Value witness only: the actual non-preview call's consumed effective
 * Scene and its complete ordered compared-name view are already proven.
 * Each visited row must hold the actual compared nonnull .NET string, in
 * original order, using full UTF-16 code units (no folding or termination
 * at U+0000). The caller owns stable readable spans and original row
 * correspondence; require an actual nonempty request for this subset.
 * A true empty row list is admissible, not a substitute for missing Scene.
 * Only MATCH writes the view ordinal, into caller-owned output disjoint
 * from all input records and units. An earlier unqualified row blocks;
 * a first matching row is not skipped for Active/Disposed or a failed
 * native binding. No actor/result receipt, live reads or post-hoc lookup. */
static inline MarvelSceneFirstNameResult marvel_effective_scene_first_name(
    const MarvelEffectiveSceneName *rows, size_t row_count,
    const MarvelEffectiveSceneName *requested, size_t *out_view_ordinal)
{
    if (!requested || !out_view_ordinal ||
        !marvel_effective_scene_name_observed(requested) || !requested->count ||
        row_count > SIZE_MAX/sizeof(*rows) || (row_count && !rows))
        return MARVEL_SCENE_FIRST_NAME_UNAVAILABLE;

    for (size_t i = 0; i < row_count; ++i) {
        const MarvelEffectiveSceneName *const row = &rows[i];
        if (!marvel_effective_scene_name_observed(row))
            return MARVEL_SCENE_FIRST_NAME_UNAVAILABLE;
        if (row->count != requested->count)
            continue;
        size_t j = 0;
        while (j < row->count && row->units[j] == requested->units[j])
            ++j;
        if (j == row->count) {
            *out_view_ordinal = i;
            return MARVEL_SCENE_FIRST_NAME_MATCH;
        }
    }
    return MARVEL_SCENE_FIRST_NAME_NO_MATCH;
}

#endif
