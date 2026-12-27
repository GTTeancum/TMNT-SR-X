#ifndef MARVEL_SOURCE_BODY_COLLISIONS_H
#define MARVEL_SOURCE_BODY_COLLISIONS_H
#include "marvel_source_collision_cache.h"
#include "physics.h"
typedef struct MarvelSourceBodyCollisionPose {
    BodyBox rect;
    Vec3 position,previous;
    int32_t quadrant_x,quadrant_y;
} MarvelSourceBodyCollisionPose;
typedef struct MarvelSourceBodyCollisionStats {uint32_t tests,contacts;} MarvelSourceBodyCollisionStats;
typedef struct MarvelSourceBodyCollisionOps {
    void *ctx;
    /* Actual retained source RigidBody property getters. */
    bool (*read_pose)(void *,const MarvelSourceCollisionBodyRef *,MarvelSourceBodyCollisionPose *);
    bool (*commit_position)(void *,const MarvelSourceCollisionBodyRef *,Vec3);
    bool (*on_collision)(void *,const MarvelSourceCollisionBodyRef *,const MarvelSourceCollisionBodyRef *,bool *);
    bool (*solve)(void *,const MarvelSourceCollisionBodyRef *,const MarvelSourceCollisionBodyRef *,Vec3 *prior,
        Vec3 displacement,bool y_axis,bool *solved,Vec3 *playfield_correction,uint32_t *contacts);
    /* Exact original #13540 independently reads active source body's
       Displacement.Position. Optional only for older source scopes;
       true Prologue source owner must supply this separate getter. */
    bool (*read_original_displacement_position)(void*,const MarvelSourceCollisionBodyRef*,Vec3*);
} MarvelSourceBodyCollisionOps;
bool marvel_source_body_collision_quadrant(BodyBox,Vec3,int32_t *,int32_t *);
bool marvel_source_body_collision_depth(BodyBox,Vec3,BodyBox,Vec3,float *,float *);
bool marvel_source_body_collisions(MarvelSourceCollisionCache *,const MarvelSourceBodyCollisionOps *,MarvelSourceBodyCollisionStats *);
#endif
