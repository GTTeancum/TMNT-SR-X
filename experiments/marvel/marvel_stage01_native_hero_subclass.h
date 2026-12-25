#ifndef MARVEL_STAGE01_NATIVE_HERO_SUBCLASS_H
#define MARVEL_STAGE01_NATIVE_HERO_SUBCLASS_H
#include "marvel_stage01_native_hero_class.h"
#include "marvel_native_attack_owner.h"
#include "marvel_stage01_common_runtime.h"
/* Per actual source constructor named AttackID object: source AttackList.GetAttack(name)
 * (and reached original Init) occurs in constructor before deserializer sets authored IDs. */
typedef struct MarvelNativeHeroCtorAttack {
 const char *field,*name;MarvelCookedGuid constructor_id;
 const AttackStats *actual_row;size_t native_ordinal;bool initialized;
} MarvelNativeHeroCtorAttack;
typedef struct MarvelNativeHeroCtorList {
 const char *field;const MarvelCookedRoleField *authored;size_t count,capacity;
 MarvelCookedRoleField *items;size_t field_count;bool constructed;
} MarvelNativeHeroCtorList;
typedef struct MarvelNativeHeroSubclass {
 const MarvelNativeHeroClassSpec *source;MarvelStage01DetachedBody *body;
 const MarvelNativeAttackOwner *attacks;
 MarvelNativeHeroCtorAttack ids[8];size_t id_count;
 MarvelNativeHeroCtorList lists[6];size_t list_count;
 Animator extra_overlay;                 /* actual per-body hammer OR CGR rope, never shared state */
 const Animator *rising_source;int32_t rising_clip;
 Vec3 ray_origin,ray_delta,old_special_position;
 int32_t rocket_max_repeats,rocket_history_size,passive_health_regen_amount;
 MarvelCookedBytes reached_rocket_key;size_t rocket_add_visits;bool rocket_add_active;
 float passive_health_regen_delay,rope_max_length,screen_width,screen_height;
 float distortion_intensity,priority_offset;
 float *distortion_displacements;size_t distortion_count;
 int32_t distortion_axis,slice_thickness;
 uint8_t storm_trail_colors[3][4],block_flash_colors[2][4];
 float block_flash_alpha,block_flash_hold,block_flash_duration,block_flash_tail;
 bool hammer_constructed,rope_constructed,tip_constructed,surf_constructed,ray_constructed,
      block_flash_constructed,distortion_list_constructed,extra_overlay_initialized,extra_overlay_visible,track_owner,
      ctor_complete,preinit_complete,init_complete;
} MarvelNativeHeroSubclass;
/* Actual source subtype external reached Rocket pool and Renderer getter.
 * Callbacks must be actual same global source owner, not fake success. */
typedef struct MarvelNativeHeroSubclassOps {
 void *ctx;
 bool (*add_original_rocket_pool)(void*,MarvelStage01DetachedBody*,MarvelCookedBytes,int32_t,bool);
 bool (*owns_original_rocket_pool)(void*,MarvelStage01DetachedBody*,MarvelCookedBytes,int32_t,bool);
 bool (*read_original_renderer_size)(void*,MarvelStage01DetachedBody*,float*,float*);
} MarvelNativeHeroSubclassOps;
bool marvel_native_hero_subclass_ctor(MarvelNativeHeroSubclass*,MarvelStage01DetachedBody*,const MarvelNativeAttackOwner*);
bool marvel_native_hero_subclass_ctor_reached(MarvelNativeHeroSubclass*,MarvelStage01DetachedBody*,const MarvelNativeAttackOwner*,const MarvelOriginalAttackGetterOps*);
bool marvel_native_hero_subclass_before_player_init(MarvelNativeHeroSubclass*);
/* Base/hammer/chain/rocket/surf implementation only. WebUsingPlayer real separate native WebSwing helper caller. */
bool marvel_native_hero_subclass_after_player_init(MarvelNativeHeroSubclass*,MarvelStage01CommonRuntimeActor*,const MarvelNativeHeroSubclassOps*);
void marvel_native_hero_subclass_release(MarvelNativeHeroSubclass*);
#endif
