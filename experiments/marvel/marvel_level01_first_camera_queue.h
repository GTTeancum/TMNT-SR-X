#ifndef MARVEL_LEVEL01_FIRST_CAMERA_QUEUE_H
#define MARVEL_LEVEL01_FIRST_CAMERA_QUEUE_H

#include <stddef.h>
#include "stage01_live.h"

/* Check only the freshly reset original Level01 camera immediately before
 * the first eligible ordinary camera tick. Caller retains the actual live
 * room/camera and the source Reset-produced ordered queue for this visit.
 * Pointers/IDs are already derived from real typed room ownership, not
 * native recollection or sorting. No effects, scheduling, or fallback. */
static inline bool marvel_level01_first_camera_queue(
    MarvelStage01Id actual_camera, MarvelStage01Id admitted_camera,
    MarvelStage01Id real_intro_block, const MarvelStage01Id *actual_queue,
    size_t actual_count, const MarvelStage01CamView *actual_view)
{
    if (!actual_camera || actual_camera != admitted_camera || !real_intro_block ||
        !actual_queue || actual_count != 16 || !actual_view ||
        actual_view->owner || actual_view->current_cutscene || actual_view->takeover ||
        actual_view->queue_head != real_intro_block || actual_queue[0] != real_intro_block)
        return false;

    for (size_t i = 0; i < actual_count; ++i) {
        if (!actual_queue[i])
            return false;
        for (size_t j = 0; j < i; ++j)
            if (actual_queue[j] == actual_queue[i])
                return false;
    }

    return true;
}
#endif
