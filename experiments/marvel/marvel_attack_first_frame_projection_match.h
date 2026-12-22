#ifndef MARVEL_ATTACK_FIRST_FRAME_PROJECTION_MATCH_H
#define MARVEL_ATTACK_FIRST_FRAME_PROJECTION_MATCH_H

#include "marvel_attack_first_frame_project.h"

/* Caller already proved a canonical in-area reference and holds both
 * the genuine authored span and the exact committed byte area. */
static inline bool marvel_attack_first_frame_text_equal_in_area(
    MarvelCookedBytes raw, MarvelExtText stored, const uint8_t *area)
{
    return raw.size == stored.length &&
        (!raw.size || (raw.data && !memcmp(raw.data, area + stored.offset, raw.size)));
}

/* Read-only prep agreement for one unfiltered original first-frame
 * projection. The catalog, accepted asset identity, semantic frame, row
 * table and committed text area must be genuine complete immutable borrows
 * throughout; an equal shape or byte sequence does not authenticate their
 * origin or bind them to a native asset. No lookup, parsing or dispatch. */
static inline bool marvel_attack_first_frame_projection_matches_authored(
    const MarvelStockAnimCatalog *catalog, MarvelCookedBytes actual_catalog_identity,
    const MarvelExtAttackFirstFrame *frame,
    const MarvelExtAttackFirstFrameReaction *table, size_t table_count,
    const uint8_t *text_area, size_t text_bytes)
{
    if (!catalog || !catalog->clips || !catalog->frames || !text_area ||
        catalog->meta.clips != catalog->nclips || catalog->nclips > UINT16_MAX ||
        !marvel_ext_attack_first_frame_text_ranges(frame, table, table_count, text_bytes) ||
        frame->authored_clip != frame->native_clip || frame->authored_clip >= catalog->nclips ||
        frame->authored_frame != frame->native_frame ||
        !marvel_attack_first_frame_text_equal_in_area(actual_catalog_identity,
                                                     frame->authored_asset, text_area))
        return false;

    const MarvelStockAnimClipRecord *clip = &catalog->clips[frame->authored_clip];
    if (clip->first_frame != frame->authored_frame || clip->first_frame >= catalog->nframes ||
        !clip->value.frame_count || clip->value.frame_count > UINT16_MAX ||
        clip->value.frame_count > catalog->nframes - clip->first_frame)
        return false;

    const MarvelStockAnimRange source = catalog->frames[clip->first_frame].messages;
    if (source.count != frame->source_slot_count ||
        source.offset > catalog->nmessages || source.count > catalog->nmessages - source.offset ||
        (source.count && !catalog->messages))
        return false;

    const size_t first = frame->reactions.first;
    size_t j = 0;
    for (size_t i = 0; i < source.count; ++i) {
        const MarvelCookedFrameMessage *msg = &catalog->messages[source.offset + i];
        if (!marvel_attack_first_frame_is_reaction(msg)) continue;
        if (j >= frame->reactions.count) return false;
        const MarvelExtAttackFirstFrameReaction *row = &table[first + j];
        if (row->source_message != i || row->only_trigger_once != (msg->only_once ? 1u : 0u) ||
            !marvel_attack_first_frame_text_equal_in_area(msg->value, row->authored_value, text_area) ||
            row->canonical_token != marvel_attack_first_frame_canonical_token(msg->value))
            return false;
        ++j;
    }
    return j == frame->reactions.count;
}

#endif
