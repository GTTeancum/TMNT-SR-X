#ifndef MARVEL_ORIGINAL_SELECTION_CONTROL_CTOR_TAIL_H
#define MARVEL_ORIGINAL_SELECTION_CONTROL_CTOR_TAIL_H
#include "marvel_original_selection_control_ctor_prefix.h"
#include "marvel_original_indexed_id_ctor_entry.h"
typedef enum MarvelSelectionCtorAnimId {MARVEL_SELECTION_CURSOR_ID,MARVEL_SELECTION_OFF_CURSOR_ID,MARVEL_SELECTION_SCROLL_UP_ID,MARVEL_SELECTION_SCROLL_DOWN_ID} MarvelSelectionCtorAnimId;
typedef enum MarvelSelectionCtorFlag {MARVEL_SELECTION_CURSOR_DRAWN_OVER,MARVEL_SELECTION_SHOW_SELECTION,MARVEL_SELECTION_CAN_LOOP,MARVEL_SELECTION_PLAY_CONFIRM} MarvelSelectionCtorFlag;
typedef enum MarvelSelectionCtorOffset {MARVEL_SELECTION_OFFSET,MARVEL_SELECTION_CURSOR_OFFSET,MARVEL_SELECTION_OFF_CURSOR_OFFSET,MARVEL_SELECTION_ARROW_OFFSET} MarvelSelectionCtorOffset;
typedef enum MarvelSelectionCtorSound {MARVEL_SELECTION_MOVE_SOUND,MARVEL_SELECTION_CONFIRM_SOUND} MarvelSelectionCtorSound;
typedef struct MarvelSelectionControlCtorTailOps {
 const MarvelSelectionControlCtorPrefixOps *prefix;
 const MarvelOriginalAnimationIDConstructorOps *animation_id;
 const MarvelOriginalIndexedCtorEntryOps *indexed;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*completed_prefix)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*interned_empty)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorAnimId,MarvelOriginalAnimationIDRef *);
 bool (*new_animation_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorAnimId,MarvelOriginalAnimationIDCall *);
 bool (*owns_new_animation_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorAnimId,const MarvelOriginalAnimationIDCall *);
 bool (*store_animation_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorAnimId,MarvelOriginalAnimationIDRef);
 bool (*store_flag)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorFlag,bool);
 bool (*vector_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorOffset,float,float,MarvelOriginalVector2 *);
 bool (*store_offset)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorOffset,MarvelOriginalVector2);
 bool (*new_sound_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorSound,MarvelOriginalRepresentativeRef *);
 bool (*owns_new_sound_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorSound,MarvelOriginalRepresentativeRef);
 bool (*store_sound_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorSound,MarvelOriginalRepresentativeRef);
} MarvelSelectionControlCtorTailOps;
bool marvel_original_selection_control_ctor_tail(const MarvelSelectionControlCtorTailOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_selection_control_ctor_prebase(const MarvelSelectionControlCtorTailOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
