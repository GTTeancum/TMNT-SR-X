#ifndef MARVEL_LEVEL_PACKAGED_STAGE_SELECTION_H
#define MARVEL_LEVEL_PACKAGED_STAGE_SELECTION_H

#include <stdint.h>
#include "level-stage-retained-admission.h"

/* Origin IDs are resolved by the existing product catalog/artifact owner.
 * Do not serialize runtime IDs, use a name or authored Index as an identity,
 * or infer the raw ordinal from the filtered native menu. Issue this only
 * after the typed StageList parses to exact EOF and the ordinal is in it. */
typedef struct MarvelLevelStageOrigin {
    uint64_t stage_list_artifact; /* exact mounted source artifact identity */
    size_t source_ordinal;       /* raw authored StageList occurrence */
} MarvelLevelStageOrigin;

typedef struct MarvelPackagedLevelSelection {
    MarvelLevelStageOrigin origin;
    bool story; /* mode of this actual prequalified Level writer output */
    const MarvelLevelStageAdmission *admission;
} MarvelPackagedLevelSelection;

typedef struct MarvelLevelSelectionOwner {
    void *ctx;
    /* Derive the origin from the actual approved live StageData handle and
     * its retained catalog generation. Reject if either owner is unavailable. */
    bool (*read_live_origin)(void *, uint64_t selected_stage, MarvelLevelStageOrigin *);
} MarvelLevelSelectionOwner;

/* Use at the existing product frontend-to-Stage handoff, after intro if
 * applicable, when the actual selected StageData handle is known. The
 * independently admitted package is retained by the caller. This matches
 * its canonical origin and mode; it does not load the file or mint an
 * admission object. The caller still owns selecting a unique receipt and
 * supplies a fresh per-attempt admission context for actual reads. */
static inline bool marvel_packaged_level_matches_stage(const MarvelLevelSelectionOwner *owner,
    const MarvelPackagedLevelSelection *package, uint64_t selected_stage, bool story)
{
    if (!owner || !owner->read_live_origin || !package || !package->admission ||
        !package->origin.stage_list_artifact || package->origin.source_ordinal >= INT32_MAX ||
        !selected_stage || package->story != story)
        return false;

    MarvelLevelStageOrigin actual = {0};
    return owner->read_live_origin(owner->ctx, selected_stage, &actual) &&
           actual.stage_list_artifact == package->origin.stage_list_artifact &&
           actual.source_ordinal == package->origin.source_ordinal;
}

#endif
