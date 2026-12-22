#ifndef MARVEL_ATTACK_FIRST_FRAME_RECORDS_H
#define MARVEL_ATTACK_FIRST_FRAME_RECORDS_H
#include "marvel_extension_records.h"
#include <stdbool.h>
#include <stddef.h>

/* Semantic records only; not a binary/wire ABI. */
/* Proof of an exact canonical first token, not a managed enum ABI. Unsupported
 * spellings, numeric input and combinations stay opaque. */
typedef enum {
    MARVEL_FRAME_REACTION_UNQUALIFIED = 0,
    MARVEL_FRAME_REACTION_END_OF_ANTIC,
    MARVEL_FRAME_REACTION_START_OF_RECOVERY,
    MARVEL_FRAME_REACTION_SHOOT,
    MARVEL_FRAME_REACTION_HURT,
    MARVEL_FRAME_REACTION_ARMOR_OFF,
    MARVEL_FRAME_REACTION_LANDED,
    MARVEL_FRAME_REACTION_TEAM_SPECIAL_HOLD
} MarvelExtAttackReactionToken;

typedef struct {
    uint32_t source_message;          /* original ordinal within frame */
    uint32_t only_trigger_once;       /* canonical serialized bool */
    MarvelExtText authored_value;     /* verbatim typed custom Type 1 value, opaque */
    MarvelExtAttackReactionToken canonical_token;
} MarvelExtAttackFirstFrameReaction;

typedef struct {
    MarvelExtText authored_asset;
    uint64_t packed_manifest_key;     /* externally authenticated pack identity */
    uint32_t authored_clip, native_clip;
    uint32_t authored_frame, native_frame;  /* absolute first-frame ordinals */
    uint32_t source_slot_count;       /* includes every unprojected message kind */
    MarvelExtRows reactions;           /* input order, subset: typed Type 1 only */
} MarvelExtAttackFirstFrame;

/* Cardinality only; this does not inspect the actual table or its ordinals. */
static inline int marvel_ext_attack_first_frame_all_slots(const MarvelExtAttackFirstFrame *f)
{
    return f && f->source_slot_count == f->reactions.count;
}
/* Prep record shape only, over a genuine complete retained reaction table.
 * Validate the physical slice, bounded source ordinals and original order
 * without pretending it is a full frame or authorized dispatch. Mixed
 * frames may have gaps for other message kinds; if cardinality also equals
 * source_slot_count, strict order and bounds prove exact coverage.
 * Canonical-token misses and raw text remain opaque; no parser or events. */
static inline bool marvel_ext_attack_first_frame_ordered_reactions(
    const MarvelExtAttackFirstFrame *f,
    const MarvelExtAttackFirstFrameReaction *table, size_t table_count)
{
    if (!f || table_count > SIZE_MAX / sizeof(*table) ||
        (table_count && !table) || f->source_slot_count > UINT8_MAX ||
        f->reactions.count > f->source_slot_count ||
        f->reactions.first > table_count ||
        f->reactions.count > table_count - f->reactions.first)
        return false;

    const size_t first = f->reactions.first;
    uint32_t previous = 0;
    for (size_t i = 0; i < f->reactions.count; ++i) {
        const MarvelExtAttackFirstFrameReaction *row = &table[first + i];
        if (row->source_message >= f->source_slot_count ||
            (i && row->source_message <= previous) || row->only_trigger_once > 1u)
            return false;
        previous = row->source_message;
    }
    return true;
}
/* Relative references into the accepted text area, never C strings.
 * Empty is canonical {0,0}; a nonempty reference must be representable
 * in the existing uint32 semantic record and lie in the real area. */
static inline bool marvel_ext_attack_text_range(MarvelExtText text, size_t text_bytes)
{
    if (!text.length) return text.offset == 0;
    return text.length <= UINT32_MAX - text.offset &&
        text.offset <= text_bytes && text.length <= text_bytes - text.offset;
}

/* Prep validation of this actual retained frame slice and the exact
 * same committed text area's byte extent. Checks references alone,
 * not source bytes, origin, token spelling, encoding or dispatch.
 * Existing projection requires a genuine nonempty authored asset key. */
static inline bool marvel_ext_attack_first_frame_text_ranges(
    const MarvelExtAttackFirstFrame *f,
    const MarvelExtAttackFirstFrameReaction *table, size_t table_count,
    size_t text_bytes)
{
    if (!marvel_ext_attack_first_frame_ordered_reactions(f, table, table_count) ||
        !f->authored_asset.length ||
        !marvel_ext_attack_text_range(f->authored_asset, text_bytes))
        return false;

    const size_t first = f->reactions.first;
    for (size_t i = 0; i < f->reactions.count; ++i)
        if (!marvel_ext_attack_text_range(table[first + i].authored_value, text_bytes))
            return false;
    return true;
}
typedef enum {
    MARVEL_ATTACK_FRAME_REACTION_SLOT_UNAVAILABLE = 0,
    MARVEL_ATTACK_FRAME_REACTION_SLOT_NOT_PROJECTED,
    MARVEL_ATTACK_FRAME_REACTION_SLOT_FOUND
} MarvelAttackFrameReactionSlotResult;

/* Prep lookup in one already authenticated, retained exact frame record
 * and its committed semantic rows/text extent. The requested slot is the
 * original message occurrence, not the compact reaction-array index.
 * A gap reports only no projected Type 1 record at that slot; it is not
 * evidence of no authored message, no callback, or a string substitute.
 * Copy only the existing semantic row into disjoint output on FOUND.
 * Text is still a relative reference and any token remains as stored. */
static inline MarvelAttackFrameReactionSlotResult marvel_ext_attack_first_frame_reaction_at(
    const MarvelExtAttackFirstFrame *f,
    const MarvelExtAttackFirstFrameReaction *table, size_t table_count,
    size_t text_bytes, uint32_t original_slot, MarvelExtAttackFirstFrameReaction *out)
{
    if (!f || !out || original_slot >= f->source_slot_count ||
        !marvel_ext_attack_first_frame_text_ranges(f, table, table_count, text_bytes))
        return MARVEL_ATTACK_FRAME_REACTION_SLOT_UNAVAILABLE;

    const size_t first = f->reactions.first;
    for (size_t i = 0; i < f->reactions.count; ++i) {
        const MarvelExtAttackFirstFrameReaction *row = &table[first + i];
        if (row->source_message > original_slot)
            break;
        if (row->source_message == original_slot) {
            *out = *row;
            return MARVEL_ATTACK_FRAME_REACTION_SLOT_FOUND;
        }
    }
    return MARVEL_ATTACK_FRAME_REACTION_SLOT_NOT_PROJECTED;
}
#endif
