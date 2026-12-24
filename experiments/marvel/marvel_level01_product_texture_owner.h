#ifndef MARVEL_LEVEL01_PRODUCT_TEXTURE_OWNER_H
#define MARVEL_LEVEL01_PRODUCT_TEXTURE_OWNER_H
#include "marvel_level01_live_draw_bridge.h"
#include "marvel_level01_full_visibility.h"
typedef struct {
    void *ctx;
    bool (*owns_actual_texture_visit)(void*,const MarvelStage01RoomOwner*,size_t,MarvelLevel01BasicSourceVisit);
    bool (*owns_actual_texture_focus)(void*,const MarvelStage01RoomOwner*,size_t,MarvelLevel01SourceFocusVisit);
    bool (*record_actual_texture_invalidation)(void*,const MarvelStage01RoomOwner*,size_t);
    bool (*read_actual_visible_rect)(void*,const Scene*,Rect,bool*);
} MarvelLevel01ProductTextureOps;
typedef struct {
    MarvelLevel01TextureInitRow init;
    MarvelLevel01TextureResetRow reset;
    MarvelLevel01SourceTextureVisibility visibility;
    bool postreset,source_has_focus,source_just_regained_focus;
    uint64_t postreset_registry_generation,visibility_registry_generation;
    size_t reset_visits,postreset_visits,visibility_visits,source_lose_focus,source_regain_focus,source_post_regain_focus;
} MarvelLevel01ProductTextureEntry;
typedef struct {
    MarvelLevel01LiveDrawBridge *draw;
    MarvelLevel01ProductTextureOps ops;
    MarvelLevel01ProductTextureEntry entries[5];
    size_t count,inits,resets,postresets,visibility_visits;
    bool prepared;
} MarvelLevel01ProductTextureOwner;
/* Five original logical TextureGameObject carriers; renderer owns Stage
 * sprites, never synthesizes native SceneObject. The actual product source
 * registry and source layer router own SetScene and ordered visit domain. */
bool marvel_level01_product_texture_prepare(MarvelLevel01ProductTextureOwner*,MarvelLevel01LiveDrawBridge*,MarvelLevel01ProductTextureOps);
bool marvel_level01_product_texture_owns(void*,const MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*);
bool marvel_level01_product_texture_visit(void*,MarvelStage01RoomOwner*,size_t,MarvelLevel01BasicSourceVisit);
bool marvel_level01_product_texture_verify(void*,const MarvelStage01RoomOwner*,size_t,MarvelLevel01BasicSourceVisit);
bool marvel_level01_product_texture_focus(void*,MarvelStage01RoomOwner*,size_t,MarvelLevel01SourceFocusVisit);
bool marvel_level01_product_texture_verify_focus(void*,const MarvelStage01RoomOwner*,size_t,MarvelLevel01SourceFocusVisit);
#endif
