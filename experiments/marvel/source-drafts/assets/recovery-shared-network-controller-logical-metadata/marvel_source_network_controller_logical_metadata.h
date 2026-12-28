#ifndef MARVEL_SOURCE_NETWORK_CONTROLLER_LOGICAL_METADATA_H
#define MARVEL_SOURCE_NETWORK_CONTROLLER_LOGICAL_METADATA_H
#include "marvel_source_game_player_controller_metadata.h"
/* Original Game.exe NetworkController class retained metadata only.
 * Neither network/packet IO nor actual remote input/state supplied here. */
typedef struct MarvelSourceNetworkControllerLogicalMetadataOps {
    const MarvelSourceGamePlayerControllerMetadataOps *base;
    bool (*get_vector2_zero)(void *,MarvelSourceDirectionVector *);
    bool (*write_pad_dir_initial_field)(void *,const MarvelSourceScalarController *,MarvelSourceDirectionVector);
} MarvelSourceNetworkControllerLogicalMetadataOps;
bool marvel_source_network_controller_ctor(const MarvelSourceNetworkControllerLogicalMetadataOps *,const MarvelSourceScalarController *);
bool marvel_source_network_controller_reset_ids(const MarvelSourceNetworkControllerLogicalMetadataOps *,const MarvelSourceScalarController *);
bool marvel_source_network_controller_get_type(const MarvelSourceNetworkControllerLogicalMetadataOps *,const MarvelSourceScalarController *,int32_t *);
#endif
