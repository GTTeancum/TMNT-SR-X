#ifndef MARVEL_WEB_PULL_BYTE_CUTOUT_H
#define MARVEL_WEB_PULL_BYTE_CUTOUT_H

#include <stdbool.h>
#include <stdint.h>

#include "opening_nxdk_shader_admission.h"

/* Only a categorical comparison for the ordinary source Simple threshold
 * and native RGBA8 point sample at one independently verified, uniform
 * shader-effective UNORM8 alpha. The compared native configuration uses
 * its unmodified mul8 and GREATER 0 and has no extra alpha modulation.
 * No sampler/texture/target/depth/blend/geometry or live-state proof,
 * renderer setter, or assertion of equality of the *surviving* alphas. */
static inline bool marvel_web_pull_point_byte_cutout_agrees(uint8_t effective_a)
{
    if (!effective_a)
        return true; /* Both discard for every sample byte. */

    /* The two categorical thresholds on sample_a*effective_a are
     * >=98 (original Simple) vs >=128 (native rounded alpha >0).
     * Only a reachable product in [98,127] can make them disagree. */
    const unsigned a = effective_a;
    const unsigned first_surviving_sample = (98u + a - 1u) / a;
    return first_surviving_sample * a >= 128u;
}


typedef enum {
    MARVEL_WEB_CUTOUT_BOTH_DISCARD,
    MARVEL_WEB_CUTOUT_BOTH_SURVIVE,
    MARVEL_WEB_CUTOUT_SOURCE_ONLY,
    MARVEL_WEB_CUTOUT_NATIVE_ONLY
} MarvelWebPullPointCutoutPair;

/* Compare only two authentic corresponding LOD0 point alpha samples with
 * the same actual shader-effective UNORM8 alpha and the unmodified
 * native mul8 then GREATER 0. No trim, absent piece, color, surviving
 * alpha, depth, blend, sampler identity or mounted-state proof. */
static inline MarvelWebPullPointCutoutPair marvel_web_pull_point_cutout_pair(
    uint8_t source_alpha, uint8_t native_alpha, uint8_t effective_alpha)
{
    const bool source_survives = mnxs_stock_cutout_two_unorm8(source_alpha, effective_alpha);
    const bool native_survives = (uint32_t)native_alpha * effective_alpha >= 128u;
    if (source_survives)
        return native_survives ? MARVEL_WEB_CUTOUT_BOTH_SURVIVE : MARVEL_WEB_CUTOUT_SOURCE_ONLY;
    return native_survives ? MARVEL_WEB_CUTOUT_NATIVE_ONLY : MARVEL_WEB_CUTOUT_BOTH_DISCARD;
}
#endif
