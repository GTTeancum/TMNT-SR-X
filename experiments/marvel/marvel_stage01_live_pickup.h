#ifndef MARVEL_STAGE01_LIVE_PICKUP_H
#define MARVEL_STAGE01_LIVE_PICKUP_H
#include "marvel_stage01_room_owner.h"
#include "marvel_stage01_native_gameplay_roles.h"
#include "marvel_stage01_native_animated_base.h"
#include "pickup.h"
typedef struct MarvelStage01LivePickup MarvelStage01LivePickup;
typedef struct MarvelStage01LivePickupOps {
    void *ctx;
    bool (*prepare_actual)(void *,MarvelStage01LivePickup *);
    bool (*owns_actual)(void *,const MarvelStage01LivePickup *);
    /* Physical collision manager/source registration; the actual body fields
     * are in this native object, not a stock LvlPickup or independent actor. */
    bool (*create_body)(void *,MarvelStage01LivePickup *);
    bool (*reset_body)(void *,MarvelStage01LivePickup *);
    bool (*set_body_enabled)(void *,MarvelStage01LivePickup *,bool);
    bool (*active_map)(void *,const MarvelStage01LivePickup *,const CollisionMap **);
    bool (*fsm_init)(void *,MarvelStage01LivePickup *);
    bool (*add_states)(void *,MarvelStage01LivePickup *);
    bool (*fsm_pre_tick)(void *,MarvelStage01LivePickup *);
    bool (*fsm_tick)(void *,MarvelStage01LivePickup *,float);
    bool (*fsm_post_tick)(void *,MarvelStage01LivePickup *,float);
    bool (*shadow_init)(void *,MarvelStage01LivePickup *);
    bool (*shadow_reset)(void *,MarvelStage01LivePickup *);
    bool (*shadow_tick)(void *,MarvelStage01LivePickup *,float);
    bool (*shadow_post_tick)(void *,MarvelStage01LivePickup *,float);
    bool (*read_gravity)(void *,float *,float *);
    /* Real selected players' original SaveGame.IsComicCubeUnlocked. */
    bool (*cube_all_unlocked)(void *,const MarvelStage01LivePickup *,bool *);
    bool (*editor)(void *,bool *);
    bool (*message)(void *,MarvelStage01LivePickup *,SceneObject *,int,const void *);
    void (*fault)(void *,MarvelStage01LivePickup *);
} MarvelStage01LivePickupOps;
struct MarvelStage01LivePickup {
    Pickup native; /* actual physical native Pickup first, data remains NULL */
    MarvelStage01NativeAnimatedBase base;
    MarvelStage01NativeAnimatedInput animated;
    const MarvelStage01NativeAnimatedOps *animated_ops;
    MarvelStage01GameplayRoleSource source;
    const MarvelStage01LivePickupOps *ops;
    MarvelStage01RoomOwner *room;
    const MarvelStage01ActorJoin *join;
    const LvlObject *native_row;
    bool use_gravity,has_shadow,body_present,admitted,initialized,reset_done,failed;
    int32_t camera_x,camera_y,shadow_type;
    uint32_t collision_type,collision_mask,collide_with_tiles;
    Vec3 body_position;
    SceneObject *secondary_target;
    float time_off_ground,cube_force_timer;
    int idle_clip,collect_clip;
};
bool marvel_stage01_live_pickup_construct(MarvelStage01LivePickup *,MarvelStage01RoomOwner *,
    const MarvelStage01ActorJoin *,const LvlObject *,const MarvelStage01LivePickupOps *,SceneObject **);
bool marvel_stage01_live_pickup_init(MarvelStage01LivePickup *);
bool marvel_stage01_live_pickup_matches(const MarvelStage01LivePickup *,const SceneObject *);
bool marvel_stage01_live_pickup_move(MarvelStage01LivePickup *,float);
#endif
