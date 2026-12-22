#ifndef MARVEL_TITLE_STORY_SWITCH_STOP_VO_TAIL_H
#define MARVEL_TITLE_STORY_SWITCH_STOP_VO_TAIL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_STORY_TAIL_UNAVAILABLE,
    MARVEL_TITLE_STORY_TAIL_INCOMPLETE,
    MARVEL_TITLE_STORY_TAIL_COMPLETE
} MarvelTitleStorySwitchStopResult;

typedef struct {
    void *ctx;
    /* The real original StageList.SwitchToStage visit, not a loaded
     * scene or successful durable transition. True means its actual
     * normal return, even if its original internal work was guarded. */
    bool (*visit_original_stage_switch)(void *, void *context, uint64_t stage,
                                         bool play_intro, bool reset_arcade_players);
    /* Stop the actual original voice-over bus through its owner. */
    bool (*stop_original_voice_over)(void *, void *context);
} MarvelTitleStorySwitchStopOps;

/* The ordinary Story CharacterSelect.StartLevel tail only, already
 * admitted after the source's own resolution and profile copy. Borrow
 * its actual nonnull typed StageData identity and context through both
 * visits. Original SwitchToStage uses (true, false); voice-over stops
 * only after its synchronous normal return, not after a fabricated
 * context or persistence confirmation. No stage resolver, profile,
 * internal stage effects, network, or runtime caller. Incomplete can
 * follow genuine effects and must not replay or roll back. */
static inline MarvelTitleStorySwitchStopResult marvel_title_story_visit_original_switch_stop_tail(
    const MarvelTitleStorySwitchStopOps *ops, void *context, uint64_t actual_stage)
{
    if (!ops || !context || !actual_stage || !ops->visit_original_stage_switch)
        return MARVEL_TITLE_STORY_TAIL_UNAVAILABLE;

    if (!ops->visit_original_stage_switch(ops->ctx, context, actual_stage, true, false) ||
        !ops->stop_original_voice_over ||
        !ops->stop_original_voice_over(ops->ctx, context))
        return MARVEL_TITLE_STORY_TAIL_INCOMPLETE;
    return MARVEL_TITLE_STORY_TAIL_COMPLETE;
}

#endif
