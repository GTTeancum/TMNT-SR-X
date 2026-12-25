#ifndef MARVEL_ORIGINAL_SCENE_SPAWN_POSITION_H
#define MARVEL_ORIGINAL_SCENE_SPAWN_POSITION_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
/* Exact original release Scene2d.GetSpawnPosition #13180. Caller must
 * provide actual current typed source fields and original list order.
 * This read never spawns, selects or moves a Player itself. */
typedef struct MarvelOriginalSpawnPosition {float x,y,z;} MarvelOriginalSpawnPosition;
typedef struct MarvelOriginalSpawnCamera {
    float x,y,width,height,zoom; /* actual source Position, Size, Zoom */
} MarvelOriginalSpawnCamera;
typedef struct MarvelOriginalSpawnPosOps {
    void*ctx;
    bool (*read_forced_position)(void*,uint8_t*actual_scene_id,MarvelOriginalSpawnPosition*);
    bool (*read_current_camera)(void*,MarvelOriginalSpawnCamera*);
    /* Original physical GameObject2dList typed PlayerSpawnPoint scan. */
    bool (*read_spawn_count)(void*,size_t*);
    bool (*read_spawn_point)(void*,size_t ordinal,int32_t*player_index,MarvelOriginalSpawnPosition*);
    /* Original Scene.Players.Values enumeration followed by each list.
       Does not sort or substitute PlayerManager/current roster. */
    bool (*read_player_body_count)(void*,size_t*);
    bool (*read_player_body)(void*,size_t ordinal,bool*active,bool*is_active_player_object,MarvelOriginalSpawnPosition*);
    bool (*read_playfield)(void*,bool*is_3d,int32_t*tile_scale);
    /* Separate source GetPlayfieldFlagAtPos (raw integer-clamped cell)
       and GetHeightAtPos (actual diagonal-aware source height). */
    bool (*read_flag)(void*,float,float,uint32_t*);
    bool (*read_height)(void*,float,float,int16_t*);
    bool (*read_allow_spawning_over_pits)(void*,bool*);
    bool (*read_drop_from_ceiling)(void*,bool*);
    bool (*read_game_resolution_height)(void*,float*);
} MarvelOriginalSpawnPosOps;
typedef enum MarvelOriginalSpawnPositionBranch {
    MARVEL_ORIGINAL_SPAWN_FORCED=1,MARVEL_ORIGINAL_SPAWN_MARKER,MARVEL_ORIGINAL_SPAWN_EXISTING_PLAYER,
    MARVEL_ORIGINAL_SPAWN_TERRAIN,MARVEL_ORIGINAL_SPAWN_RELEASE_THROW_FALLBACK
} MarvelOriginalSpawnPositionBranch;
typedef struct MarvelOriginalSpawnPositionReceipt {
    MarvelOriginalSpawnPosition result;
    MarvelOriginalSpawnPositionBranch branch;
    size_t spawn_points,player_bodies,terrain_candidates,flag_reads,height_reads,release_throw_visits;
} MarvelOriginalSpawnPositionReceipt;
bool marvel_original_scene_get_spawn_position(const MarvelOriginalSpawnPosOps*,int32_t actual_player_id,
    bool at_spawn_point,MarvelOriginalSpawnPositionReceipt*);
#endif
