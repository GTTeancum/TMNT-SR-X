#ifndef MARVEL_ORIGINAL_MENU_OBJECT_PROPERTIES_H
#define MARVEL_ORIGINAL_MENU_OBJECT_PROPERTIES_H
#include "marvel_original_frontend_retained_metadata.h"
#include "marvel_original_geometry.h"
typedef struct MarvelMenuObjectPropertyOps {
 const MarvelMenuObjectMetadataOps *menu;
 const MarvelFrontendRetainedOps *frontend;
 bool (*bool_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool *);
 bool (*ref_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef *);
 bool (*owns_game_object)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*position_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalVector3 *);
 bool (*position_visit)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool,unsigned *,MarvelOriginalAnimatedObjectCall *);
 bool (*panel_position_visit)(void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef,unsigned *,MarvelOriginalAnimatedObjectCall *);
 bool (*vector3_zero)(void *,const MarvelSelectionPanelCall *,MarvelOriginalVector3 *);
} MarvelMenuObjectPropertyOps;
bool marvel_original_menu_object_bool_property(const MarvelMenuObjectPropertyOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool *);
bool marvel_original_menu_object_ref_property(const MarvelMenuObjectPropertyOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef *);
bool marvel_original_game_object_get_position(const MarvelMenuObjectPropertyOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalVector3 *);
bool marvel_original_menu_object_get_position(const MarvelMenuObjectPropertyOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalVector3 *);
bool marvel_original_selection_panel_get_position(const MarvelMenuObjectPropertyOps *,void *,const MarvelSelectionPanelCall *,MarvelOriginalVector3 *);
#endif
