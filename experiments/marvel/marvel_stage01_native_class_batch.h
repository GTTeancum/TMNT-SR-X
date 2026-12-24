#ifndef MARVEL_STAGE01_NATIVE_CLASS_BATCH_H
#define MARVEL_STAGE01_NATIVE_CLASS_BATCH_H
#include "marvel_stage01_class_admission_proof.h"
#include "marvel_stage01_native_scene_roles.h"
#include "marvel_stage01_native_cutscene_node.h"
#include "marvel_stage01_native_curve.h"
#include "marvel_stage01_native_sound_trigger.h"
enum { MARVEL_STAGE01_PLAIN_COUNT=58 };
typedef struct {
    union {MarvelStage01NativeSceneRole role;MarvelStage01NativeCutsceneNode node;
        MarvelStage01NativeCurve curve;MarvelStage01NativeSoundTrigger sound;} object;
    MarvelNYCutCurveKey keys[4];
    SceneObject *actor;
    MarvelSceneIdentity id;
    size_t emitted;
} MarvelStage01PlainBatchEntry;
typedef enum {
    MARVEL_CLASS_BATCH_CONSTRUCT=1, MARVEL_CLASS_BATCH_BEGIN_INIT,
    MARVEL_CLASS_BATCH_INIT, MARVEL_CLASS_BATCH_BEGIN_RESET,
    MARVEL_CLASS_BATCH_RESET, MARVEL_CLASS_BATCH_VERIFY_DYNAMIC,
    MARVEL_CLASS_BATCH_VERIFY
} MarvelStage01ClassBatchPhase;
typedef struct {
    void *ctx;
    /* Additional scoped exact Basic/PFX owners, optional. Providers must
     * append the actual typed class shell, no fake native or source Init. */
    bool include_basic,include_particle,include_camera,include_camblocks;
    const bool *include_emitted; /* exact retained source rows, disjoint from named categories */
    size_t included_count;
    bool (*construct)(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
    bool (*owns_shell)(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,
        const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
    bool (*owns_init_context)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
    bool (*original_init)(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
    bool (*verify_init)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
    bool (*original_reset)(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
    bool (*verify_reset)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
    /* Optional authenticated local Scene source lifecycle stores. Called
     * after all scoped shells, then before the reverse source Reset. */
    bool (*begin_init)(void*,MarvelStage01ClassAdmissionProof*);
    bool (*begin_reset)(void*,MarvelStage01ClassAdmissionProof*);
    /* Authenticated full source Texture Init interleave before each
     * actual native authored occurrence and trailing source Init.
     * Never counts a static Texture as a physical native actor. */
    bool (*before_original_init)(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
    bool (*after_original_init)(void*,const MarvelStage01ClassAdmissionProof*);
    bool (*before_original_reset)(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
    bool (*after_original_reset)(void*,const MarvelStage01ClassAdmissionProof*);
    /* Verify every actual dynamic source identity after Reset (e.g.
     * Newspaper original custom Spawn), exactly count additional members. */
    bool (*verify_dynamic)(void*,const MarvelStage01ClassAdmissionProof*,size_t*);
    /* Diagnostic-only reached boundary: no behavioral return/override.
     * emitted/source_ordinal SIZE_MAX for the nonactor phase stores. */
    void (*progress)(void*,MarvelStage01ClassBatchPhase,size_t emitted,size_t source_ordinal,bool completed);
} MarvelStage01ClassBatchExtra;
typedef struct {
    MarvelStage01ClassAdmissionProof *proof;
    const MarvelStage01SoundOps *sound;
    const MarvelStage01ClassBatchExtra *extra;
    MarvelStage01PlainBatchEntry plains[MARVEL_STAGE01_PLAIN_COUNT];
    SceneObject *actors[412];
    size_t plain_count,constructed,initialized,reset,basics,particles,cameras,camblocks,selected_extra,dynamic;
    MarvelStage01ClassBatchPhase last_phase;
    size_t last_emitted,last_source_ordinal;
    bool last_completed,completed,failed;
} MarvelStage01NativeClassBatch;
/* proof already configured with actual SceneInit, original Stage/TLVL,
 * initialized exact global AttackList and native membership. Construct
 * source ordered scope, Init forward and Reset reverse, verify same
 * physical membership. Non-admitted source classes are expressly absent.
 * Cannot publish genuine room, never claims selected Story context. */
bool marvel_stage01_native_class_batch_run(MarvelStage01NativeClassBatch*,MarvelStage01ClassAdmissionProof*,
    const MarvelStage01SoundOps*,const MarvelStage01ClassBatchExtra*);
bool marvel_stage01_native_class_batch_verify(const MarvelStage01NativeClassBatch*);
/* Exact actual native body second original source virtual Reset. The
 * dedicated repeat owner must independently prove the current source
 * layer visit; first Init/physical receipts and counts are untouched. */
bool marvel_stage01_native_class_batch_repeat_reset(MarvelStage01NativeClassBatch*,size_t emitted,
    void*ctx,bool(*owns_repeat)(void*,const MarvelStage01ClassAdmissionProof*,size_t,const SceneObject*));
#endif
