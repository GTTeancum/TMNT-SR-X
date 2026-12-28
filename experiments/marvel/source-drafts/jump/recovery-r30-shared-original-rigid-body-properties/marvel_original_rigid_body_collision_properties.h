#ifndef MARVEL_ORIGINAL_RIGID_BODY_COLLISION_PROPERTIES_H
#define MARVEL_ORIGINAL_RIGID_BODY_COLLISION_PROPERTIES_H
#include <stdbool.h>
#include <stdint.h>
typedef uint64_t MOOriginalRigidBodyRef;
typedef enum {
 MO_RB_COLLISION_TYPE = 0x2022,
 MO_RB_COLLISION_MASK = 0x2023,
 MO_RB_COLLIDE_WITH_TILES = 0x2027,
 MO_RB_COLLIDE_WITH_BOUNDARY_X = 0x2029,
 MO_RB_COLLIDE_WITH_BOUNDARY_Y = 0x202a
} MOOriginalRigidBodyField;
typedef struct {
 void *ctx;
 bool (*owns_original_rigid_body)(void *, MOOriginalRigidBodyRef);
 bool (*read_i32)(void *, MOOriginalRigidBodyRef, MOOriginalRigidBodyField, int32_t *);
 bool (*write_i32)(void *, MOOriginalRigidBodyRef, MOOriginalRigidBodyField, int32_t);
 bool (*read_bool)(void *, MOOriginalRigidBodyRef, MOOriginalRigidBodyField, bool *);
 bool (*write_bool)(void *, MOOriginalRigidBodyRef, MOOriginalRigidBodyField, bool);
} MOOriginalRigidBodyCollisionOps;
#define MO_RB_PROPERTY_DECL(name, type) \
 bool mo_original_rigid_body_get_##name(const MOOriginalRigidBodyCollisionOps *, MOOriginalRigidBodyRef, type *); \
 bool mo_original_rigid_body_set_##name(const MOOriginalRigidBodyCollisionOps *, MOOriginalRigidBodyRef, type)
MO_RB_PROPERTY_DECL(collision_type, int32_t);
MO_RB_PROPERTY_DECL(collision_mask, int32_t);
MO_RB_PROPERTY_DECL(collide_with_tiles, int32_t);
MO_RB_PROPERTY_DECL(collide_with_boundary_x, bool);
MO_RB_PROPERTY_DECL(collide_with_boundary_y, bool);
#undef MO_RB_PROPERTY_DECL
#endif
