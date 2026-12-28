#ifndef MARVEL_ORIGINAL_ANIMATION_CONSTRUCTORS_H
#define MARVEL_ORIGINAL_ANIMATION_CONSTRUCTORS_H
#include "marvel_original_animated_object_init.h"

/* Exact constructor source fields/setters. This owner is orchestration of
 * actual external allocation/CLR/base/value operations, no actor or asset
 * creation in host tests and no root activation. */
typedef struct MarvelOriginalAnimatorConstructorOps {
    void *ctx;
    const MarvelOriginalAnimatorDataLifecycleOps *lifecycle;
    const MarvelOriginalAnimatorPathOps *path;
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*store_blink_original_color_white)(void *,const MarvelOriginalAnimatorCall *);
    bool (*store_enable_animation_messages)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*system_object_ctor)(void *,const MarvelOriginalAnimatorCall *);
    bool (*set_position2d_zero)(void *,const MarvelOriginalAnimatorCall *);
    bool (*set_is_blinking)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_visible_on_screen)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_audible_on_screen)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_align_screen)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_override_texture)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
} MarvelOriginalAnimatorConstructorOps;
bool marvel_original_animator_ctor(const MarvelOriginalAnimatorConstructorOps *,const MarvelOriginalAnimatorCall *);

typedef struct MarvelOriginalAnimationIDConstructorOps {
    void *ctx;
    const MarvelOriginalAnimationIDOps *fields; /* R175 actual cache setter */
    bool (*owns_body)(void *,const MarvelOriginalAnimationIDCall *,unsigned);
    bool (*generic_collection_string_ctor)(void *,const MarvelOriginalAnimationIDCall *,bool,MarvelOriginalAnimationIDRef);
} MarvelOriginalAnimationIDConstructorOps;
/* Actual source public ctor overloads, has_value distinguishes overload
 * (nullable string argument is not default ctor). */
bool marvel_original_animation_id_ctor(const MarvelOriginalAnimationIDConstructorOps *,const MarvelOriginalAnimationIDCall *,bool,MarvelOriginalAnimationIDRef);
bool marvel_original_animation_texture_id_ctor(const MarvelOriginalAnimationIDConstructorOps *,const MarvelOriginalAnimationIDCall *,bool,MarvelOriginalAnimationIDRef);

typedef enum MarvelOriginalAnimatedObjectInitialField {
    MARVEL_OBJECT_FACE_RIGHT, MARVEL_OBJECT_ENABLE_MESSAGES_ON_START,
    MARVEL_OBJECT_REENABLE_MESSAGES, MARVEL_OBJECT_MASTER_VISIBLE,
    MARVEL_BASIC_START_VISIBLE
} MarvelOriginalAnimatedObjectInitialField;
typedef enum MarvelOriginalAnimatedObjectStaticValue {
    MARVEL_OBJECT_ANIM_COLOR_WHITE, MARVEL_OBJECT_ANIMATION_OFFSET_ZERO,
    MARVEL_OBJECT_AUDIBILITY_ZONE_EMPTY, MARVEL_BASIC_ANIM_COLOR_WHITE,
    MARVEL_BASIC_TRIGGERED_COLOR_WHITE, MARVEL_BASIC_PARALLAX_SPEED_ZERO
} MarvelOriginalAnimatedObjectStaticValue;
typedef struct MarvelOriginalAnimatedObjectConstructorOps {
    void *ctx;
    const MarvelOriginalAnimatorConstructorOps *animator;
    const MarvelOriginalAnimationIDConstructorOps *id;
    bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*store_bool_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectInitialField,bool);
    /* Exact original static value getter followed by direct field store,
     * e.g. Color.White / Vector3.Zero; no substitute renderer data. */
    bool (*store_static_value)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectStaticValue);
    bool (*store_shader_palette_index)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*base_game_object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
    /* Actual reserved child occurrence of original newobj; only publish
     * reference after its actual constructor completed. */
    bool (*new_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorCall *);
    bool (*set_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_basic_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*new_id)(void *,const MarvelOriginalAnimatedObjectCall *,bool,MarvelOriginalAnimationIDCall *);
    bool (*store_animation_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimationIDRef);
    bool (*store_animation_texture_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimationIDRef);
    bool (*set_use_random_frame)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*render_priority)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Actual original global class-name managed string literal operand. */
    bool (*basic_render_priority_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*set_render_priority_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
} MarvelOriginalAnimatedObjectConstructorOps;
bool marvel_original_animated_object_ctor(const MarvelOriginalAnimatedObjectConstructorOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_basic_animated_object_ctor(const MarvelOriginalAnimatedObjectConstructorOps *,const MarvelOriginalAnimatedObjectCall *);

typedef enum MarvelOriginalAnimationMetadataCollection {
    MARVEL_DATA_ANIMATIONS, MARVEL_DATA_TEXTURE_FILENAMES, MARVEL_DATA_PALETTE_NAMES,
    MARVEL_DATA_TEXTURES, MARVEL_DATA_ANIMATION_INDEXES_BY_NAME,
    MARVEL_ANIMATION_FRAMES, MARVEL_FRAME_ATTACK_BOXES, MARVEL_FRAME_VULNERABILITY_BOXES,
    MARVEL_FRAME_ANCHOR_POINTS, MARVEL_FRAME_MESSAGES, MARVEL_FRAME_ATTACK_BOXES_BY_NAME,
    MARVEL_FRAME_VULNERABILITY_BOXES_BY_NAME, MARVEL_FRAME_ANCHOR_POINTS_BY_NAME
} MarvelOriginalAnimationMetadataCollection;
typedef struct MarvelOriginalAnimationMetadataConstructorOps {
    void *ctx;
    bool (*owns_body)(void *,const MarvelOriginalAnimationMetadataCall *,unsigned);
    /* Genuine original typed newobj allocation for given source field.
     * comparer nonnull only original animation-name dictionary ctor;
     * other dictionaries use original default ctor, not that comparer. */
    bool (*new_collection)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimationMetadataCollection,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*store_collection)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimationMetadataCollection,MarvelOriginalAnimatorRef);
    bool (*store_shader_palette_enabled)(void *,const MarvelOriginalAnimationMetadataCall *,bool);
    bool (*interned_empty_string)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef *);
    bool (*store_path)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef);
    bool (*ordinal_ignore_case_comparer)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef *);
    bool (*system_object_ctor)(void *,const MarvelOriginalAnimationMetadataCall *);
} MarvelOriginalAnimationMetadataConstructorOps;
bool marvel_original_animator_data_ctor(const MarvelOriginalAnimationMetadataConstructorOps *,const MarvelOriginalAnimationMetadataCall *);
bool marvel_original_animation_ctor(const MarvelOriginalAnimationMetadataConstructorOps *,const MarvelOriginalAnimationMetadataCall *);
bool marvel_original_frame_ctor(const MarvelOriginalAnimationMetadataConstructorOps *,const MarvelOriginalAnimationMetadataCall *);
#endif
