#ifndef MARVEL_BREAKABLE_SPAWNER_SOURCE_H
#define MARVEL_BREAKABLE_SPAWNER_SOURCE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Exact original authored Scene2d group members. Not prefab pool entries.
 * Actual provider must prove native physical member and incarnation against
 * same live source registry before every reached use. */
typedef struct MarvelBreakableSpawnRef {
 const void *object; uint64_t scene,member,incarnation; uint8_t guid[16];
} MarvelBreakableSpawnRef;
typedef struct MarvelBreakableSpawnSettings {
 float initial_delay,delay_min,delay_max;
 int32_t max_active; bool spawn_all_once,fully_visible;
} MarvelBreakableSpawnSettings;
typedef enum MarvelBreakableSpawnVisit {
 MBS_INIT,MBS_RESET,MBS_UNINIT,MBS_ADD_LINKS,MBS_TICK,MBS_IDLE,MBS_COOLDOWN,MBS_MESSAGE,MBS_ANIM_CUSTOM,MBS_FLAGS
} MarvelBreakableSpawnVisit;
typedef struct MarvelBreakableSpawnerSource MarvelBreakableSpawnerSource;
typedef struct MarvelBreakableSpawnerOps {
 void *ctx;
 bool (*owns_visit)(void*,const MarvelBreakableSpawnerSource*,MarvelBreakableSpawnVisit);
 bool (*base_visit)(void*,MarvelBreakableSpawnerSource*,MarvelBreakableSpawnVisit,float,int,const MarvelBreakableSpawnRef*,const void*);
 bool (*bind_spawned_animation_source)(void*,MarvelBreakableSpawnerSource*);
 bool (*link_message48)(void*,MarvelBreakableSpawnerSource*);
 bool (*read_editor)(void*,bool*);
 bool (*read_authority)(void*,const MarvelBreakableSpawnerSource*,bool*);
 /* Actual original GetGroup may return null; only nonnull reaches
    actual Scene2d.Active then Members getter. */
 /* Actual GroupID.get_IsEmpty; blank source ID returns null in
    #12840 without reading Scene2d.Active or name lookup. */
 bool (*read_group_id)(void*,const MarvelBreakableSpawnerSource*,const uint8_t**,size_t*);
 bool (*read_group_present)(void*,const MarvelBreakableSpawnerSource*,bool*);
 bool (*read_active_scene)(void*,const MarvelBreakableSpawnerSource*,uint64_t*);
 bool (*read_group_count)(void*,const MarvelBreakableSpawnerSource*,size_t*);
 /* Missing source GUID resolves found=false, not synthetic actor. */
 bool (*read_group_guid)(void*,const MarvelBreakableSpawnerSource*,size_t,uint8_t[16]);
 bool (*resolve_group_member)(void*,const MarvelBreakableSpawnerSource*,size_t,bool*,MarvelBreakableSpawnRef*);
 bool (*owns_member)(void*,const MarvelBreakableSpawnerSource*,const MarvelBreakableSpawnRef*);
 bool (*read_member_active)(void*,const MarvelBreakableSpawnRef*,bool*);
 bool (*set_member_active)(void*,const MarvelBreakableSpawnRef*,bool);
 bool (*send_direct)(void*,const MarvelBreakableSpawnerSource*,const MarvelBreakableSpawnRef*,int,bool,bool);
 bool (*member_reset)(void*,const MarvelBreakableSpawnRef*);
 bool (*member_post_reset)(void*,const MarvelBreakableSpawnRef*);
 bool (*random_index)(void*,int32_t min,int32_t max,int32_t*);
 bool (*random_delay)(void*,float,float,float*);
 bool (*spawned_animation_empty)(void*,const MarvelBreakableSpawnerSource*,bool*);
 bool (*send_self)(void*,MarvelBreakableSpawnerSource*,int,const MarvelBreakableSpawnRef*,bool,bool);
 bool (*send_all48)(void*,MarvelBreakableSpawnerSource*,bool,bool);
 bool (*add_current_camera_wave)(void*,const MarvelBreakableSpawnerSource*,const MarvelBreakableSpawnRef*);
 bool (*play_spawned_animation)(void*,MarvelBreakableSpawnerSource*);
 bool (*read_visibility)(void*,const MarvelBreakableSpawnerSource*,bool fully,bool*);
 bool (*read_animation_finished)(void*,const MarvelBreakableSpawnerSource*,bool*);
 bool (*current_is_source_idle)(void*,const MarvelBreakableSpawnerSource*,bool*);
 bool (*current_is_spawned)(void*,const MarvelBreakableSpawnerSource*,bool*);
 bool (*cooldown_animation_empty)(void*,const MarvelBreakableSpawnerSource*,bool*);
 /* #4185 actual canonical authored IdleAnim.ID and flip suffix. */
 bool (*read_idle_name)(void*,const MarvelBreakableSpawnerSource*,const uint8_t**,size_t*);
 bool (*read_horizontal_flipped)(void*,const MarvelBreakableSpawnerSource*,bool*);
 bool (*has_animation_name)(void*,const MarvelBreakableSpawnerSource*,const uint8_t*,size_t,bool*);
 bool (*play_animation_name)(void*,MarvelBreakableSpawnerSource*,const uint8_t*,size_t,bool,float);
} MarvelBreakableSpawnerOps;
struct MarvelBreakableSpawnerSource {
 const MarvelBreakableSpawnerOps *ops; MarvelBreakableSpawnSettings settings;
 MarvelBreakableSpawnRef self,next;
 /* Caller owns actual distinct list/hashset storage; no new actors. */
 MarvelBreakableSpawnRef *active; size_t active_count,active_cap;
 uint8_t (*spawned)[16]; size_t spawned_count,spawned_cap;
 MarvelBreakableSpawnRef *candidates; size_t candidate_cap;
 float local_timer;
 uint64_t spawn123_visits;
 MarvelBreakableSpawnRef last_spawn123;
 bool constructed,initialized,failed;
};
bool marvel_breakable_spawner_prepare(MarvelBreakableSpawnerSource*,const MarvelBreakableSpawnerOps*,MarvelBreakableSpawnRef,MarvelBreakableSpawnSettings,MarvelBreakableSpawnRef*,size_t,uint8_t(*)[16],size_t,MarvelBreakableSpawnRef*,size_t);
/* Original #4170 false, #4171/#4172 base getter short circuit. Caller
 * supplies the actual specific base virtual getter, not a constant guess. */
bool marvel_breakable_spawner_wave_flag(MarvelBreakableSpawnerSource*,unsigned,bool(*)(void*,bool*),void*,bool*);
bool marvel_breakable_spawner_init(MarvelBreakableSpawnerSource*);
bool marvel_breakable_spawner_reset(MarvelBreakableSpawnerSource*);
bool marvel_breakable_spawner_uninit(MarvelBreakableSpawnerSource*);
bool marvel_breakable_spawner_add_links(MarvelBreakableSpawnerSource*);
bool marvel_breakable_spawner_tick(MarvelBreakableSpawnerSource*,float);
bool marvel_breakable_spawner_message(MarvelBreakableSpawnerSource*,int,const MarvelBreakableSpawnRef*,const MarvelBreakableSpawnRef*,const void*);
bool marvel_breakable_spawner_anim_custom(MarvelBreakableSpawnerSource*,int,const void*);
bool marvel_breakable_spawner_idle(MarvelBreakableSpawnerSource*,unsigned,float);
bool marvel_breakable_spawner_cooldown(MarvelBreakableSpawnerSource*,unsigned,float);
#endif
