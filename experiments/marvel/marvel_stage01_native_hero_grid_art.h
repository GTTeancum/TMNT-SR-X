#ifndef MARVEL_STAGE01_NATIVE_HERO_GRID_ART_H
#define MARVEL_STAGE01_NATIVE_HERO_GRID_ART_H
#include "marvel_stage01_native_frontend_presenter.h"
#include "marvel_native_menu_texture_owner.h"
/* Actual CharacterSelectionContainer #2090 dynamic source grid visuals.
 * Real source constructor builds independent BG and Hero Animator2d
 * occurrences and optional locked texture child. No selected HeroInfo,
 * controller, source Story context, consent or character choice here. */
typedef struct MarvelNativeHeroGridArtEntry {
    const MarvelNativeHeroGridItem *item;
    uint64_t zone;
    MarvelFrontendAnimLease bg,hero;
    Animator bg_animator,hero_animator;
    const MarvelNativeControllerTexture *lock;
    bool ready,lock_visible;
} MarvelNativeHeroGridArtEntry;
typedef struct MarvelNativeHeroGridArtOwner {
    const MarvelFrontendPresenterOps *art;
    MarvelNativeMenuTextureOwner *textures;
    const MarvelControllerOriginalContent *texture_source;
    void *ctx;
    bool (*owns_actual_grid_occurrence)(void *,uint64_t zone,const MarvelNativeHeroGridItem *);
    MarvelNativeHeroGridArtEntry entries[MARVEL_SOURCE_MAX_CHARACTERS];
    size_t count;
    bool ready,failed;
} MarvelNativeHeroGridArtOwner;
bool marvel_native_hero_grid_art_prepare(MarvelNativeHeroGridArtOwner *,const MarvelFrontendPresenterOps *,
    MarvelNativeMenuTextureOwner *,const MarvelControllerOriginalContent *,void *,
    bool (*owns_actual_grid_occurrence)(void *,uint64_t,const MarvelNativeHeroGridItem *));
/* Matches NativeMenuArtOps create_grid_item and owns_grid_item. Use both
 * against actual source grid constructor or explicitly scoped art proof. */
bool marvel_native_hero_grid_art_create(void *,uint64_t,const MarvelNativeHeroGridItem *,const char *,const char *,const char *);
bool marvel_native_hero_grid_art_owns(void *,const MarvelNativeHeroGridItem *);
/* Native actual source grid BG, hero child and source lock child. Source
 * constructor hides the separate lock texture immediately after Init. */
bool marvel_native_hero_grid_art_tick(MarvelNativeHeroGridArtOwner *,float);
bool marvel_native_hero_grid_art_draw(MarvelNativeHeroGridArtOwner *,uint64_t zone,float source_offset_x,float source_offset_y);
bool marvel_native_hero_grid_art_release(MarvelNativeHeroGridArtOwner *);
#endif
