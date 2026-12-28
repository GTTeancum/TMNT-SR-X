#ifndef MARVEL_ORIGINAL_CAMBLOCK_CLEANUP_H
#define MARVEL_ORIGINAL_CAMBLOCK_CLEANUP_H
#include "marvel_original_camblock_wave_object.h"
#include <stdint.h>
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
typedef struct MarvelOriginalWaveContent MarvelOriginalWaveContent;
typedef struct MarvelOriginalCamBlockCleanupOps {
    bool (*get_wave_content)(void *, const MarvelOriginalCamBlock *, MarvelOriginalWaveContent **);
    bool (*get_count)(void *, MarvelOriginalWaveContent *, int32_t *);
    bool (*get_item)(void *, MarvelOriginalWaveContent *, int32_t, const MarvelOriginalGameObject2d **);
    bool (*remove_at)(void *, MarvelOriginalWaveContent *, int32_t);
    bool (*set_force_delay_next_wave)(void *, const MarvelOriginalCamBlock *, bool);
    MarvelOriginalCamBlockWaveObjectOps wave_object;
} MarvelOriginalCamBlockCleanupOps;
/* #755. Distinguishes actual #759 false from operation failure; prior successful mutations remain. Requires genuine retained original list & field owners. */
bool marvel_original_camblock_cleanup_wave(const MarvelOriginalCamBlockCleanupOps *, void *, const MarvelOriginalCamBlock *);
#endif
