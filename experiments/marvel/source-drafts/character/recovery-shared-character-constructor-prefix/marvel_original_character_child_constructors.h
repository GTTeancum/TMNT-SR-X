#ifndef MARVEL_ORIGINAL_CHARACTER_CHILD_CONSTRUCTORS_H
#define MARVEL_ORIGINAL_CHARACTER_CHILD_CONSTRUCTORS_H
#include "marvel_original_character_combat_service_setup.h"
#include "marvel_original_character_shadow_lifecycle.h"
#include "marvel_original_animation_constructors.h"
typedef struct MarvelHealthStatCtorCall {MarvelDamageStateHealthStat *health;uint64_t source_visit;} MarvelHealthStatCtorCall;
typedef enum MarvelCombatServiceCtorMethod {MARVEL_PUSHBACK_CTOR=20218,MARVEL_SHAKABLE_CTOR=20233} MarvelCombatServiceCtorMethod;
typedef struct MarvelCharacterChildCtorOps {
 bool (*owns_health_ctor)(void *,const MarvelHealthStatCtorCall *);
 bool (*health_hp)(void *,const MarvelHealthStatCtorCall *,int32_t);
 bool (*health_max_hp)(void *,const MarvelHealthStatCtorCall *,int32_t);
 bool (*health_object_ctor)(void *,const MarvelHealthStatCtorCall *);
 bool (*owns_taker_ctor)(void *,const MarvelDamageTakerSetupCall *);
 bool (*reserve_health)(void *,const MarvelDamageTakerSetupCall *,MarvelHealthStatCtorCall *);
 bool (*store_health)(void *,const MarvelDamageTakerSetupCall *,MarvelDamageStateHealthStat *);
 bool (*taker_bool_field)(void *,const MarvelDamageTakerSetupCall *,unsigned,bool);
 bool (*taker_object_ctor)(void *,const MarvelDamageTakerSetupCall *);
 bool (*owns_freezable_ctor)(void *,const MarvelFreezableSetupCall *);
 bool (*freezable_object_ctor)(void *,const MarvelFreezableSetupCall *);
 bool (*owns_service_ctor)(void *,const MarvelCombatServiceCall *,MarvelCombatServiceCtorMethod);
 bool (*pushback_vector_zero)(void *,const MarvelCombatServiceCall *,unsigned);
 bool (*pushback_speed_factor)(void *,const MarvelCombatServiceCall *,float);
 bool (*service_object_ctor)(void *,const MarvelCombatServiceCall *,MarvelCombatServiceCtorMethod);
 bool (*pushback_set_bool)(void *,const MarvelCombatServiceCall *,unsigned,bool);
} MarvelCharacterChildCtorOps;
MarvelComponentStatus marvel_original_health_stat_ctor(const MarvelCharacterChildCtorOps *,void *,const MarvelHealthStatCtorCall *);
MarvelComponentStatus marvel_original_damage_taker_ctor(const MarvelCharacterChildCtorOps *,void *,const MarvelDamageTakerSetupCall *);
MarvelComponentStatus marvel_original_freezable_ctor(const MarvelCharacterChildCtorOps *,void *,const MarvelFreezableSetupCall *);
MarvelComponentStatus marvel_original_combat_service_ctor(const MarvelCharacterChildCtorOps *,void *,const MarvelCombatServiceCall *,MarvelCombatServiceCtorMethod);
typedef struct MarvelShadowCtorOps {
 const MarvelOriginalAnimationIDConstructorOps *id;
 bool (*owns_ctor)(void *,const MarvelOriginalShadowCall *);
 bool (*store_silhouette_scale_zero)(void *,const MarvelOriginalShadowCall *);
 bool (*store_visible)(void *,const MarvelOriginalShadowCall *,bool);
 bool (*medium_literal)(void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimationIDRef *);
 bool (*reserve_blob_id)(void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimationIDCall *);
 bool (*store_blob_id)(void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimationIDRef);
 bool (*object_ctor)(void *,const MarvelOriginalShadowCall *);
} MarvelShadowCtorOps;
MarvelComponentStatus marvel_original_shadow_renderer_ctor(const MarvelShadowCtorOps *,void *,const MarvelOriginalShadowCall *);
#endif
