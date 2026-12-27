#ifndef MARVEL_PROLOGUE_CHARACTER_BODY_DOMAIN_H
#define MARVEL_PROLOGUE_CHARACTER_BODY_DOMAIN_H
#include "marvel_product_prologue_character_factory.h"
#include "marvel_prologue_collision_manager.h"
#include "marvel_source_body_contact_solver.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueCharacterBodyDomain MarvelPrologueCharacterBodyDomain;
typedef enum {MPCB_CACHE=1,MPCB_TEST,MPCB_INVALIDATE} MarvelPrologueCharacterBodyVisit;
typedef struct MarvelPrologueCharacterBodyDomainOps {
 void *ctx;
 /* Same actual Prologue source root, current registry/Scene/ticket and
    authentic current collision or InvalidateRigidBody source method. */
 bool (*owns_visit)(void*,const MarvelPrologueCharacterBodyDomain*,MarvelPrologueCharacterBodyVisit);
 /* Independent actual source RigidBody ctor/lifetime and owner Scene field.
    The actual RigidBody is represented by this embedded common sidecar;
    not inferred from ObjectKind, box, or GameObjectData member number.
    The root must retain genuinely withdrawn body occurrences if pending. */
 bool (*read_actual_body_identity)(void*,const MarvelPrologueCharacterBodyDomain*,const MarvelProloguePhysicalCharacter*,const MarvelStage01NativeCommonActor**,uint64_t*,const Scene**);
 /* Source virtual GetBodyComponent #13486: can genuinely be null/different. */
 bool (*read_actual_owner_component)(void*,const MarvelPrologueCharacterBodyDomain*,const MarvelProloguePhysicalCharacter*,const MarvelStage01NativeCommonActor**);
 bool (*virtual_set_owner_position)(void*,MarvelProloguePhysicalCharacter*,Vec3);
 bool (*virtual_on_collision)(void*,MarvelProloguePhysicalCharacter*,MarvelProloguePhysicalCharacter*,bool*);
 bool (*virtual_has_collided)(void*,MarvelProloguePhysicalCharacter*,MarvelProloguePhysicalCharacter*);
 bool (*contains_actual_link)(void*,const MarvelProloguePhysicalCharacter*,const MarvelProloguePhysicalCharacter*,bool*);
 bool (*attach_actual_link)(void*,MarvelProloguePhysicalCharacter*,MarvelProloguePhysicalCharacter*);
} MarvelPrologueCharacterBodyDomainOps;
struct MarvelPrologueCharacterBodyDomain {
 const MarvelPrologueCharacterBodyDomainOps*ops;
 MarvelPrologueCharacterFactory*factory;
 MarvelPrologueCollisionManager*manager;
 MarvelSourceCollisionCacheOps cache_ops;
 bool prepared;
};
/* Authored R88 physical Character-family only. No generic fallback for
   Player, Projectile, Pickup, Trigger or logical-only GameObject2d. Root
   assembles those separate actual classes before a complete domain. */
bool marvel_prologue_character_body_domain_prepare(MarvelPrologueCharacterBodyDomain*,const MarvelPrologueCharacterBodyDomainOps*,MarvelPrologueCharacterFactory*,MarvelPrologueCollisionManager*);
bool marvel_prologue_character_body_ref(MarvelPrologueCharacterBodyDomain*,const MarvelProloguePhysicalCharacter*,MarvelSourceCollisionBodyRef*);
bool marvel_prologue_character_body_owns(void*,const MarvelPrologueCollisionManager*,const MarvelSourceCollisionBodyRef*);
bool marvel_prologue_character_body_read_cache(void*,const MarvelSourceCollisionBodyRef*,MarvelSourceCollisionBodyState*);
bool marvel_prologue_character_body_cleanup(void*,const MarvelSourceCollisionBodyRef*);
bool marvel_prologue_character_body_read_pose(void*,const MarvelSourceCollisionBodyRef*,MarvelSourceBodyCollisionPose*);
bool marvel_prologue_character_body_read_displacement(void*,const MarvelSourceCollisionBodyRef*,Vec3*);
bool marvel_prologue_character_body_set_position(void*,const MarvelSourceCollisionBodyRef*,Vec3);
bool marvel_prologue_character_body_set_displacement(void*,const MarvelSourceCollisionBodyRef*,Vec3);
bool marvel_prologue_character_body_same_component(void*,const MarvelSourceCollisionBodyRef*,bool*);
bool marvel_prologue_character_body_set_owner_position(void*,const MarvelSourceCollisionBodyRef*,Vec3);
bool marvel_prologue_character_body_on_collision(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*,bool*);
bool marvel_prologue_character_body_solve(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*,Vec3*,Vec3,bool,bool*,Vec3*,uint32_t*);
#endif
#endif
