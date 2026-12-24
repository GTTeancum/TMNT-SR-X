#ifndef MARVEL_STAGE01_CLASS_HERO_SESSION_H
#define MARVEL_STAGE01_CLASS_HERO_SESSION_H
#include "marvel_stage01_class_hero_spawn.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_stage01_class_marker.h"
#include "marvel_stage01_class_scope_cutscene_query.h"
/* Real shared class-local Scene/common owner, not independent HRO/Story. */
enum {MARVEL_CLASS_HERO_POOL_COUNT=5};
typedef struct MarvelClassHeroActualCameraOps {
    void *ctx;
    bool (*add_actual_target)(void *,const MarvelStage01ClassLocalScope *,MarvelStage01DetachedBody *);
    bool (*actual_visible_rect)(void *,const Scene *,Rect,bool *);
} MarvelClassHeroActualCameraOps;
struct MarvelStage01ClassCinematicRuntime;
struct MarvelStage01ClassCinematicBatch;
typedef struct MarvelClassHeroPeerGuidOps {
    void *ctx;
    /* Actual existing other source detached pools, e.g. original
     * SceneInstance Boss groups and already-initialized global FX.
     * No recursion into this source HeroRuntime's own GUID table. */
    bool (*guid_exists)(void*,MarvelCookedGuid,bool*);
    /* Same actual original scoped PlayerManager used by Boss and CP
     * source owners, not a second detached diagnostic empty manager. */
    const MarvelSourcePlayerManager *actual_players;
    MarvelOriginalGlobalPoolRuntime *global_pools;
    bool (*owns_actual_global_pools)(void*,const MarvelStage01ClassLocalScope*,const MarvelOriginalGlobalPoolRuntime*);
    bool (*owns_actual_empty_players)(void*,const MarvelStage01ClassLocalScope*,const MarvelSourcePlayerManager*);
    /* Complete actual Max controller registry + read-only live source
     * Reset receipt (including post-Loading read). Needed before native
     * Bool IsPlaying queries, so unavailable is not treated as false. */
    bool (*verify_actual_cutscene_scope)(void*,const MarvelStage01ClassLocalScope*);
    struct MarvelStage01ClassCinematicRuntime *cinematic_runtime;
    const struct MarvelStage01ClassCinematicBatch *cinematic_batch;
} MarvelClassHeroPeerGuidOps;
typedef struct MarvelStage01ClassHeroSession {
    MarvelStage01ClassLocalScope *scope;
    MarvelStage01BodyOwner *assets;
    const MarvelClassHeroActualCameraOps *camera;
    const MarvelClassHeroPeerGuidOps *peer_guids;
    MarvelStage01NativeBodyOwner bodies;
    MarvelSourceHeroRuntime runtime;
    MarvelSourceHeroPoolOwner pool;
    MarvelStage01ClassScopeCutsceneQuery query;
    MarvelStage01ClassHeroSpawn spawn;
    MarvelStage01DetachedBody *body_rows[MARVEL_CLASS_HERO_POOL_COUNT];
    MarvelSourceHeroRuntimeEntry runtime_rows[MARVEL_CLASS_HERO_POOL_COUNT];
    MarvelStage01PoolTemplateRow template_rows[2];
    MarvelStage01PoolBodyRow pool_rows[MARVEL_CLASS_HERO_POOL_COUNT];
    MarvelSourceHeroRuntimeHooks hooks;
    uint64_t *allocations,*guids;
    volatile uint32_t *progress;
    char failure[160];
    size_t actual_initialized;
    uint64_t actual_hero_posttick_visits;
    bool running,prepared,passed,failed;
} MarvelStage01ClassHeroSession;
bool marvel_stage01_class_hero_session_run(MarvelStage01ClassHeroSession *,MarvelStage01ClassLocalScope *,
    MarvelStage01BodyOwner *,uint64_t canonical_character,uint64_t actual_template,
    MarvelOriginalDamageCounter *,uint64_t process_generation,const MarvelClassHeroActualCameraOps *,
    uint64_t *durable_allocation,uint64_t *durable_guid);
/* Same original shared class scene flow with independent existing
 * detached-peer source GUID domain (required for Boss pool scope). */
bool marvel_stage01_class_hero_session_run_with_peers(MarvelStage01ClassHeroSession *,MarvelStage01ClassLocalScope *,
    MarvelStage01BodyOwner *,uint64_t,uint64_t,MarvelOriginalDamageCounter *,uint64_t,const MarvelClassHeroActualCameraOps *,
    const MarvelClassHeroPeerGuidOps *,uint64_t *,uint64_t *);
/* Execute the actual native source virtual Player.PostTick in caller's
 * actual scoped source frame PostTick phase. No shadow-only callback,
 * fake player selection or stock body tick. */
bool marvel_stage01_class_hero_session_posttick(MarvelStage01ClassHeroSession*,Scene*,float actual_scaled_dt);
/* Only actual scoped source common MessageSystem receiver route may
 * invoke this. Existing typed cinematic value, no stock native enum. */
bool marvel_stage01_class_hero_session_message(void*,MarvelStage01CommonRuntimeActor*,SceneObject*,int32_t,const void*);
#endif
