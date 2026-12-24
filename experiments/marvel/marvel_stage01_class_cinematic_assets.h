#ifndef MARVEL_STAGE01_CLASS_CINEMATIC_ASSETS_H
#define MARVEL_STAGE01_CLASS_CINEMATIC_ASSETS_H
#include "marvel_stage01_class_cinematic_batch.h"
#include "cooked_content_source.h"
typedef struct MarvelStage01ClassCinematicAssetFile {
    MarvelCookedBytes key,decoded;
    uint64_t generation;
    size_t references;
} MarvelStage01ClassCinematicAssetFile;
typedef struct MarvelStage01ClassCinematicAssets {
    const MarvelStage01ClassAdmissionProof *proof;
    const MarvelStage01TypedCatalog *catalog;
    MarvelProductLevelView metadata;
    MarvelStage01CinematicWriter writer;
    MarvelStage01PlacedWriter placed;
    MarvelStage01NativeSections projected;
    MarvelStage01ClassCinematicAssetFile files[30];
    size_t file_count,visits;
    MarvelNYCutProgram programs[30];
    MarvelNYCutBuffers buffers[30];
    MarvelCookedVoice *voices[30];
    size_t source_file[30];
    uint64_t generation;
    bool prepared,failed;
} MarvelStage01ClassCinematicAssets;
/* Actual source selected CutscenePath eager LoadContent in source authored
 * order. Read original immutable bytes from the real owned content root,
 * strict raw decode, share repeated source resource file but retain a
 * distinct mutable original Cutscene program per placed controller. */
/* Independent actual source asset/native metadata preflight, no Scene or
 * class proof is minted here. Actual class binding below remains separate. */
bool marvel_stage01_class_cinematic_assets_prepare_metadata(MarvelStage01ClassCinematicAssets *,
    const MarvelStage01TypedCatalog *,const void *actual_level,size_t actual_level_extent,
    const MarvelCookedFileOps *,uint64_t *serial);
bool marvel_stage01_class_cinematic_assets_prepare(MarvelStage01ClassCinematicAssets *,
    const MarvelStage01ClassAdmissionProof *,const MarvelCookedFileOps *,uint64_t *serial);
bool marvel_stage01_class_cinematic_assets_owns(const MarvelStage01ClassCinematicAssets *,
    const MarvelStage01ClassCinematicBatch *,const MarvelStage01ClassCinematicEntry *);
bool marvel_stage01_class_cinematic_assets_release(MarvelStage01ClassCinematicAssets *);
#endif
