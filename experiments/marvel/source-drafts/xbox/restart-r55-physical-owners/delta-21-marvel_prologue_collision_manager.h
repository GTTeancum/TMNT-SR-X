#ifndef MARVEL_PROLOGUE_COLLISION_MANAGER_H
#define MARVEL_PROLOGUE_COLLISION_MANAGER_H
#include "marvel_prologue_playfield_runtime.h"
#include "marvel_source_body_collisions.h"
#include <SDL_mutex.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueCollisionManager MarvelPrologueCollisionManager;
typedef enum {MPCM_INIT=1,MPCM_BIND_PLAYFIELD,MPCM_INVALIDATE,MPCM_RESET} MarvelPrologueCollisionVisit;
typedef enum {MPCM_ATTACKER=0,MPCM_DEFENDER,MPCM_ENEMY,MPCM_FRIENDLY} MarvelPrologueLogicalList;
typedef struct MarvelPrologueCollisionManagerOps {
 void*ctx;
 /* Actual source same Scene/Stage/ticket/Registry/CollisionManager and
    original source method occurrence; no Level01/class-only authority. */
 bool(*owns_actual_visit)(void*,const MarvelPrologueCollisionManager*,MarvelPrologueCollisionVisit,unsigned);
 bool(*owns_actual_body_cache)(void*,const MarvelPrologueCollisionManager*,const MarvelSourceCollisionCache*,SDL_mutex*);
 bool(*owns_actual_body)(void*,const MarvelPrologueCollisionManager*,const MarvelSourceCollisionBodyRef*);
 bool(*read_disable_invalidate)(void*,bool*);
 bool(*clear_original_type_dictionary)(void*,const MarvelPrologueCollisionManager*);
 bool(*add_original_type_list)(void*,const MarvelPrologueCollisionManager*,uint16_t,MarvelSourceCollisionList*);
 bool(*owns_original_type_dictionary)(void*,const MarvelPrologueCollisionManager*,const uint16_t*,MarvelSourceCollisionList*const*,size_t);
 bool(*owns_actual_damage_reset)(void*,const MarvelPrologueCollisionManager*,unsigned);
 bool(*read_logical_pending_count)(void*,const MarvelPrologueCollisionManager*,size_t*);
 bool(*clear_actual_logical_list)(void*,const MarvelPrologueCollisionManager*,MarvelPrologueLogicalList);
 bool(*owns_cleared_logical_list)(void*,const MarvelPrologueCollisionManager*,MarvelPrologueLogicalList);
 bool(*read_editor)(void*,bool*);
 /* Actual typed physical RigidBody source getters + independent movement
    source object and virtual receiver. No stock or fabricated geometry. */
 bool(*read_pose)(void*,const MarvelSourceCollisionBodyRef*,MarvelSourceBodyCollisionPose*);
 bool(*read_displacement_position)(void*,const MarvelSourceCollisionBodyRef*,Vec3*);
 bool(*set_body_position)(void*,const MarvelSourceCollisionBodyRef*,Vec3);
 bool(*set_displacement_position)(void*,const MarvelSourceCollisionBodyRef*,Vec3);
 bool(*read_same_owner_body_component)(void*,const MarvelSourceCollisionBodyRef*,bool*);
 bool(*set_owner_position)(void*,const MarvelSourceCollisionBodyRef*,Vec3);
 bool(*on_collision)(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*,bool*);
 bool(*solve_collision)(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*,Vec3*,Vec3,bool,bool*,Vec3*,uint32_t*);
} MarvelPrologueCollisionManagerOps;
typedef struct MarvelPrologueCollisionResetReceipt {
 unsigned round;uint64_t body_updates;
 size_t pending_rigid_before,pending_rigid_after,pending_objects_before,pending_objects_after,active,need_test,types[13];
 uint32_t tests,contacts;
 bool complete;
} MarvelPrologueCollisionResetReceipt;
struct MarvelPrologueCollisionManager {
 const MarvelPrologueCollisionManagerOps*ops;
 const void*stage_owner,*registry,*actual_collision_manager;
 Scene*scene;uint64_t context,ticket,scene_id,generation;
 SDL_mutex*thread_lock;MarvelSourceCollisionCache*body_cache;
 MarvelProloguePlayfieldRuntime*playfield;
 MarvelSourceCollisionList none,all,*type_lists[13];
 uint16_t keys[13];
 MarvelPrologueCollisionResetReceipt last;
 bool prepared,initialized,reset_live,failed;
};
bool marvel_prologue_collision_manager_prepare(MarvelPrologueCollisionManager*,const MarvelPrologueCollisionManagerOps*,const void*,const void*,const void*,Scene*,uint64_t,uint64_t,uint64_t,uint64_t,SDL_mutex*,MarvelSourceCollisionCache*);
bool marvel_prologue_collision_manager_init(MarvelPrologueCollisionManager*);
bool marvel_prologue_collision_manager_bind_playfield(MarvelPrologueCollisionManager*,MarvelProloguePlayfieldRuntime*);
bool marvel_prologue_collision_manager_invalidate(MarvelPrologueCollisionManager*,MarvelSourceCollisionBodyRef);
bool marvel_prologue_collision_manager_reset(MarvelPrologueCollisionManager*,unsigned,MarvelPrologueCollisionResetReceipt*);
#endif
#endif
