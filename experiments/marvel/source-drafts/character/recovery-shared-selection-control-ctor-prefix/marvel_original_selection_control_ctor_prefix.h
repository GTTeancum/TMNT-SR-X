#ifndef MARVEL_ORIGINAL_SELECTION_CONTROL_CTOR_PREFIX_H
#define MARVEL_ORIGINAL_SELECTION_CONTROL_CTOR_PREFIX_H
#include "marvel_original_animation_constructors.h"
#include "marvel_original_geometry.h"
typedef enum MarvelSelectionCtorAnimator {MARVEL_SELECTION_CURSOR_ANIMATOR,MARVEL_SELECTION_OFF_CURSOR_ANIMATOR,MARVEL_SELECTION_SCROLL_UP_ANIMATOR,MARVEL_SELECTION_SCROLL_DOWN_ANIMATOR} MarvelSelectionCtorAnimator;
typedef enum MarvelSelectionCtorVector {MARVEL_SELECTION_ARROW_UP_POS,MARVEL_SELECTION_ARROW_DOWN_POS,MARVEL_SELECTION_CURSOR_CHILD_OFFSET} MarvelSelectionCtorVector;
typedef enum MarvelSelectionCtorPath {MARVEL_SELECTION_SCROLL_ARROW_PATH,MARVEL_SELECTION_SCROLL_THUMB_PATH} MarvelSelectionCtorPath;
typedef enum MarvelSelectionCtorList {MARVEL_SELECTION_TEMP_INT_LIST,MARVEL_SELECTION_ITEM_LIST} MarvelSelectionCtorList;
typedef struct MarvelSelectionControlCtorPrefixOps {
 const MarvelOriginalAnimatorConstructorOps *animator;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*new_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorAnimator,MarvelOriginalAnimatorCall *);
 bool (*store_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorAnimator,MarvelOriginalAnimatorRef);
 bool (*vector_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorVector,MarvelOriginalVector2 *);
 bool (*store_vector)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorVector,MarvelOriginalVector2);
 bool (*interned_empty)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorPath,MarvelOriginalAnimatorRef *);
 bool (*store_path)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorPath,MarvelOriginalAnimatorRef);
 bool (*new_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorList,MarvelOriginalAnimatorRef *);
 bool (*store_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelSelectionCtorList,MarvelOriginalAnimatorRef);
 bool (*store_offset_list)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
 bool (*store_ready)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelSelectionControlCtorPrefixOps;
bool marvel_original_selection_control_ctor_prefix(const MarvelSelectionControlCtorPrefixOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
