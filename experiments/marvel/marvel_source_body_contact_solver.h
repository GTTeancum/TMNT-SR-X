#ifndef MARVEL_SOURCE_BODY_CONTACT_SOLVER_H
#define MARVEL_SOURCE_BODY_CONTACT_SOLVER_H
#include "marvel_source_body_collisions.h"
typedef struct MarvelSourceBodyContactState {
    MarvelSourceBodyCollisionPose pose;
    Vec3 correction,link_displacement;
    uint16_t type,playfield_type,collide_with_tiles;
    bool fell_thru,fall_thru,fallthrough_link,can_go_up,disable_x,disable_y,
        link_parent,link_ignore,link_with_collided_objects;
} MarvelSourceBodyContactState;
typedef struct MarvelSourceBodyContactOps {
    void *ctx;
    bool (*read)(void*,const MarvelSourceCollisionBodyRef*,MarvelSourceBodyContactState*);
    bool (*write_correction)(void*,const MarvelSourceCollisionBodyRef*,Vec3);
    bool (*set_fell_thru)(void*,const MarvelSourceCollisionBodyRef*);
    /* Actual source HasCollidedWith and set_PushedAgainst, not a
     * synthetic interaction; inherited no-op only for exact classes. */
    bool (*has_collided_and_push)(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*);
    bool (*contains_link)(void*,const MarvelSourceCollisionBodyRef*parent,const MarvelSourceCollisionBodyRef*child,bool*);
    bool (*attach_link)(void*,const MarvelSourceCollisionBodyRef*parent,const MarvelSourceCollisionBodyRef*child);
    bool (*set_fallthrough_link)(void*,const MarvelSourceCollisionBodyRef*);
} MarvelSourceBodyContactOps;
/* Exact original CollisionManager.SolveCollision. A false return is
 * unavailable original source state/operation, never an ignored contact. */
bool marvel_source_body_contact_solve(const MarvelSourceBodyContactOps*,const MarvelSourceCollisionBodyRef*,
    const MarvelSourceCollisionBodyRef*,Vec3*prior,Vec3 displacement,bool y_axis,bool*solved,Vec3*correction,uint32_t*contacts);
#endif
