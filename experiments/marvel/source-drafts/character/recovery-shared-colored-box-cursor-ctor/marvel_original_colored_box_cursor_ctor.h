#ifndef MARVEL_ORIGINAL_COLORED_BOX_CURSOR_CTOR_H
#define MARVEL_ORIGINAL_COLORED_BOX_CURSOR_CTOR_H
#include "marvel_original_menu_base_constructors.h"
#include "marvel_original_player_init_flash_definitions.h"
typedef enum MarvelBoxColorField {MARVEL_BOX_COLOR,MARVEL_BOX_OUTLINE_COLOR} MarvelBoxColorField;
typedef struct MarvelColoredBoxCursorOps {
 const MarvelMenuBaseConstructorOps *menu;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*color_literal)(void *,const MarvelOriginalAnimatedObjectCall *,bool,MarvelOriginalPlayerFlashColor *);
 bool (*store_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelBoxColorField,MarvelOriginalPlayerFlashColor);
 bool (*rectangle_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,int32_t,int32_t,int32_t,MarvelOriginalRectangle *);
 bool (*store_dimensions)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRectangle);
 bool (*store_do_render)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
 bool (*colored_box_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
 bool (*color_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelBoxColorField,MarvelOriginalPlayerFlashColor *);
 bool (*dimensions_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRectangle *);
 bool (*blink_time_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool,float *);
 bool (*offset_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalVector2 *);
} MarvelColoredBoxCursorOps;
bool marvel_original_colored_box_ctor_prefix(const MarvelColoredBoxCursorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_colored_box_ctor(const MarvelColoredBoxCursorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_cursor_control_ctor(const MarvelColoredBoxCursorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_colored_box_get_color(const MarvelColoredBoxCursorOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalPlayerFlashColor *);
bool marvel_original_colored_box_get_dimensions(const MarvelColoredBoxCursorOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRectangle *);
bool marvel_original_cursor_control_get_blink_time(const MarvelColoredBoxCursorOps *,void *,const MarvelOriginalAnimatedObjectCall *,unsigned,float *);
bool marvel_original_cursor_control_get_offset(const MarvelColoredBoxCursorOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalVector2 *);
#endif
