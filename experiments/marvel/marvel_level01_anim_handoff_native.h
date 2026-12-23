#ifndef MARVEL_LEVEL01_ANIM_HANDOFF_NATIVE_H
#define MARVEL_LEVEL01_ANIM_HANDOFF_NATIVE_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "stage.h"

typedef struct {
    uint32_t stage_ordinal;
    uint32_t basic_ordinal;
    const char *expected_layer;
    uint8_t expected_palette;
    uint8_t expected_variant;
} MarvelLevel01AnimHandoff;

/* Apply only to the exact retained Stage and native Level backing named
 * by the complete same-room paired writer receipt. Hold that original
 * identity, genuine allocations/extents, and nonaliased plan/arrays/stage
 * through commit and later draw; any expected strings are terminated.
 * Caller authenticates BasicAnim registration, material and sole actual
 * live draw eligibility. This is a once-before-gather transfer on pristine
 * destinations, not a race, repair, relink or fallback. No callbacks. */
static inline bool marvel_level01_commit_anim_handoffs(
    Stage *stage, size_t basic_count, const char **basic_layers,
    int *basic_rows, uint8_t *basic_variants,
    const MarvelLevel01AnimHandoff *plan, size_t count)
{
    if (!stage || !stage->blob || !stage->hdr ||
        count > stage->hdr->animCount || count > basic_count)
        return false;
    if (!count)
        return true;
    if (!stage->anims || !stage->animLive || !stage->priorities ||
        !stage->strings || !basic_layers || !basic_rows ||
        !basic_variants || !plan)
        return false;

    for (size_t i = 0; i < count; ++i) {
        const MarvelLevel01AnimHandoff *p = &plan[i];
        if (p->stage_ordinal >= stage->hdr->animCount ||
            p->basic_ordinal >= basic_count || !p->expected_layer ||
            (i && p->stage_ordinal <= plan[i - 1].stage_ordinal) ||
            stage->animLive[p->stage_ordinal] || basic_layers[p->basic_ordinal])
            return false;
        for (size_t j = 0; j < i; ++j)
            if (plan[j].basic_ordinal == p->basic_ordinal)
                return false;

        const TstgAnim *a = &stage->anims[p->stage_ordinal];
        if (a->priority >= stage->hdr->priorityCount ||
            a->parallaxX != 0 || a->parallaxY != 0 ||
            a->palette != p->expected_palette || a->variant != p->expected_variant)
            return false;
        const uint32_t offset = stage->priorities[a->priority].name;
        if (offset >= stage->hdr->stringBytes)
            return false;
        const char *const layer = stage->strings + offset;
        if (!*layer || !memchr(layer, 0, stage->hdr->stringBytes - offset) ||
            strcmp(layer, p->expected_layer) != 0)
            return false;
    }

    for (size_t i = 0; i < count; ++i) {
        const MarvelLevel01AnimHandoff *p = &plan[i];
        const TstgAnim *a = &stage->anims[p->stage_ordinal];
        basic_layers[p->basic_ordinal] = stage->strings + stage->priorities[a->priority].name;
        basic_rows[p->basic_ordinal] = a->palette;
        basic_variants[p->basic_ordinal] = a->variant;
        stage->animLive[p->stage_ordinal] = true;
    }
    return true;
}

#endif
