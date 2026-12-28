#ifndef MARVEL_ORIGINAL_CHARACTER_SHADOW_LIFECYCLE_H
#define MARVEL_ORIGINAL_CHARACTER_SHADOW_LIFECYCLE_H
#include "marvel_original_character_component_lifecycle.h"
#include "marvel_original_animation_metadata_init.h"
typedef struct MarvelOriginalShadowCall {MarvelOriginalAnimatorRef shadow;uint64_t source_visit;} MarvelOriginalShadowCall;
typedef enum MarvelShadowMethod { MARVEL_SHADOW_SET_TYPE=2358,MARVEL_SHADOW_SET_SOURCE=2361,MARVEL_SHADOW_GET_VISIBLE=2374,MARVEL_SHADOW_SET_VISIBLE=2375,MARVEL_SHADOW_INIT=2381,MARVEL_SHADOW_SETUP_TYPE=2382,MARVEL_SHADOW_UNINIT=2383,MARVEL_SHADOW_RESET=2384 } MarvelShadowMethod;
typedef struct MarvelShadowLifecycleOps {
 const MarvelOriginalAnimatorInitOps *animator;
 bool (*owns_body)(void *,const MarvelOriginalShadowCall *,MarvelShadowMethod);
 bool (*store_type)(void *,const MarvelOriginalShadowCall *,int32_t);
 bool (*store_source)(void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimatorRef);
 bool (*visible_field)(void *,const MarvelOriginalShadowCall *,bool *);
 bool (*store_visible)(void *,const MarvelOriginalShadowCall *,bool);
 bool (*store_animation_state)(void *,const MarvelOriginalShadowCall *,int32_t);
 bool (*set_override_animation_id_null)(void *,const MarvelOriginalShadowCall *);
 bool (*set_force_shadow_from_pit)(void *,const MarvelOriginalShadowCall *,bool);
 bool (*setup_type_visit)(void *,const MarvelOriginalShadowCall *,MarvelOriginalShadowCall *);
 bool (*setup_shadow_type_2382)(void *,const MarvelOriginalShadowCall *);
 bool (*blob_animator_field)(void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimatorRef *);
 bool (*blob_animator_uninit_visit)(void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorCall *);
 bool (*store_blob_animator)(void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimatorRef);
} MarvelShadowLifecycleOps;
MarvelComponentStatus marvel_original_shadow_set_type(const MarvelShadowLifecycleOps *,void *,const MarvelOriginalShadowCall *,int32_t);
MarvelComponentStatus marvel_original_shadow_set_source(const MarvelShadowLifecycleOps *,void *,const MarvelOriginalShadowCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_shadow_get_visible(const MarvelShadowLifecycleOps *,void *,const MarvelOriginalShadowCall *,bool *);
MarvelComponentStatus marvel_original_shadow_set_visible(const MarvelShadowLifecycleOps *,void *,const MarvelOriginalShadowCall *,bool);
MarvelComponentStatus marvel_original_shadow_lifecycle(const MarvelShadowLifecycleOps *,void *,const MarvelOriginalShadowCall *,MarvelShadowMethod);
typedef enum MarvelCharacterShadowPhase {MARVEL_CHARACTER_SHADOW_INIT=5363,MARVEL_CHARACTER_SHADOW_UNINIT=5364,MARVEL_CHARACTER_SHADOW_RESET=5379} MarvelCharacterShadowPhase;
typedef struct MarvelCharacterShadowOps {
 const MarvelShadowLifecycleOps *shadow;
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterShadowPhase,unsigned,unsigned);
 bool (*shadow_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool,MarvelOriginalAnimatorRef *);
 bool (*shadow_type)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
 bool (*shadow_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelShadowMethod,MarvelOriginalShadowCall *);
 bool (*character_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*equipment_overlay_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*equipment_animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalComponentCall *);
 bool (*equipment_animator)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
 bool (*has_shadow)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
 bool (*set_shadow_hidden_spawn_toggled)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelCharacterShadowOps;
MarvelComponentStatus marvel_original_character_shadow_lifecycle(const MarvelCharacterShadowOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterShadowPhase);
#endif
