#ifndef MARVEL_SOURCE_AXIS_PLAYFIELD_H
#define MARVEL_SOURCE_AXIS_PLAYFIELD_H
#include "marvel_source_stationary_playfield.h"
typedef enum MarvelSourceAxisResult {
 MARVEL_SOURCE_AXIS_INVALID=0,MARVEL_SOURCE_AXIS_ACCEPTED=1,
 MARVEL_SOURCE_AXIS_HORIZONTAL_INTERSECTION=2,MARVEL_SOURCE_AXIS_UNSUPPORTED_Z_INTERSECTION=3,
 MARVEL_SOURCE_AXIS_PASSIVE_SPEED=4,MARVEL_SOURCE_AXIS_PIT_EVENT=5,
 MARVEL_SOURCE_AXIS_NETWORK_OR_LOG_STEP=6
} MarvelSourceAxisResult;
typedef struct MarvelSourceAxisReceipt {
 size_t steps,axes,samples,z_landings,xy_contacts,slope_retries;
 int32_t blocked_x,blocked_y,blocked_axis;
 MarvelSourceAxisResult result;
} MarvelSourceAxisReceipt;
/* Original per-axis source sample coordinates and order, source world
 * HeightmapInfo query, original XY wall/diagonal intersection and Z contact/no-effect branch.
 * Exact retained source CollisionMap all-six-plane backing is mandatory.
 * Non-Level01 half-tiles, speed modifiers and OnInsidePit are
 * explicit reached unsupported outcomes; output values remain untouched
 * unless the exact branch including final pit/boundary tail succeeds. */
MarvelSourceAxisResult marvel_source_axis_playfield_step(const MarvelTstgFloorView*,BodyBox,Vec3 intermediate,Vec3 displaced,
    float actual_speed_z,bool was_pit,bool ignore_walls,bool can_treat_pit_like_floor,uint32_t collide_tiles,
    bool boundary_x,bool boundary_y,Vec3*,CollisionResult*,MarvelSourceAxisReceipt*);
/* Physical Character source owner commit. A reached source setter fault
 * is fatal, never retry with another collision solver after mutation. */
MarvelSourceAxisResult marvel_stage01_common_actor_axis_playfield(MarvelStage01NativeCommonActor*,const MarvelTstgFloorView*);
#endif
