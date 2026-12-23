#ifndef MARVEL_SOURCE_FLAT_PLAYFIELD_H
#define MARVEL_SOURCE_FLAT_PLAYFIELD_H
#include "marvel_stage01_native_common_actor.h"
/* Exact original RigidBody.DoPlayfieldCollision3D no-wall/flat-zero
 * initial scope. Every potentially visited native source height/tile
 * cell and neighboring probe is verified normal height0/Empty flag256,
 * tile mask0 and pitHeight0. One original source substep only.
 * False = outside proved scope, require real full source solver.
 * Never approximate a wall, pit, speed tile, diagonal or long move. */
bool marvel_source_flat_playfield_step(const CollisionMap *,BodyBox,Vec3 intermediate,Vec3 displaced,
    bool was_inside_pit,Vec3 *actual_corrected,CollisionResult *accumulated);
bool marvel_stage01_common_actor_flat_playfield(MarvelStage01NativeCommonActor *,const CollisionMap *actual_map);
#endif
