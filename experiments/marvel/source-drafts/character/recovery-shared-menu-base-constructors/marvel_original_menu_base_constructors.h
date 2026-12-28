#ifndef MARVEL_ORIGINAL_MENU_BASE_CONSTRUCTORS_H
#define MARVEL_ORIGINAL_MENU_BASE_CONSTRUCTORS_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_geometry.h"
typedef enum MarvelMenuCtorListKind {MARVEL_MENU_CTOR_OBJECT_LIST,MARVEL_MENU_CTOR_DEPENDENCIES_LIST} MarvelMenuCtorListKind;
typedef struct MarvelMenuBaseConstructorOps {
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*new_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelMenuCtorListKind,MarvelOriginalAnimatorRef *);
 bool (*store_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelMenuCtorListKind,MarvelOriginalAnimatorRef);
 bool (*store_visible)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
 bool (*vector2_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalVector2 *);
 bool (*store_render_offset)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalVector2);
 bool (*interned_empty)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*store_submenu_path)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
 bool (*menu_object_ctor_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
 bool (*game_object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*system_object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
} MarvelMenuBaseConstructorOps;
bool marvel_original_game_menu_ctor_prefix(const MarvelMenuBaseConstructorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_game_menu_ctor(const MarvelMenuBaseConstructorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_menu_object_ctor_prefix(const MarvelMenuBaseConstructorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_menu_object_ctor(const MarvelMenuBaseConstructorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_group_control_ctor(const MarvelMenuBaseConstructorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_submenu_control_ctor(const MarvelMenuBaseConstructorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
