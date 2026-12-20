/* Optional Marvel v5 room preflight. Byte extents and optional exact flag equality;
 * it is not a Stage loader or proof of room identity and provenance.
 * No native load or build target invokes it. */
#include "marvel_tstg_v5_structural_extent.h"
#include <limits.h>
#include <string.h>
#include "stage_format.h"

static uint32_t mv_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint16_t mv_le16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static bool mv_take_size(size_t *at, size_t limit, size_t count, size_t stride)
{
    if (*at > limit || !stride || count > (limit - *at) / stride)
        return false;
    *at += count * stride;
    return true;
}

/* Scoped rectangular nonempty native room. Successful receipt is not
 * portable to a different generation, offset, dimensions, or blob. */
static bool marvel_tstg_v5_strip_extent(const uint8_t *bytes, size_t size,
    size_t map_at, size_t map_limit, uint16_t width, uint16_t height,
    unsigned required, const uint32_t *expected_flags, unsigned *present_out)
{
    const uint64_t cells64 = (uint64_t)width * height;
    if (!bytes || !width || !height ||
        cells64 > (uint64_t)INT_MAX || cells64 > (uint64_t)SIZE_MAX ||
        map_at > map_limit || map_limit > size ||
        ((map_at | map_limit) & (size_t)3) || (required & ~0x3fu))
        return false;

    const size_t cells = (size_t)cells64;
    const size_t logical = cells / 32 + (cells % 32 != 0);
    size_t at = map_at;
    unsigned present = 0;

    for (unsigned plane = 0; plane < 6; ++plane) {
        const size_t count_at = at;
        if (!mv_take_size(&at, map_limit, 1, 4))
            return false;
        const uint32_t distinct = mv_le32(bytes + count_at);
        if (!distinct)
            continue; /* exactly the count field, no index or payload */
        if (distinct > UINT32_C(65536))
            return false; /* beyond u16-addressable pool domain */

        const size_t index_at = at;
        if (!mv_take_size(&at, map_limit, logical, 2) ||
            ((logical & 1u) && !mv_take_size(&at, map_limit, 1, 2)))
            return false;
        /* Planes 0..4: 32 x little-endian 16-bit. Plane 5 tile IDs:
         * 32 x u8. Payload bytes are already a multiple of four. */
        const size_t dictionary_at = at;
        if (!mv_take_size(&at, map_limit, distinct, plane == 5 ? 32u : 64u))
            return false;

        for (size_t i = 0; i < logical; ++i) {
            const uint8_t *p = bytes + index_at + 2 * i;
            const uint32_t index = (uint32_t)p[0] | ((uint32_t)p[1] << 8);
            if (index >= distinct)
                return false;
            if (plane == 1 && expected_flags) {
                const size_t first = i * 32u;
                const size_t used = cells - first < 32u ? cells - first : 32u;
                const uint8_t *strip = bytes + dictionary_at + (size_t)index * 64u;
                for (size_t j = 0; j < used; ++j) {
                    const uint32_t expected = expected_flags[first + j];
                    if (expected > UINT16_MAX || mv_le16(strip + 2u * j) != expected)
                        return false;
                }
            }
        }
        present |= 1u << plane;
    }
    if (at != map_limit || (present & required) != required)
        return false;
    if (present_out)
        *present_out = present;
    return true;
}

_Static_assert(sizeof(TstgHeader) == 64, "TSTG v5 header");
_Static_assert(sizeof(TstgPriority) == 8, "TSTG v5 priority");
_Static_assert(sizeof(TstgImage) == 12, "TSTG v5 image");
_Static_assert(sizeof(TanmPiece) == 16, "TSTG v5 piece");
_Static_assert(sizeof(TstgSprite) == 40, "TSTG v5 sprite");
_Static_assert(sizeof(TstgAnim) == 36, "TSTG v5 anim");
_Static_assert(sizeof(TstgObject) == 24, "TSTG v5 object");
_Static_assert(sizeof(float) == 4, "TSTG v5 camera path pair");


/* Prefix table and exact string trailer have already been bounded on the
 * same immutable bytes by the caller. Accumulate references, not strings. */
static bool mv_v5_accumulate_string_offsets(const uint8_t *file,
    size_t table, size_t count, size_t stride, size_t field,
    size_t strings_at, size_t string_bytes, bool *any, size_t *maximum)
{
    if (table > strings_at || stride < 4 || field > stride - 4 ||
        count > (strings_at - table) / stride)
        return false;
    for (size_t i = 0; i < count; ++i) {
        const uint32_t offset = mv_le32(file + table + i * stride + field);
        if ((uint64_t)offset >= (uint64_t)string_bytes)
            return false;
        if ((size_t)offset > *maximum)
            *maximum = (size_t)offset;
        *any = true;
    }
    return true;
}

/* Structure, early string extents and decoration references on the same buffer.
 * required uses native MAP_* bit positions. This Silver-room extraction
 * always requires flags; caller also requires every actual consumer plane. */
static bool mv_tstg_v5_extent(const uint8_t *file, size_t size,
    unsigned required, const MarvelTstgExpectedFlags *expected, unsigned *present_out)
{
    if (!file || size < sizeof(TstgHeader) || size > (size_t)PTRDIFF_MAX)
        return false;
#define H16(member) mv_le16(file + offsetof(TstgHeader, member))
#define H32(member) mv_le32(file + offsetof(TstgHeader, member))
    if (H32(magic) != TSTG_MAGIC || H16(version) != TSTG_VERSION ||
        TSTG_VERSION != 5)
        return false;

    /* Header values here are on-wire unsigned; qualified source dimensions
     * and scale must fit the managed signed16 input before product admission. */
    const uint16_t w = H16(hmWidth), h = H16(hmHeight), s = H16(hmTileSize);
    if (!w || !h || !s || w > INT16_MAX || h > INT16_MAX || s > INT16_MAX ||
        (uint64_t)w * s > INT_MAX || (uint64_t)h * s > INT_MAX)
        return false;
    if (expected && (!expected->rows || expected->width != w ||
        expected->height != h || expected->scale != s ||
        (uint64_t)expected->count != (uint64_t)w * h ||
        expected->count > (size_t)PTRDIFF_MAX / sizeof(*expected->rows)))
        return false;

    size_t trailer = 0;
    if (!mv_take_size(&trailer, size, H16(pathCount), 2 * sizeof(float)) ||
        !mv_take_size(&trailer, size, H32(stringBytes), 1))
        return false;
    const size_t map_limit = size - trailer;

    const TstgHeader sheets = {
        .sheetCount = H16(sheetCount),
        .paletteGroups = H16(paletteGroups),
    };
    const size_t sheet_at = sizeof(TstgHeader);
    size_t map_at = sheet_at;
    if (!mv_take_size(&map_at, map_limit, tstgSheetTables(&sheets), 1))
        return false;
    const size_t priority_at = map_at;
    if (!mv_take_size(&map_at, map_limit, H16(priorityCount), sizeof(TstgPriority)))
        return false;
    const size_t anim_set_at = map_at;
    if (!mv_take_size(&map_at, map_limit, H16(animSetCount), sizeof(uint32_t)) ||
        !mv_take_size(&map_at, map_limit, H32(imageCount), sizeof(TstgImage)) ||
        !mv_take_size(&map_at, map_limit, H32(pieceCount), sizeof(TanmPiece)) ||
        !mv_take_size(&map_at, map_limit, H32(spriteCount), sizeof(TstgSprite)))
        return false;
    const size_t anim_at = map_at;
    if (!mv_take_size(&map_at, map_limit, H32(animCount), sizeof(TstgAnim)))
        return false;
    const size_t object_at = map_at;
    if (!mv_take_size(&map_at, map_limit, H32(objectCount), sizeof(TstgObject)))
        return false;

    const size_t string_bytes = H32(stringBytes);
    const size_t strings_at = size - string_bytes;
    bool any = false;
    size_t maximum = 0;
    if (!mv_v5_accumulate_string_offsets(file, priority_at, H16(priorityCount),
            sizeof(TstgPriority), offsetof(TstgPriority, name),
            strings_at, string_bytes, &any, &maximum) ||
        !mv_v5_accumulate_string_offsets(file, sheet_at, H16(sheetCount),
            sizeof(uint32_t), 0, strings_at, string_bytes, &any, &maximum) ||
        !mv_v5_accumulate_string_offsets(file, object_at, H32(objectCount),
            sizeof(TstgObject), offsetof(TstgObject, type),
            strings_at, string_bytes, &any, &maximum))
        return false;
    const uint16_t set_count = H16(animSetCount);
    const uint16_t priority_count = H16(priorityCount);
    const uint32_t anim_count = H32(animCount);
    for (uint32_t i = 0; i < anim_count; ++i) {
        /* Both fixed table spans were checked above against map_limit. */
        const size_t row = anim_at + (size_t)i * sizeof(TstgAnim);
        const uint16_t set = mv_le16(file + row + offsetof(TstgAnim, set));
        const uint8_t priority = file[row + offsetof(TstgAnim, priority)];
        if (set >= set_count || priority >= priority_count)
            return false;
        const size_t set_name = anim_set_at + (size_t)set * sizeof(uint32_t);
        if (!mv_v5_accumulate_string_offsets(file, row, 1,
                sizeof(TstgAnim), offsetof(TstgAnim, anim),
                strings_at, string_bytes, &any, &maximum) ||
            !mv_v5_accumulate_string_offsets(file, set_name, 1,
                sizeof(uint32_t), 0, strings_at, string_bytes, &any, &maximum))
            return false;
    }
    if (any && !memchr(file + strings_at + maximum, 0, string_bytes - maximum))
        return false;
#undef H16
#undef H32
    return marvel_tstg_v5_strip_extent(file, size, map_at, map_limit, w, h,
        required | (1u << 1), expected ? expected->rows : NULL, present_out);
}

/* Standalone structural path; intentionally does not compare source flags. */
bool marvel_tstg_v5_structural_extent(const uint8_t *file, size_t size,
    unsigned required, unsigned *present_out)
{
    return mv_tstg_v5_extent(file, size, required, NULL, present_out);
}
bool marvel_tstg_v5_verify_flag_values(const uint8_t *file, size_t size,
    unsigned required, const MarvelTstgExpectedFlags *expected,
    unsigned *present_out)
{
    return expected &&
        mv_tstg_v5_extent(file, size, required, expected, present_out);
}
