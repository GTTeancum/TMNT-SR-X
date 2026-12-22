#ifndef MARVEL_WEB_PULL_BYTE_CUTOUT_H
#define MARVEL_WEB_PULL_BYTE_CUTOUT_H

#include <stdbool.h>
#include <stdint.h>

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

#endif
