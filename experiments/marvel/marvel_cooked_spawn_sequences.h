#ifndef MARVEL_COOKED_SPAWN_SEQUENCES_H
#define MARVEL_COOKED_SPAWN_SEQUENCES_H
#include "cooked_scene_read.h"
typedef enum MarvelSpawnFieldKind {MARVEL_SPAWN_F32,MARVEL_SPAWN_I32,MARVEL_SPAWN_FLAG,MARVEL_SPAWN_STRING,MARVEL_SPAWN_PRIORITY,MARVEL_SPAWN_ATTACK,MARVEL_SPAWN_RGBA} MarvelSpawnFieldKind;
typedef struct MarvelSpawnField {const char*name;MarvelSpawnFieldKind kind;unsigned index;union{float f;int32_t i;bool flag;MarvelCookedBytes text;MarvelCookedGuid guid[2];uint8_t rgba[4];}value;} MarvelSpawnField;
typedef struct MarvelSpawnActionSource {MarvelCookedBytes tag,accepted;size_t first_field,field_count;} MarvelSpawnActionSource;
typedef struct MarvelSpawnSequenceSource {MarvelCookedBytes name,accepted;MarvelCookedGuid id;size_t first_action,action_count;} MarvelSpawnSequenceSource;
typedef struct MarvelCookedSpawnSequences {MarvelCookedBytes source;MarvelSpawnSequenceSource*rows;MarvelSpawnActionSource*actions;MarvelSpawnField*fields;size_t row_capacity,action_capacity,field_capacity,row_count,action_count,field_count;} MarvelCookedSpawnSequences;
/* Strict original complete SpawnSequenceList #545 + sequence #539 + all
 * concrete source action readers. No enum coercion, unknown tag rejection,
 * retain exact source occurrence and typed field values. No runtime action. */
bool marvel_cooked_spawn_sequence_catalog_extent(MarvelCookedBytes,size_t *rows,size_t *actions,size_t *fields);
bool marvel_cooked_spawn_sequence_catalog_read(MarvelCookedBytes,MarvelCookedSpawnSequences*);
const MarvelSpawnSequenceSource*marvel_cooked_spawn_sequence_catalog_find(const MarvelCookedSpawnSequences*,const MarvelCookedGuid*);
#endif
