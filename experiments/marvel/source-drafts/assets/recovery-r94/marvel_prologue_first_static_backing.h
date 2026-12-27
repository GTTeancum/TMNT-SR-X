#ifndef MARVEL_PROLOGUE_FIRST_STATIC_BACKING_H
#define MARVEL_PROLOGUE_FIRST_STATIC_BACKING_H
#include "cooked_scene_read.h"
#include "anim_format.h"
#include <citro3d.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Exact R87 named first two source Texture2D backing leaves only. Not a
 * ContentManager, ReloadableTexture, Scene actor, renderer or root activation. */
typedef struct MarvelPrologueFirstStaticBacking MarvelPrologueFirstStaticBacking;
typedef struct MarvelPrologueFirstStaticLogical {
 const MarvelPrologueFirstStaticBacking *owner;
 MarvelCookedBytes raw;
 uint64_t manager,source_generation,identity,lease;
 unsigned row,width,height;
 bool live,retired;
} MarvelPrologueFirstStaticLogical;
typedef struct MarvelPrologueFirstStaticOps {
 void *ctx;
 bool (*owns_metadata)(void*,const MarvelPrologueFirstStaticBacking*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
 /* Actual inner #15450 LoadContent<Texture2D> source occurrence, same R64
  * current resolved manager, original raw span and allocated object identity. */
 bool (*owns_load)(void*,const MarvelPrologueFirstStaticBacking*,MarvelCookedBytes,MarvelCookedBytes,uint64_t,uint64_t,uint64_t);
 bool (*owns_raw)(void*,const MarvelPrologueFirstStaticBacking*,MarvelCookedBytes,MarvelCookedBytes,uint64_t,uint64_t);
 /* Actual immutable approved native disc path, independently owns the
  * physical file span returned by dataReadFile at the real load visit. */
 bool (*owns_native_file)(void*,const MarvelPrologueFirstStaticBacking*,const char*,MarvelCookedBytes,uint64_t);
 bool (*register_sheet)(void*,MarvelPrologueFirstStaticBacking*,const C3D_Tex*,uint64_t,uint64_t*);
 bool (*owns_sheet)(void*,const MarvelPrologueFirstStaticBacking*,const C3D_Tex*,uint64_t);
 bool (*register_logical)(void*,MarvelPrologueFirstStaticBacking*,MarvelPrologueFirstStaticLogical*,uint64_t*);
 /* Actual current R64 inner source object/cache or in-flight publication. */
 bool (*owns_logical)(void*,const MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticLogical*);
 /* Source cache has already cleared typed rows before framework Texture2D
  * disposal; the actual retained source disposal list/identity owns this
  * exact logical resource and original raw backing through this callback.
  * Actual source underlying Texture2D disposal (not wrapper.Uninit) and
  * last completed source renderer frame, independently authenticated. */
 bool (*owns_dispose)(void*,const MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticLogical*,uint64_t);
 bool (*owns_completed_frame)(void*,const MarvelPrologueFirstStaticBacking*,uint64_t);
 bool (*retire_logical)(void*,MarvelPrologueFirstStaticBacking*,MarvelPrologueFirstStaticLogical*,uint64_t);
 bool (*retire_sheet)(void*,MarvelPrologueFirstStaticBacking*,const C3D_Tex*,uint64_t,uint64_t);
} MarvelPrologueFirstStaticOps;
struct MarvelPrologueFirstStaticBacking {
 const MarvelPrologueFirstStaticOps *ops;
 MarvelCookedBytes receipt,palette_source;
 uint64_t generation,sheet_lease;
 C3D_Tex sheet;
 uint8_t palette[1024];
 MarvelPrologueFirstStaticLogical logical[2];
 size_t logical_count;
 bool prepared,sheet_live,closed,failed;
};
typedef struct MarvelPrologueFirstStaticView {
 const C3D_Tex *sheet;
 const TanmPiece *pieces;
 const uint8_t *palette;
 uint64_t sheet_lease;
 unsigned width,height,piece_count;
} MarvelPrologueFirstStaticView;
/* Pure source identity/geometry check and exact existing private metadata bytes.
 * No source manager, allocation, importer or renderer is invoked. */
bool marvel_prologue_first_static_metadata(MarvelCookedBytes receipt,MarvelCookedBytes palette);
const char* marvel_prologue_first_static_key(unsigned row);
bool marvel_prologue_first_static_source(MarvelCookedBytes key,MarvelCookedBytes raw,unsigned *row);
bool marvel_prologue_first_static_prepare(MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticOps*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
bool marvel_prologue_first_static_load(MarvelPrologueFirstStaticBacking*,MarvelCookedBytes,MarvelCookedBytes,uint64_t manager,uint64_t source_generation,uint64_t source_identity,const MarvelPrologueFirstStaticLogical**);
bool marvel_prologue_first_static_owns(const MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticLogical*);
bool marvel_prologue_first_static_view(const MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticLogical*,MarvelPrologueFirstStaticView*);
bool marvel_prologue_first_static_retire_logical(MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticLogical*,uint64_t completed_frame);
bool marvel_prologue_first_static_close(MarvelPrologueFirstStaticBacking*,uint64_t completed_frame);
#endif /* TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT */
#endif
