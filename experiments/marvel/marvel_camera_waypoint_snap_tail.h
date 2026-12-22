#ifndef MARVEL_CAMERA_WAYPOINT_SNAP_TAIL_H
#define MARVEL_CAMERA_WAYPOINT_SNAP_TAIL_H

#include <stdbool.h>

typedef enum {
    MARVEL_CAMERA_SNAP_TAIL_UNAVAILABLE,
    MARVEL_CAMERA_SNAP_TAIL_INCOMPLETE,
    MARVEL_CAMERA_SNAP_TAIL_COMPLETE
} MarvelCameraSnapTailResult;

typedef struct {
    void *camera;
    bool (*set_force_reset)(void *);
    /* Original stores to both _lineDragRatio and pathRatio, including their
     * true relative order. The argument is the real successful Flat ratio. */
    bool (*store_snap_ratios)(void *, float);
    /* Actual GetPosAtRatio on the retained source path and its posOnPath
     * store, including original argument reads. */
    bool (*resolve_and_store_path_position)(void *);
    /* Real Position setter with posOnPath - (Size / Zoom) / 2 from this
     * same camera. Preserve original observers and operand read order. */
    bool (*publish_actual_position)(void *);
    bool (*snap_actual_destination)(void *);
    bool (*force_group_target_refresh)(void *);
    /* Original descending segment selection, not a new path or drag
     * calculation and not the last serialized point by default. */
    bool (*select_actual_drag_segment_descending)(void *);
} MarvelCameraSnapTailOps;

/* Original positive SnapToClosestWaypoint tail only. The caller already
 * proved a real retained path, the original controller guard permits
 * this snap (a controller is not required), and a successful Flat ratio
 * rather than the original failure sentinel. This does
 * not fetch/recompute those observations, snap just because takeover
 * ended, or perform camera Reset. Incomplete is not retryable. */
static inline MarvelCameraSnapTailResult marvel_camera_commit_waypoint_snap(
    const MarvelCameraSnapTailOps *ops, float actual_successful_ratio)
{
    if (!ops || !ops->camera || !ops->set_force_reset || !ops->store_snap_ratios ||
        !ops->resolve_and_store_path_position || !ops->publish_actual_position ||
        !ops->snap_actual_destination || !ops->force_group_target_refresh ||
        !ops->select_actual_drag_segment_descending)
        return MARVEL_CAMERA_SNAP_TAIL_UNAVAILABLE;
    if (!ops->set_force_reset(ops->camera) ||
        !ops->store_snap_ratios(ops->camera, actual_successful_ratio) ||
        !ops->resolve_and_store_path_position(ops->camera) ||
        !ops->publish_actual_position(ops->camera) ||
        !ops->snap_actual_destination(ops->camera) ||
        !ops->force_group_target_refresh(ops->camera) ||
        !ops->select_actual_drag_segment_descending(ops->camera))
        return MARVEL_CAMERA_SNAP_TAIL_INCOMPLETE;
    return MARVEL_CAMERA_SNAP_TAIL_COMPLETE;
}

#endif
