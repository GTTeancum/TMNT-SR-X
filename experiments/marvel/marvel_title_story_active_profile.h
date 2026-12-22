#ifndef MARVEL_TITLE_STORY_ACTIVE_PROFILE_H
#define MARVEL_TITLE_STORY_ACTIVE_PROFILE_H

#include "marvel_arcade_live_profiles.h"
#include "marvel_title_story_switch_stop_vo_tail.h"

typedef enum {
    MARVEL_TITLE_STORY_PROFILE_UNAVAILABLE,
    MARVEL_TITLE_STORY_PROFILE_INCOMPLETE,
    MARVEL_TITLE_STORY_PROFILE_COMPLETE
} MarvelTitleStoryProfileResult;

/* Ordinary Story CharacterSelect.StartLevel only, after the original
 * owner positively resolved a nonnull typed StageData. Retain that stage
 * and the actual CharacterSelect context through the tail, and supply
 * the current CustomGameConfig's genuine distinct Local and Active
 * subobjects in their existing backing. The source copies Local into
 * the existing Active in place, before visiting the stage switch and
 * voice-over stop. No synthetic, default or saved profile is admitted.
 *
 * Delegate only to the existing dormant profile and Story operations:
 * no mode selection, stage resolution, Arcade reset, separate save or
 * packet call, stock edits, or installed caller. Completion describes
 * this source span, not a loaded stage or persisted profile. Incomplete
 * may follow a real profile copy or stage switch; do not replay or undo. */
static inline MarvelTitleStoryProfileResult marvel_title_story_commit_active_profile_and_tail(
    MarvelArcadeLiveProfiles *actual_profiles,
    const MarvelTitleStorySwitchStopOps *tail_ops, void *context,
    uint64_t actual_stage)
{
    if (!actual_profiles || !context || !actual_stage)
        return MARVEL_TITLE_STORY_PROFILE_UNAVAILABLE;

    if (!marvel_arcade_live_commit_local(actual_profiles))
        return MARVEL_TITLE_STORY_PROFILE_INCOMPLETE;

    if (marvel_title_story_visit_original_switch_stop_tail(
            tail_ops, context, actual_stage) != MARVEL_TITLE_STORY_TAIL_COMPLETE)
        return MARVEL_TITLE_STORY_PROFILE_INCOMPLETE;
    return MARVEL_TITLE_STORY_PROFILE_COMPLETE;
}

#endif
