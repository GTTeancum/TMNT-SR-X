#ifndef MARVEL_LEVEL01_REQUIRED_DECOR_LOAD_H
#define MARVEL_LEVEL01_REQUIRED_DECOR_LOAD_H

#include <stddef.h>
#include <stdint.h>
#include "anim.h"
#include "stage.h"

typedef struct {
    uint32_t stage_anim;
    uint32_t basic_anim; /* UINT32_MAX = authenticated Stage-owned draw */
    uint16_t expected_stage_set;
    unsigned resolved_native_clip;
    uint8_t resolved_native_variant;
    /* -1 = positively no authored palette rows, otherwise actual row. */
    int native_palette_row;
} MarvelLevel01RequiredDecor;

typedef struct {
    void *ctx;
    /* Return the exact live drawing view, not its data-only AnimSet.
     * Bind the same retained BasicAnim and accepted original draw owner
     * proven by the writer/scene receiver. The product implementation
     * uses its real native view selection (as live BasicAnim draw does). */
    AnimSet *(*current_live_view)(void *, const Stage *, uint32_t, uint32_t);
} MarvelLevel01DecorLoadOps;

/* Live load only, after real link ownership and Stage view setup, before
 * ordinary frame publication. Plan is the authentic complete required
 * decoration set of this milestone, with explicitly resolved clip,
 * variant and palette for each actual owner; unsupported/unknown
 * required rows are never omitted from that independent qualification.
 * Retain this Stage, whole plan, actual views/backing and scene adoption
 * across native decode/eviction. This neither chooses clip names nor
 * validates that a native view was mapped from the original art. */
static inline bool marvel_level01_load_required_decor(
    Stage *stage, const MarvelLevel01RequiredDecor *plan, size_t count,
    const MarvelLevel01DecorLoadOps *ops)
{
    if (!stage || !stage->blob || !stage->hdr ||
        (count && (!plan || !stage->anims || !stage->animLive || !stage->animSets)))
        return false;

    for (size_t i = 0; i < count; ++i) {
        const MarvelLevel01RequiredDecor *p = &plan[i];
        if (p->stage_anim >= stage->hdr->animCount ||
            p->expected_stage_set >= stage->hdr->animSetCount || p->native_palette_row < -1)
            return false;
        const TstgAnim *a = &stage->anims[p->stage_anim];
        if (a->set != p->expected_stage_set || a->variant != p->resolved_native_variant ||
            stage->animLive[p->stage_anim] != (p->basic_anim != UINT32_MAX) ||
            (p->basic_anim != UINT32_MAX && (!ops || !ops->current_live_view)))
            return false;
    }

    for (size_t i = 0; i < count; ++i) {
        const MarvelLevel01RequiredDecor *p = &plan[i];
        AnimSet *view = p->basic_anim == UINT32_MAX
            ? &stage->animSets[p->expected_stage_set]
            : ops->current_live_view(ops->ctx, stage, p->stage_anim, p->basic_anim);
        if (!view || !view->hdr || p->resolved_native_variant >= view->hdr->variantCount ||
            p->resolved_native_clip >= view->hdr->animCount)
            return false;
        if (p->native_palette_row == -1) {
            if (view->hdr->paletteRows)
                return false;
        } else if (p->native_palette_row >= view->hdr->paletteRows ||
                   view->paletteRow != p->native_palette_row) {
            return false;
        }
        if (!animLoadRequiredVariantClip(view, p->resolved_native_clip,
                                         p->resolved_native_variant))
            return false; /* actual effects may have occurred; no replay or stock fallback */
    }
    return true;
}

#endif
