#ifndef MARVEL_ROOM_EXIT_LOAD_SLOTS_H
#define MARVEL_ROOM_EXIT_LOAD_SLOTS_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "../../include/level_format.h"

static inline size_t marvel_room_exit_mark_bytes(uint32_t payload_count)
{
    return (size_t)(payload_count / 8u) + (payload_count % 8u != 0u);
}

/* Check flat target addresses without forming either one-past pointer. */
static inline bool marvel_room_exit_marks_disjoint(const uint8_t *claimed, size_t marks,
    const void *retained, size_t retained_size)
{
    if (!marks || !retained_size)
        return true;
    if (!claimed || !retained)
        return false;
    const uintptr_t a = (uintptr_t)claimed, b = (uintptr_t)retained;
    if (marks - 1 > UINTPTR_MAX - a || retained_size - 1 > UINTPTR_MAX - b)
        return false;
    return a < b ? b - a >= marks : a - b >= retained_size;
}

/* Preflight against the actual typed tables in the same accepted Level.
 * The caller must already have checked the blob extent, header/version,
 * alignment and table spans. This does not establish authored identity or
 * live enrollment. The writable marks must not overlap either table. */
static inline bool marvel_room_exit_load_slots(const LvlObject *objects,
    uint32_t object_count, const LvlRoom *rooms, uint32_t room_count,
    uint32_t payload_count, uint8_t *claimed, size_t claimed_size)
{
    const size_t marks = marvel_room_exit_mark_bytes(payload_count);
    if ((object_count && !objects) || (room_count && !rooms) ||
        object_count > INT32_MAX || room_count > INT32_MAX ||
        object_count > SIZE_MAX / sizeof *objects || room_count > SIZE_MAX / sizeof *rooms ||
        (marks && (!claimed || claimed_size < marks)) ||
        !marvel_room_exit_marks_disjoint(claimed, marks, objects,
                                       (size_t)object_count * sizeof *objects) ||
        !marvel_room_exit_marks_disjoint(claimed, marks, rooms,
                                       (size_t)room_count * sizeof *rooms))
        return false;

    uint32_t placed = 0;
    while (placed < object_count && !(objects[placed].flags & LVL_OBJ_POOLED))
        ++placed;
    for (uint32_t room = 0; room < room_count; ++room) {
        const int32_t first = rooms[room].firstObject;
        const int32_t count = rooms[room].objectCount;
        if (first < 0 || count < 0 || (uint32_t)first > placed ||
            (uint32_t)count > placed - (uint32_t)first)
            return false;
    }
    if (marks)
        memset(claimed, 0, marks);
    for (uint32_t i = 0; i < object_count; ++i) {
        const LvlObject *object = &objects[i];
        if (object->kind != LVL_OBJ_ROOM_EXIT)
            continue;
        if (i >= placed || object->data < 0 || (uint32_t)object->data >= payload_count)
            return false;
        if (room_count) {
            bool found = false;
            for (uint32_t room = 0; room < room_count; ++room) {
                const uint32_t first = (uint32_t)rooms[room].firstObject;
                if (i >= first && i - first < (uint32_t)rooms[room].objectCount) {
                    if (found)
                        return false; /* native would use the last range */
                    found = true;
                }
            }
            if (!found)
                return false; /* native default room 0 is not provenance */
        }
        /* No room table means one native room with the placed prefix only. */
        const uint32_t slot = (uint32_t)object->data;
        const uint8_t bit = (uint8_t)(1u << (slot % 8u));
        if (claimed[slot / 8u] & bit)
            return false; /* both rows would construct on the same address */
        claimed[slot / 8u] |= bit;
    }
    return true;
}

/* Do not form a table pointer until its complete span is inside the decoded
 * allocation. Empty tables need no backing and are never dereferenced. */
static inline bool marvel_room_exit_table_span(const uint8_t *blob, size_t size,
    uint32_t offset, uint32_t count, size_t stride, size_t alignment)
{
    return !count || (offset >= sizeof(LvlHeader) && offset <= size &&
           count <= (size - offset) / stride &&
           (uintptr_t)(blob + offset) % alignment == 0);
}

/* Decoded Level entry, for use before freeSets or the first room-table read.
 * Checks only the tables needed for exit slot admission, not the rest of the
 * Level, receipt origin, strings, payload values or successful enrollment. */
static inline bool marvel_room_exit_load_blob_slots(const void *decoded,
    size_t size, uint32_t native_room_limit, uint8_t *claimed, size_t claimed_size)
{
    const uint8_t *blob = decoded;
    if (!blob || size < sizeof(LvlHeader) ||
        (uintptr_t)blob % _Alignof(LvlHeader) != 0 || !native_room_limit)
        return false;
    const LvlHeader *header = decoded;
    if (header->magic != LVL_MAGIC || header->version != LVL_VERSION ||
        header->roomCount > native_room_limit ||
        !marvel_room_exit_table_span(blob, size, header->objectsOffset,
            header->objectCount, sizeof(LvlObject), _Alignof(LvlObject)) ||
        !marvel_room_exit_table_span(blob, size, header->roomsOffset,
            header->roomCount, sizeof(LvlRoom), _Alignof(LvlRoom)) ||
        !marvel_room_exit_table_span(blob, size, header->roomExitsOffset,
            header->roomExitCount, sizeof(LvlRoomExit), _Alignof(LvlRoomExit)))
        return false;

    /* Protect the whole decoded artifact, including the header, the exit
     * payloads and other bytes subsequent native consumers may trust. */
    if (!marvel_room_exit_marks_disjoint(claimed, marvel_room_exit_mark_bytes(header->roomExitCount),
                                       decoded, size))
        return false;

    const LvlObject *objects = header->objectCount ?
        (const LvlObject *)(blob + header->objectsOffset) : NULL;
    const LvlRoom *rooms = header->roomCount ?
        (const LvlRoom *)(blob + header->roomsOffset) : NULL;
    return marvel_room_exit_load_slots(objects, header->objectCount, rooms,
        header->roomCount, header->roomExitCount, claimed, claimed_size);
}

typedef struct MarvelRoomExitPreparedLevel {
    const char *selected_path; /* exact logical load key for the selected mode */
    const void *decoded;       /* retained exact input to the authorized compressor */
    size_t decoded_size;
} MarvelRoomExitPreparedLevel;

/* A narrow match for the selected product's already-authenticated writer
 * transaction. Compare the actual readLevel result, never a second path
 * read. This neither authenticates the expected record nor qualifies other
 * Level tables; the product must establish both before allowing a load. */
static inline bool marvel_room_exit_match_packed_level(
    const MarvelRoomExitPreparedLevel *expected, const char *actual_path,
    const void *actual_decoded, size_t actual_size, uint32_t native_room_limit,
    uint8_t *claimed, size_t claimed_size)
{
    if (!expected || !expected->selected_path || !actual_path ||
        !expected->selected_path[0] || strcmp(expected->selected_path, actual_path) ||
        !expected->decoded || !actual_decoded || actual_size != expected->decoded_size ||
        actual_size < sizeof(LvlHeader) || (uintptr_t)actual_decoded % _Alignof(LvlHeader) != 0 ||
        memcmp(expected->decoded, actual_decoded, actual_size))
        return false;

    /* The aligned header is in bounds. The decode entry still owns all
     * format checks. Guard only the prefix it can write, including against
     * the independently retained expected lease. */
    const LvlHeader *header = actual_decoded;
    const size_t marks = marvel_room_exit_mark_bytes(header->roomExitCount);
    if (marks && (claimed_size < marks ||
        !marvel_room_exit_marks_disjoint(claimed, marks, expected, sizeof *expected) ||
        !marvel_room_exit_marks_disjoint(claimed, marks, expected->decoded, actual_size) ||
        !marvel_room_exit_marks_disjoint(claimed, marks, expected->selected_path,
                                       strlen(expected->selected_path) + 1) ||
        !marvel_room_exit_marks_disjoint(claimed, marks, actual_path,
                                       strlen(actual_path) + 1)))
        return false;

    return marvel_room_exit_load_blob_slots(actual_decoded, actual_size,
        native_room_limit, claimed, claimed_size);
}
#endif
