#ifndef MARVEL_ORIGINAL_DOTEMU_CONTENT_SOURCE_H
#define MARVEL_ORIGINAL_DOTEMU_CONTENT_SOURCE_H
#include "marvel_original_dotemu_animator_source.h"
#include "marvel_original_tribute_logo_binding.h"
#if defined(TMNX_MARVEL_DOTEMU_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE)
typedef struct MarvelOriginalDotemuContentSource MarvelOriginalDotemuContentSource;
typedef enum MarvelDotemuPhase { MDS_PATH=1,MDS_SELECT,MDS_REPLACE,MDS_NOTICE,MDS_DLC,MDS_BINARY,MDS_RAW,MDS_READER,MDS_END_READ,MDS_PUBLISH,MDS_DONE,MDS_TEXTURES_GATE,MDS_TEXTURES,MDS_DATA,MDS_DEBUG_FIRST,MDS_FRAME_ACTIVE,MDS_FRAME_EDITOR,MDS_DEBUG_SECOND,MDS_DELEGATE,MDS_RESTORE_AUDIO,MDS_EXPLICIT_ID,MDS_POSITION,MDS_COMPLETE } MarvelDotemuPhase;
typedef struct MarvelOriginalDotemuContentOps {
 void*ctx;
 /* Same real main-thread current loaded Logo #1832 second source
    LoadNextLogo, actual Fader opaque branch, current fixed visit; actual
    source getters/manifest/AssetPack/notice/DLC scope at each named phase. */
 bool(*owns_actual_call)(void*,const MarvelOriginalDotemuContentSource*,MarvelDotemuPhase);
 bool(*owns_actual_cache_history)(void*,const MarvelOriginalDotemuContentSource*,MarvelProductContentContext,const MarvelSourceObjectCache*);
 /* Actual #16992 source path, two ContextManager getters, original
    plain Texture2D Load/Read and physical lease. Must publish actual
    typed+FNA source result under exact same local manager. No atlas. */
 bool(*load_actual_plain_texture)(void*,MarvelOriginalDotemuContentSource*,const void**,uint64_t*);
 bool(*owns_actual_plain_texture)(void*,const MarvelOriginalDotemuContentSource*,const void*,uint64_t);
 bool(*read_actual_debug_enabled)(void*,const MarvelOriginalDotemuContentSource*,bool*);
 bool(*read_actual_scene_active)(void*,const MarvelOriginalDotemuContentSource*,const void**);
 bool(*read_actual_editor)(void*,const MarvelOriginalDotemuContentSource*,bool*);
} MarvelOriginalDotemuContentOps;
struct MarvelOriginalDotemuContentSource {
 const MarvelOriginalDotemuContentOps*ops;
 MarvelOriginalTributeLogoBinding*first;
 MarvelProductFrontendDiscProvider*disc;
 MarvelProductContentContext manager;
 MarvelSourceObjectCache*cache;
 MarvelSourceObjectCacheItem*item;
 const MarvelOriginalBinaryReader*reader;
 MarvelDotemuSourceAnimator data;
 const void*plain_texture;
 uint64_t plain_identity,context,ticket,fixed;
 SDL_threadID thread;
 uint8_t raw[351],decoded[5674];
 MarvelCookedBytes source;
 unsigned phase;
 bool entered,locked,complete,failed,published;
};
/* Exact 2nd original source content, only in actual current fixed source
   Logo load. Uses same source Animator instance; no second timeline. */
bool marvel_original_dotemu_content_load(MarvelOriginalDotemuContentSource*,const MarvelOriginalDotemuContentOps*,MarvelOriginalTributeLogoBinding*,uint64_t actual_fixed);
#endif
#endif
