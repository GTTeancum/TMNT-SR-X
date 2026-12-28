#ifndef MARVEL_ORIGINAL_SELECTION_CONTROL_METADATA_H
#define MARVEL_ORIGINAL_SELECTION_CONTROL_METADATA_H
#include "marvel_original_menu_object_properties.h"
#include "marvel_original_animator_setters.h"
typedef struct MarvelSelectionControlMetadataOps {
 const MarvelMenuObjectPropertyOps *menu;
 const MarvelOriginalAnimatorSetterOps *animator;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*bool_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool *);
 bool (*int_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,int32_t *);
 bool (*ref_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef *);
 bool (*menu_focus_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
 bool (*scroll_animator_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*scroll_animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned *,MarvelOriginalAnimatorCall *);
} MarvelSelectionControlMetadataOps;
bool marvel_original_selection_control_get_bool(const MarvelSelectionControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool *);
bool marvel_original_selection_control_get_int(const MarvelSelectionControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,int32_t *);
bool marvel_original_selection_control_get_ref(const MarvelSelectionControlMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef *);
#endif
