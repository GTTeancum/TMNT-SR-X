#ifndef MARVEL_ORIGINAL_PLAYER_LIFECYCLE_PROPERTIES_H
#define MARVEL_ORIGINAL_PLAYER_LIFECYCLE_PROPERTIES_H
#include "marvel_original_player_jump_ctor.h"
#include "marvel_original_combat_ring_reset.h"
typedef struct MOPlayerBaseSave MOPlayerBaseSave;
typedef struct MOPlayerGameSave MOPlayerGameSave;
typedef struct {MOJumpActor*actor;uint64_t source_visit;} MOPlayerLifecyclePropertyCall;
typedef enum {MO_PLAYER_LEAVING_GAME=0x12cd,MO_PLAYER_FINISH_CELEBRATION=0x127a,MO_PLAYER_SHOULD_CELEBRATE=0x128a} MOPlayerLifecycleBoolField;
typedef struct {
 void*ctx;
 bool (*owns_body)(void*,const MOPlayerLifecyclePropertyCall*,unsigned);
 bool (*read_bool_field)(void*,MOJumpActor*,MOPlayerLifecycleBoolField,bool*);
 bool (*write_bool_field)(void*,MOJumpActor*,MOPlayerLifecycleBoolField,bool);
 bool (*read_player_info_field)(void*,MOJumpActor*,MOJumpPlayerInfo**);
 bool (*read_player_index_field)(void*,MOJumpActor*,uint8_t*);
 bool (*write_player_index_field)(void*,MOJumpActor*,uint8_t);
 bool (*read_combat_ring_field)(void*,MOJumpActor*,MOCombatRing**);
 bool (*write_combat_ring_field)(void*,MOJumpActor*,MOCombatRing*);
 bool (*base_player_info_get_save)(void*,MOJumpPlayerInfo*,MOPlayerBaseSave**);
 bool (*cast_save_game)(void*,MOPlayerBaseSave*,MOPlayerGameSave**);
} MOOriginalPlayerLifecyclePropertyOps;
#define DECL(name,type) \
 bool mo_original_player_get_##name(const MOOriginalPlayerLifecyclePropertyOps*,const MOPlayerLifecyclePropertyCall*,type*); \
 bool mo_original_player_set_##name(const MOOriginalPlayerLifecyclePropertyOps*,const MOPlayerLifecyclePropertyCall*,type)
DECL(is_leaving_game,bool);
DECL(finish_celebration,bool);
DECL(player_index,uint8_t);
DECL(combat_ring,MOCombatRing*);
#undef DECL
bool mo_original_player_get_player_info(const MOOriginalPlayerLifecyclePropertyOps*,const MOPlayerLifecyclePropertyCall*,MOJumpPlayerInfo**);
bool mo_original_iplayer_get_player_info(const MOOriginalPlayerLifecyclePropertyOps*,const MOPlayerLifecyclePropertyCall*,MOJumpPlayerInfo**);
bool mo_original_player_get_current_save(const MOOriginalPlayerLifecyclePropertyOps*,const MOPlayerLifecyclePropertyCall*,MOPlayerGameSave**);
#endif
