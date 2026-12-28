#ifndef MARVEL_ORIGINAL_CHARACTER_CTOR_DEPENDENCIES_H
#define MARVEL_ORIGINAL_CHARACTER_CTOR_DEPENDENCIES_H
#include "marvel_original_player_constructor_postbase.h"
#include "marvel_original_actor_fsm_constructor.h"
#include "marvel_original_status_list.h"
#include "marvel_original_character_component_lifecycle.h"
typedef struct MarvelCharacterMinHPOps {
 const MarvelOriginalCharacterCtorSetterOps *common;
 bool (*resolve_health_min_hp_method)(void *,const MarvelDamageStateHealthStat *,unsigned *);
 bool (*store_min_hp)(void *,const MarvelDamageStateHealthStat *,int32_t);
 bool (*player_health_stat_set_min_hp)(void *,const MarvelDamageStateHealthStat *,int32_t);
 bool (*store_taker_bool)(void *,MarvelDamageStateTaker *,unsigned,bool);
} MarvelCharacterMinHPOps;
bool marvel_original_health_stat_set_min_hp(const MarvelCharacterMinHPOps *,const MarvelDamageStateHealthStat *,int32_t);
bool marvel_original_damage_taker_set_min_hp(const MarvelCharacterMinHPOps *,MarvelDamageStateTaker *,int32_t);
bool marvel_original_character_set_min_hp(const MarvelCharacterMinHPOps *,MarvelDamageStateActor *,int32_t);
bool marvel_original_damage_taker_set_ctor_flag(const MarvelCharacterMinHPOps *,MarvelDamageStateTaker *,unsigned,bool);
typedef struct MarvelOriginalActorCollisionBoxOps {
 const MarvelOriginalActorConstructorOps *actor;
 bool (*owns_body)(void *,const MarvelOriginalGameObjectCall *);
 bool (*store_collision_box)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalActorCollisionRect);
 bool (*context_singleton)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*editor_mode)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,bool *);
 bool (*create_body_visit)(void *,const MarvelOriginalGameObjectCall *,unsigned *,MarvelOriginalGameObjectCall *);
 bool (*set_collision_rect_13613)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalActorCollisionRect);
} MarvelOriginalActorCollisionBoxOps;
MarvelComponentStatus marvel_original_actor2d_set_collision_box(const MarvelOriginalActorCollisionBoxOps *,void *,const MarvelOriginalGameObjectCall *,MarvelOriginalActorCollisionRect);
typedef struct MarvelStatusListCtorCall {MarvelOriginalStatusList *list;uint64_t source_visit;} MarvelStatusListCtorCall;
typedef struct MarvelStatusListCtorOps {
 bool (*owns_body)(void *,const MarvelStatusListCtorCall *,unsigned);
 bool (*new_status_storage)(void *,const MarvelStatusListCtorCall *,MarvelOriginalAnimatorRef *);
 bool (*store_status_storage)(void *,const MarvelStatusListCtorCall *,MarvelOriginalAnimatorRef);
 bool (*object_ctor)(void *,const MarvelStatusListCtorCall *);
 bool (*owner_setter_visit)(void *,const MarvelStatusListCtorCall *,MarvelStatusListCtorCall *);
 bool (*store_owner)(void *,const MarvelStatusListCtorCall *,MarvelOriginalStatusOwner *);
} MarvelStatusListCtorOps;
MarvelStatusListResult marvel_original_status_list_set_owner(const MarvelStatusListCtorOps *,void *,const MarvelStatusListCtorCall *,MarvelOriginalStatusOwner *);
MarvelStatusListResult marvel_original_status_list_ctor(const MarvelStatusListCtorOps *,void *,const MarvelStatusListCtorCall *,MarvelOriginalStatusOwner *);
#endif
