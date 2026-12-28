#ifndef MARVEL_ORIGINAL_TINTED_FLASH_EFFECT_LIFECYCLE_H
#define MARVEL_ORIGINAL_TINTED_FLASH_EFFECT_LIFECYCLE_H
#include "marvel_original_character_component_lifecycle.h"
typedef enum MarvelTintedFlashKind { MARVEL_TINTED_FLASH_INDEXED,MARVEL_TINTED_FLASH_STANDARD } MarvelTintedFlashKind;
typedef struct MarvelOriginalTintedFlashCall { MarvelOriginalAnimatorRef fx;uint64_t source_visit;MarvelTintedFlashKind kind; } MarvelOriginalTintedFlashCall;
typedef enum MarvelTintedFlashEffectMethod { MARVEL_TINTED_FLASH_INDEXED_CTOR=17903,MARVEL_TINTED_FLASH_STANDARD_CTOR=17943,MARVEL_TINTED_FLASH_GENERIC_CTOR=17977,MARVEL_TINTED_FLASH_EFFECT_INIT=17995,MARVEL_TINTED_FLASH_EFFECT_UNINIT=17996,MARVEL_TINTED_FLASH_EFFECT_RESET=17997,MARVEL_TINTED_FLASH_EFFECT_STOP=18000 } MarvelTintedFlashEffectMethod;
typedef struct MarvelTintedFlashEffectOps {
 bool (*owns_body)(void *,const MarvelOriginalTintedFlashCall *,MarvelTintedFlashEffectMethod);
 bool (*generic_visit)(void *,const MarvelOriginalTintedFlashCall *,MarvelTintedFlashEffectMethod,MarvelOriginalTintedFlashCall *);
 bool (*object_ctor)(void *,const MarvelOriginalTintedFlashCall *);
 bool (*context_singleton)(void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef *);
 bool (*editor_mode)(void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef,bool *);
 bool (*store_shader)(void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef);
 bool (*shader_field)(void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef *);
 bool (*create_shader_data)(void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
 bool (*store_typed_shader_data)(void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef);
 bool (*initobj_shader)(void *,const MarvelOriginalTintedFlashCall *);
 bool (*initobj_shader_data)(void *,const MarvelOriginalTintedFlashCall *);
 bool (*set_interruptible)(void *,const MarvelOriginalTintedFlashCall *,bool);
 bool (*store_active)(void *,const MarvelOriginalTintedFlashCall *,bool);
 bool (*store_animation)(void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef);
 bool (*initobj_nullable_color)(void *,const MarvelOriginalTintedFlashCall *);
 bool (*store_timer)(void *,const MarvelOriginalTintedFlashCall *,float);
} MarvelTintedFlashEffectOps;
MarvelComponentStatus marvel_original_tinted_flash_effect_ctor(const MarvelTintedFlashEffectOps *,void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_tinted_flash_generic_ctor(const MarvelTintedFlashEffectOps *,void *,const MarvelOriginalTintedFlashCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_tinted_flash_effect_lifecycle(const MarvelTintedFlashEffectOps *,void *,const MarvelOriginalTintedFlashCall *,MarvelTintedFlashEffectMethod);
#endif
