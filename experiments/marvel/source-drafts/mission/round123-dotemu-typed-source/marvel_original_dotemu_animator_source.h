#ifndef MARVEL_ORIGINAL_DOTEMU_ANIMATOR_SOURCE_H
#define MARVEL_ORIGINAL_DOTEMU_ANIMATOR_SOURCE_H
#include "cooked_animation_read.h"
typedef struct MarvelDotemuSourceFrame {
 uint64_t identity,lists[4],dicts[3];
 MarvelCookedFrame source;
 bool read;
} MarvelDotemuSourceFrame;
typedef struct MarvelDotemuSourceAnimator {
 uint64_t identity,collections[5],clip_identity,frame_list;
 MarvelCookedBytes decoded,filename,palette_name,path;
 MarvelCookedAnimatorMeta meta;
 MarvelCookedClip clip;
 MarvelDotemuSourceFrame frames[121];
 unsigned frame_ctor,frame_count,texture_count;
 const void*textures[1];
 bool shader_palette_enabled,clip_read,read,initialized,failed;
} MarvelDotemuSourceAnimator;
bool marvel_dotemu_source_animator_read_fields(MarvelDotemuSourceAnimator*,MarvelCookedBytes,void*,bool(*)(void*,uint64_t*));
#endif
