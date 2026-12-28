#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_STYLE_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_STYLE_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_player_init_flash_definitions.h" /* shared typed Color value */

/* Original ButtonDisplayStyle and ButtonDisplay typed metadata. No actual
 * font resource, draw, input, menu activation or save. */
typedef MarvelOriginalPlayerFlashColor MarvelOriginalButtonStyleColor;
typedef struct MarvelOriginalButtonStyleVec2 {float x,y;} MarvelOriginalButtonStyleVec2;
typedef enum MarvelOriginalButtonStyleColorField {
    MARVEL_BUTTON_STYLE_TEXT,MARVEL_BUTTON_STYLE_OUTLINE,MARVEL_BUTTON_STYLE_GRADIENT,MARVEL_BUTTON_STYLE_DROP_SHADOW
} MarvelOriginalButtonStyleColorField;
typedef enum MarvelOriginalButtonStyleColorLiteral {
    MARVEL_BUTTON_STYLE_WHITE,MARVEL_BUTTON_STYLE_BLACK,MARVEL_BUTTON_STYLE_TRANSPARENT
} MarvelOriginalButtonStyleColorLiteral;
typedef struct MarvelOriginalButtonDisplayStyleOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Actual complete FontID default ctor #16192 -> #9166/#9156
     * logical typed ID owner external; no actual resource resolved. */
    bool (*new_font_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*style_font)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*store_style_font)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*color_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorLiteral,MarvelOriginalButtonStyleColor *);
    bool (*style_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorField,MarvelOriginalButtonStyleColor *);
    bool (*store_style_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorField,MarvelOriginalButtonStyleColor);
    bool (*vector2_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2 *);
    bool (*style_drop_shadow_offset)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2 *);
    bool (*store_style_drop_shadow_offset)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
    bool (*style_text_case)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*store_style_text_case)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalButtonDisplayStyleOps;
bool marvel_original_button_display_style_ctor(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_button_display_style_get_font(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_button_display_style_set_font(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
bool marvel_original_button_display_style_get_color(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorField,MarvelOriginalButtonStyleColor *);
bool marvel_original_button_display_style_set_color(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorField,MarvelOriginalButtonStyleColor);
bool marvel_original_button_display_style_get_drop_shadow_offset(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2 *);
bool marvel_original_button_display_style_set_drop_shadow_offset(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
bool marvel_original_button_display_style_get_text_case(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
bool marvel_original_button_display_style_set_text_case(const MarvelOriginalButtonDisplayStyleOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);

typedef struct MarvelOriginalButtonDisplaySetupStyleOps {
    void *ctx;
    const MarvelOriginalButtonDisplayStyleOps *style;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*owns_style_argument)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalAnimatedObjectCall *);
    bool (*display_font)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Actual same source FontID virtual #9168/#9169 complete bodies.
     * Nullable source ID value retained and true actual notifications
     * required; no replacement FontID object, no resource load. */
    bool (*font_id_get_virtual)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*font_id_set_virtual)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*store_display_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorField,MarvelOriginalButtonStyleColor);
    bool (*store_display_drop_shadow_offset)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
    bool (*store_display_text_case)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
} MarvelOriginalButtonDisplaySetupStyleOps;
bool marvel_original_button_display_setup_style(const MarvelOriginalButtonDisplaySetupStyleOps *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalAnimatedObjectCall *);
#endif
