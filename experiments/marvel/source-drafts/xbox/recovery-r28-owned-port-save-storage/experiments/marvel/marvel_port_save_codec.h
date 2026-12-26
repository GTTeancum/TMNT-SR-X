#ifndef MARVEL_PORT_SAVE_CODEC_H
#define MARVEL_PORT_SAVE_CODEC_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Deliberately port-native, VERSIONED, NOT original PC encrypted save
 * compatibility. First fresh pre-consent local SaveGame logical state. */
enum {MARVEL_PORT_SAVE_CAP=16384,MARVEL_PORT_SAVE_STATS=19,MARVEL_PORT_SAVE_ACHIEVEMENTS=35,MARVEL_PORT_SAVE_HEROES=15,MARVEL_PORT_SAVE_PROFILE=11};
typedef struct MarvelPortSaveText {const uint8_t*data;size_t size;} MarvelPortSaveText;
typedef struct MarvelPortSaveStat {MarvelPortSaveText key;uint8_t type;uint32_t value,increment;} MarvelPortSaveStat;
typedef struct MarvelPortSaveAchievement {MarvelPortSaveText key;uint8_t state;} MarvelPortSaveAchievement;
typedef struct MarvelPortSaveHero {MarvelPortSaveText name;bool complete;int32_t xp;uint8_t lock_state;} MarvelPortSaveHero;
typedef struct MarvelPortSaveLogical {
 uint32_t source_version,stats_version,profile_version;
 MarvelPortSaveAchievement achievements[MARVEL_PORT_SAVE_ACHIEVEMENTS];
 MarvelPortSaveStat stats[MARVEL_PORT_SAVE_STATS];
 MarvelPortSaveHero heroes[MARVEL_PORT_SAVE_HEROES];
 uint32_t achievement_count,stat_count,hero_count;
 /* MCPS-only stage_index255 maps the actual source empty LastStage string. */
 uint8_t stage_index,player_index,save_slot;
 bool accepted_eula,username_present,vibration;
 MarvelPortSaveText username,player_name,last_story;
 uint32_t story_count,cube_count,vault_count,corps_count;
 int64_t timestamp;
 uint8_t profile[MARVEL_PORT_SAVE_PROFILE];
} MarvelPortSaveLogical;
bool marvel_port_save_encode(const MarvelPortSaveLogical*,uint8_t*,size_t,size_t*);
/* Strict owned-port decoder. Returned text borrows the caller's exact
 * immutable validated record, not a live original source SaveGame. */
bool marvel_port_save_decode(const uint8_t*,size_t,MarvelPortSaveLogical*);
bool marvel_port_save_record_valid(const uint8_t*,size_t);
/* Repeated pre-consent Title write: same complete source logical identity
 * and state, with new actual UTC timestamp and current player name only.
 * No accepted legal state, selected Story or progression scope. */
bool marvel_port_save_same_unaccepted_title(const uint8_t*,size_t,const uint8_t*,size_t);
typedef struct MarvelPortSaveStorage {
#ifndef TMNX_XBOX
 const char*test_directory; /* host fixtures only, never user path */
#endif
 uint8_t digest[32];size_t size;bool created,persisted,opened,failed;
} MarvelPortSaveStorage;
/* Actual new shared account native-only file; existing original/native
 * path or orphan temp is refused. Never replace any existing slot. */
bool marvel_port_save_slot_absent(const MarvelPortSaveStorage*);
bool marvel_port_save_store_new(MarvelPortSaveStorage*,const uint8_t*,size_t);
bool marvel_port_save_readback(const MarvelPortSaveStorage*,const uint8_t*,size_t);
/* Read ONLY the native-owned slot, not the desktop save; exact EOF and
 * full typed decoder. An owned receipt does not set original Loaded,
 * Ready, EULA or apply any source fields. Caller must retain exact bytes. */
bool marvel_port_save_open_owned(MarvelPortSaveStorage*,uint8_t*,size_t,size_t*);
/* Caller: sole genuine same SaveSystem writer under its source lock.
 * Existing record and persisted receipt independently re-read before
 * same-directory native atomic replacement; failure remains sticky. */
bool marvel_port_save_replace_owned(MarvelPortSaveStorage*,const uint8_t*,size_t,const uint8_t*,size_t);
#endif
