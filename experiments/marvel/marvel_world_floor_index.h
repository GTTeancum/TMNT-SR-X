#ifndef MARVEL_WORLD_FLOOR_INDEX_H
#define MARVEL_WORLD_FLOOR_INDEX_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*MarvelFloorFlagsAt)(const void *, size_t, uint32_t *);

static inline bool marvel_floor_i4_float(float x)
{
    return isfinite(x) && (double)x >= (double)INT32_MIN &&
           (double)x <= (double)INT32_MAX;
}

static inline int marvel_floor_clamp_index(int64_t x, int maximum)
{
    return x < 0 ? 0 : x > maximum ? maximum : (int)x;
}

/* One coordinate rule for typed authored rows and admitted packed
 * native rows. Read flags from the unshifted logical cell. The owner
 * must present its actual authored dimensions and collision scale. */
static inline bool marvel_world_floor_index(
    int width, int height, int scale, float wx, float wy,
    MarvelFloorFlagsAt read_flags, const void *ctx, size_t *out)
{
    if (!out || !read_flags || width <= 0 || width > INT16_MAX ||
        height <= 0 || height > INT16_MAX || scale <= 0 || scale > INT16_MAX ||
        !marvel_floor_i4_float(wx))
        return false;
    const float inverse_y = (float)((int32_t)height * scale) - wy;
    if (!marvel_floor_i4_float(inverse_y))
        return false;

    const int x = marvel_floor_clamp_index((int32_t)wx / scale, width - 1);
    const int y = marvel_floor_clamp_index((int64_t)height -
                                         (int32_t)inverse_y / scale, height - 1);
    size_t slot = (size_t)y * (size_t)width + (size_t)x;
    if (y < height - 1) {
        const float ax = (float)((int32_t)x * scale), ts = (float)scale;
        uint32_t flag;
        if (!read_flags(ctx, slot, &flag))
            return false;
        float from_y, delta_y;
        bool slope_up;
        if (flag & 4096u) {
            from_y = (float)((int32_t)y * scale);
            delta_y = (from_y + ts) - from_y;
            slope_up = true;
        } else if (flag & 8192u) {
            from_y = (float)((int32_t)(y + 1) * scale);
            delta_y = (from_y - ts) - from_y;
            slope_up = false;
        } else {
            *out = slot;
            return true;
        }
        const float delta_x = (ax + ts) - ax;
        const volatile float xstep = ((wy - from_y) / delta_y) * delta_x;
        const float cross = xstep + ax;
        if (slope_up ? cross >= wx : cross <= wx)
            slot += (size_t)width;
    }
    *out = slot;
    return true;
}

#endif
