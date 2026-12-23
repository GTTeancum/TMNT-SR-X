#ifndef MARVEL_STAGE01_HERO_CLASS_PROOF_H
#define MARVEL_STAGE01_HERO_CLASS_PROOF_H
#include "marvel_stage01_source_hero_pool.h"
#include "marvel_stage01_source_admission.h"
enum {MARVEL_HERO_CLASS_PROOF_CAPACITY=5};
typedef enum MarvelHeroClassProofPhase {
    MARVEL_HERO_CLASS_PROOF_EMPTY,MARVEL_HERO_CLASS_PROOF_SOURCE,
    MARVEL_HERO_CLASS_PROOF_COMMON,MARVEL_HERO_CLASS_PROOF_RUNTIME,
    MARVEL_HERO_CLASS_PROOF_TEMPLATE,MARVEL_HERO_CLASS_PROOF_POOL,
    MARVEL_HERO_CLASS_PROOF_COMPLETE,MARVEL_HERO_CLASS_PROOF_FAILED
} MarvelHeroClassProofPhase;
/* Actual detached original class execution diagnostic. No active source
 * Scene, Story, user selection, controls, camera, SpawnIn or EULA.
 * Retain this owner and all backing until real source Uninit/retirement;
 * do not invoke production game frame on its detached class bodies. */
typedef struct MarvelStage01HeroClassProof {
    const MarvelStage01SourceAdmission *original;
    MarvelStage01BodyOwner *assets;
    const MarvelStage01BodyOwnerSlot *source_slot;
    MarvelStage01ProductCommonOwner product;
    MarvelSourceHeroRuntime runtime;
    MarvelSourceHeroPoolOwner pool;
    MarvelStage01NativeBodyOwner bodies;
    MarvelStage01DetachedBody *body_storage[MARVEL_HERO_CLASS_PROOF_CAPACITY];
    MarvelStage01CommonRuntimeActor common_storage[MARVEL_HERO_CLASS_PROOF_CAPACITY];
    MarvelSourceHeroRuntimeEntry runtime_storage[MARVEL_HERO_CLASS_PROOF_CAPACITY];
    MarvelStage01PoolBodyRow pool_body_storage[MARVEL_HERO_CLASS_PROOF_CAPACITY];
    MarvelStage01PoolTemplateRow pool_template_storage[2];
    MarvelProductCommonLink message_links[256];
    MarvelProductCommonHooks context_hooks;
    MarvelSourceHeroRuntimeHooks hero_hooks;
    uint64_t allocations,guids;
    MarvelHeroClassProofPhase phase;
    size_t actual_bodies,actual_initialized,actual_disposed,actual_trails,actual_rings,actual_rope_components;
    uint64_t actual_menu_init_visits,actual_character_pool_visits;
    char failure[160];
    bool running,passed;
    /* Optional externally visible guest diagnostic words:
     * [0] exact proof phase, [1] actual pool count before body ctor,
     * [2] last successfully reached materializer milestone,
     * [3] low32 actual allocation generation. No synthetic pass. */
    volatile uint32_t *diagnostic_progress;
} MarvelStage01HeroClassProof;
/* actual typed canonical loose source body already retained by Asset BodyOwner
 * in same real original global resource owner. Use class template ID
 * from that source owner, never select a user or create a fake PlayerInfo. */
bool marvel_stage01_hero_class_proof_run(MarvelStage01HeroClassProof *,
    const MarvelStage01SourceAdmission *,MarvelStage01BodyOwner *,
    MarvelParticleRuntimeOwner *,uint64_t actual_character,uint64_t actual_template);
/* Explicit detached class visual diagnostic. Returns the actual
 * initialized native Animator's current frame, actual live native asset
 * and palette backing. No source scene/member, no chosen hero, no
 * activation, no animation playback mutation, no stock hero sprite. */
typedef struct MarvelHeroClassDrawView {
    const Player *actual_native_body;
    const AnimSet *actual_anim_set;
    const char *actual_animation_name;
    MarvelCookedBytes original_character_name;
    uint32_t actual_frame;
    uint64_t allocation_generation;
    int32_t source_palette_row,native_variant;
    bool source_flipped,source_animator_visible;
} MarvelHeroClassDrawView;
bool marvel_stage01_hero_class_proof_draw_view(MarvelStage01HeroClassProof *,size_t native_body_ordinal,MarvelHeroClassDrawView *);
#endif
