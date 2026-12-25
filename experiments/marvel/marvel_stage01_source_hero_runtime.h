#ifndef MARVEL_STAGE01_SOURCE_HERO_RUNTIME_H
#define MARVEL_STAGE01_SOURCE_HERO_RUNTIME_H
#include "marvel_stage01_product_common_owner.h"
#include "marvel_stage01_hero_roster_bridge.h"
#include "marvel_stage01_hero_initial_components.h"
#include "marvel_stage01_hero_trail.h"
#include "marvel_stage01_hero_web_components.h"
#include "marvel_source_identity_time.h"
#include "marvel_stage01_source_registry.h"
#include "marvel_grab_detection_damage_info.h"
#include "marvel_stage01_source_backbuffers.h"
#include "marvel_stage01_native_hero_subclass.h"
typedef struct MarvelSourceHeroRuntime MarvelSourceHeroRuntime;
typedef struct MarvelSourceHeroRuntimeEntry {
    MarvelStage01DetachedBody *body;
    uint64_t allocation,member,repeat_scene_sets,unspawn_visits;
    int64_t ctor_disposed_field_time,ctor_disposed_set_time;
    size_t global_unlink_visits,registry_duplicate_guid_visits;
    bool registry_pending_without_insert;
    MarvelCookedGuid constructor_guid,authored_guid,source_guid;
    MarvelSourceHero *health_source;
    const MarvelStage01FixedHealth *health_stat;
    MarvelSourceHeroTrail trail;
    MarvelSourceWebComponents web;
    MarvelNativeHeroSubclass subclass;
    MarvelGrabDetectionDamageInfo grab_detection;
    MarvelSourceBackBuffers backbuffers;
    bool allocated,pending,registered,reloadable,ctor_done,subclass_initialized,failed;
    float team_swap_timer,in_combat_timer,spawn_id_show_timer,health_delay_refill,vampire_consumption;
    int32_t web_pull_break_type;
    MarvelSourceDirection bot_direction,initial_heavy_input_direction;
    bool waiting_to_release_heavy_input;
    SceneObject *team_swap_target,*creator;
    bool special_held,special_was_held,special_released,death_completed,leaving;
    Vec3 previous_speed;
    const void *current_team_swap_settings;
    float current_flying_z_offset,fly_double_tap[2],block_start_timer,ammo_refresh_cooldown,
        dodge_time_elapsed,grab_reaction_button_timer,special_hold_timer,nova_force_duration;
    bool heavy_swing_fully_charged,finish_celebration,special_ready_for_teamup,special_teamup_bonus;
    int32_t special_attack_instance_id;
    uint64_t *special_waiting_ids,*special_activated_ids;
    size_t special_waiting_count,special_activated_count,special_id_capacity;
} MarvelSourceHeroRuntimeEntry;
/* External genuine original source owners still needed at real reached
 * controller, camera, later class/combat visits. This runtime provides
 * concrete selected roster, source body identity, common physical actor,
 * original ctor/Init/Reset fields, fixed health stat, Trail and ring. */
typedef struct MarvelSourceHeroTickSettings {
    float energy_regen_interval,vampire_loss_interval,show_id_doubletap,slowed_movement_factor;
    int32_t energy_regen_count,energy_concentration_multiplier,vampire_hp_loss,energy_per_bar;
} MarvelSourceHeroTickSettings;
bool marvel_source_hero_tick_settings_decode(MarvelCookedBytes,MarvelSourceHeroTickSettings *);
typedef struct MarvelSourceHeroRuntimeHooks {
    void *ctx;
    bool (*read_pool_count)(void *,uint64_t template_id,size_t *);
    bool (*read_precontext_difficulty)(void*,int32_t*);
    bool (*new_guid)(void *,MarvelCookedGuid *);
    bool (*guid_exists_elsewhere)(void *,MarvelCookedGuid,bool *);
    bool (*add_camera_target)(void *,MarvelStage01DetachedBody *);
    bool (*detect_local_cutscene_lock)(void *,MarvelStage01DetachedBody *); /* authenticated complete local class query */
    bool (*read_camera_horizontal)(void *,MarvelStage01DetachedBody *,int32_t *);
    /* Original Scene2d.IsVisibleOnScreen checks actual camera registry
     * with source ForceReset and actual camera zones. */
    bool (*scene_visible_rect)(void *,MarvelStage01DetachedBody *,Rect,bool *);
    bool (*read_stage_prologue)(void *,bool *);
    bool (*set_just_swapped)(void *,MarvelSourcePlayer *,bool);
    bool (*input_predicate)(void *,MarvelStage01DetachedBody *,MarvelStage01InputPredicate,bool *);
    /* Actual source controller movement converted once into final Player.GetDirection
     * world axes (Y negated + normalize); runtime performs source eligibility. */
    bool (*input_direction)(void *,MarvelStage01DetachedBody *,MarvelSourceDirection *);
    /* Real current selected source controller and source action-set, never
     * native stock pad bits. Read BaseController trigger (raw) here; the
     * Player wrappers below apply actual active/HUD guards themselves. */
    bool (*controller_action)(void *,uint64_t controller,MarvelSourceBufferAction,bool just_triggered,bool *);
    bool (*main_hud_paused)(void *,const Scene *,bool *); /* false if actual HUD absent/not MainHUD */
    bool (*cheat_value)(void *,int32_t source_cheat_id,int32_t *);
    bool (*cheat_active)(void *,int32_t source_cheat_id,bool *);
    bool (*current_camera_zone)(void *,const Scene *,bool *present,bool *beat_em_up,Rect *);
    bool (*custom_config_active)(void *,int32_t,bool *);
    /* Actual saved static sprint mode and original GetDirection on
     * MovementAnalog/MovementDigital with true,false arguments. */
    bool (*sprint_analog_flick)(void *,bool *);
    bool (*sprint_raw_direction)(void *,MarvelStage01DetachedBody *,bool analog,bool first_arg,MarvelSourceDirection *);
    bool (*locomotion_visit)(void *,MarvelStage01DetachedBody *,MarvelStage01LocomotionVisit,float,bool,MarvelSourceDirection,bool *);
    bool (*movement_factor)(void *,MarvelStage01DetachedBody *,float *);
    bool (*flying_movement)(void *,MarvelStage01DetachedBody *,float,bool,float);
    bool (*source_actor_visit)(void *,MarvelStage01DetachedBody *,Scene *,MarvelStage01BodyActorVisit,float,SceneObject *,int,const void *);
    bool (*source_subclass_init)(void *,MarvelStage01DetachedBody *);
    MarvelNativeHeroSubclassOps exact_subclass;
    bool (*source_late_state)(void *,MarvelStage01DetachedBody *,Scene *,uint8_t,int,float);
    bool (*owns_late_state)(void *,MarvelStage01BodyClass,unsigned);
    bool (*source_show_slow)(void *,MarvelStage01DetachedBody *);
    bool (*safe_uninit)(void *,MarvelStage01DetachedBody *);
    /* Actual normal product original ParisObject.UnlinkAllMessages,
     * same root process MessageSystem. Detached constructor and final
     * Disposed(true) each make the real source visit. */
    bool (*unlink_global_original_messages)(void*,MarvelStage01DetachedBody*,bool ctor);
    void (*fault)(void *,MarvelStage01DetachedBody *,const char *);
    /* Actual original CharacterInfo.SpawnSound, called only if source SpawnIn reaches it. */
    bool (*play_original_spawn_sound)(void*,MarvelStage01DetachedBody*,const MarvelStage01CharacterInfo*);
} MarvelSourceHeroRuntimeHooks;
struct MarvelSourceHeroRuntime {
    MarvelStage01ProductCommonOwner *product;
    MarvelStage01NativeBodyOwner *bodies;
    MarvelStage01SourceRegistry *registry;
    MarvelHeroRosterBridge roster;
    const MarvelSourceCharacterCatalog *canonical_catalog;
    void *catalog_ctx;
    bool (*owns_canonical_catalog)(void*,const MarvelSourceCharacterCatalog*);
    bool catalog_only_origin;
    const MarvelSourceHeroRuntimeHooks *hooks;
    /* Stable original pre-context constructor hooks remain intact; the later
     * independently authenticated product Scene owner supplies reached room methods. */
    const MarvelSourceHeroRuntimeHooks *room_hooks;
    MarvelSourceNewGuidOwner guid_owner;
    MarvelStage01NativeBodySourceOps body_ops;
    MarvelStage01NativeFirstLiveOps first_ops;
    MarvelHeroInitialOps initial_ops;
    MarvelStage01FirstLiveSettings first_settings;
    MarvelSourceHeroTickSettings tick_settings;
    MarvelOriginalDamageCounter *damage_counter;
    uint64_t damage_process_generation;
    MarvelSourceHeroRuntimeEntry *entries;size_t capacity;
    bool prepared,failed;
};
/* Actual repeat Registry.ClearAll then same source Scene setter.
 * Outer source repeat registry appends the actual same logical GUID row. */
bool marvel_source_hero_runtime_rebind_current(MarvelSourceHeroRuntime*,const MarvelStage01SourceRegistryRow*);
/* Actual original GameObject2d.Unspawn + native source layer RemoveAt.
 * Same persistent physical pool allocation; optional actual participant
 * mapping removal only for independently observed bound actor. */
bool marvel_source_hero_runtime_unspawn_for_repeat(MarvelSourceHeroRuntime*,SceneObject*,void*,
 bool(*retire_actual_participant_member)(void*,MarvelStage01RoomOwner*,const MarvelSceneBinding*));
bool marvel_source_hero_runtime_bind_product_room(MarvelSourceHeroRuntime*,MarvelStage01SourceRegistry*);
bool marvel_source_hero_runtime_bind_product_room_hooks(MarvelSourceHeroRuntime*,MarvelStage01SourceRegistry*,const MarvelSourceHeroRuntimeHooks*);
bool marvel_source_hero_runtime_prepare(MarvelSourceHeroRuntime *,MarvelStage01ProductCommonOwner *,
    MarvelStage01NativeBodyOwner *,MarvelStage01SourceRegistry *,MarvelSourcePlayerManager *,
    const MarvelSourceHeroRuntimeHooks *,MarvelSourceHeroRuntimeEntry *,size_t,uint64_t *guid_serial);
/* Original actual CharacterManager.Setup before original PlayerManager
 * ctor; only actual detached allocations enabled. */
bool marvel_source_hero_runtime_prepare_catalog(MarvelSourceHeroRuntime*,MarvelStage01ProductCommonOwner*,
 MarvelStage01NativeBodyOwner*,const MarvelSourceCharacterCatalog*,void*,bool(*)(void*,const MarvelSourceCharacterCatalog*),
 const MarvelSourceHeroRuntimeHooks*,MarvelSourceHeroRuntimeEntry*,size_t,uint64_t*);
/* Original actual later PlayerManager constructor, same canonical catalog
 * and all retained detached body allocations; no replay of Init or Reset. */
bool marvel_source_hero_runtime_accepts_player_manager(const MarvelSourceHeroRuntime*,const MarvelSourcePlayerManager*);
bool marvel_source_hero_runtime_attach_player_manager(MarvelSourceHeroRuntime*,MarvelSourcePlayerManager*);
/* Actual pre-context source join may precede FinishInit. Independent
 * initial-platform/manager proof mandatory for any nonempty roster. */
bool marvel_source_hero_runtime_accepts_initial_manager(const MarvelSourceHeroRuntime*,const MarvelSourcePlayerManager*,void*,bool(*)(void*,const MarvelSourcePlayerManager*));
bool marvel_source_hero_runtime_attach_initial_manager(MarvelSourceHeroRuntime*,MarvelSourcePlayerManager*,void*,bool(*)(void*,const MarvelSourcePlayerManager*));
/* Actual shared source process counter initialized once outside the
 * room/hero lifetime. No per-actor or per-scene counter reset. */
/* Invoke at original Player.Tick offset 056c or TickFreezeFrame offset
 * 0015; caller owns the actual current GamePlayerController action lookup.
 * Source base method is performed even for WebUsingPlayer, whose extra
 * subclass inputs are a separate reached source override. */
bool marvel_source_hero_runtime_update_backbuffers(MarvelSourceHeroRuntime *,
    MarvelStage01DetachedBody *,const MarvelSourceBackBufferOps *,float);
bool marvel_source_hero_runtime_bind_damage_counter(MarvelSourceHeroRuntime *,MarvelOriginalDamageCounter *,uint64_t);
bool marvel_source_hero_runtime_guid_exists(void *,MarvelCookedGuid,bool *);
MarvelSourceHeroRuntimeEntry *marvel_source_hero_runtime_entry(MarvelSourceHeroRuntime *,MarvelStage01DetachedBody *);
#endif

