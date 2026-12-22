#ifndef MARVEL_WEB_PULL_TIP_WRITER_ROW_H
#define MARVEL_WEB_PULL_TIP_WRITER_ROW_H

#include "marvel_web_pull_source_discovery.h"
#include "marvel_prompt_cooked_writer_geometry.h"

/* One same-transaction positive observation. Caller authenticates the
 * actual full writer occurrence without authored shader palette for the
 * currently mapped native frame and geometry row, and that emission used
 * unchanged source texture order and base, without palette expansion or
 * texture replacement. Also authenticate the current native variant count
 * and live source clip/frame/variant. This only checks that
 * their existing physical source texture rows coincide; it is not an
 * occurrence issuer, native frame/UV validator, effective asset winner,
 * sheet lease or sampled-pixel proof. Output is disjoint and borrows the
 * same retained source catalog/backing as the authored lookup. */
static inline bool marvel_web_pull_tip_writer_row_matches(
    const MarvelStockAnimCatalog *catalog, MarvelCookedBytes selected_cooked,
    int32_t clip, int32_t local_frame, int32_t live_variant, uint16_t native_variants,
    const MarvelPromptWriterGeometry *emitted, MarvelWebPullAuthoredTipTexture *out)
{
    MarvelWebPullAuthoredTipTexture authored;
    if (!out || !emitted ||
        !marvel_web_pull_authored_tip_texture(catalog, selected_cooked, clip, local_frame,
                                             live_variant, &authored) ||
        emitted->clip != (size_t)clip || emitted->local_frame != (size_t)local_frame ||
        !marvel_prompt_cooked_writer_geometry_matches(catalog, selected_cooked, emitted))
        return false;

    int32_t drawn_variant;
    if (!marvel_web_pull_packed_variant_matches((uint32_t)catalog->meta.base_texture_count,
                                               live_variant, authored.frame->texture_id,
                                               (uint32_t)catalog->ntextures, native_variants,
                                               &drawn_variant) ||
        emitted->variant != (size_t)drawn_variant ||
        emitted->texture_ordinal != authored.texture_ordinal)
        return false;

    *out = authored;
    return true;
}

#endif
