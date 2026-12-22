#ifndef MARVEL_WEB_PULL_STRAIGHT_RGB_H
#define MARVEL_WEB_PULL_STRAIGHT_RGB_H

#include <stdint.h>

typedef enum {
    MARVEL_WEB_PULL_RGB_UNQUALIFIED,
    MARVEL_WEB_PULL_RGB_DIFFERS_FOR_SOME_DEST,
    MARVEL_WEB_PULL_RGB_SAME_FOR_ALL_DEST
} MarvelWebPullStraightRgbComparison;

/* One already authenticated, corresponding point-sampled channel: compare
 * native byte RGB blending of premul with ONE versus straight with
 * SRC_ALPHA, both using ONE_MINUS_SRC_ALPHA for destination and the same
 * unchanged blend-source alpha. Scope is native combined round-to-byte
 * arithmetic over every possible destination byte, not the visible
 * framebuffer, authored blend or sampler, cutout, alpha output, stage
 * tint/TEV, or whether either configuration is actually installed. */
static inline MarvelWebPullStraightRgbComparison
marvel_web_pull_straight_rgb_compare(uint8_t premul, uint8_t straight,
                                    uint8_t unchanged_alpha)
{
    if (premul > unchanged_alpha)
        return MARVEL_WEB_PULL_RGB_UNQUALIFIED;

    return 255u * premul == (unsigned)unchanged_alpha * straight
        ? MARVEL_WEB_PULL_RGB_SAME_FOR_ALL_DEST
        : MARVEL_WEB_PULL_RGB_DIFFERS_FOR_SOME_DEST;
}

#endif
