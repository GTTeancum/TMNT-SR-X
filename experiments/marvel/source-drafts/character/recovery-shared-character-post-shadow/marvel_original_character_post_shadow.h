#ifndef MARVEL_ORIGINAL_CHARACTER_POST_SHADOW_H
#define MARVEL_ORIGINAL_CHARACTER_POST_SHADOW_H
#include "marvel_original_tinted_overlay_lifecycle.h"
#include "marvel_original_actor2d_lifecycle.h"
typedef enum MarvelCharacterPostShadowPhase { MARVEL_CHARACTER_POST_SHADOW_INIT=5363,MARVEL_CHARACTER_POST_SHADOW_UNINIT=5364 } MarvelCharacterPostShadowPhase;
typedef enum MarvelCharacterPostShadowResult { MARVEL_POST_SHADOW_NOT_STARTED,MARVEL_POST_SHADOW_INCOMPLETE,MARVEL_POST_SHADOW_FOREACH_READY,MARVEL_POST_SHADOW_SOURCE_RETURN } MarvelCharacterPostShadowResult;
typedef struct MarvelCharacterPostShadowOps {
 const MarvelOriginalActor2dLifecycleOps *actor2d;
 const MarvelTintedOverlayLifecycleOps *tinted;
 const MarvelIndexedShaderQueryOps *indexed;
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterPostShadowPhase,unsigned,unsigned);
 bool (*context_manager)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*editor_mode)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
 bool (*trail_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*data_has_indexed_visit)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimationMetadataCall *);
 bool (*trail_init_2349)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool);
 bool (*trail_setup_2350)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
 bool (*flash_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*virtual_flash_lifecycle)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned);
 bool (*equipment_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*equipment_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,unsigned *,MarvelOriginalComponentCall *);
 bool (*fx_path_getter)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef *);
 bool (*string_is_null_or_empty)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
 bool (*pool_manager_singleton)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*add_pool_12987)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,int32_t,bool);
 bool (*set_grab_target_5384)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
 bool (*base_actor_uninit_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalGameObjectCall *);
} MarvelCharacterPostShadowOps;
MarvelCharacterPostShadowResult marvel_original_character_post_shadow(const MarvelCharacterPostShadowOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterPostShadowPhase);
#endif
