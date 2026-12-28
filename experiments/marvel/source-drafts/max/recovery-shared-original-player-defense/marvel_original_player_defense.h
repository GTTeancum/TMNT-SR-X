#ifndef MARVEL_ORIGINAL_PLAYER_DEFENSE_H
#define MARVEL_ORIGINAL_PLAYER_DEFENSE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelDefensePlayer MarvelDefensePlayer;
typedef struct MarvelDefenseReference MarvelDefenseReference;
typedef enum {MARVEL_DEFENSE_UNAVAILABLE=-1,MARVEL_DEFENSE_FALSE=0,MARVEL_DEFENSE_TRUE=1} MarvelDefenseResult;
typedef enum {
 MARVEL_DEFENSE_CAPTAIN_HAS_SHIELD=9367,MARVEL_DEFENSE_CAPTAIN_CAN=9381,MARVEL_DEFENSE_PLAYER_SHOULD=9634, MARVEL_DEFENSE_PLAYER_CAN=9635,MARVEL_DEFENSE_PLAYER_BACK_BUFFER=9648
} MarvelDefenseMethod;
typedef struct {
 bool(*qualify)(void*,MarvelDefensePlayer*,MarvelDefenseMethod);
 bool(*has_authority)(void*,MarvelDefensePlayer*,bool*);
 bool(*is_ko)(void*,MarvelDefensePlayer*,bool*);
 bool(*room_exit)(void*,MarvelDefensePlayer*,const MarvelDefenseReference**);
 bool(*virtual_has_control)(void*,MarvelDefensePlayer*,bool*);
 bool(*virtual_is_on_ground)(void*,MarvelDefensePlayer*,bool*);
 bool(*grab_target)(void*,MarvelDefensePlayer*,const MarvelDefenseReference**);
 bool(*resolve_virtual_can)(void*,MarvelDefensePlayer*,MarvelDefenseMethod*);
 bool(*shield_projectile)(void*,MarvelDefensePlayer*,const MarvelDefenseReference**);
 bool(*fsm_is_in_state)(void*,MarvelDefensePlayer*,int32_t,bool*);
 bool(*read_buffer)(void*,MarvelDefensePlayer*,int32_t,float*);
 bool(*write_buffer)(void*,MarvelDefensePlayer*,int32_t,float);
} MarvelDefenseOps;
MarvelDefenseResult marvel_original_captain_has_shield(const MarvelDefenseOps*,void*,MarvelDefensePlayer*);
MarvelDefenseResult marvel_original_captain_can_defend(const MarvelDefenseOps*,void*,MarvelDefensePlayer*);
MarvelDefenseResult marvel_original_player_can_defend(const MarvelDefenseOps*,void*,MarvelDefensePlayer*);
MarvelDefenseResult marvel_original_player_should_defend(const MarvelDefenseOps*,void*,MarvelDefensePlayer*);
MarvelDefenseResult marvel_original_player_back_buffer_active(const MarvelDefenseOps*,void*,MarvelDefensePlayer*,int32_t,bool);
/* Actual retained source ownership is mandatory. Unavailable never means original
 * false. Failed write may have effects; no retry of incomplete source occurrence. */
#endif
