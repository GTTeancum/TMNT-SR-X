#ifndef MARVEL_LEVEL_STAGE_RETAINED_ADMISSION_H
#define MARVEL_LEVEL_STAGE_RETAINED_ADMISSION_H

#include "room-exit-load-slots.h"

/* Exact immutable leases from one already-authorized Level writer
 * transaction, not inferred from a runtime path or an untrusted digest.
 * Product owns the expected Level, the room array and all backing bytes
 * through publication/refusal. Room entries use the actual writer ordinal. */
typedef struct MarvelExpectedStageLease {
    const char *stage_path;
    const void *bytes;
    size_t size;
} MarvelExpectedStageLease;

typedef struct MarvelLevelStageAdmission {
    MarvelRoomExitPreparedLevel expected_level;
    const MarvelExpectedStageLease *expected_rooms;
    size_t expected_room_count;
    uint32_t native_room_limit;
    uint8_t *exit_claims;
    size_t exit_claims_size;
    /* Initially zero. These borrow the actual Level allocation only. */
    const void *admitted;
    size_t admitted_size;
} MarvelLevelStageAdmission;

/* One flat-address overlap check without computing either end address.
 * The owner supplies valid retained objects and string starts. */
static inline bool marvel_level_stage_disjoint(const void *first, size_t first_size,
                                               const void *second, size_t second_size)
{
    if (!first_size || !second_size)
        return true;
    if (!first || !second)
        return false;
    const uintptr_t a = (uintptr_t)first, b = (uintptr_t)second;
    if (first_size - 1 > UINTPTR_MAX - a || second_size - 1 > UINTPTR_MAX - b)
        return false;
    return a < b ? b - a >= first_size : a - b >= second_size;
}

/* Claims and admission publication both write. Require those two
 * writable regions to be mutually exclusive and separate from every
 * retained input they could otherwise change after validation. Inputs
 * may still share backing with one another. This is not a lifetime or
 * readable-memory proof: every nonempty span and C string stays valid. */
static inline bool marvel_level_stage_borrow_isolated(const MarvelLevelStageAdmission *a,
    const void *borrow, size_t size)
{
    return marvel_level_stage_disjoint(a, sizeof *a, borrow, size) &&
           marvel_level_stage_disjoint(a->exit_claims, a->exit_claims_size, borrow, size);
}

static inline bool marvel_level_stage_attempt_storage_isolated(const MarvelLevelStageAdmission *a,
    const char *selected_path, const void *actual, size_t actual_size)
{
    if (!selected_path || !a->expected_level.selected_path ||
        a->expected_room_count > SIZE_MAX / sizeof *a->expected_rooms ||
        !marvel_level_stage_disjoint(a->exit_claims, a->exit_claims_size, a, sizeof *a) ||
        !marvel_level_stage_borrow_isolated(a, actual, actual_size) ||
        !marvel_level_stage_borrow_isolated(a, a->expected_level.decoded,
                                            a->expected_level.decoded_size) ||
        !marvel_level_stage_borrow_isolated(a, a->expected_rooms,
                                            a->expected_room_count * sizeof *a->expected_rooms) ||
        !marvel_level_stage_borrow_isolated(a, selected_path, strlen(selected_path) + 1) ||
        !marvel_level_stage_borrow_isolated(a, a->expected_level.selected_path,
                                            strlen(a->expected_level.selected_path) + 1))
        return false;

    for (size_t k = 0; k < a->expected_room_count; ++k) {
        const MarvelExpectedStageLease *room = &a->expected_rooms[k];
        if (!room->stage_path ||
            !marvel_level_stage_borrow_isolated(a, room->stage_path,
                                                strlen(room->stage_path) + 1) ||
            !marvel_level_stage_borrow_isolated(a, room->bytes, room->size))
            return false;
    }
    return true;
}

/* Call from the existing admitLevel before room file acquisition. The exact
 * Level artifact must already have been joined by the writer to the retained
 * Stage leases; this check does not create or authenticate that join. */
static inline bool marvel_level_stage_admit_level(MarvelLevelStageAdmission *a,
    const char *selected_path, const void *actual, size_t actual_size)
{
    if (!a || a->admitted || a->admitted_size || !a->expected_rooms ||
        !a->expected_room_count ||
        a->expected_room_count > a->native_room_limit ||
        !marvel_level_stage_attempt_storage_isolated(a, selected_path, actual, actual_size) ||
        !marvel_room_exit_match_packed_level(&a->expected_level, selected_path,
            actual, actual_size, a->native_room_limit, a->exit_claims,
            a->exit_claims_size))
        return false;

    const LvlHeader *header = actual;
    if (header->roomCount != a->expected_room_count)
        return false;

    /* match_packed_level preflights the full room table before this cast. */
    const LvlRoom *rooms = (const LvlRoom *)((const uint8_t *)actual + header->roomsOffset);
    for (uint32_t i = 0; i < header->roomCount; ++i) {
        const MarvelExpectedStageLease *expected = &a->expected_rooms[i];
        if (!expected->stage_path || !expected->stage_path[0] ||
            !expected->bytes || !expected->size ||
            !rooms[i].stagePath[0] ||
            !memchr(rooms[i].stagePath, 0, sizeof rooms[i].stagePath) ||
            strcmp(rooms[i].stagePath, expected->stage_path))
            return false;
    }

    a->admitted = actual;
    a->admitted_size = actual_size;
    return true;
}

/* Call only for the one already-acquired buffer; do not open the path
 * again. Rebound the current room table and require the same admitted
 * Level, ordinal, and exact borrowed path before comparing Stage bytes.
 * This is a structural recheck, not re-admission or replacement for the
 * owner's immutable Level, expected leases, and actual readable backing. */
static inline bool marvel_level_stage_admit_room(const MarvelLevelStageAdmission *a,
    const void *actual_level, size_t level_size, unsigned room, const char *path,
    const void *stage, size_t stage_size)
{
    if (!a || !a->admitted || actual_level != a->admitted ||
        level_size != a->admitted_size || level_size < sizeof(LvlHeader) ||
        (uintptr_t)actual_level % _Alignof(LvlHeader) ||
        !a->expected_rooms || room >= a->expected_room_count ||
        a->expected_room_count > a->native_room_limit ||
        a->expected_room_count > SIZE_MAX / sizeof *a->expected_rooms ||
        !stage || !stage_size)
        return false;

    const LvlHeader *header = actual_level;
    if (header->magic != LVL_MAGIC || header->version != LVL_VERSION ||
        header->roomCount != a->expected_room_count ||
        !marvel_room_exit_table_span(actual_level, level_size, header->roomsOffset,
            header->roomCount, sizeof(LvlRoom), _Alignof(LvlRoom)))
        return false;

    const LvlRoom *rooms = (const LvlRoom *)((const uint8_t *)actual_level + header->roomsOffset);
    const LvlRoom *row = &rooms[room];
    const MarvelExpectedStageLease *expected = &a->expected_rooms[room];
    return path == row->stagePath && row->stagePath[0] &&
           memchr(row->stagePath, 0, sizeof row->stagePath) &&
           expected->stage_path && !strcmp(row->stagePath, expected->stage_path) &&
           expected->bytes && stage_size == expected->size &&
           !memcmp(stage, expected->bytes, stage_size);
}

/* Revoke only a published borrow, before Level memory can free. A refused
 * fresh attempt never published and needs no writes here. The owner keeps
 * this control block disjoint and releases its expected leases separately. */
static inline void marvel_level_stage_revoke(MarvelLevelStageAdmission *a)
{
    if (a && a->admitted) {
        a->admitted = NULL;
        a->admitted_size = 0;
    }
}

#endif
