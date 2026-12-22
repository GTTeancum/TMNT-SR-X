#ifndef MARVEL_TITLE_MISSION_SELECTION_ZONE_H
#define MARVEL_TITLE_MISSION_SELECTION_ZONE_H

#include <stdint.h>

typedef struct {
    int32_t x, y, width, height;
} MarvelTitleMissionSelectionZone;

/* Only the already-observed signed rectangle of the real authored
 * AnimatedObjectControl's original GetSelectionZone visit. Keep its
 * origin; width at or below two replaces both extents with ten.
 * No height-triggered fallback, extent clamping, native draw/crop,
 * inferred frame getter order or new input/control owner. The caller
 * supplies a genuine lossless observation; zeroed defaults are not one. */
static inline MarvelTitleMissionSelectionZone marvel_title_mission_selection_zone_value(
    MarvelTitleMissionSelectionZone actual)
{
    if (actual.width <= 2) {
        actual.width = 10;
        actual.height = 10;
    }
    return actual;
}

#endif
