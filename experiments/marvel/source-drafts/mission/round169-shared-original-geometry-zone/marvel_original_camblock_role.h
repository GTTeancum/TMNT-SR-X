#ifndef MARVEL_ORIGINAL_CAMBLOCK_ROLE_H
#define MARVEL_ORIGINAL_CAMBLOCK_ROLE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
typedef struct MarvelOriginalNetworkManager MarvelOriginalNetworkManager;
typedef struct MarvelOriginalCamBlockRoleOps {
    bool (*get_network_manager)(void *,const MarvelOriginalNetworkManager **);
    bool (*get_is_host)(void *,const MarvelOriginalNetworkManager *,bool *);
    bool (*get_is_connected)(void *,const MarvelOriginalNetworkManager *,bool *);
    bool (*base_game_object_get_remote_role)(void *,const MarvelOriginalCamBlock *,int32_t *);
} MarvelOriginalCamBlockRoleOps;
bool marvel_original_camblock_get_role(const MarvelOriginalCamBlockRoleOps *,void *,const MarvelOriginalCamBlock *,int32_t *);
bool marvel_original_camblock_get_remote_role(const MarvelOriginalCamBlockRoleOps *,void *,const MarvelOriginalCamBlock *,int32_t *);
#endif
