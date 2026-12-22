#ifndef MARVEL_TITLE_MISSION_SETUP_PROFILE_PREFIX_H
#define MARVEL_TITLE_MISSION_SETUP_PROFILE_PREFIX_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_SETUP_PROFILE_UNAVAILABLE,
    MARVEL_TITLE_MISSION_SETUP_PROFILE_INCOMPLETE,
    MARVEL_TITLE_MISSION_SETUP_PROFILE_BOUND
} MarvelTitleMissionSetupProfileResult;

typedef struct {
    void *ctx;
    /* Bind the actual original SaveGame reference on this MissionSelect.
     * This is an owner reference, not a file read or save-state write. */
    bool (*bind_original_save)(void *, void *mission_select, uint64_t actual_save);
    /* Set the original initialized field on that same retained owner. */
    bool (*write_original_initialized)(void *, void *mission_select, bool initialized);
} MarvelTitleMissionSetupProfileOps;

/* Positive already-reached MissionSelect.UpdateStageSetup prefix only.
 * The actual networked-host SaveGame operand is already resolved, nonnull
 * and retained with the original MissionSelect through both visits.
 * Do not substitute first-local title gate data, choose a host, provide
 * an absent-profile behavior, refresh nodes or move the cursor.
 * Completion is only the source profile binding and initialized write.
 * Incomplete may be after an attempted or completed original effect;
 * it does not authorize replay, restoration, or ordinary continuation. */
static inline MarvelTitleMissionSetupProfileResult marvel_title_mission_setup_profile_prefix(
    const MarvelTitleMissionSetupProfileOps *ops, void *mission_select,
    uint64_t actual_save)
{
    if (!ops || !mission_select || !actual_save || !ops->bind_original_save)
        return MARVEL_TITLE_MISSION_SETUP_PROFILE_UNAVAILABLE;

    if (!ops->bind_original_save(ops->ctx, mission_select, actual_save) ||
        !ops->write_original_initialized ||
        !ops->write_original_initialized(ops->ctx, mission_select, true))
        return MARVEL_TITLE_MISSION_SETUP_PROFILE_INCOMPLETE;
    return MARVEL_TITLE_MISSION_SETUP_PROFILE_BOUND;
}

#endif
