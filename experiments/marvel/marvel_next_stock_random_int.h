#ifndef MARVEL_NEXT_STOCK_RANDOM_INT_H
#define MARVEL_NEXT_STOCK_RANDOM_INT_H
#include <stdbool.h>
#include <stdint.h>

/* The callback is the live Marvel global sample, at its actual cursor.
 * It must not be a second RNG or TMNT's retrying sceneRandomNext. */
typedef bool (*MarvelLiveGameRandomWord)(void *, uint32_t *);

/* Parameterless ParisMath.GetRandomInt (#12291 → #12546). Its max-value fallback uses
 * the base sample once, not a second shifted sample and not a loop. */
static inline bool marvel_next_stock_random_int(MarvelLiveGameRandomWord next,
                                        void *ctx, int32_t *seed)
{
    if (!next || !seed) return false;
    uint32_t raw;
    if (!next(ctx, &raw)) return false;
    int32_t result = (int32_t)(raw >> 1);
    if (result == INT32_MAX) {
        if (!next(ctx, &raw)) return false;
        result = (int32_t)(((double)raw * 0x1p-32) * (double)INT32_MAX);
    }
    *seed = result;
    return true;
}

#endif
