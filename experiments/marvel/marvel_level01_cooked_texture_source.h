#ifndef MARVEL_LEVEL01_COOKED_TEXTURE_SOURCE_H
#define MARVEL_LEVEL01_COOKED_TEXTURE_SOURCE_H

#include "cooked_scene_read.h"

typedef struct {
    size_t ordinal;
    MarvelCookedObjectPrefix original;
    MarvelCookedTextureActor visual;
} MarvelLevel01CookedTextureSource;

/* Offline typed row adapter, not a Scene/runtime loader. The caller
 * already retained the genuine cooked main Level01, its original row
 * ordinal, and the prefix and bounded reader from that same original
 * occurrence. Retain the backing for every borrowed text span until
 * writer consumption. Keep out/prefix/reader locations nonaliased.
 * This reads only the supported concrete TextureGameObject row.
 * No guessing effective layer from its serialized priority, no crop
 * normalization, no default texture, no tint composition or pose change.
 * A refused row does not consume the caller's cursor or publish out. */
static inline bool marvel_level01_read_cooked_texture_source(
    size_t ordinal, const MarvelCookedObjectPrefix *original,
    MarvelCookedReader *reader, MarvelLevel01CookedTextureSource *out)
{
    if (!original || !reader || !out || ordinal >= 417 ||
        !marvel_cooked_string_equals(original->reader_name,
            "ParisSerializer.TextureGameObjectReadWriter"))
        return false;

    MarvelCookedReader cursor = *reader;
    MarvelCookedTextureActor fields;
    if (!marvel_cooked_texture_tail(&cursor, &fields) ||
        cursor.at != cursor.bytes.size)
        return false;
    *out = (MarvelLevel01CookedTextureSource){ordinal, *original, fields};
    *reader = cursor;
    return true;
}

#endif
