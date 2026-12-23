#ifndef MARVEL_STAGE_DATA_CATALOG_OWNER_H
#define MARVEL_STAGE_DATA_CATALOG_OWNER_H
#include "cooked_story_stage01.h"
#include "level-packaged-stage-selection.h"

/* Actual owned StageData object: one original complete StageList occurrence,
 * with raw ordinal distinct from authored StageData.Index. All text/array
 * views borrow the immutable retained source. IDs are owner-issued, not
 * pointer casts, name hashes or array ordinals. */
typedef struct MarvelStageDataObject {
    MarvelStage01Id handle;
    MarvelCookedStageOccurrence occurrence;
} MarvelStageDataObject;

typedef struct MarvelStageDataCatalogOwner {
    MarvelCookedBytes source;
    MarvelStageDataObject *objects;
    size_t count, capacity;
    uint64_t *serial; /* durable owner counter; persists after retire */
    MarvelStage01Id artifact, generation;
    MarvelNYStoryStartup *story;
    MarvelStage01Id pending, selected, entered_context, entered_ticket;
    size_t pending_ordinal, selected_ordinal;
    bool live;
} MarvelStageDataCatalogOwner;

typedef struct MarvelStageDataLiveSelection {
    MarvelStage01Id stage_data, catalog_generation;
    MarvelStage01Id stage_context, stage_ticket;
    bool original_story_handoff;
} MarvelStageDataLiveSelection;

/* For an actual owned, strict decoded StageList source. Caller owns that
 * exact immutable payload and disjoint storage until retire. On failure no
 * live owner, source-origin or handle is issued. This standalone catalog read
 * may support a diagnostic or an independent native package writer; it does
 * not confirm CharacterSelect, change CurrentStageData or enter a context. */
bool marvel_stage_data_catalog_capture(MarvelStageDataCatalogOwner *,
    MarvelCookedBytes source,MarvelStageDataObject *,size_t capacity,uint64_t *durable_serial);

/* At the real marvel_ny_story_prepare -> adopt_globals callback on the
 * same startup object. This uses the actual successfully read StageList
 * bytes, not a second file read or a stock generated list. The product
 * composite's other globals/catalog providers remain its responsibility. */
bool marvel_stage_data_catalog_adopt_story(MarvelStageDataCatalogOwner *,
    MarvelNYStoryStartup *,const MarvelNYStoryGlobals *,MarvelStageDataObject *,
    size_t capacity,uint64_t *durable_serial);

/* Independent package writer can obtain an exact retained source origin
 * from this catalog, by RAW authored ordinal (never StageData.Index). */
bool marvel_stage_data_catalog_origin_at(const MarvelStageDataCatalogOwner *,
    size_t raw_ordinal,MarvelLevelStageOrigin *);
const MarvelStageDataObject *marvel_stage_data_catalog_at(
    const MarvelStageDataCatalogOwner *,size_t raw_ordinal);

/* Wire these from the actual reached lookup_native_stage and
 * set_current_stage callbacks of marvel_ny_story_confirmed. The first
 * returns a real owner-issued native StageData object handle; only the
 * second commits CurrentStageData for the original confirmed selection. */
bool marvel_stage_data_lookup_confirmed(MarvelStageDataCatalogOwner *,
    const MarvelCookedStageRow *,MarvelStage01Id *);
bool marvel_stage_data_set_current(MarvelStageDataCatalogOwner *,MarvelStage01Id);

/* The real original illustration End requested Stage; the reached native
 * Stage context's own entry then supplies its ACTUAL context ID. Recheck
 * that original owner callback and the exact Story ticket on every live
 * read. A queued transition alone is not an entered/live Stage context. */
bool marvel_stage_data_entered_original_stage(MarvelStageDataCatalogOwner *,MarvelStage01Id actual_context);
bool marvel_stage_data_read_live_selection(const MarvelStageDataCatalogOwner *,MarvelStageDataLiveSelection *);
MarvelLevelSelectionOwner marvel_stage_data_level_selection_owner(MarvelStageDataCatalogOwner *);

/* Call before releasing or changing retained StageList/catalog backing.
 * Counter persists in the caller; stale handle/epoch cannot be reused. */
void marvel_stage_data_catalog_retire(MarvelStageDataCatalogOwner *);
#endif
