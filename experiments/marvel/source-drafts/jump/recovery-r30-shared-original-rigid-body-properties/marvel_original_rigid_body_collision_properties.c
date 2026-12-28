#include "marvel_original_rigid_body_collision_properties.h"
static bool owns(const MOOriginalRigidBodyCollisionOps *o, MOOriginalRigidBodyRef r)
{ return o && r && o->owns_original_rigid_body && o->owns_original_rigid_body(o->ctx,r); }
#define PROPERTY(name,type,field,kind) \
 bool mo_original_rigid_body_get_##name(const MOOriginalRigidBodyCollisionOps *o, MOOriginalRigidBodyRef r, type *result) { \
  type v; if (!result || !owns(o,r) || !o->read_##kind || !o->read_##kind(o->ctx,r,field,&v)) return false; \
  *result=v; return true; \
 } \
 bool mo_original_rigid_body_set_##name(const MOOriginalRigidBodyCollisionOps *o, MOOriginalRigidBodyRef r, type v) { \
  return owns(o,r) && o->write_##kind && o->write_##kind(o->ctx,r,field,v); \
 }
PROPERTY(collision_type,int32_t,MO_RB_COLLISION_TYPE,i32)
PROPERTY(collision_mask,int32_t,MO_RB_COLLISION_MASK,i32)
PROPERTY(collide_with_tiles,int32_t,MO_RB_COLLIDE_WITH_TILES,i32)
PROPERTY(collide_with_boundary_x,bool,MO_RB_COLLIDE_WITH_BOUNDARY_X,bool)
PROPERTY(collide_with_boundary_y,bool,MO_RB_COLLIDE_WITH_BOUNDARY_Y,bool)
#undef PROPERTY
