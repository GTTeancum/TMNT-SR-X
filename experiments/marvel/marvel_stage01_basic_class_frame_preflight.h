#ifndef MARVEL_STAGE01_BASIC_CLASS_FRAME_PREFLIGHT_H
#define MARVEL_STAGE01_BASIC_CLASS_FRAME_PREFLIGHT_H
#include "owned-load-local/marvel_stage01_native_stage_preflight.h"
#include "owned-load-local/marvel_stage01_native_resource_preflight.h"
#include "owned-load-local/marvel_stage01_direct_particle_preflight.h"
#include "marvel_stage01_native_class_batch.h"
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_newspaper_product_owner.h"
#include "marvel_level01_class_draw_receipts.h"
#include "marvel_level01_scoped_basic_draw.h"
#include "marvel_level01_source_class_rng.h"
#include "marvel_original_audio_event_catalog.h"
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
#include "marvel_level01_joint_hero_class_input.h"
#ifdef MARVEL_FULL_LAYER_VISIBILITY_BUILD
#include "marvel_level01_full_visibility.h"
#endif
#endif
/* Authentic scoped 58 plain + 60 Basic + 3 direct ParticleFX native
 * source Init/Reset in one actual native Scene, plus source Newspaper
 * dynamic Spawn. Does not construct remaining source classes or publish
 * actual product room/party/camera/frame session. */
typedef struct MarvelStage01BasicClassFrameInput {
    MarvelStage01NativeStagePreflight *stage;
    const MarvelLevel01VisualPackage *visual;
    size_t actual_level_extent;
    const MarvelStage01NativeResourcePreflightProof *resources;
    MarvelAttackFXRuntime *attack_fx;
    MarvelStage01ParticlePoolPreflight *particles;
    MarvelStage01DirectParticlePreflight *direct;
    MarvelRetainedAnimOwner *animations; /* actual source retained native Animator owner */
    bool shared_material_owner; /* explicit master-only: resources must be NULL */
    const MarvelOriginalAudioCatalog *audio;
    MarvelCookedBytes newspaper_actor,newspaper_project;
    void *asset_ctx;
    bool (*owns_newspaper_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    /* Optional additional actual detached GUID collision authority. Source
     * GameObject2d.Register indexes only attached Scene; independent prior
     * detached class proofs with no actual GUID owner do not invent IDs.
     * This driver separately checks actual scoped Newspaper detached IDs. */
    bool (*read_other_source_guid)(void*,MarvelCookedGuid,bool*);
    uint64_t *durable_serial;
    C3D_RenderTarget *target;
    /* Optional actual guest diagnostic progress words, stable readback. */
    volatile uint32_t *progress;
    volatile uint32_t *newspaper_progress; /* optional Asset actual reached trace */
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    const MarvelLevel01JointHeroClassInput *joint;
#endif
} MarvelStage01BasicClassFrameInput;
typedef struct MarvelStage01BasicClassFrameRecord {
    uint32_t step,plain,basics,particles,constructed,initialized,reset,dynamic,source_random_draws,basic_random_draws,
        newspaper_pool_members,source_message18_links,plain_no_draw,pfx_empty_draw,shadow_posttick;
    uint32_t newspaper_asset_stage,newspaper_spawn_step,newspaper_member;
    uint32_t source_static_sound_id_checks,source_static_sound_id_converted;
    uint32_t shared_materials,shared_actor_views; /* same retained master, no diagnostic sets */
    MarvelLevel01ScopedBasicDrawRecord draw;
    char failure[128];
    bool actual_class_lifecycle,accepted,retired;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    MarvelLevel01ClassHeroDrawRecord joint_hero_draw;
    size_t selected_extra,hero_initialized,hero_posttick_visits,detached_source_clone_capacity;
    bool joint_hero_attached;
#ifdef MARVEL_FULL_LAYER_VISIBILITY_BUILD
    MarvelLevel01FullVisibilityRecord original_layer_visibility;
    size_t original_static_texture_inits,original_physical_refreshes,original_static_texture_resets,original_static_texture_invalidations;
#endif
    void *retained_joint;
#endif
    void *pinned_failure; /* source allocation remains pinned if partial native transaction cannot retire safely */
} MarvelStage01BasicClassFrameRecord;
bool marvel_stage01_basic_class_frame_preflight(MarvelStage01BasicClassFrameRecord*,const MarvelStage01BasicClassFrameInput*);
#endif
