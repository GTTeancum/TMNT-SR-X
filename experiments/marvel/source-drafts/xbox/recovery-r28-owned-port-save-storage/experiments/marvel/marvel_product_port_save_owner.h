#ifndef MARVEL_PRODUCT_PORT_SAVE_OWNER_H
#define MARVEL_PRODUCT_PORT_SAVE_OWNER_H
#include "marvel_product_late_save_worker.h"
#include "marvel_product_native_core_services.h"
#include "marvel_product_achievement_owner.h"
#include "marvel_arcade_live_profiles.h"
#include "marvel_port_save_codec.h"
typedef struct MarvelProductPortSaveOps {
 void*ctx;
 /* Same retained native application and genuine joined source participant;
  * actual root authorizes exact current PlayerManager getter occurrence. */
 bool(*owns_actual_root)(void*,const MarvelProductGlobalServices*);
 bool(*owns_actual_joined_local_player)(void*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
 /* Later source progress owner is the same collection, not an inferred
  * count. Required when actual source_progress has been attached. */
 bool(*read_actual_empty_progress)(void*,const MarvelSourceSaveOwner*,const struct MarvelSourceSaveProgressOwner*,bool*);
} MarvelProductPortSaveOps;
typedef struct MarvelProductPortSaveOwner {
 const MarvelProductPortSaveOps*source;
 MarvelProductLateSaveWorker*worker;
 MarvelProductNativeCoreServices*core;
 MarvelProductLocalServices*local;
 MarvelProductAchievementOwner*achievement;
 MarvelProductNativeSaveWriteOps ops;
 MarvelArcadeLiveProfiles profiles; /* actual one source CustomGameConfig Local/Active */
 MarvelPortSaveStorage storage;
 uint8_t record[MARVEL_PORT_SAVE_CAP],next_record[MARVEL_PORT_SAVE_CAP];
 size_t record_size,write_count;
 const MarvelSourceSaveGame*written;
 uint64_t receipt;
 bool prepared,profile_constructed,player_getter_live,failed;
} MarvelProductPortSaveOwner;
bool marvel_product_port_save_prepare(MarvelProductPortSaveOwner*,const MarvelProductPortSaveOps*,MarvelProductLateSaveWorker*,MarvelProductNativeCoreServices*,MarvelProductLocalServices*,MarvelProductAchievementOwner*);
bool marvel_product_port_save_owns_player_getter(const MarvelProductPortSaveOwner*);
/* Existing genuine unaccepted local Save after real first source Write,
 * actual previous Save worker joined, same old physical participant and
 * persisted exact native record. A root must separately qualify the
 * genuine repeat Title edge BEFORE original RemoveAllPlayers. Not an
 * input/consent owner and not a restart/existing-load state shortcut. */
bool marvel_product_port_save_owns_repeat_title(const MarvelProductPortSaveOwner*,const MarvelSourceSaveGame*);
#endif
