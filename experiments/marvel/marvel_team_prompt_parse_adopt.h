#ifndef MARVEL_TEAM_PROMPT_PARSE_ADOPT_H
#define MARVEL_TEAM_PROMPT_PARSE_ADOPT_H

#include "marvel_team_prompt_parse_bounds.h"
#include "marvel_team_special_prompt_overlay.h"
#include <stdlib.h>

/* Product-only metadata boundary, independent of the stock DataSet cache.
 * Caller already proved the effective winner and the source-to-native
 * row mapping including loop configuration. Supply an exclusive, free-
 * compatible buffer and exact accepted extent, plus empty stable storage.
 * Invalid output storage is not a transfer. Once accepted, this consumes
 * the buffer whether or not it successfully installs the metadata.
 * Close with animDataFree after all dependent Animators/views are retired.
 * This deliberately does not mint a stock PackBorrow or load sheet data. */
static inline bool marvel_team_prompt_parse_adopt(AnimSet *out, void *blob, size_t size,
    uint32_t verified_clip_count, int32_t teamattack1, int32_t teamattack2)
{
    if (!out || out->blob || out->hdr || !blob)
        return false;
    if (!marvel_team_prompt_parse_bounds(blob,size)) {
        free(blob);
        return false;
    }
    AnimSet candidate;
    if (!animDataParse(&candidate,blob,size))
        return false; /* parser owns the failed buffer */
    if (!marvel_team_prompt_exact_schedule(&candidate,verified_clip_count,teamattack1,teamattack2)) {
        animDataFree(&candidate);
        return false;
    }
    *out = candidate;
    return true;
}

#endif
