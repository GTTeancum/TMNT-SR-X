#ifndef MARVEL_STAGE01_NATIVE_STAGE_PREFLIGHT_H
#define MARVEL_STAGE01_NATIVE_STAGE_PREFLIGHT_H
#include "stage.h"
#include "marvel_stage01_source_admission.h"

typedef struct {
    Stage stage;
    const MarvelStage01SourceAdmission *source;
    size_t admitted_bytes,adopted_bytes;
    uint32_t static_sheets,static_texture_bytes,anim_sets,anims,sprites,objects,priorities,path_count;
    bool preparse_accepted,loaded;
} MarvelStage01NativeStagePreflight;

/* Native full Stage leaf from genuine paired-writer candidate, not a
 * Level/session owner or a room mount. Verify exact original terrain pre-
 * parse and actual native Stage parse/static sheet residency. */
bool marvel_stage01_native_stage_preflight(MarvelStage01NativeStagePreflight *,
    const MarvelStage01SourceAdmission *);
#endif
