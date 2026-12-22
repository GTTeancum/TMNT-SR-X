#ifndef MARVEL_STORY_RESULT_PROGRESS_GATE_H
#define MARVEL_STORY_RESULT_PROGRESS_GATE_H

#include <stdbool.h>
#include <math.h>

typedef enum {
    MARVEL_STORY_RESULT_CONTEXT_UNAVAILABLE,
    MARVEL_STORY_RESULT_NOT_STORY,
    MARVEL_STORY_RESULT_NO_CURRENT_STAGE,
    MARVEL_STORY_RESULT_CURRENT_TYPED_STAGE
} MarvelStoryResultContext;

typedef enum {
    MARVEL_STORY_PROGRESS_UNAVAILABLE,
    MARVEL_STORY_PROGRESS_SKIP,
    MARVEL_STORY_PROGRESS_APPLY
} MarvelStoryResultProgress;

/* Only the MainHUD result listener's later Story progression gate.
 * Inputs are genuine typed result/context/time observations from that
 * phase, never a legacy result, cached clock, or a substituted stage.
 * Defined placeholder values for absent observations are not evidence.
 * This does not order getters, mutate profiles, request a save, or gate
 * earlier hero unlock and outer GameInfo XP. */
static inline MarvelStoryResultProgress marvel_story_result_progress_admit(
    bool has_typed_result,bool mission_clear,MarvelStoryResultContext context,
    bool has_typed_elapsed,float elapsed)
{
    if (!has_typed_result)
        return MARVEL_STORY_PROGRESS_UNAVAILABLE;
    if (!mission_clear)
        return MARVEL_STORY_PROGRESS_SKIP;
    if (context==MARVEL_STORY_RESULT_NOT_STORY ||
        context==MARVEL_STORY_RESULT_NO_CURRENT_STAGE)
        return MARVEL_STORY_PROGRESS_SKIP;
    if (context!=MARVEL_STORY_RESULT_CURRENT_TYPED_STAGE ||
        !has_typed_elapsed || !isfinite(elapsed))
        return MARVEL_STORY_PROGRESS_UNAVAILABLE;
    return elapsed>0.f ? MARVEL_STORY_PROGRESS_APPLY : MARVEL_STORY_PROGRESS_SKIP;
}
#endif
