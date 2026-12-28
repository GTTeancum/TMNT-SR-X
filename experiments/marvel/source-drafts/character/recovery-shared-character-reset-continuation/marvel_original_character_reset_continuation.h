#ifndef MARVEL_ORIGINAL_CHARACTER_RESET_CONTINUATION_H
#define MARVEL_ORIGINAL_CHARACTER_RESET_CONTINUATION_H
#include "marvel_original_overlay_lifecycle.h"
#include "marvel_original_status_list.h"
typedef struct MarvelTintedOverlayResetOps {
 const MarvelOverlayLifecycleOps *overlay;
 bool (*owns_body)(void *,const MarvelOriginalComponentCall *);
 bool (*base_reset_visit)(void *,const MarvelOriginalComponentCall *,MarvelOriginalComponentCall *);
 bool (*context_manager_singleton)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
 bool (*editor_mode)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef,bool *);
 bool (*tinted_flash_field)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
 bool (*virtual_flash_reset)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef);
} MarvelTintedOverlayResetOps;
MarvelComponentStatus marvel_original_tinted_overlay_reset(const MarvelTintedOverlayResetOps *,void *,const MarvelOriginalComponentCall *);
typedef enum MarvelCharacterResetContinuationResult {
 MARVEL_CHAR_RESET_NOT_STARTED,MARVEL_CHAR_RESET_INCOMPLETE,MARVEL_CHAR_RESET_SOURCE_RETURN,MARVEL_CHAR_RESET_TAIL_READY
} MarvelCharacterResetContinuationResult;
typedef struct MarvelCharacterResetContinuationOps {
 const MarvelStatusListOps *status;
 const MarvelTintedOverlayResetOps *tinted;
 bool (*owns_continuation)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*clear_nullable_camera_collision)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*status_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalStatusList **);
 bool (*trail_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*trail_reset_2351)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
 bool (*initialized)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
 bool (*overlay_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*equipment_overlay_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*component_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,unsigned *,MarvelOriginalComponentCall *);
 bool (*set_equipment_vulnerable)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
 bool (*set_can_currently_be_frozen)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelCharacterResetContinuationOps;
MarvelCharacterResetContinuationResult marvel_original_character_reset_continuation(const MarvelCharacterResetContinuationOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
