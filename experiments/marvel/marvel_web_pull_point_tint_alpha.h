#ifndef MARVEL_WEB_PULL_POINT_TINT_ALPHA_H
#define MARVEL_WEB_PULL_POINT_TINT_ALPHA_H

#include <stdbool.h>
#include <stdint.h>
#include <citro2d.h>

/* Project the encoded alpha for an actual ordinary native texture
 * submission whose direct path and inactive TEV stages 4/5 are
 * independently established. The caller holds the exact input tint
 * from that submission; NULL means the real omitted tint, not unknown.
 * Accept only canonical uniform zero-weight tint. Output is disjoint
 * and unchanged on refusal. This is the native uniform factor before
 * point sample modulation, not authored FNA tint, RGBA, cutoff or a
 * renderer state/queue assertion. */
static inline bool marvel_web_pull_point_native_tint_alpha(
    const C2D_ImageTint *actual_tint, uint8_t *out_native_alpha)
{
    if (!out_native_alpha)
        return false;
    if (!actual_tint) {
        *out_native_alpha = UINT8_MAX;
        return true;
    }

    const uint32_t color = actual_tint->corners[0].color;
    for (unsigned i = 0; i < 4; ++i)
        if (actual_tint->corners[i].color != color ||
            actual_tint->corners[i].blend != 0.0f)
            return false;
    *out_native_alpha = (uint8_t)(color >> 24);
    return true;
}

#endif
