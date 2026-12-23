#ifndef MARVEL_FIRST_HERO_DRAW_MATERIAL_H
#define MARVEL_FIRST_HERO_DRAW_MATERIAL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_HERO_DRAW_MATERIAL_UNKNOWN = 0,
    MARVEL_HERO_DRAW_MATERIAL_NO_AUTHORED_ROW,
    MARVEL_HERO_DRAW_MATERIAL_AUTHORED_ROW
} MarvelHeroDrawMaterialKind;

typedef struct {
    MarvelHeroDrawMaterialKind authored_material;
    MarvelHeroDrawMaterialKind native_material;
    uint32_t native_variant_count;
    int32_t expected_native_variant;
    int32_t submitted_native_variant;
    uint32_t native_palette_row_count;
    int32_t expected_native_palette_row;
    int32_t submitted_native_palette_row;
} MarvelHeroDrawMaterialObservation;

/* Same genuine actor, animator, authored frame/image and corresponding
 * native draw unit, held through the visit. The source provider must
 * actually observe the effective authored image/row (not a saved value
 * alone), and the full writer receipt maps those to expected native
 * indices. The native provider observes the arguments before any
 * clamp/default and attests material kind for the reached draw unit,
 * not from a whole-set palette count. NO_AUTHORED_ROW can include a
 * separately qualified intrinsic atlas palette; it is not a default row.
 * No geometry, coverage, palette bytes, image visibility or draw occurs. */
static inline bool marvel_first_hero_draw_material_exact(
    const MarvelHeroDrawMaterialObservation *observed)
{
    if (!observed ||
        observed->authored_material != observed->native_material ||
        observed->expected_native_variant < 0 ||
        observed->submitted_native_variant != observed->expected_native_variant ||
        (uint32_t)observed->expected_native_variant >= observed->native_variant_count)
        return false;

    switch (observed->authored_material) {
    case MARVEL_HERO_DRAW_MATERIAL_NO_AUTHORED_ROW:
        return true;
    case MARVEL_HERO_DRAW_MATERIAL_AUTHORED_ROW:
        return observed->expected_native_palette_row >= 0 &&
               observed->submitted_native_palette_row ==
                   observed->expected_native_palette_row &&
               (uint32_t)observed->expected_native_palette_row <
                   observed->native_palette_row_count;
    default:
        return false;
    }
}
#endif
