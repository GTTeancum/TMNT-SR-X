#ifndef MARVEL_STAGE01_PRODUCT_PLAYER_GROUND_H
#define MARVEL_STAGE01_PRODUCT_PLAYER_GROUND_H
#include "marvel_stage01_source_hero_runtime.h"
#include "marvel_stage01_original_frame_owner.h"
#include "marvel_source_player_ground_order.h"
/* Future selected normal Story-only actual actor Tick. No detached class
   proof, no source root activation, no flight toggle and no integration. */
typedef struct MarvelStage01ProductPlayerGround {
 MarvelSourceHeroRuntime*runtime;
 const MarvelStage01OriginalFrameOwner*frame;
 uint64_t room_generation;
} MarvelStage01ProductPlayerGround;
bool marvel_stage01_product_player_ground_prepare(MarvelStage01ProductPlayerGround*,
 MarvelSourceHeroRuntime*,const MarvelStage01OriginalFrameOwner*);
/* Optional future root callback for native FirstLive original virtual
   Player IsOnGround in actual selected actor Tick. */
bool marvel_stage01_product_player_ground_read(void*,MarvelStage01DetachedBody*,bool*);
#endif
