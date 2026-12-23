#ifndef MARVEL_LEVEL01_VISUAL_PACKAGE_H
#define MARVEL_LEVEL01_VISUAL_PACKAGE_H
#include "marvel_level01_live_draw_bridge.h"
#include "marvel_stage01_product_read_receipts.h"

/* Actual retained verified metadata from canonical native animator files;
 * live native views remain separately cache-owned and verified at bind. */
typedef struct {
    char key[96];
    AnimSet metadata;
    size_t bytes;
} MarvelLevel01RetainedMaterial;
typedef struct {
    const MarvelStage01SourceAdmission *source;
    const MarvelStage01TypedCatalog *catalog;
    MarvelCookedBytes scene,playfield,priorities,stage,art_manifest,visual_manifest;
    uint64_t conversion;
    /* Actual upstream private converter/source package authority. Never
     * accept only because matching manifests sit next to native files. */
    void *authority_ctx;
    bool (*owns_package)(void*,uint64_t,const void*,size_t,const void*,size_t);
    MarvelLevel01RetainedMaterial *materials;
    size_t material_capacity,material_count;
    MarvelStage01StageAppend *appends;
    size_t append_capacity,append_count;
    MarvelNativeArtifactManifest artifacts;
    MarvelProductReadReceiptStorage storage;
    MarvelProductReadReceipts receipts;
    MarvelStage01PairedStageInput paired;
    bool accepted;
} MarvelLevel01VisualPackage;

/* Pre-factory, before constructing the RoomOwner plan. Exact native
 * metadata profile stamps, original typed source + actual Stage append
 * receipt, real canonical resources opened through current product root.
 * On success, receipts and package bytes must remain immutable and alive
 * through actual RoomOwner teardown. No Scene or actor exists yet. */
bool marvel_level01_visual_package_prepare(MarvelLevel01VisualPackage*,const void*,size_t);
/* Configures retained bridge; caller still supplies actual source audio,
 * custom message, non-Basic owners and writable live binding storage. */
bool marvel_level01_visual_package_bridge(MarvelLevel01VisualPackage*,MarvelLevel01LiveDrawBridge*);
void marvel_level01_visual_package_retire(MarvelLevel01VisualPackage*);
#endif
