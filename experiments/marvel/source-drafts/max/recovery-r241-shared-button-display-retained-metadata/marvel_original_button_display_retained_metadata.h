#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_RETAINED_METADATA_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_RETAINED_METADATA_H
#include "marvel_original_button_display_style.h"

/* Original direct logical metadata properties, actual retained
 * typed refs/values. No renderer, resource or controller/input. */
typedef enum MarvelOriginalButtonDisplayRefField {
    MARVEL_BUTTON_DISPLAY_BACKGROUND_CONTROL,
    MARVEL_BUTTON_DISPLAY_ICONS_ANIMATOR,
    MARVEL_BUTTON_DISPLAY_FONT_ID
} MarvelOriginalButtonDisplayRefField;
typedef enum MarvelOriginalButtonDisplayVecField {
    MARVEL_BUTTON_DISPLAY_START_POS_READ,
    MARVEL_BUTTON_DISPLAY_SIZE_READ,
    MARVEL_BUTTON_DISPLAY_ORIGIN_READ,
    MARVEL_BUTTON_DISPLAY_SHADOW_OFFSET
} MarvelOriginalButtonDisplayVecField;
typedef enum MarvelOriginalButtonDisplayPointField {
    MARVEL_BUTTON_DISPLAY_BACKGROUND_POSITION_OFFSET,
    MARVEL_BUTTON_DISPLAY_BACKGROUND_SIZE_OFFSET
} MarvelOriginalButtonDisplayPointField;
typedef struct MarvelOriginalButtonDisplayPoint {int32_t x,y;} MarvelOriginalButtonDisplayPoint;
typedef enum MarvelOriginalButtonDisplayBoolField {
    MARVEL_BUTTON_DISPLAY_CENTERED,
    MARVEL_BUTTON_DISPLAY_HIDE_ACCEPT,
    MARVEL_BUTTON_DISPLAY_HIDE_CANCEL
} MarvelOriginalButtonDisplayBoolField;
typedef enum MarvelOriginalButtonDisplayDirectColorField {
    MARVEL_BUTTON_DISPLAY_BUTTON_COLOR,
    MARVEL_BUTTON_DISPLAY_HOVER_COLOR,
    MARVEL_BUTTON_DISPLAY_FLASH_COLOR
} MarvelOriginalButtonDisplayDirectColorField;
typedef struct MarvelOriginalButtonDisplayRetainedOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*read_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayRefField,MarvelOriginalAnimatorRef *);
    bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayRefField,MarvelOriginalAnimatorRef);
    bool (*read_vec)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayVecField,MarvelOriginalButtonStyleVec2 *);
    bool (*store_shadow_offset)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
    bool (*read_point)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayPointField,MarvelOriginalButtonDisplayPoint *);
    bool (*store_point)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayPointField,MarvelOriginalButtonDisplayPoint);
    bool (*read_bool)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayBoolField,bool *);
    bool (*store_bool)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayBoolField,bool);
    bool (*read_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayDirectColorField,MarvelOriginalButtonStyleColor *);
    bool (*store_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayDirectColorField,MarvelOriginalButtonStyleColor);
    bool (*read_render_priority)(void *,const MarvelOriginalAnimatedObjectCall *,float *);
    bool (*store_render_priority)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*store_layout_dirty)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelOriginalButtonDisplayRetainedOps;
bool marvel_original_button_display_get_retained_ref(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayRefField,MarvelOriginalAnimatorRef *);
bool marvel_original_button_display_set_retained_ref(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayRefField,MarvelOriginalAnimatorRef);
bool marvel_original_button_display_get_retained_vec(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayVecField,MarvelOriginalButtonStyleVec2 *);
bool marvel_original_button_display_set_shadow_offset(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
bool marvel_original_button_display_get_retained_point(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayPointField,MarvelOriginalButtonDisplayPoint *);
bool marvel_original_button_display_set_retained_point(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayPointField,MarvelOriginalButtonDisplayPoint);
bool marvel_original_button_display_get_retained_bool(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayBoolField,bool *);
bool marvel_original_button_display_set_retained_bool(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayBoolField,bool);
bool marvel_original_button_display_get_direct_color(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayDirectColorField,MarvelOriginalButtonStyleColor *);
bool marvel_original_button_display_set_direct_color(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayDirectColorField,MarvelOriginalButtonStyleColor);
bool marvel_original_button_display_get_render_priority(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,float *);
bool marvel_original_button_display_set_render_priority(const MarvelOriginalButtonDisplayRetainedOps *,const MarvelOriginalAnimatedObjectCall *,float);
#endif
