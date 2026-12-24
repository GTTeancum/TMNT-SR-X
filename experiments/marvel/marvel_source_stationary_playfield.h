#ifndef MARVEL_SOURCE_STATIONARY_PLAYFIELD_H
#define MARVEL_SOURCE_STATIONARY_PLAYFIELD_H
#include "marvel_stage01_native_common_actor.h"
#include "marvel_tstg_world_floor.h"
/* Exact original RigidBody.DoPlayfieldCollision3D stationary branch:
 * no per-axis sweep when Source Displacement.Position equals
 * IntermediatePosition, but actual pit test and boundary tail still run.
 * Returns false for reached OnInsidePit virtual event (actual owner
 * needed), numeric/terrain proof absent, or nonstationary movement.
 * This does NOT claim general swept collision solver. */
bool marvel_source_stationary_playfield_step(const MarvelTstgFloorView*,BodyBox,Vec3 intermediate,Vec3 displaced,
    bool was_inside_pit,uint32_t collide_tiles,bool boundary_x,bool boundary_y,Vec3*,CollisionResult*);
/* Original FindFloorHeight3D: actual source HeightmapInfo.Empty.Height0
 * unless large rect samples center first, then four exact corner points
 * (right-1,bottom-1). No stock point/row coordinate mapping. */
bool marvel_source_exact_rectangle_floor(const MarvelTstgFloorView*,BodyBox,float,float,int16_t*);
bool marvel_stage01_common_actor_stationary_playfield(MarvelStage01NativeCommonActor*,const MarvelTstgFloorView*);
#endif
