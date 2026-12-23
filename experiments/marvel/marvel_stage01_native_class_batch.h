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
typedef struct {
    void *ctx;
    /* Additional scoped exact Basic/PFX owners, optional. Providers must
     * append the actual typed class shell, no fake native or source Init. */
    bool include_basic,include_particle;
    bool (*construct)(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
    bool (*owns_shell)(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,
        const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
    bool (*owns_init_context)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
    bool (*original_init)(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
    bool (*verify_init)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
    bool (*original_reset)(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
    bool (*verify_reset)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
} MarvelStage01ClassBatchExtra;
typedef struct {
    MarvelStage01ClassAdmissionProof *proof;
    const MarvelStage01SoundOps *sound;
    const MarvelStage01ClassBatchExtra *extra;
    MarvelStage01PlainBatchEntry plains[MARVEL_STAGE01_PLAIN_COUNT];
    SceneObject *actors[412];
    size_t plain_count,constructed,initialized,reset,basics,particles;
    bool completed,failed;
} MarvelStage01NativeClassBatch;
/* proof already configured with actual SceneInit, original Stage/TLVL,
 * initialized exact global AttackList and native membership. Construct
 * source ordered scope, Init forward and Reset reverse, verify same
 * physical membership. Non-admitted source classes are expressly absent.
 * Cannot publish genuine room, never claims selected Story context. */
bool marvel_stage01_native_class_batch_run(MarvelStage01NativeClassBatch*,MarvelStage01ClassAdmissionProof*,
    const MarvelStage01SoundOps*,const MarvelStage01ClassBatchExtra*);
bool marvel_stage01_native_class_batch_verify(const MarvelStage01NativeClassBatch*);
#endif
