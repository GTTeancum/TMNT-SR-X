#ifndef MARVEL_TSTG_BODY_FLOOR_H
#define MARVEL_TSTG_BODY_FLOOR_H

#include "marvel_tstg_world_floor.h"

typedef enum {
    MARVEL_TSTG_BODY_FLOOR_UNAVAILABLE,
    MARVEL_TSTG_BODY_FLOOR_ACTUAL_EMPTY,
    MARVEL_TSTG_BODY_FLOOR_ACTUAL_SAMPLE
} MarvelTstgBodyFloorResult;

/* Scoped RigidBody.FindFloorHeight3D footprint reduction. The body box
 * is the actual caller's positive-size box, not an authored default.
 * Use the same admitted room throughout; no wall sweep, body move,
 * collision flag mutation, or manufacture of a floor on failure.
 * Empty is an original result distinct from a selected sample at 0.
 * Only ACTUAL_SAMPLE writes separate caller output storage. */
static inline MarvelTstgBodyFloorResult marvel_tstg_body_floor(
    const MarvelTstgFloorView *view, BodyBox box, float x, float y,
    MarvelTstgFloorSample *out)
{
    if (!view || !view->map || view->map->tileSize <= 0 ||
        !out || box.w <= 0 || box.h <= 0)
        return MARVEL_TSTG_BODY_FLOOR_UNAVAILABLE;

    const int64_t right = (int64_t)box.x + box.w - 1;
    const int64_t bottom = (int64_t)box.y + box.h - 1;
    if (right < INT32_MIN || right > INT32_MAX ||
        bottom < INT32_MIN || bottom > INT32_MAX)
        return MARVEL_TSTG_BODY_FLOOR_UNAVAILABLE;

    const int corners[4][2] = {
        {box.x, box.y}, {(int)right, box.y},
        {box.x, (int)bottom}, {(int)right, (int)bottom}
    };
    int16_t best_height = 0; /* the source Empty selection threshold */
    bool have_sample = false;
    MarvelTstgFloorSample best;

    if (box.w > view->map->tileSize || box.h > view->map->tileSize) {
        const int center_x = box.x + box.w / 2;
        const int center_y = box.y + box.h / 2;
        if (!marvel_tstg_world_floor(view, (float)center_x + x,
                                     (float)center_y + y, &best))
            return MARVEL_TSTG_BODY_FLOOR_UNAVAILABLE;
        have_sample = true;
        best_height = best.height;
    }
    for (unsigned i = 0; i < 4; ++i) {
        MarvelTstgFloorSample candidate;
        if (!marvel_tstg_world_floor(view, (float)corners[i][0] + x,
                                     (float)corners[i][1] + y, &candidate))
            return MARVEL_TSTG_BODY_FLOOR_UNAVAILABLE;
        /* Strict comparison preserves the earlier whole sample on a tie. */
        if (candidate.height > best_height) {
            best = candidate;
            best_height = candidate.height;
            have_sample = true;
        }
    }
    if (!have_sample)
        return MARVEL_TSTG_BODY_FLOOR_ACTUAL_EMPTY;
    *out = best;
    return MARVEL_TSTG_BODY_FLOOR_ACTUAL_SAMPLE;
}

#endif
