#ifndef MARVEL_STAGE01_PRODUCT_HERO_PLACEMENT_H
#define MARVEL_STAGE01_PRODUCT_HERO_PLACEMENT_H
#include "marvel_stage01_product_hero_preload_session.h"
#include "marvel_stage01_native_body_spawn_services.h"

/* True normal Stage only. This ties the same original CharacterManager
 * worker's persistent body allocation table and global pool dictionary to
 * the selected Story room and actual source PlayerInfo/Scene map.
 * It never selects a character or starts the Intro itself. */
typedef struct MarvelStage01ProductHeroPlacementSource {
    void *ctx;
    bool (*owns_original_stage)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayerManager*);
    bool (*owns_started_selection)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayer*);
    bool (*read_joining_network_game)(void*,const MarvelStage01RoomOwner*,bool*);
    /* Original Scene2d.SpawnPlayer #13181 sends #17, null sender,
       actual PlayerInfoMessageParam, false/false. Same retained source bus. */
    bool (*send_original_player_spawned17)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayer*,bool,bool);
} MarvelStage01ProductHeroPlacementSource;
typedef struct MarvelStage01ProductHeroPlacement {
    MarvelProductHeroPreloadSession *preload;
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistry *registry;
    const MarvelStage01ProductHeroPlacementSource *source;
    const MarvelSourceHeroRuntimeHooks *room_hooks;
    MarvelStage01SelectedTemplateOwner selected;
    MarvelStage01NativePlacementOwner native;
    MarvelStage01NativeBodySpawnServices spawn;
    MarvelStage01PlacementOps lifecycle;
    MarvelSpawnNoticeOps notice;
    bool configured,failed;
} MarvelStage01ProductHeroPlacement;
/* Bind only after real common source entered the actual Stage and registry
 * owner prepared; before first original Intro Tick. Selected roster
 * remains owned by same real global PlayerManager. */
bool marvel_stage01_product_hero_placement_prepare(MarvelStage01ProductHeroPlacement*,
    MarvelProductHeroPreloadSession*,MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,
    const MarvelSourceHeroRuntimeHooks*,const MarvelStage01ProductHeroPlacementSource*);
bool marvel_stage01_product_hero_placement_active_scene(void*,MarvelStage01Id*);
MarvelNYCutSpawnVisit marvel_stage01_product_hero_placement_spawn(void*,MarvelStage01Id,MarvelStage01Id,MarvelNYPosition,bool,bool);
bool marvel_stage01_product_hero_placement_floor(void*,MarvelSceneIdentity,float*);
bool marvel_stage01_product_hero_placement_fixed_index(void*,MarvelSceneIdentity,unsigned*);
#endif
