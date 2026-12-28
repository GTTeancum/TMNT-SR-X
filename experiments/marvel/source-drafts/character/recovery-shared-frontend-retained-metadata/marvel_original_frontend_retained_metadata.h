#ifndef MARVEL_ORIGINAL_FRONTEND_RETAINED_METADATA_H
#define MARVEL_ORIGINAL_FRONTEND_RETAINED_METADATA_H
#include "marvel_original_character_selection_queries.h"
#include "marvel_original_animator_play_request.h"
typedef struct MarvelMenuObjectMetadataOps {
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*visible_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
 bool (*parent_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*parent_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned *,MarvelOriginalAnimatedObjectCall *);
 bool (*animator_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
} MarvelMenuObjectMetadataOps;
bool marvel_original_menu_object_get_visible(const MarvelMenuObjectMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_menu_object_get_parent(const MarvelMenuObjectMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_animated_object_control_get_animator(const MarvelMenuObjectMetadataOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
typedef struct MarvelFrontendRetainedOps {
 const MarvelMenuObjectMetadataOps *menu;
 bool (*owns_panel)(void *,const MarvelSelectionPanelCall *,unsigned);
 bool (*panel_bool_field)(void *,const MarvelSelectionPanelCall *,unsigned,bool *);
 bool (*panel_field)(void *,const MarvelSelectionPanelCall *,unsigned,MarvelOriginalAnimatorRef *);
 bool (*control_visit)(void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatedObjectCall *);
 bool (*owns_container)(void *,const MarvelSelectionContainerCall *,unsigned);
 bool (*panels_field)(void *,const MarvelSelectionContainerCall *,MarvelOriginalAnimatorRef *);
 bool (*max_players_field)(void *,const MarvelSelectionContainerCall *,int32_t *);
 bool (*owns_character_select)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*modifiers_changed_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
} MarvelFrontendRetainedOps;
bool marvel_original_selection_panel_metadata_bool(const MarvelFrontendRetainedOps *,void *,const MarvelSelectionPanelCall *,unsigned,bool *);
bool marvel_original_selection_panel_get_animator(const MarvelFrontendRetainedOps *,void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_selection_container_get_panels(const MarvelFrontendRetainedOps *,void *,const MarvelSelectionContainerCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_selection_container_get_max_player_allowed(const MarvelFrontendRetainedOps *,void *,const MarvelSelectionContainerCall *,int32_t *);
bool marvel_original_character_select_get_modifiers_changed(const MarvelFrontendRetainedOps *,void *,const MarvelOriginalAnimatedObjectCall *,bool *);
#endif
