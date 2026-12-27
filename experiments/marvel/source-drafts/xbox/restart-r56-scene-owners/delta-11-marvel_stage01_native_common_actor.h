#ifndef MARVEL_STAGE01_NATIVE_COMMON_ACTOR_H
#define MARVEL_STAGE01_NATIVE_COMMON_ACTOR_H
#include "marvel_stage01_native_animated_base.h"
#include "marvel_stage01_native_common_character.h"
#include "marvel_source_collision_cache.h"

typedef struct MarvelStage01NativeCommonActor MarvelStage01NativeCommonActor;
typedef enum MarvelStage01CommonBool {
    MARVEL_COMMON_HAS_OVERLAY,MARVEL_COMMON_HAS_SHADOW,MARVEL_COMMON_HAS_TRAIL,
    MARVEL_COMMON_HAS_EQUIPMENT_SHADOW,MARVEL_COMMON_RESET_HP,
    MARVEL_COMMON_CAN_TOGGLE_SHADOW,MARVEL_COMMON_IS_PLAYER,
    MARVEL_COMMON_IS_DESPAWNING,MARVEL_COMMON_CAN_REPLICATE,MARVEL_COMMON_IS_3D,
    MARVEL_COMMON_CAN_STEP_HOP,MARVEL_COMMON_IS_IN_STATE_THROWN
} MarvelStage01CommonBool;
typedef enum MarvelStage01CommonVisit {
    /* Explicit original source component/sidecar operations not
     * represented by native Character fields. Use genuine component
     * owner, not empty callbacks pretending that Init happened. */
    MARVEL_COMMON_BODY_LINK_CLEANUP,
    MARVEL_COMMON_BODY_RESET_PREDICTION,
    MARVEL_COMMON_FLASH_CONSTRUCT_INDEXED,
    MARVEL_COMMON_FLASH_CONSTRUCT_STANDARD,
    MARVEL_COMMON_FLASH_PULSE_SLOW,
    MARVEL_COMMON_FLASH_PULSE_REGEN,
    MARVEL_COMMON_FLASH_PULSE_STAGGER,
    MARVEL_COMMON_SHADOW_INIT,
    MARVEL_COMMON_EQUIP_SHADOW_INIT,
    MARVEL_COMMON_TRAIL_INIT,
    MARVEL_COMMON_FLASH_INIT,
    MARVEL_COMMON_STATUS_RESET,
    MARVEL_COMMON_TRAIL_RESET,
    MARVEL_COMMON_SHADOW_RESET,
    MARVEL_COMMON_EQUIP_SHADOW_RESET,
    MARVEL_COMMON_FLASH_RESET,
    MARVEL_COMMON_STATUS_REGEN_ADD,
    MARVEL_COMMON_VALIDATE_GRAB,
    MARVEL_COMMON_DELAYED_MESSAGES,
    MARVEL_COMMON_TRAIL_TICK,
    MARVEL_COMMON_FLASH_TICK,
    MARVEL_COMMON_PUSHBACK_MIRROR_TICK,
    MARVEL_COMMON_SHAKE_TICK,
    MARVEL_COMMON_SHADOW_TICK,
    MARVEL_COMMON_EQUIP_SHADOW_TICK,
    MARVEL_COMMON_STATUS_TICK,
    MARVEL_COMMON_UPDATE_REINFORCED_ARMOR,
    MARVEL_COMMON_SHADOW_POSTTICK,
    MARVEL_COMMON_SOURCE_PAUSED_OVERLAYS,
    MARVEL_COMMON_SOURCE_GRAB_TARGET_CLEAR,
    MARVEL_COMMON_SOURCE_SYNC_TARGET_CLEAR,
    MARVEL_COMMON_SOURCE_HEALTH_STAT_RESET, /* only external/actual fixed HeroInfo health */
    MARVEL_COMMON_SHADOW_TOGGLE /* original ToggleShadow(visible,false) */
} MarvelStage01CommonVisit;

typedef enum MarvelStage01CommonComponentPhase {
    MARVEL_COMMON_COMPONENT_INIT,MARVEL_COMMON_COMPONENT_RESET,
    MARVEL_COMMON_COMPONENT_POSTRESET,MARVEL_COMMON_COMPONENT_PRETICK,
    MARVEL_COMMON_COMPONENT_TICK,MARVEL_COMMON_COMPONENT_POSTTICK
} MarvelStage01CommonComponentPhase;

typedef struct MarvelStage01NativeCommonActorInput {
    const MarvelStage01NativeAnimatedInput *animated;
    const MarvelStage01CommonCharacterFields *fields; /* complete genuine accepted typed source */
    const CharClass *effective_class; /* independently completed effective getters */
    const AnimSet *equipment; /* actual source EquipmentAnimationSet, or genuine absence */
    uint64_t class_owner;
    bool source_has_indexed_shader; /* actual original Animator2dData.HasIndexedShader */
} MarvelStage01NativeCommonActorInput;

typedef struct MarvelStage01NativeCommonActorOps {
    void *ctx;
    const MarvelStage01NativeAnimatedOps *animated;
    bool (*owns_actual_actor)(void *,const MarvelStage01NativeCommonActor *);
    /* Virtual original class methods. bool return is availability,
     * output false is actual reached false. No inferred class default. */
    bool (*read_bool)(void *,const MarvelStage01NativeCommonActor *,MarvelStage01CommonBool,bool *);
    bool (*read_effective_shadow_type)(void *,const MarvelStage01NativeCommonActor *,int32_t *);
    bool (*read_gravity)(void *,const MarvelStage01NativeCommonActor *,float *accel,float *max);
    bool (*read_blink_frequency)(void *,float *);
    bool (*read_hop_max)(void *,float *);
    bool (*read_active_point_floor)(void *,const MarvelStage01NativeCommonActor *,Vec3,float *);
    bool (*invalidate_rigid_body)(void *,MarvelStage01NativeCommonActor *);
    bool (*visit)(void *,MarvelStage01NativeCommonActor *,MarvelStage01CommonVisit,float,bool);
    /* Actual original class AddStates and FSM.IsInState/dispatch; source
     * ordered state list, not stock state constants. */
    bool (*add_original_states)(void *,MarvelStage01NativeCommonActor *,unsigned *);
    bool (*run_state)(void *,MarvelStage01NativeCommonActor *,uint8_t,int,float);
    /* Real ordered Character._components list. Native common overlay
     * registers actual embedded animator (not a second source fake list).
     * Other source component objects remain concrete owner operations. */
    bool (*add_overlay_component)(void *,MarvelStage01NativeCommonActor *,Animator *);
    bool (*read_component_count)(void *,const MarvelStage01NativeCommonActor *,size_t *);
    bool (*read_component)(void *,const MarvelStage01NativeCommonActor *,size_t,
        const void **actual_component,bool *is_common_overlay);
    bool (*component_visit)(void *,MarvelStage01NativeCommonActor *,const void *,
        MarvelStage01CommonComponentPhase,float);
    bool (*equipment_visit)(void *,MarvelStage01NativeCommonActor *,MarvelStage01CommonComponentPhase,float);
    bool (*equipment_play)(void *,MarvelStage01NativeCommonActor *,const char *,bool,float);
    bool (*apply_palette)(void *,MarvelStage01NativeCommonActor *,int32_t source_requested_row);
    bool (*add_original_pool)(void *,MarvelStage01NativeCommonActor *,MarvelCookedBytes,int32_t,bool);
    /* Actual source basic health stat from native fields until attached
     * real external stat. Source owner observes whether replacement was
     * reached; not guessed from kind or current PlayerInfo null state. */
    bool (*has_external_health_stat)(void *,const MarvelStage01NativeCommonActor *,bool *);
    /* Original source animator event owner shared by real overlay/equip
     * and main; actual source scene gate and message kind, no stock
     * dispatch. Primary uses animated base typed owner. */
    bool (*overlay_gate)(void *,const MarvelStage01NativeCommonActor *,const Animator *,bool *);
    bool (*overlay_can_deliver)(void *,const MarvelStage01NativeCommonActor *,const Animator *,
        const AnimSet *,uint32_t,int32_t,const char *);
    bool (*overlay_qualify_sound)(void *,const MarvelStage01NativeCommonActor *,const Animator *,const AnimSet *,const char *);
    bool (*overlay_deliver)(void *,MarvelStage01NativeCommonActor *,const Animator *,
        const AnimSet *,uint32_t,int32_t,const char *);
    void (*fault)(void *,MarvelStage01NativeCommonActor *,const char *);
    /* Optional actual source #9062 RigidBody ctor/#9042 same-body
       assignment identity. Prologue owner binds before source CreateBody;
       legacy/Stage01 null leaves existing behavior. */
    bool (*register_original_body_constructor)(void*,MarvelStage01NativeCommonActor*);

} MarvelStage01NativeCommonActorOps;

struct MarvelStage01NativeCommonActor {
    Character *character;
    const MarvelStage01NativeCommonActorInput *input;
    const MarvelStage01NativeCommonActorOps *ops;
    MarvelStage01NativeAnimatedBase animated;
    AnimMarvelMessageOps overlay_messages;
    bool bound,initialized,failed,body_present,overlay_present,equip_present,shadow_present,
        equip_shadow_present,trail_present,body_invalid_quadrant,fall_thru,fell_thru,
        body_ignore_replicated_enable,overlay_can_resume,overlay_track_owner,overlay_flipped,
        freezable_just_started,freezable_wants_replication,source_can_friendly_fire;
    uint32_t collide_with_tiles;
    unsigned state_count;
    int32_t shadow_type;
    int32_t clips[16];
    Vec3 body_position,body_intermediate,overlay_position,equipment_position,shadow_position;
    float shadow_floor,overlay_priority,quick_hit_timer,floor_height_ignoring_pits;
    int32_t reinforced_max_hp,reinforced_hp,reinforced_repair_threshold,reinforced_repair_count;
    float reinforced_repair_limit,reinforced_repair_timer;
    int32_t attack_alternate_counter;
    int32_t body_quadrant_x,body_quadrant_y; /* original lazy source Quadrant backing */
    bool body_was_inside_pit,gravity_modified,body_is_moved_by_tick,body_link_with_collided_objects;
    bool body_disable_repulse_x,body_disable_repulse_y;
    bool body_link_ignore,body_fallthrough_link,body_can_go_up_through_fallthrough;
    uint16_t body_playfield_type;
    Vec3 body_link_displacement;
    MarvelSourceCollisionBodyRef body_pushed_against; /* actual source body reference + allocation */
    const void *body_link_parent; /* actual source RigidBody parent, default null */
    Vec3 previous_gravity_accel_factor,previous_gravity_max_factor;
    Vec3 camera_follow_position;
    int32_t body_camera_margin_y;
    bool camera_follow_position_present;
    bool can_treat_pit_like_floor; /* original RigidBody backing property, ctor default false */
    bool attack_started_in_air; /* source auto-property CLR default; only actual StartAttack writes */
    SceneObject *last_grab_instigator,*stagger_instigator,*slow_fx,*cosmic_hold_fx,*burn_fx;
    float regen_timer,cosmic_damage_timer;
    int32_t cosmic_damage_hits,last_packet_attack_id;
    const void *residual_cosmic_damage,*residual_burn_damage,*burn_instigator,*source_grab_detection_damage;
    float displacement_factor;
    Vec3 accel_factor,max_speed_factor;
};

bool marvel_stage01_common_actor_bind(MarvelStage01NativeCommonActor *,Character *,
    const MarvelStage01NativeCommonActorInput *,const MarvelStage01NativeCommonActorOps *);
bool marvel_stage01_common_actor_init(MarvelStage01NativeCommonActor *);
bool marvel_stage01_common_actor_reset(MarvelStage01NativeCommonActor *);
bool marvel_stage01_common_actor_post_reset(MarvelStage01NativeCommonActor *);
bool marvel_stage01_common_actor_pre_tick(MarvelStage01NativeCommonActor *);
bool marvel_stage01_common_actor_tick(MarvelStage01NativeCommonActor *,float);
bool marvel_stage01_common_actor_post_tick(MarvelStage01NativeCommonActor *,float);
bool marvel_stage01_common_actor_set_active(MarvelStage01NativeCommonActor *,bool);
bool marvel_stage01_common_actor_set_body_playfield_type(MarvelStage01NativeCommonActor*,uint16_t);
bool marvel_stage01_common_actor_set_body_enabled(MarvelStage01NativeCommonActor *,bool);
/* Original RigidBody-only SetPosition, not GameObject2d.Position setter.
 * Holds distinct physical body position until actual Actor2d.PostTick. */
bool marvel_stage01_common_actor_set_body_position(MarvelStage01NativeCommonActor *,Vec3);
/* Original Vector3Displacement.UpdateSpeed and local RigidBody.Tick
 * physical advancement. Actual source CollisionManager must perform its
 * subsequent ordered camera/playfield/body collision phase before
 * Actor2d.PostTick. This never invokes stock charCollide. */
float marvel_source_displacement_update_speed(float dt,float speed,float acceleration,float deceleration,float maximum);
bool marvel_stage01_common_actor_tick_body_displacement(MarvelStage01NativeCommonActor *,float dt,bool actual_is_moved_by_tick);
/* Source GameObject2d nullable CameraFollowPosition backing, actual
 * original setter only. No synthesized camera target or source pad. */
bool marvel_stage01_common_actor_set_camera_follow_position(MarvelStage01NativeCommonActor *,const Vec3 *actual_or_null);
/* Original RigidBody.DoCameraCollision exact source geometry using
 * actual GameCamera2d.GetCollisionBounds and body/owner positions.
 * Unlike old native helper, source clamps negative floor to zero. */
bool marvel_source_camera_collision(BodyBox,Vec3 body,Vec3 owner_follow,float floor_height,Rect camera_bounds,
    int32_t margin_x,int32_t margin_y,bool boundary_top,bool boundary_bottom,Vec3 *corrected,Vec3 *correction);
bool marvel_stage01_common_actor_camera_collide(MarvelStage01NativeCommonActor *,Rect actual_camera_bounds);
bool marvel_stage01_common_actor_set_collision_mask(MarvelStage01NativeCommonActor *,uint16_t);
bool marvel_stage01_common_actor_set_can_treat_pit_like_floor(MarvelStage01NativeCommonActor *,bool);
bool marvel_stage01_common_actor_set_body_moved_by_tick(MarvelStage01NativeCommonActor *,bool);
bool marvel_stage01_common_actor_set_link_with_collided_objects(MarvelStage01NativeCommonActor *,bool);
bool marvel_stage01_common_actor_set_disable_repulse(MarvelStage01NativeCommonActor *,bool x,bool y);
bool marvel_stage01_common_actor_body_fallthrough_tick(MarvelStage01NativeCommonActor *);
bool marvel_stage01_common_actor_body_post_tick(MarvelStage01NativeCommonActor *,const CollisionMap *actual_map);
bool marvel_stage01_common_actor_stop(MarvelStage01NativeCommonActor *);
bool marvel_stage01_common_actor_set_position(MarvelStage01NativeCommonActor *,Vec3);
bool marvel_stage01_common_actor_set_initial_position(MarvelStage01NativeCommonActor *,Vec3);
bool marvel_stage01_common_actor_set_flipped(MarvelStage01NativeCommonActor *,bool);
bool marvel_stage01_common_actor_set_visible(MarvelStage01NativeCommonActor *,bool);
bool marvel_stage01_common_actor_play(MarvelStage01NativeCommonActor *,const char *,bool,float);
bool marvel_stage01_common_actor_is_on_ground(MarvelStage01NativeCommonActor *,bool *);
bool marvel_stage01_common_actor_is_live(const MarvelStage01NativeCommonActor *);
#endif
