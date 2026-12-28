#ifndef MARVEL_ORIGINAL_ANIMATED_CONTROL_CONSTRUCTOR_H
#define MARVEL_ORIGINAL_ANIMATED_CONTROL_CONSTRUCTOR_H
#include "marvel_original_menu_base_constructors.h"
#include "marvel_original_frontend_retained_metadata.h"
#include "marvel_original_animation_constructors.h"
#include "marvel_original_player_init_flash_definitions.h"
typedef MarvelOriginalPlayerFlashColor MarvelAnimatedControlColor;
typedef struct MarvelAnimatedControlCtorOps {
 const MarvelOriginalAnimatorConstructorOps *animator_ctor;
 const MarvelOriginalAnimationIDConstructorOps *id_ctor;
 const MarvelMenuBaseConstructorOps *menu_ctor;
 const MarvelMenuObjectMetadataOps *metadata;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*color_white)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelAnimatedControlColor *);
 bool (*color_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelAnimatedControlColor *);
 bool (*store_color_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelAnimatedControlColor);
 bool (*scale_field)(void *,const MarvelOriginalAnimatedObjectCall *,float *);
 bool (*store_scale_field)(void *,const MarvelOriginalAnimatedObjectCall *,float);
 bool (*new_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorCall *);
 bool (*store_animator_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
 bool (*new_id)(void *,const MarvelOriginalAnimatedObjectCall *,bool,MarvelOriginalAnimationIDCall *);
 bool (*store_id_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool,MarvelOriginalAnimationIDRef);
 bool (*control_visit)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatedObjectCall *);
 bool (*animator_color_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned *,MarvelOriginalAnimatorCall *);
 bool (*owns_animator_method)(void *,const MarvelOriginalAnimatorCall *,unsigned);
 bool (*store_animator_color)(void *,const MarvelOriginalAnimatorCall *,MarvelAnimatedControlColor);
} MarvelAnimatedControlCtorOps;
bool marvel_original_animator_set_anim_color(const MarvelAnimatedControlCtorOps *,void *,const MarvelOriginalAnimatorCall *,MarvelAnimatedControlColor);
bool marvel_original_animated_control_get_start_color(const MarvelAnimatedControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelAnimatedControlColor *);
bool marvel_original_animated_control_set_start_color(const MarvelAnimatedControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelAnimatedControlColor);
bool marvel_original_animated_control_get_scale(const MarvelAnimatedControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *,float *);
bool marvel_original_animated_control_set_scale(const MarvelAnimatedControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *,float);
bool marvel_original_animated_control_ctor_prefix(const MarvelAnimatedControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_animated_control_ctor(const MarvelAnimatedControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
