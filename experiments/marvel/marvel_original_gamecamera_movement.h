#ifndef MARVEL_ORIGINAL_GAMECAMERA_MOVEMENT_H
#define MARVEL_ORIGINAL_GAMECAMERA_MOVEMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Exact release source GameCamera2d.ApplyCameraMovement #12958 plus
 * virtual Position/ClampPositionToBoundaries leaves. Runtime wrapper
 * must supply current source backing, actual Size/Zoom, source frame
 * occurrence, Scene/CameraBlock authority and real Position/Dirty store.
 * These value operations never drive a diagnostic scene on their own. */
typedef struct MarvelOriginalCameraVec3 {float x,y,z;} MarvelOriginalCameraVec3;
typedef struct MarvelOriginalCameraRect {int32_t x,y,w,h;} MarvelOriginalCameraRect;
typedef struct MarvelOriginalGameCameraMotion {
    MarvelOriginalCameraVec3 position,destination,previous,speed;
    float follow_current[2],follow_destination[2],follow_speed[2],follow_timer;
    float min_speed,max_speed,accel,follow_max,follow_accel,follow_delay;
    float width,height,zoom;
    int32_t horizontal_direction;
    MarvelOriginalCameraRect locked_zone;
    bool force_reset;
} MarvelOriginalGameCameraMotion;
typedef struct MarvelOriginalGameCameraBoundaries {
    float offset_x,offset_y,field_width,field_height;
    MarvelOriginalCameraRect block_world_zone;
    bool camera_block,movement_taken_over,has_playfield,editor_lock_camera;
} MarvelOriginalGameCameraBoundaries;
/* Actual original release CheatValue(7)==0. proposed is the argument to
 * original virtual Position setter, after the actual locked-zone tail.
 * Does not clear ForceReset or call UpdatePosition itself. */
bool marvel_original_gamecamera_apply_movement(MarvelOriginalGameCameraMotion*,float dt,MarvelOriginalCameraVec3*proposed);
/* Actual original virtual setter's body (GameCamera2d #12911,
 * BeatEmUpCamera #4126/#4125, base Clamp #12943). Current source Position
 * compares to itself for auto ForceReset, so no new ForceReset store.
 * Dirty change corresponds to actual GameObject2d.set_Position #9385. */
bool marvel_original_gamecamera_position_value(const MarvelOriginalGameCameraMotion*,
    const MarvelOriginalGameCameraBoundaries*,MarvelOriginalCameraVec3 proposed,
    MarvelOriginalCameraVec3*final_position,bool*dirty_changed);
#endif
