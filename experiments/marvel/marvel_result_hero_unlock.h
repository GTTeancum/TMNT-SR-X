#ifndef MARVEL_RESULT_HERO_UNLOCK_H
#define MARVEL_RESULT_HERO_UNLOCK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    MARVEL_RESULT_HERO_UNLOCK_UNCHANGED,
    MARVEL_RESULT_HERO_UNLOCK_CHANGED,
    MARVEL_RESULT_HERO_UNLOCK_UNAVAILABLE,
    MARVEL_RESULT_HERO_UNLOCK_INCOMPLETE /* a write was attempted; do not replay */
} MarvelResultHeroUnlockStatus;

/* Exact managed UTF-16 code units, not NUL-terminated or normalized.
 * A genuine null string is distinct from a nonnull zero-unit string.
 * Provider must retain all reported units for their documented visit. */
typedef struct {
    const uint16_t *units;
    size_t count;
    bool is_null;
} MarvelResultHeroUnlockText;

typedef struct {
    /* Actual GameInfo.CurrentStageData and that stage's ID, not a stock
     * scene key. Return true with stage_present=false for genuine absence.
     * This exact leaf admits only a present nonempty ID when a Stage exists.
     * Keep the stage ID view valid through this listener's invocation. */
    bool (*get_current_stage_id)(void *, bool *stage_present, MarvelResultHeroUnlockText *);
    bool (*catalog_count)(void *, size_t *);
    /* Both indices must refer to the existing same catalog generation. */
    bool (*profile_hero_count)(void *, uint64_t profile, size_t *);
    bool (*read_lockstate)(void *, uint64_t profile, size_t hero, int32_t *);
    bool (*catalog_unlock_condition)(void *, size_t hero, MarvelResultHeroUnlockText *);
    bool (*set_lockstate)(void *, uint64_t profile, size_t hero, int32_t);
} MarvelResultHeroUnlockOps;

/* Only at MainHUD's result listener after storing real LevelCompletionInfo
 * and obtaining the real unique typed SaveGame list. Profile identities
 * must be unique object identities in first registered occurrence order,
 * not one entry per body, seat, account label or chosen hero slot.
 * Stage progress, save request, popup and final result dispatch are not here. */
MarvelResultHeroUnlockStatus marvel_result_hero_unlock(
    const MarvelResultHeroUnlockOps *, void *owner, bool mission_clear,
    const uint64_t *unique_profiles, size_t profile_count);

#endif
