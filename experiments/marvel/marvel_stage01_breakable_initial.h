#ifndef MARVEL_STAGE01_BREAKABLE_INITIAL_H
#define MARVEL_STAGE01_BREAKABLE_INITIAL_H
#include "marvel_stage01_live_subtype.h"
/* Source retained TintedFlashAnimation.CreateLerp mode0,
 * fixed source delay .01, exact original field color. */
typedef struct {
    const MarvelStage01TypedActor*source;
    MarvelCookedBytes idle,source_knockdown_sound;
    uint8_t hurt_frames[20][4];
    bool can_only_ground,playfield,repulse_x,repulse_y;
    float hurt_delay;
    unsigned hurt_mode,hurt_count;
} MarvelStage01BreakableInitial;
bool marvel_stage01_breakable_initial_source(const MarvelStage01TypedCatalog*,size_t,MarvelStage01BreakableInitial*);
bool marvel_stage01_breakable_initial_bind(MarvelStage01SubtypeActor*);
bool marvel_stage01_breakable_initial_reset(MarvelStage01SubtypeActor*);
#endif
