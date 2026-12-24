#ifndef MARVEL_STAGE01_ROOM_OWNER_H
#define MARVEL_STAGE01_ROOM_OWNER_H

#include "viewers.h"
#include "level-product-launch-admission.h"
#include "marvel_stage01_prepare_live_room.h"
#include "marvel_stage01_preparse_terrain_gate.h"
#include "marvel_stage01_native_membership.h"
#include "marvel_stage01_native_intro_driver.h"
#include "marvel_stage01_native_cutscene_node.h"
#include "marvel_stage01_native_placement.h"
#include "marvel_stage01_native_curve.h"
struct MarvelStage01NativeSceneRole;
struct MarvelStage01NativeSoundTrigger;
struct MarvelStage01SoundScene;
struct MarvelStage01SoundOps;

typedef struct MarvelStage01RoomOwner MarvelStage01RoomOwner;
typedef enum MarvelStage01RoomPhase {
    MARVEL_STAGE01_ROOM_EMPTY,
    MARVEL_STAGE01_ROOM_SELECTING,
    MARVEL_STAGE01_ROOM_LEVEL_KEY,
    MARVEL_STAGE01_ROOM_LEVEL_DECODED,
    MARVEL_STAGE01_ROOM_STAGE_ADMITTED,
    MARVEL_STAGE01_ROOM_STAGED,
    MARVEL_STAGE01_ROOM_FACTORY_BOUND,
    MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED,
    MARVEL_STAGE01_ROOM_READY,
    MARVEL_STAGE01_ROOM_PUBLISHED,
    MARVEL_STAGE01_ROOM_FAILED,
    MARVEL_STAGE01_ROOM_RETIRING,
    MARVEL_STAGE01_ROOM_RETIRED,
    MARVEL_STAGE01_ROOM_CLASS_PROOF /* isolated actual native class diagnostic, never production publication */
} MarvelStage01RoomPhase;

/* Issued by the actual typed source/paired writer, NOT reconstructed from
 * native bytes. One entry for each genuine authored placed native Level
 * row, ordered by its emission ordinal. Stage-only art and actual native
 * pool outputs have distinct independent writer receipts. */
typedef struct MarvelStage01ActorJoin {
    size_t source_ordinal;
    MarvelCookedGuid source_guid;
    uint32_t emitted_index;
    int32_t packed_kind, packed_data;
    ObjectKind native_kind;
} MarvelStage01ActorJoin;

typedef struct MarvelStage01ActorReceipt {
    MarvelSceneIdentity actor_id;
    const LvlObject *admitted_row;
} MarvelStage01ActorReceipt;

typedef struct MarvelStage01SelectionVisit {
    MarvelStage01Id stage_data, catalog_generation;
    bool original_story_handoff; /* original illustration End/next Stage reached */
} MarvelStage01SelectionVisit;

/* These are real providers from the original product content, StageData,
 * character and engine owners. The adapter intentionally provides no
 * fake always-true providers. The caller keeps them retained and visits
 * on the native loader thread; no reentrant/second lifecycle transaction. */
typedef struct MarvelStage01RoomOps {
    void *ctx;
    bool (*read_stage_selection)(void *, MarvelStage01SelectionVisit *);
    /* Validate current original context/source startup and all actual
     * native global prerequisites (characters, attacks, settings, etc.)
     * before legacy native infrastructure opens anything. */
    bool (*read_original_launch_ready)(void *, const MarvelStage01SelectionVisit *);
    /* Entire real paired immutable Level writer authority: complete
     * native table bounds/type correspondence, authored root/role and
     * pool closure, resource references. Reject a missing role BEFORE
     * native freeSets/constructors; exact bytes alone are not sufficient. */
    bool (*qualify_native_level)(void *, const MarvelStage01RoomOwner *,
                                   const void *actual, size_t extent);
    /* Install original equivalent native resources before constructors
     * consume them, including actual source settings/shadow/FX/audio.
     * No stock fixed path or temporary substitute. */
    bool (*prepare_original_resources)(void *, MarvelStage01RoomOwner *);
    /* Actual Wave source-owned draw adapter, after source/lifetime join
     * receipt is committed and before first original OnInit/Reset. Must
     * bind canonical Basic view/blob/message/flat path and source ordinal
     * for all real placed actors; no stock stage matching fallback. */
    bool (*bind_original_actor_visual)(void *,MarvelStage01RoomOwner *,size_t,const LvlObject *,SceneObject *);
    bool (*finish_original_draw)(void *,MarvelStage01RoomOwner *);

    /* A reached stock-equivalent native constructor must be a real
     * implementation of this original role, not just name/kind/position. */
    bool (*qualify_native_actor)(void *, const MarvelStage01RoomOwner *,
        const MarvelStage01ActorJoin *, const MarvelStage01TypedActor *,
        const SceneObject *actual);
    /* Other supported source-authenticated product classes, at the real
     * reached otherwise-unhandled row factory. Absent implementation is
     * a blocker, and a false after effects is not retried. CutsceneNode
     * is supplied concretely by this adapter through Max's constructor. */
    bool (*construct_original_actor)(void *, MarvelStage01RoomOwner *,
        const MarvelStage01ActorJoin *, const MarvelStage01TypedActor *,
        const LvlObject *, SceneObject **actual);
    /* Read actual retained source Scene identity paired to this adopted
     * native Scene incarnation. Distinct from observing it as Active. */
    bool (*read_scene_identity)(void *, MarvelStage01RoomOwner *, MarvelStage01Id *);
    /* Source ActiveScene store/read, never a presumed selected room. */
    bool (*read_active_scene)(void *, MarvelStage01Id *);
    /* All30 actual source CP programs/casts prepare metadata only. Each
     * physical controller remains a source shell until its forward source
     * Init, when the one genuine typed driver (including Intro) resolves. */
    bool (*prepare_typed_actors)(void *, MarvelStage01RoomOwner *);
    bool (*verify_original_cinematics)(void *,const MarvelStage01RoomOwner *,bool reset_ready);
    bool (*init_original_cinematic_actor)(void *,MarvelStage01RoomOwner *,MarvelSceneIdentity);
    /* Original camera Reset provider calls room_reset_camera_queue at
     * the actually reached queue construction substep; owns the rest
     * (base Reset, source spawn averaging/path, source start permission). */
    bool (*reset_original_camera)(void *, MarvelStage01RoomOwner *, CameraObject *);
    /* Original Stage.Init / Scene.Init (source inner Init via
     * room_resolve_intro; one actor Reset), Stage.Reset and focus order.
     * Calls exactly the actual native visits. No stock double reset. */
    bool (*run_original_room_lifecycle)(void *, MarvelStage01RoomOwner *);
    /* Final whole mount authority. Actual typed participant/session
     * launch, HUD/render/required asset bindings and native product
     * input route must be prepared. No proof substitute. The enclosing
     * game.c currently refuses earlier at the missing launch owner. */
    bool (*publish_original_room)(void *, MarvelStage01RoomOwner *);
    /* Withdraw live/provisional consumers, actual source teardown of
     * actors/casts while retained; do not free the driver or node
     * backing HERE (native LevelFree still has its original pointers). */
    void (*revoke_original_room)(void *, MarvelStage01RoomOwner *);
} MarvelStage01RoomOps;

typedef struct MarvelStage01RoomPlan {
    const MarvelPackagedLevelSelection *package;
    const MarvelLevelSelectionOwner *selection_owner;
    MarvelLevelStageAdmission *admission;
    const MarvelStage01NativeContent *original;
    const MarvelStage01TypedCatalog *catalog;
    const char *stage_path; /* exact actual selected canonical writer key */
    size_t independent_sheet_count;
    const MarvelStage01ActorJoin *joins;
    size_t join_count; /* exactly native placed prefix, not source row count */
    /* Source ordinal of the genuine original use of each role, supplied
     * by the original scene/cast authority. Name/type checks are only
     * secondary consistency checks; ordinal/name cannot mint a live ID. */
    size_t camera_source, intro_block_source, intro_source, marker_source;
} MarvelStage01RoomPlan;

typedef struct MarvelStage01RoomStorage {
    uint64_t *room_serial, *native_serial, *actor_serial; /* independent durable owners */
    MarvelSceneIdentitySlot *identity_slots;
    size_t identity_capacity;
    MarvelStage01ActorReceipt *receipts;
    size_t receipt_capacity;
    MarvelStage01NativeCutsceneNode *nodes; /* retained through native free */
    size_t node_capacity;
    struct MarvelStage01NativeSceneRole *roles;
    size_t role_capacity;
    MarvelStage01NativeCurve *curves;
    size_t curve_capacity;
    MarvelNYCutCurveKey *curve_keys; /* stable 4 keys per genuine source curve */
    size_t curve_key_capacity;
    struct MarvelStage01NativeSoundTrigger *sound_triggers;
    size_t sound_trigger_capacity;
    struct MarvelStage01SoundScene *sound_scene;
    const struct MarvelStage01SoundOps *sound_ops; /* real original retained audio context */

} MarvelStage01RoomStorage;

struct MarvelStage01RoomOwner {
    const MarvelStage01RoomPlan *plan;
    const MarvelStage01RoomOps *ops;
    MarvelStage01RoomStorage storage;
    MarvelProductLevelLaunch launch;
    MarvelStage01RoomPhase phase;
    MarvelStage01SelectionVisit selection;
    bool selection_observed, resources_prepared, failed, retiring_fault;
    uint64_t room_generation;
    const Stage *stage;
    size_t stage_extent;
    Scene *scene;
    void *native_level; /* opaque real existing owner, never a fabricated Level */
    MarvelStage01PreparedRoom prepared;
    SceneNativeMembership membership;
    MarvelSceneIdentityOwner identities;
    MarvelSceneParticipants participants;
    MarvelStage01Id scene_id;
    MarvelSceneIdentity camera_id, intro_block_id, intro_id, marker_id;
    CameraObject *camera;
    CutscenePlayer *intro;
    MarvelStage01NativeCutsceneNode *marker;
    size_t receipt_count, node_count, role_count, curve_count, sound_trigger_count;
    unsigned original_scene_reset_visits;
    bool repeated_reset_running;
    /* Generic exact all30 typed cinematic owner is retained by RoomOps. */
};

/* Zero a fresh retained RoomOwner and supply all separately retained plan,
 * output, source and provider backing. This does not select/load/create
 * anything and does not install on the actual game's copied diagnostic. */
bool marvel_stage01_room_owner_configure(MarvelStage01RoomOwner *,
    const MarvelStage01RoomPlan *, const MarvelStage01RoomOps *,
    const MarvelStage01RoomStorage *);
/* Existing gameRunPartyWithLevelAdmission callbacks; use only together. */
const GameRunProductLevelHooks *marvel_stage01_room_hooks(void);
bool marvel_stage01_room_admit_level(void *, const char *, const void *, size_t);

/* Called by the actual source layer Init visit before Scene Reset. */
bool marvel_stage01_room_init_static_role(MarvelStage01RoomOwner *,MarvelSceneIdentity,
    bool (*original_base_init)(void *,struct MarvelStage01NativeSceneRole *),void *);
bool marvel_stage01_room_init_sound_trigger(MarvelStage01RoomOwner *,MarvelSceneIdentity,
    bool (*original_base_init)(void *,SceneObject *),void *);
/* Exact reached native receipt for Wave's draw-owner verify_actor_join
 * callback. Context is real retained RoomOwner; actual row pointer MUST
 * be the original admitted decoded Level row. */
bool marvel_stage01_room_verify_actor_join(void *,const Scene *,size_t,const LvlObject *,const SceneObject *);
bool marvel_stage01_room_resolve_intro(MarvelStage01RoomOwner *);
bool marvel_stage01_room_resolve_cinematic(MarvelStage01RoomOwner *,MarvelSceneIdentity);
/* Caller owns the actual outer Stage.Context.Reset source visit, not a
 * diagnostic promotion. Existing private native allocation is retained. */
bool marvel_stage01_room_run_original_second_reset(MarvelStage01RoomOwner*,void*,
    bool(*)(void*,const MarvelStage01RoomOwner*,unsigned),
    bool(*)(void*,MarvelStage01RoomOwner*));
bool marvel_stage01_room_bind_original_camera_reset(MarvelStage01RoomOwner *,CameraObject *);
bool marvel_stage01_room_reset_camera_queue(MarvelStage01RoomOwner *, CameraObject *);

/* High placement active-room and typed Player0Spawn checks. Only final
 * published active source context, never initialization-local pointers. */
bool marvel_stage01_room_active_placement(void *, MarvelStage01PlacementRoom *);
bool marvel_stage01_room_owns_player0spawn(void *, const MarvelStage01PlacementRoom *,
                                           const SceneObject *);
/* Followed by actual native sceneFree/levelFree; retaining the RoomOwner,
 * node and driver storage remains mandatory until both have finished. */
void marvel_stage01_room_revoke(void *);

#endif
