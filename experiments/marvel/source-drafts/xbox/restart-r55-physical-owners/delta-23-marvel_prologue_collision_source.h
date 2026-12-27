#ifndef MARVEL_PROLOGUE_COLLISION_SOURCE_H
#define MARVEL_PROLOGUE_COLLISION_SOURCE_H
#include "cooked_playfield_read.h"
/* Distinct opt-in original Prologue collision occurrence. No change to
 * the stock/Stage01 resolver, no arbitrary unknown ID fallback. Actual
 * owner must authenticate the source named LoadContent (exact retained
 * decoded payload and actual current Scene/Playfield/source Init visit). */
typedef struct MarvelPrologueCollisionSourceOps {
 void *ctx;
 bool (*owns_actual_playfield)(void*,MarvelCookedBytes source_key,MarvelCookedBytes decoded);
} MarvelPrologueCollisionSourceOps;
bool marvel_prologue_collision_heightmap(const MarvelPrologueCollisionSourceOps*,MarvelCookedBytes source_key,MarvelCookedBytes decoded,
    MarvelCookedTileLayer *actual_collision,MarvelCookedHeight *rows,size_t count);
#endif
