#ifndef MARVEL_ROOM_EXIT_LOAD_SLOTS_H
#define MARVEL_ROOM_EXIT_LOAD_SLOTS_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "../../include/level_format.h"

/* Preflight against the actual typed tables in the same accepted Level.
 * The caller must already have checked the blob extent, header/version,
 * alignment and table spans. This does not establish authored identity or
 * live enrollment. Payload marks are temporary caller-owned scratch. */
static inline bool marvel_room_exit_load_slots(const LvlObject *objects,
    uint32_t object_count, const LvlRoom *rooms, uint32_t room_count,
    uint32_t payload_count, uint8_t *claimed, size_t claimed_size)
{
    const size_t marks = (size_t)(payload_count / 8u) + (payload_count % 8u != 0u);
    if ((object_count && !objects) || (room_count && !rooms) ||
        object_count > INT32_MAX || room_count > INT32_MAX ||
        (marks && (!claimed || claimed_size < marks)))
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
#endif
