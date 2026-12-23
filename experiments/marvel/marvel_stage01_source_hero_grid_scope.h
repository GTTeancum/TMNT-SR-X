#ifndef MARVEL_STAGE01_SOURCE_HERO_GRID_SCOPE_H
#define MARVEL_STAGE01_SOURCE_HERO_GRID_SCOPE_H
#include "marvel_stage01_frontend_render_scope.h"
typedef struct MarvelSourceHeroGridScope {
 const MarvelFrontendRenderScope *view;
 const MarvelSourceCharacterCatalog *catalog;
 MarvelSourceSaveOwner *fresh_visual_save; /* real retained, optional, read-only */
 void *ctx;
 bool (*owns_globals)(void *,const MarvelSourceCharacterCatalog *,const MarvelStageDataCatalogOwner *);
 bool (*read_cheat)(void *,unsigned,bool *);
 bool (*read_dlc)(void *,MarvelCookedBytes,bool *);
 bool ready,failed;
} MarvelSourceHeroGridScope;
bool marvel_source_hero_grid_scope_prepare(MarvelSourceHeroGridScope *,const MarvelFrontendRenderScope *,
 const MarvelSourceCharacterCatalog *,MarvelSourceSaveOwner *,void *,bool (*)(void *,const MarvelSourceCharacterCatalog *,const MarvelStageDataCatalogOwner *),
 bool (*)(void *,unsigned,bool *),bool (*)(void *,MarvelCookedBytes,bool *));
bool marvel_source_hero_grid_scope_locked(void *,uint64_t,const MarvelStage01CharacterInfo *,bool *);
bool marvel_source_hero_grid_scope_recommended(void *,const MarvelStage01CharacterInfo *,bool *);
#endif
