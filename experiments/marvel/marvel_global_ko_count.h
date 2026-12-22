#ifndef MARVEL_GLOBAL_KO_COUNT_H
#define MARVEL_GLOBAL_KO_COUNT_H

#include <stdint.h>

/* Both functions use the same actual nonnull GameInfo.EnemiesDefeated Int32 cell.
 * Never pass per-player credit, a room counter, native HUD snapshot or
 * unqualified aggregate. The GameInfo owner retains the cell across rooms. */

/* After this GameInfo's original base OnBeforeResetStage has returned,
 * before its separate completion-snapshot clear. Not a room focus/reset. */
static inline void marvel_global_ko_stage_reset(int32_t *game_info_count)
{
    *game_info_count=0;
}

/* Only the genuine GameInfo receiver's semantic #76 phase, after its
 * original base message handling. One increment per actual receipt,
 * including real repeated receipts. No extra mode/sender/credit tests.
 * Branch only to express the original unchecked Int32 add safely in C. */
static inline void marvel_global_ko_received(int32_t *game_info_count)
{
    if (*game_info_count==INT32_MAX)
        *game_info_count=INT32_MIN;
    else
        ++*game_info_count;
}
#endif
