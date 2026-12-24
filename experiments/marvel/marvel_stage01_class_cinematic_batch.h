#ifndef MARVEL_STAGE01_CLASS_CINEMATIC_BATCH_H
#define MARVEL_STAGE01_CLASS_CINEMATIC_BATCH_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_native_cinematic_writer.h"
#include "cooked_stage01_cinematic_bridge.h"
#include "cutscene.h"
enum { MARVEL_STAGE01_CLASS_CINEMATICS=30 };
typedef struct MarvelStage01ClassCinematicBatch MarvelStage01ClassCinematicBatch;
typedef struct MarvelStage01ClassCinematicEntry {
    struct MarvelStage01ClassCinematicBatch *owner;
    CutscenePlayer controller;
    const MarvelStage01NativeCinematicSections *source;
    MarvelNYCutProgram *program;
    const LvlObject *native_row;
    size_t emitted;
    MarvelSceneIdentity member,marker;
    MarvelNYCutOps inner;
    MarvelNYCutPlayerOps outer;
    MarvelNYCutPlayerBridge bridge;
    bool constructed,init_attempted,initialized,has_focus,reset_attempted,reset,retired,failed;
} MarvelStage01ClassCinematicEntry;
typedef struct MarvelStage01ClassCinematicOps {
    void *ctx;
    /* Original source LoadContent("CutscenePath") effective selected
     * resource owner and exact decoded identity, not raw text match. */
    bool (*owns_selected_program)(void *,const MarvelStage01ClassCinematicBatch *,
                                 const MarvelStage01ClassCinematicEntry *);
    /* Real typed cast/actor, camera/fade, audio, player and original
     * message owner callbacks in the explicitly admitted class scope.
     * No fixture/no-op for absent required leaf. */
    bool (*bind_original_operations)(void *,MarvelStage01ClassCinematicEntry *,
                                     MarvelNYCutOps *,MarvelNYCutPlayerOps *);
    bool (*owns_original_operations)(void *,const MarvelStage01ClassCinematicEntry *);
    bool (*explicit_original_start)(void *,MarvelStage01ClassCinematicEntry *);
    void (*retire_original_operations)(void *,MarvelStage01ClassCinematicEntry *);
} MarvelStage01ClassCinematicOps;
struct MarvelStage01ClassCinematicBatch {
    MarvelStage01ClassLocalScope *scope;
    const MarvelStage01CinematicWriter *writer;
    MarvelNYCutProgram *programs;
    size_t program_count;
    const MarvelStage01ClassCinematicOps *ops;
    CutsceneLibrary library;
    bool include_emitted[412];
    MarvelStage01ClassCinematicEntry entries[MARVEL_STAGE01_CLASS_CINEMATICS];
    size_t count,constructed,initialized,reset;
    bool prepared,failed;
};
/* All30 exact typed originals and actual independently retained native
 * profile sections required. This is CLASS_PROOF only, not publication. */
bool marvel_stage01_class_cinematics_prepare(MarvelStage01ClassCinematicBatch *,
    MarvelStage01ClassLocalScope *,const MarvelStage01CinematicWriter *,
    MarvelNYCutProgram *,size_t,const MarvelStage01ClassCinematicOps *);
bool marvel_stage01_class_cinematic_construct(void *,MarvelStage01ClassAdmissionProof *,size_t,const LvlObject *,SceneObject **);
bool marvel_stage01_class_cinematic_owns_shell(void *,const MarvelStage01ClassAdmissionProof *,
    const MarvelStage01ActorJoin *,const MarvelStage01TypedActor *,const LvlObject *,const SceneObject *);
bool marvel_stage01_class_cinematic_owns_init(void *,const MarvelStage01ClassAdmissionProof *,const SceneObject *);
bool marvel_stage01_class_cinematic_init(void *,const MarvelStage01ClassAdmissionProof *,SceneObject *);
bool marvel_stage01_class_cinematic_verify_init(void *,const MarvelStage01ClassAdmissionProof *,const SceneObject *);
bool marvel_stage01_class_cinematic_reset(void *,const MarvelStage01ClassAdmissionProof *,SceneObject *);
bool marvel_stage01_class_cinematic_verify_reset(void *,const MarvelStage01ClassAdmissionProof *,const SceneObject *);
bool marvel_stage01_class_cinematics_verify(const MarvelStage01ClassCinematicBatch *);
#endif
