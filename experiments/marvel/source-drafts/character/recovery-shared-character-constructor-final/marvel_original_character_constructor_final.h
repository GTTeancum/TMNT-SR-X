#ifndef MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_FINAL_H
#define MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_FINAL_H
#include "marvel_original_character_ctor_dependencies.h"
typedef enum MarvelCharacterConstructorFinalResult { MARVEL_CHARACTER_CTOR_NOT_STARTED,MARVEL_CHARACTER_CTOR_INCOMPLETE,MARVEL_CHARACTER_CTOR_SOURCE_RETURN } MarvelCharacterConstructorFinalResult;
typedef struct MarvelCharacterConstructorFinalOps {
 const MarvelOriginalActorConstructorOps *base;
 const MarvelOriginalActorCollisionBoxOps *collision;
 const MarvelCharacterMinHPOps *health;
 const MarvelStatusListCtorOps *status;
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned);
 bool (*completed_prebase)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*base_ctor_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalGameObjectCall *);
 bool (*completed_base_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalGameObjectCall *);
 bool (*collision_box_visit)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned *,MarvelOriginalGameObjectCall *);
 bool (*same_damage_actor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelDamageStateActor **);
 bool (*same_status_owner)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalStatusOwner **);
 bool (*reserve_status_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelStatusListCtorCall *);
 bool (*owns_new_status_list)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelStatusListCtorCall *);
 bool (*store_status_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalStatusList *);
 bool (*owns_source_return)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
} MarvelCharacterConstructorFinalOps;
MarvelCharacterConstructorFinalResult marvel_original_character_constructor_final(const MarvelCharacterConstructorFinalOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
