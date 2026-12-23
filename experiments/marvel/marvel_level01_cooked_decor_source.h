#ifndef MARVEL_LEVEL01_COOKED_DECOR_SOURCE_H
#define MARVEL_LEVEL01_COOKED_DECOR_SOURCE_H

#include "cooked_stage01_roles.h"

enum { MARVEL_LEVEL01_COOKED_DECOR_MAX_FIELDS = 19 };

typedef struct {
    size_t ordinal;
    MarvelCookedObjectPrefix original;
    MarvelCookedStageType type;
    size_t field_count;
    MarvelCookedRoleField fields[MARVEL_LEVEL01_COOKED_DECOR_MAX_FIELDS];
} MarvelLevel01CookedDecorSource;

static inline bool marvel_level01_capture_decor_field(
    void *context, const MarvelCookedRoleField *field)
{
    MarvelLevel01CookedDecorSource *row = context;
    if (!field || field->depth ||
        row->field_count >= MARVEL_LEVEL01_COOKED_DECOR_MAX_FIELDS)
        return false;
    row->fields[row->field_count++] = *field;
    return true;
}

/* Offline actual cooked main-room row only. Original prefix, original
 * ordinal and bounded tail are separately authenticated as the same
 * occurrence. Caller retains source bytes and disjoint output/reader
 * through completion and keeps all borrows until writer consumption.
 * Exact existing schema and original order only; preserve wrappers,
 * empty strings, signed values and shadow suffix. This does not turn
 * raw ids into effective animations, palettes, textures or owners. */
static inline bool marvel_level01_read_cooked_decor_source(
    size_t ordinal, const MarvelCookedObjectPrefix *original,
    MarvelCookedReader *reader, MarvelLevel01CookedDecorSource *out)
{
    if (!original || !reader || !out || ordinal >= 417)
        return false;
    const MarvelCookedStageType type =
        marvel_cooked_stage01_role_type(original->reader_name);
    if (type != MARVEL_COOKED_STAGE_BASIC_ANIMATED &&
        type != MARVEL_COOKED_STAGE_BASIC_SHADOW)
        return false;

    MarvelLevel01CookedDecorSource row = {
        .ordinal = ordinal, .original = *original, .type = type
    };
    MarvelCookedReader cursor = *reader;
    const size_t wanted = type == MARVEL_COOKED_STAGE_BASIC_SHADOW ? 19 : 15;
    if (!marvel_cooked_stage01_role_read(&cursor, type,
            marvel_level01_capture_decor_field, &row) ||
        cursor.at != cursor.bytes.size || row.field_count != wanted)
        return false;
    *out = row;
    *reader = cursor;
    return true;
}

#endif
