#ifndef MARVEL_STAGE01_NATIVE_PLACEMENT_H
#define MARVEL_STAGE01_NATIVE_PLACEMENT_H

#include "cooked_stage01_cinematic_bridge.h"
#include "marvel_stage01_prepare_live_room.h"
#include "marvel_scene_identity.h"
#include "marvel_native_player_pool.h"
#include "marvel_spawn_in_policy.h"
#include "marvel_spawn_post_body_displacement.h"
#include "marvel_spawn_complete_participant_notice.h"
#include "marvel_spawn_owner.h"

/* Snapshot of the actual active native Stage01 room from the Mission
 * owner, not the latest file, a preparse borrow, or a next-room guess.
 * The generation persists independently of native address reuse.
 * Marker uses the same native identity namespace, authenticated by its
 * accepted source typed row before the Intro's Cast resolves. Retain
 * all allocations and serialize against revocation across each visit. */
typedef struct MarvelStage01PlacementRoom {
    MarvelStage01Id scene_id, player0spawn;
    uint64_t generation;
    Scene *scene;
    const Stage *stage;
    size_t stage_extent;
    const MarvelStage01PreparedRoom *prepared;
    MarvelSceneIdentityOwner *ids;
    MarvelSceneParticipants *participants;
} MarvelStage01PlacementRoom;

typedef struct MarvelStage01PlacementPool {
    MarvelSceneIdentity template_id;
    const ScenePool *native_pool;
    /* Provider's retained genuine typed template/asset lease; not a
     * pointer cast or inferred name. Room admission does not create it. */
    MarvelSceneIdentity template_lease;
} MarvelStage01PlacementPool;

/* Each effectful service must be the actual reached source operation
 * on the named actor/participant and observe the source return. No
 * stock playerInit/gameSpawnPlayer, substitute body, raw Active write,
 * zero retirement time, or manufactured readiness. The stable typed
 * owner owns global CharacterInfo/ActorTemplate pools and resources,
 * class-specific callbacks, retained PlayerInfo and real typed state. */
typedef struct MarvelStage01PlacementOps {
    void *ctx;
    bool (*active_room)(void *, MarvelStage01PlacementRoom *);
    bool (*owns_authored_player0spawn)(void *, const MarvelStage01PlacementRoom *,
                                        const SceneObject *);
    /* Exact earlier Scene2d.SpawnPlayer gates on the same PlayerInfo;
     * force bypasses only spawner-disabled, not other observed guards.
     * REJECTED is a genuine normal false outcome. */
    MarvelSpawnOuterResult (*earlier_outer_gates)(void *, MarvelStage01Id,
        MarvelSceneIdentity participant, bool at_spawn_point, bool forced);
    bool (*can_currently_spawn)(void *, MarvelStage01Id, MarvelSceneIdentity, bool *);
    /* Actual GetActorTemplate(fixed) result; true+zero is actual empty. */
    bool (*read_template)(void *, MarvelSceneIdentity, unsigned, MarvelSceneIdentity *);
    bool (*read_original_player_id)(void *, MarvelSceneIdentity, int32_t *);
    bool (*read_current_hero_index)(void *, MarvelSceneIdentity, unsigned *);
    /* Actual original global/template-keyed pool; may be missing before
     * source growth. True with native_pool NULL proves a genuine miss,
     * not an unsupported/missing provider. */
    bool (*read_template_pool)(void *, MarvelSceneIdentity, MarvelStage01PlacementPool *);
    /* Original reentrant pool-manager lock, including nested growth
     * retry. Keep source lease and owner pinned during the visit. */
    bool (*enter_original_pool_lock)(void *);
    void (*leave_original_pool_lock)(void *);
    /* Actual registered _poolMaxes lookup for this template, with true
     * absent key distinct from missing observation. */
    bool (*read_registered_pool_max)(void *, MarvelSceneIdentity, bool *, int32_t *);
    /* Actual original AddPoolInternal growth request: count computed
     * from source, constructor flag true, whether pool already existed.
     * Success does not prove a candidate; retry observes the live pool. */
    bool (*grow_original_pool)(void *, MarvelSceneIdentity, int32_t count,
                                bool constructor_flag, bool existing_pool);
    MarvelReadPlayerRetirement read_disposed_time;
    /* Authenticates candidate's actual retained typed class, template,
     * complete resources and exact native pool membership/lease; ensures
     * actor memory remains retained through the synchronous operation. */
    bool (*owns_template_body)(void *, const MarvelStage01PlacementPool *, const Player *);
    /* Actual original set_Scene, including native registry duties:
     * initial pool attach, native layer append's own setter, and
     * post-Init repeated same-scene setter. Preserve all three visits. */
    bool (*attach_scene)(void *, Player *, Scene *);
    /* Original GameObjectLayer.AddGameObject after layer insertion and
     * set_Scene: writes source LoadingBaseScenes value (false here). */
    bool (*set_original_base_scene_object)(void *, Player *, bool);
    /* Actual original pooled Disposed setter, not just a native flag. */
    bool (*set_original_disposed)(void *, Player *, bool);
    bool (*clear_original_creator)(void *, Player *);
    bool (*init_original_if_needed)(void *, Player *); /* called only if !initialized */
    bool (*reset_original)(void *, Player *);
    bool (*post_reset_original)(void *, Player *);
    bool (*load_original)(void *, Player *);
    bool (*just_spawned_original)(void *, Player *);
    /* Proven ordinary virtual Player.SpawnIn dispatch for actual class.
     * Distinct overrides not implemented by this policy must fail. */
    bool (*owns_ordinary_spawn_in)(void *, const Player *, MarvelSceneIdentity template_id);
    /* Real source provider for SetPlayerInfo, cached/fixed CharacterInfo,
     * editor/PlayerInfo, authored audio and actual FSM state transition.
     * Height/live Z/drop flag/currentCutscene are native-owned below;
     * no external floor or requested-coordinate substitution. */
    const MarvelSpawnInOps *typed_spawn_in;
    const MarvelSpawnPostBodyOps *post_spawn;
    /* Actual virtual Active operation, including body/linked callbacks
     * and retention. Not a raw SceneObject.active assignment. */
    bool (*set_original_virtual_active)(void *, Player *, bool);
    const MarvelSpawnNoticeOps *notice;
} MarvelStage01PlacementOps;

typedef struct MarvelStage01NativePlacement {
    const MarvelStage01PlacementOps *ops;
    bool visiting, failed;
    MarvelStage01PlacementRoom captured;
    MarvelSceneIdentity pending_actor, pending_template;
} MarvelStage01NativePlacement;

/* Fits MarvelNYCutSpawnBridge.active_scene and
 * .visit_original_scene_spawn_player. Only the positively scoped actual
 * Stage01 forced Player0Spawn visit is installed here. The typed caller
 * re-resolves its same PlayerCast after the genuine original outcome.
 * The exact physical body is admitted on original source lifecycle;
 * original AddPlayer writes its fixed native field and participant map
 * before virtual SpawnIn. A failure after effects is not retryable. */
bool marvel_stage01_native_active_scene(void *, MarvelStage01Id *);
MarvelNYCutSpawnVisit marvel_stage01_native_visit_spawn_player(
    void *, MarvelStage01Id, MarvelStage01Id, MarvelNYPosition, bool, bool);

/* Lifetime-bound point-floor provider, callable also by an actual typed
 * SpawnIn context for the same live actor. This samples the actor's
 * physical XY against the exact adopted Scene map, not a requested
 * position, stock body box, cached floor, or constant. No actor move. */
bool marvel_stage01_native_spawn_height(void *, MarvelSceneIdentity, float *);

/* Read actual product PlayerIndex written by this placement, not a
 * current hero/controller. False means absent/mismatched incarnation. */
bool marvel_stage01_native_fixed_index(void *, MarvelSceneIdentity, unsigned *);
#endif
