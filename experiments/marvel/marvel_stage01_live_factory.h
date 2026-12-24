#ifndef MARVEL_STAGE01_LIVE_FACTORY_H
#define MARVEL_STAGE01_LIVE_FACTORY_H
#include "marvel_stage01_room_owner.h"
#include "marvel_stage01_native_enemy_carrier.h"
#include "marvel_stage01_native_gameplay_roles.h"
#include "marvel_stage01_native_common_actor.h"
#include "enemy.h"
#include "breakable.h"
typedef struct MarvelStage01LiveCharacter MarvelStage01LiveCharacter;
typedef struct MarvelStage01LiveCharacterPoolProof {
    void *ctx;
    bool (*owns_original_allocation)(void *,const MarvelStage01LiveCharacter *);
} MarvelStage01LiveCharacterPoolProof;
typedef struct MarvelStage01LiveCharacterOps {
    void *ctx;
    /* Genuine selected source actor input, Asset source class resource
     * lease and final effective CharClass from High shared source projection.
     * Writes only the actual allocated class fields and retained input;
     * no stock LvlEnemy/LvlBreakable, no native default class. */
    bool (*prepare_actual)(void *,MarvelStage01LiveCharacter *);
    bool (*owns_actual)(void *,const MarvelStage01LiveCharacter *);
    /* Source-specific NonPlayerCharacter/Enemy/Rusher/Shield/Boss/Breakable
     * ordered visits around original Character.Init and Reset. Enemy
     * movement component is before common Init; exact AttackList/spawner
     * deps/FSM/base/subclass after. No standby/no-op provider. */
    bool (*before_init)(void *,MarvelStage01LiveCharacter *);
    bool (*after_init)(void *,MarvelStage01LiveCharacter *);
    bool (*before_reset)(void *,MarvelStage01LiveCharacter *);
    bool (*after_reset)(void *,MarvelStage01LiveCharacter *);
    bool (*after_post_reset)(void *,MarvelStage01LiveCharacter *);
    bool (*pre_tick)(void *,MarvelStage01LiveCharacter *);
    bool (*tick)(void *,MarvelStage01LiveCharacter *,float);
    bool (*post_tick)(void *,MarvelStage01LiveCharacter *,float);
    bool (*message)(void *,MarvelStage01LiveCharacter *,SceneObject *,int,const void *);
    void (*fault)(void *,MarvelStage01LiveCharacter *);
} MarvelStage01LiveCharacterOps;
struct MarvelStage01LiveCharacter {
    /* Native real physical layout: all native common Scene physics/draw
     * accesses see the existing Character first. Product source hooks
     * MUST intercept direct enemy/breakable stock-class accesses. */
    union { Enemy enemy;Breakable breakable;Character common; } native;
    MarvelStage01NativeCommonActor base;
    MarvelStage01NativeCommonActorInput input;
    MarvelStage01NativeAnimatedInput animated;
    MarvelStage01WireCharClass wire;
    MarvelStage01CommonCharacterFields fields;
    const MarvelStage01NativeCommonActorOps *common_ops;
    const MarvelStage01LiveCharacterOps *ops;
    const MarvelStage01RoomOwner *room;
    const MarvelStage01ActorJoin *join;
    const MarvelStage01TypedActor *source;
    const LvlObject *native_row;
    Scene *scene;
    const MarvelStage01LiveCharacterPoolProof *pool_proof;
    MarvelCookedGuid instance_guid; /* source template GUID stays immutable */
    const char *instance_name;
    uint64_t reset_visits,post_reset_visit;
    bool pool_allocated,admitted,initialized,reset_done,post_reset_done,failed;
};
bool marvel_stage01_live_character_construct(MarvelStage01LiveCharacter *,MarvelStage01RoomOwner *,
    const MarvelStage01ActorJoin *,const LvlObject *,const MarvelStage01LiveCharacterOps *,SceneObject **);
/* Original SceneInstance pool clones exact source template into distinct
 * detached native storage. New source GUID/name before virtual Init,
 * no SceneAdd until actual SpawnObject. */
bool marvel_stage01_live_character_construct_pool(MarvelStage01LiveCharacter *,MarvelStage01RoomOwner *,
    const MarvelStage01ActorJoin *,const LvlObject *,const MarvelStage01LiveCharacterOps *,
    const MarvelStage01LiveCharacterPoolProof *,MarvelCookedGuid,const char *);
bool marvel_stage01_live_character_pool_matches(const MarvelStage01LiveCharacter *);
bool marvel_stage01_live_character_init(MarvelStage01LiveCharacter *);
bool marvel_stage01_live_character_matches(const MarvelStage01LiveCharacter *,const SceneObject *);
#endif
