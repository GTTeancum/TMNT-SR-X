#ifndef MARVEL_STAGE01_ATTACK_FX_INPUT_H
#define MARVEL_STAGE01_ATTACK_FX_INPUT_H
#include "cooked_scene_read.h"
typedef struct MarvelStage01AttackFXInput {
    MarvelCookedBytes source,actor_key,animator_key,start_animation,end_animation;
    MarvelCookedObjectPrefix prefix;
    uint8_t animation_color[4];
    int32_t orientation,audibility_zone[4];
    bool enable_messages,face_right,reenable_messages,die_animation,die_timer,persistent;
    float parallax[2],time_max,time_min;
} MarvelStage01AttackFXInput;
/* Original Actor2d/FX flat typed FXReadWriter, full exact EOF. */
bool marvel_stage01_attack_fx_input_read(MarvelCookedBytes,MarvelCookedBytes actor_key,
    MarvelStage01AttackFXInput *);
#endif
