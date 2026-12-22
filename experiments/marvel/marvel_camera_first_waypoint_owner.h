#ifndef MARVEL_CAMERA_FIRST_WAYPOINT_OWNER_H
#define MARVEL_CAMERA_FIRST_WAYPOINT_OWNER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    MARVEL_CAMERA_WAYPOINT_ROW_UNAVAILABLE,
    MARVEL_CAMERA_WAYPOINT_ROW_NOT_CONTAINER,
    MARVEL_CAMERA_WAYPOINT_ROW_CONTAINER
} MarvelCameraWaypointRowKind;

typedef struct {
    MarvelCameraWaypointRowKind kind;
    uint64_t actual_container;
} MarvelCameraWaypointRow;

typedef enum {
    MARVEL_CAMERA_WAYPOINT_UNAVAILABLE,
    MARVEL_CAMERA_WAYPOINT_ABSENT,
    MARVEL_CAMERA_WAYPOINT_FOUND
} MarvelCameraWaypointSelection;

/* The original Init/Reset source chooses the first assignable
 * WaypointContainer in this camera's actual effective scene cache. Visit
 * only a genuine retained ordered view with its real extent, not serialized
 * order or a filtered list. No point reads, Active filter, geometry or
 * runtime install. A found container can have zero/one/degenerate points;
 * later usable rows may not replace it. Unknown prior rows block selection.
 * The positive identity is borrowed from that same retained view;
 * only FOUND writes the caller's separate result cell. */
static inline MarvelCameraWaypointSelection marvel_camera_first_waypoint_owner(
    bool has_actual_view, const MarvelCameraWaypointRow *rows, size_t count,
    uint64_t *out)
{
    if (!has_actual_view || !out || count > SIZE_MAX / sizeof(*rows) || (count && !rows))
        return MARVEL_CAMERA_WAYPOINT_UNAVAILABLE;
    for (size_t i = 0; i < count; ++i) {
        const MarvelCameraWaypointRow *const row = &rows[i];
        if (row->kind == MARVEL_CAMERA_WAYPOINT_ROW_CONTAINER) {
            if (!row->actual_container)
                return MARVEL_CAMERA_WAYPOINT_UNAVAILABLE;
            *out = row->actual_container;
            return MARVEL_CAMERA_WAYPOINT_FOUND;
        }
        if (row->kind != MARVEL_CAMERA_WAYPOINT_ROW_NOT_CONTAINER)
            return MARVEL_CAMERA_WAYPOINT_UNAVAILABLE;
    }
    return MARVEL_CAMERA_WAYPOINT_ABSENT;
}

#endif
