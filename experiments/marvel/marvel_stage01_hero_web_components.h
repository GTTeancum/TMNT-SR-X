#ifndef MARVEL_STAGE01_HERO_WEB_COMPONENTS_H
#define MARVEL_STAGE01_HERO_WEB_COMPONENTS_H
#include "marvel_stage01_common_runtime.h"
typedef struct MarvelSourceWebSwing {
    MarvelStage01DetachedBody *owner;
    Player *player;
    Character *character;
    Vec3 start,attached,previous_speed;
    float local_timer,distance,target_distance,distance_speed,angle,angle_speed,angle_direction;
    float cooldown,auto_input_cooldown,time_since_last;
    int32_t reversal_count,kick_count;
    bool hit_wall,holding,activated,prevent_activate,pre_swing_state_present;
    uint8_t pre_swing_state;
} MarvelSourceWebSwing;
typedef struct MarvelSourceWebComponents {
    MarvelStage01DetachedBody *owner;
    MarvelSourceWebSwing swing;
    Animator rope;
    float *offsets,*speeds,*delays;
    struct {float value;bool present;} *dissolve_delays;
    size_t width;
    Vec3 rope_position;
    float priority_offset;
    int32_t distortion_axis,tip_idle,tip_grazed;
    bool initialized,visible,track_owner,flipped;
} MarvelSourceWebComponents;
/* Original WebUsingPlayer.Init binds real owner/player/character and
 * actual native retained WebPull Animator data; creates distinct original
 * hidden rope component and width-dependent arrays. Later visible rope
 * distortion drawing is intentionally gated at the actual reached visit. */
bool marvel_source_web_components_init(MarvelSourceWebComponents *,MarvelStage01DetachedBody *,
    MarvelStage01CommonRuntimeActor *,float actual_original_game_resolution_x);
bool marvel_source_web_swing_reset(MarvelSourceWebComponents *);
bool marvel_source_web_rope_hide(MarvelSourceWebComponents *);
bool marvel_source_web_component_visit(MarvelSourceWebComponents *,const void *,MarvelStage01CommonComponentPhase,float);
bool marvel_source_web_component_pause(MarvelSourceWebComponents *,bool);
void marvel_source_web_components_release(MarvelSourceWebComponents *);
#endif
