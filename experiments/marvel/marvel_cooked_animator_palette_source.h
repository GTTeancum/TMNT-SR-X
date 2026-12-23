#ifndef MARVEL_COOKED_ANIMATOR_PALETTE_SOURCE_H
#define MARVEL_COOKED_ANIMATOR_PALETTE_SOURCE_H
#include "cooked_scene_read.h"
/* Original Animator2dData.ReadWriter complete root, not native TANM
 * representability. Preserve exact original strings in actual source order.
 * All animation, frame, anchor, hitbox, message and texture fields are typed
 * read before palette labels may commit. No native residency implied. */
typedef struct MarvelCookedAnimatorPaletteSource {
 MarvelCookedBytes source,shader_palette;
 size_t clip_count,frame_count,message_count,base_texture_count;
 MarvelCookedBytes *palette_names,*texture_names;
 size_t palette_count,texture_count;
} MarvelCookedAnimatorPaletteSource;
/* Caller owns immutable original bytes. Label arrays allocated independently;
 * output changes only on exact EOF. */
bool marvel_cooked_animator_palette_source_read(MarvelCookedBytes,MarvelCookedAnimatorPaletteSource *);
void marvel_cooked_animator_palette_source_release(MarvelCookedAnimatorPaletteSource *);
#endif
