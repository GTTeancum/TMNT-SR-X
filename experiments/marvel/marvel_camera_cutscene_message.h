#ifndef MARVEL_CAMERA_CUTSCENE_MESSAGE_H
#define MARVEL_CAMERA_CUTSCENE_MESSAGE_H

#include <stdbool.h>

typedef enum {
    MARVEL_CAMERA_CUTSCENE_MESSAGE_UNAVAILABLE,
    MARVEL_CAMERA_CUTSCENE_MESSAGE_INCOMPLETE,
    MARVEL_CAMERA_CUTSCENE_MESSAGE_COMPLETE
} MarvelCameraCutsceneMessageResult;

typedef struct {
    void *camera;
    /* Real base GameObject2d.ProcessMessage with the original envelope. */
    bool (*process_base_message)(void *, const void *);
    /* Read the actual retained controller and its live virtual
     * TakeoverCamera, not a start-time latch, stop sender, Active or Running.
     * Known absent is a successful false observation. */
    bool (*read_actual_takeover)(void *, bool *);
    bool (*write_line_drag_ratio)(void *, float);
    /* Original Flat=1/no weights/no debug projection of this camera's live
     * CenterPos and its own posOnPath/pathRatio writes. This operation owns
     * their internal argument and storage order. */
    bool (*project_center_and_store_path)(void *);
    bool (*copy_current_to_previous_path_pos)(void *);
    bool (*write_current_speed)(void *, float);
    bool (*clear_current_controller)(void *);
} MarvelCameraCutsceneStopOps;

/* Actual BeatEmUpCamera CutsceneStop handler only. Retain the camera and
 * genuine envelope for the visit. No sender-identity check after base,
 * physical snap, ForceReset, StopCamBlock or release of another owner.
 * INCOMPLETE may follow effects; do not replay or fall back to stock. */
static inline MarvelCameraCutsceneMessageResult marvel_camera_process_cutscene_stop(
    const MarvelCameraCutsceneStopOps *ops, const void *actual_stop)
{
    bool takeover;
    if (!ops || !ops->camera || !actual_stop || !ops->process_base_message ||
        !ops->read_actual_takeover || !ops->clear_current_controller)
        return MARVEL_CAMERA_CUTSCENE_MESSAGE_UNAVAILABLE;
    if (!ops->process_base_message(ops->camera, actual_stop) ||
        !ops->read_actual_takeover(ops->camera, &takeover))
        return MARVEL_CAMERA_CUTSCENE_MESSAGE_INCOMPLETE;
    if (takeover) {
        if (!ops->write_line_drag_ratio || !ops->project_center_and_store_path ||
            !ops->copy_current_to_previous_path_pos || !ops->write_current_speed ||
            !ops->write_line_drag_ratio(ops->camera, -1.0f) ||
            !ops->project_center_and_store_path(ops->camera) ||
            !ops->copy_current_to_previous_path_pos(ops->camera) ||
            !ops->write_current_speed(ops->camera, 0.0f))
            return MARVEL_CAMERA_CUTSCENE_MESSAGE_INCOMPLETE;
    }
    return ops->clear_current_controller(ops->camera)
        ? MARVEL_CAMERA_CUTSCENE_MESSAGE_COMPLETE
        : MARVEL_CAMERA_CUTSCENE_MESSAGE_INCOMPLETE;
}

typedef struct {
    void *camera;
    bool (*process_base_message)(void *, const void *);
    /* Cast the actual sender in the retained envelope to the original
     * controller interface. true with NULL is an observed null/wrong type,
     * not an unavailable sender or failed provider. */
    bool (*read_sender_as_controller)(void *, const void *, void **);
    /* Real camera field and reference ownership. Store NULL as supplied. */
    bool (*write_current_controller)(void *, void *);
} MarvelCameraCutsceneStartOps;

/* Only the positively identified actual CutsceneStart or BossCutsceneStart
 * on this same camera/message owner. These messages share the verified
 * controller assignment; do not also sample TakeoverCamera/Active/Running
 * or move the camera here. An incomplete result may follow base effects. */
static inline MarvelCameraCutsceneMessageResult marvel_camera_process_cutscene_start(
    const MarvelCameraCutsceneStartOps *ops, const void *actual_start)
{
    void *controller = 0;
    if (!ops || !ops->camera || !actual_start || !ops->process_base_message ||
        !ops->read_sender_as_controller || !ops->write_current_controller)
        return MARVEL_CAMERA_CUTSCENE_MESSAGE_UNAVAILABLE;
    if (!ops->process_base_message(ops->camera, actual_start) ||
        !ops->read_sender_as_controller(ops->camera, actual_start, &controller) ||
        !ops->write_current_controller(ops->camera, controller))
        return MARVEL_CAMERA_CUTSCENE_MESSAGE_INCOMPLETE;
    return MARVEL_CAMERA_CUTSCENE_MESSAGE_COMPLETE;
}

#endif
