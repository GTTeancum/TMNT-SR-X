#ifndef MARVEL_TITLE_LAUNCH_STAGE_ID_CHOICE_H
#define MARVEL_TITLE_LAUNCH_STAGE_ID_CHOICE_H

#include <stdbool.h>
#include <stdint.h>

/* Identity of the actual source name object, not a hash, native pointer,
 * numeric stage index, or translated string. Zero is observed null. */
typedef struct { uint64_t value; } MarvelTitleStageIdName;

typedef enum {
    MARVEL_TITLE_STAGE_ID_UNAVAILABLE,
    MARVEL_TITLE_STAGE_ID_INCOMPLETE,
    MARVEL_TITLE_STAGE_ID_FROM_CURRENT_STAGE,
    MARVEL_TITLE_STAGE_ID_FROM_FIRST_SETTING
} MarvelTitleStageIdChoiceResult;

typedef struct {
    void *ctx;
    /* True fills actual CurrentStageData presence at the source branch. */
    bool (*observe_original_current_stage_presence)(void *, void *context, bool *);
    /* True fills the actual StageData.ID (Name) result on the real
     * reached receiver. Keep the actual original receiver resolution. */
    bool (*read_original_current_stage_id)(void *, void *context, MarvelTitleStageIdName *);
    /* True fills the actual GameSettings.FirstStageName result. */
    bool (*read_original_first_stage_name)(void *, void *context, MarvelTitleStageIdName *);
} MarvelTitleStageIdChoiceOps;

/* Only the original ID operand choice at an already-admitted ordinary
 * CharacterSelect.LaunchGame visit. Actual CurrentStageData present
 * uses its original ID; genuine absence is the only settings fallback.
 * Preserve the exact observed name (even true null), not a guessed
 * default for empty, invalid or unavailable names. No lookup, stage
 * launch, profile, transport, source getter-choreography or earlier gate.
 * The provider/caller retains the actual name object through original
 * operand consumption; this result is a borrow, never ownership or a
 * new resolution. Incomplete leaves out untouched and is not a
 * fallback or replay. */
static inline MarvelTitleStageIdChoiceResult marvel_title_choose_original_stage_id(
    const MarvelTitleStageIdChoiceOps *ops, void *context, MarvelTitleStageIdName *out)
{
    if (!ops || !context || !out || !ops->observe_original_current_stage_presence)
        return MARVEL_TITLE_STAGE_ID_UNAVAILABLE;

    bool present;
    MarvelTitleStageIdName name;
    if (!ops->observe_original_current_stage_presence(ops->ctx, context, &present))
        return MARVEL_TITLE_STAGE_ID_INCOMPLETE;

    if (present) {
        if (!ops->read_original_current_stage_id ||
            !ops->read_original_current_stage_id(ops->ctx, context, &name))
            return MARVEL_TITLE_STAGE_ID_INCOMPLETE;
        *out = name;
        return MARVEL_TITLE_STAGE_ID_FROM_CURRENT_STAGE;
    }
    if (!ops->read_original_first_stage_name ||
        !ops->read_original_first_stage_name(ops->ctx, context, &name))
        return MARVEL_TITLE_STAGE_ID_INCOMPLETE;
    *out = name;
    return MARVEL_TITLE_STAGE_ID_FROM_FIRST_SETTING;
}

#endif
