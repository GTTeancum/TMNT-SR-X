#ifndef MARVEL_PORT_SAVE_REOPEN_PROJECTION_H
#define MARVEL_PORT_SAVE_REOPEN_PROJECTION_H
#include "marvel_port_save_codec.h"
/* Exact MCPS v1 own-port preconsent projection. The serialized player0
 * marker is the writer's shared-account file origin; it is NOT the native
 * SaveGame object identity of the actual source row being read. Preserve
 * every stored value, independently qualify actual source dictionary keys;
 * no existing progress is synthesized, cleared or applied here. */
typedef struct MarvelPortSaveReopenKeys {
 MarvelPortSaveText achievements[MARVEL_PORT_SAVE_ACHIEVEMENTS];
 MarvelPortSaveText stats[MARVEL_PORT_SAVE_STATS];
 uint8_t stat_type[MARVEL_PORT_SAVE_STATS];
 MarvelPortSaveText heroes[MARVEL_PORT_SAVE_HEROES];
} MarvelPortSaveReopenKeys;
bool marvel_port_save_reopen_projection(const uint8_t*,size_t,const MarvelPortSaveReopenKeys*,MarvelPortSaveLogical*);
#endif
