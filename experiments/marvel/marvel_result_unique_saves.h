#ifndef MARVEL_RESULT_UNIQUE_SAVES_H
#define MARVEL_RESULT_UNIQUE_SAVES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    bool complete;
    size_t count;
} MarvelUniqueSaveOrderResult;

static inline bool marvel_result_save_is_first(const uint64_t *observed_saves,size_t i)
{
    const uint64_t id=observed_saves[i];
    if (!id)
        return false;
    for (size_t j=0;j<i;++j)
        if (observed_saves[j]==id)
            return false;
    return true;
}

/* Authenticated ordered registration observations for the MainHUD
 * result's actual typed SaveGame query. A zero cell is a witnessed no-qualified-save registration,
 * never an unavailable read. Nonzero cells are stable genuine save-object
 * identities, not player/seat IDs or names. Keep the observation array
 * immutable, its identities retained, and the output span disjoint.
 * Produces first registered occurrence order. Capacity failure publishes
 * no output cells. No live registry visits, new pool, preference or save IO. */
static inline MarvelUniqueSaveOrderResult marvel_result_unique_save_order(
    const uint64_t *observed_saves,size_t observed_count,uint64_t *ordered,size_t capacity)
{
    const MarvelUniqueSaveOrderResult unavailable={false,0};
    if (observed_count && !observed_saves)
        return unavailable;

    size_t count=0;
    for (size_t i=0;i<observed_count;++i)
        if (marvel_result_save_is_first(observed_saves,i))
            ++count;

    if (count>capacity || (count && !ordered))
        return unavailable;

    size_t write=0;
    for (size_t i=0;i<observed_count;++i)
        if (marvel_result_save_is_first(observed_saves,i))
            ordered[write++]=observed_saves[i];
    return (MarvelUniqueSaveOrderResult){true,count};
}
#endif
