#ifndef MARVEL_STAGE01_PRODUCT_RUNTIME_AUTHORITY_H
#define MARVEL_STAGE01_PRODUCT_RUNTIME_AUTHORITY_H
#include "marvel_stage01_product_story_launch_owner.h"
#include "marvel_level01_visual_package.h"
#include "marvel_stage01_spawn_sequence_preflight.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_retained_anim_owner.h"
#include "marvel_stage01_enemy_input.h"
#include "marvel_stage01_native_gameplay_roles.h"
#include "marvel_stage01_native_enemy_spawner.h"
/* Resource/input authority before actual native Scene creation. Every
 * source-owned section needs actual retained original source data AND
 * concrete original class/operation provider. No fabricated positive
 * runtime receipt just because metadata says SOURCE_OWNER. */
typedef struct MarvelStage01ProductRuntimeAuthorityOps {
    void*ctx;
    bool(*owns_native_placed_and_camera)(void*,const MarvelStage01RoomOwner*,MarvelProductTable);
    bool(*owns_original_settings)(void*,const MarvelStage01ProductGlobalData*);
    bool(*owns_attack_dispatch)(void*,const MarvelNativeAttackOwner*,bool projectile);
    bool(*owns_selected_hero_resources)(void*,const MarvelSourcePlayerManager*,const MarvelRetainedAnimOwner*);
    bool(*owns_pool_services)(void*,const MarvelOriginalGlobalPoolRuntime*);
    bool(*owns_original_character_equipment)(void*,const MarvelSourcePlayerManager*);
    bool(*owns_enemy_init_services)(void*,const MarvelStage01TypedCatalog*,const MarvelStage01SpawnSequencePreflight*,const MarvelRetainedAnimOwner*);
    bool(*owns_breakable_init_services)(void*,const MarvelStage01TypedCatalog*,const MarvelRetainedAnimOwner*);
    bool(*owns_pickup_init_services)(void*,const MarvelStage01TypedCatalog*,const MarvelSourcePlayerManager*,const MarvelRetainedAnimOwner*);
    bool(*owns_spawner_init_services)(void*,const MarvelStage01TypedCatalog*,const MarvelRetainedAnimOwner*);
    bool(*owns_trigger_body_and_audio)(void*,const MarvelStage01TypedCatalog*);
    bool(*owns_particle_services)(void*,const MarvelParticleRuntimeOwner*);
    bool(*owns_stage_draw_services)(void*,const MarvelLevel01VisualPackage*);
    bool(*owns_cinematic_services)(void*,const MarvelStage01RoomOwner*,MarvelProductTable);
    bool(*owns_original_scene_services)(void*,const MarvelStage01RoomOwner*);
    bool(*owns_source_no_local_rows)(void*,const MarvelStage01RoomOwner*,MarvelProductTable);
} MarvelStage01ProductRuntimeAuthorityOps;
typedef struct MarvelStage01ProductRuntimeAuthority {
    MarvelStage01RoomOwner *room;
    MarvelStage01ProductGlobalData *global;
    MarvelNativeAttackOwner *attack;
    MarvelOriginalGlobalPoolRuntime *pools;
    MarvelParticleRuntimeOwner *particles;
    MarvelRetainedAnimOwner *animations;
    const MarvelLevel01VisualPackage *visual;
    const MarvelStage01SpawnSequencePreflight *sequences;
    const MarvelStage01ProductRuntimeAuthorityOps *ops;
    uint64_t generation;
    size_t types[24],textures,equipment,projectiles,particle_projects;
    size_t source_anim_rows,section_reads;
    bool prepared,failed;
} MarvelStage01ProductRuntimeAuthority;
bool marvel_stage01_product_runtime_authority_prepare(MarvelStage01ProductRuntimeAuthority*,MarvelStage01RoomOwner*,
    MarvelStage01ProductGlobalData*,MarvelNativeAttackOwner*,MarvelOriginalGlobalPoolRuntime*,MarvelParticleRuntimeOwner*,
    MarvelRetainedAnimOwner*,const MarvelLevel01VisualPackage*,const MarvelStage01SpawnSequencePreflight*,
    const MarvelStage01ProductRuntimeAuthorityOps*);
/* Direct actual launch.owns_runtime_section hook. */
bool marvel_stage01_product_runtime_authority_section(void*,const MarvelStage01RoomOwner*,const MarvelProductLevelView*,const MarvelProductSectionDisposition*);
#endif
