#ifndef MARVEL_ORIGINAL_TINTED_OVERLAY_LIFECYCLE_H
#define MARVEL_ORIGINAL_TINTED_OVERLAY_LIFECYCLE_H
#include "marvel_original_character_reset_continuation.h"
typedef struct MarvelIndexedShaderQueryOps {
 bool (*owns_body)(void *,const MarvelOriginalAnimationMetadataCall *);
 bool (*indexed_shader_data_field)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef *);
} MarvelIndexedShaderQueryOps;
bool marvel_original_animator_data_has_indexed_shader(const MarvelIndexedShaderQueryOps *,void *,const MarvelOriginalAnimationMetadataCall *,bool *);
typedef enum MarvelTintedOverlayMethod { MARVEL_TINTED_OVERLAY_INIT=1273,MARVEL_TINTED_OVERLAY_UNINIT=1274 } MarvelTintedOverlayMethod;
typedef struct MarvelTintedOverlayLifecycleOps {
 const MarvelTintedOverlayResetOps *common;
 const MarvelIndexedShaderQueryOps *indexed;
 bool (*owns_body)(void *,const MarvelOriginalComponentCall *,MarvelTintedOverlayMethod);
 bool (*base_lifecycle_visit)(void *,const MarvelOriginalComponentCall *,MarvelOverlayLifecycleMethod,MarvelOriginalComponentCall *);
 bool (*data_has_indexed_visit)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimationMetadataCall *);
 bool (*game_context_singleton)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
 bool (*shader_getter)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorRef *);
 bool (*construct_flash)(void *,const MarvelOriginalComponentCall *,unsigned,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
 bool (*store_tinted_flash_field)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef);
 bool (*virtual_flash_lifecycle)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef,unsigned);
} MarvelTintedOverlayLifecycleOps;
MarvelComponentStatus marvel_original_tinted_overlay_lifecycle(const MarvelTintedOverlayLifecycleOps *,void *,const MarvelOriginalComponentCall *,MarvelTintedOverlayMethod);
#endif
