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
#endif
