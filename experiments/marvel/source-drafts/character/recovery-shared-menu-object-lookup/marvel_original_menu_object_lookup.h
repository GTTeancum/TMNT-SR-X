#ifndef MARVEL_ORIGINAL_MENU_OBJECT_LOOKUP_H
#define MARVEL_ORIGINAL_MENU_OBJECT_LOOKUP_H
#include "marvel_original_animator_play_request.h"
typedef struct MarvelMenuLookupOps {
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*ref_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef *);
 bool (*bool_field)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool *);
 bool (*submenu_menu_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*child_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,bool,unsigned *,MarvelOriginalAnimatedObjectCall *);
 bool (*get_enumerator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool,MarvelOriginalAnimatorRef *);
 bool (*move_next)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
 bool (*current)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
 bool (*dispose)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
 bool (*string_equal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool *);
 bool (*cast_menu_object)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
} MarvelMenuLookupOps;
bool marvel_original_menu_lookup_get_ref(const MarvelMenuLookupOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef *);
bool marvel_original_game_menu_get_just_switched_focus(const MarvelMenuLookupOps *,void *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_game_object_get_child_object(const MarvelMenuLookupOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
bool marvel_original_game_object_get_child_object_from(const MarvelMenuLookupOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
bool marvel_original_game_menu_get_object_by_name(const MarvelMenuLookupOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
bool marvel_original_submenu_get_object_by_name(const MarvelMenuLookupOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
#endif
