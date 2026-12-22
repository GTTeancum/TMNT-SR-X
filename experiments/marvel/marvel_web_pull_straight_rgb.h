#ifndef MARVEL_WEB_PULL_STRAIGHT_RGB_H
#define MARVEL_WEB_PULL_STRAIGHT_RGB_H

#include <stdbool.h>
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


/* A one-way input gate for the exact direct native RGBA5551 decode.
 * False means no opaque texel in that format can express this byte.
 * True only means representable: not a converter or corresponding
 * texel/pixel proof. For opaque input RGB, test each actual channel. */
static inline bool marvel_web_pull_opaque_rgba5551_channel_representable(uint8_t source)
{
    /* Native expand5(q) is (q << 3) | (q >> 2). Its high five bits are q,
     * so the only possible stored q is source >> 3. Its low bits must
     * therefore equal the source's top three bits. */
    const unsigned value = source;
    return (value & 7u) == (value >> 5);
}
#endif
