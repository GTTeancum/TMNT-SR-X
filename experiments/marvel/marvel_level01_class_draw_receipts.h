#ifndef MARVEL_LEVEL01_CLASS_DRAW_RECEIPTS_H
#define MARVEL_LEVEL01_CLASS_DRAW_RECEIPTS_H
#include "marvel_level01_class_basic_owner.h"
/* Exact retained VisualPackage + actual physical Stage source receipt
 * adapter for the independent CLASS_PROOF native Basic frame. Does not
 * require or synthesize product gameplay Level/gLevel/RoomOwner publication. */
typedef struct {
    void*ctx;
    bool (*owns_actual_stage_sheet)(void*,const Stage*,size_t,const char*,const MarvelNativeArtifactManifest*);
    bool (*verify_class_actor_join)(void*,const Scene*,size_t,const LvlObject*,const SceneObject*);
} MarvelLevel01ClassDrawReceiptOps;
typedef struct {
    MarvelStage01ClassAdmissionProof *proof;
    const MarvelLevel01VisualPackage *package;
    MarvelLevel01ClassBasicOwner *basics;
    const MarvelLevel01ClassDrawReceiptOps *ops;
    uint32_t sprites[5],animations[60];
    MarvelLevel01OriginalDrawOwner draw;
    MarvelCookedBytes shadow_priority;
    float shadow_opacity;
    int shadow_type;
    bool prepared;
} MarvelLevel01ClassDrawReceipts;
/* Call after actual native Stage loaded, before scoped Basic construction.
 * `basics` points to durable storage later prepared with &receipts.draw.
 * Caller provides actual guest Stage sheet and class actor authority. */
bool marvel_level01_class_draw_receipts_prepare(MarvelLevel01ClassDrawReceipts*,MarvelStage01ClassAdmissionProof*,
    const MarvelLevel01VisualPackage*,MarvelLevel01ClassBasicOwner*,const MarvelLevel01ClassDrawReceiptOps*);
#endif
