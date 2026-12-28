#include "marvel_original_animation_constructors.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
bool marvel_original_animator_ctor(const MarvelOriginalAnimatorConstructorOps *o,const MarvelOriginalAnimatorCall *c)
{
    if (!o || !c || !c->animator || !c->source_visit || !CALL(o,owns_body,c,16808) ||
        !o->lifecycle || !o->lifecycle->setter || !o->lifecycle->setter->play ||
        !o->lifecycle->setter->play->query || !o->path) return false;
    const MarvelOriginalAnimatorDataLifecycleOps *l=o->lifecycle;
    const MarvelOriginalAnimatorPlayOps *p=l->setter->play;
    MarvelOriginalAnimatorRef empty=0;
    /* Three actual source field initializers precede base ctor. */
    return CALL0(o,store_blink_original_color_white,c) && CALL(p->query,interned_empty_string,c,&empty) && empty &&
        CALL(o->path,store_animation_set_path,c,empty) && CALL(o,store_enable_animation_messages,c,true) &&
        CALL0(o,system_object_ctor,c) && CALL(p,set_play_speed,c,1.f) && CALL(p,set_visible,c,true) &&
        CALL0(o,set_position2d_zero,c) && CALL(p,set_has_just_changed_frame,c,false) &&
        CALL(l,set_horizontal_flipped,c,false) && CALL(l,set_vertical_flipped,c,false) &&
        CALL(p,set_delay,c,0.f) && CALL(p,set_finished,c,false) && CALL(o,set_is_blinking,c,false) &&
        CALL0(l,set_anim_color_white,c) && CALL(o,set_visible_on_screen,c,true) &&
        CALL(o,set_audible_on_screen,c,true) && CALL(l,store_animation_data,c,0) &&
        CALL(o,set_align_screen,c,false) && CALL(o,set_override_texture,c,0) && CALL(l,set_scale,c,1.f);
}
static bool id_own(const MarvelOriginalAnimationIDConstructorOps *o,const MarvelOriginalAnimationIDCall *c,unsigned method)
{return o && c && c->id && c->source_visit && CALL(o,owns_body,c,method);}
static bool id_base(const MarvelOriginalAnimationIDConstructorOps *o,const MarvelOriginalAnimationIDCall *c,bool with_value,MarvelOriginalAnimationIDRef value)
{
    return id_own(o,c,with_value?16778:16777) && id_own(o,c,with_value?9157:9156) &&
        CALL(o,generic_collection_string_ctor,c,with_value,value);
}
bool marvel_original_animation_id_ctor(const MarvelOriginalAnimationIDConstructorOps *o,const MarvelOriginalAnimationIDCall *c,bool with_value,MarvelOriginalAnimationIDRef value)
{
    return id_own(o,c,with_value?17050:17049) && o->fields && CALL(o->fields,store_anim_index,c,-1) &&
        id_base(o,c,with_value,value);
}
bool marvel_original_animation_texture_id_ctor(const MarvelOriginalAnimationIDConstructorOps *o,const MarvelOriginalAnimationIDCall *c,bool with_value,MarvelOriginalAnimationIDRef value)
{
    return id_own(o,c,with_value?16798:16797) && o->fields && CALL(o->fields,store_texture_id,c,-1) &&
        id_base(o,c,with_value,value);
}
static bool object_own(const MarvelOriginalAnimatedObjectConstructorOps *o,const MarvelOriginalAnimatedObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
static bool new_animator(const MarvelOriginalAnimatedObjectConstructorOps *o,const MarvelOriginalAnimatedObjectCall *c,bool basic,MarvelOriginalAnimatorRef first,MarvelOriginalAnimatorRef second)
{
    MarvelOriginalAnimatorCall a={0};
    return CALL(o,new_animator,c,&a) && a.animator && a.animator!=c->object && a.animator!=first && a.animator!=second && a.source_visit &&
        marvel_original_animator_ctor(o->animator,&a) &&
        (basic?CALL(o,store_basic_animator,c,a.animator):CALL(o,set_animator,c,a.animator));
}
static bool new_id(const MarvelOriginalAnimatedObjectConstructorOps *o,const MarvelOriginalAnimatedObjectCall *c,bool texture,MarvelOriginalAnimationIDRef forbidden,MarvelOriginalAnimationIDRef *out)
{
    MarvelOriginalAnimationIDCall id={0};
    return CALL(o,new_id,c,texture,&id) && id.id && id.id!=c->object && id.id!=forbidden && id.source_visit &&
        (texture?marvel_original_animation_texture_id_ctor(o->id,&id,false,0):marvel_original_animation_id_ctor(o->id,&id,false,0)) &&
        (texture?CALL(o,store_animation_texture_id,c,id.id):CALL(o,store_animation_id,c,id.id)) && ((*out=id.id),true);
}
bool marvel_original_animated_object_ctor(const MarvelOriginalAnimatedObjectConstructorOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    return object_own(o,c,17718) && CALL(o,store_bool_field,c,MARVEL_OBJECT_FACE_RIGHT,true) &&
        CALL(o,store_static_value,c,MARVEL_OBJECT_ANIM_COLOR_WHITE) && CALL(o,store_static_value,c,MARVEL_OBJECT_ANIMATION_OFFSET_ZERO) &&
        CALL(o,store_static_value,c,MARVEL_OBJECT_AUDIBILITY_ZONE_EMPTY) && CALL(o,store_bool_field,c,MARVEL_OBJECT_ENABLE_MESSAGES_ON_START,true) &&
        CALL(o,store_bool_field,c,MARVEL_OBJECT_REENABLE_MESSAGES,true) && CALL(o,store_bool_field,c,MARVEL_OBJECT_MASTER_VISIBLE,true) &&
        CALL0(o,base_game_object_ctor,c) && new_animator(o,c,false,0,0);
}
bool marvel_original_basic_animated_object_ctor(const MarvelOriginalAnimatedObjectConstructorOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    MarvelOriginalAnimatorRef priority=0,name=0,first=0,second=0;
    return object_own(o,c,17804) && CALL(o,store_static_value,c,MARVEL_BASIC_ANIM_COLOR_WHITE) &&
        new_id(o,c,false,0,&first) && new_id(o,c,true,first,&second) && CALL(o,store_shader_palette_index,c,1) &&
        CALL(o,store_static_value,c,MARVEL_BASIC_TRIGGERED_COLOR_WHITE) && CALL(o,store_bool_field,c,MARVEL_BASIC_START_VISIBLE,true) &&
        new_animator(o,c,true,first,second) && CALL(o,store_static_value,c,MARVEL_BASIC_PARALLAX_SPEED_ZERO) &&
        CALL0(o,base_game_object_ctor,c) && CALL(o,set_use_random_frame,c,true) &&
        CALL(o,render_priority,c,&priority) && priority && CALL(o,basic_render_priority_literal,c,&name) && name &&
        CALL(o,set_render_priority_id,c,priority,name);
}
static bool metadata_own(const MarvelOriginalAnimationMetadataConstructorOps *o,const MarvelOriginalAnimationMetadataCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
static bool collection(const MarvelOriginalAnimationMetadataConstructorOps *o,const MarvelOriginalAnimationMetadataCall *c,MarvelOriginalAnimationMetadataCollection field,MarvelOriginalAnimatorRef cmp)
{
    MarvelOriginalAnimatorRef list=0;
    return CALL(o,new_collection,c,field,cmp,&list) && list && CALL(o,store_collection,c,field,list);
}
bool marvel_original_animator_data_ctor(const MarvelOriginalAnimationMetadataConstructorOps *o,const MarvelOriginalAnimationMetadataCall *c)
{
    MarvelOriginalAnimatorRef empty=0,cmp=0;
    return metadata_own(o,c,16967) && collection(o,c,MARVEL_DATA_ANIMATIONS,0) &&
        collection(o,c,MARVEL_DATA_TEXTURE_FILENAMES,0) && CALL(o,store_shader_palette_enabled,c,true) &&
        collection(o,c,MARVEL_DATA_PALETTE_NAMES,0) && collection(o,c,MARVEL_DATA_TEXTURES,0) &&
        CALL(o,interned_empty_string,c,&empty) && empty && CALL(o,store_path,c,empty) &&
        CALL(o,ordinal_ignore_case_comparer,c,&cmp) && cmp && collection(o,c,MARVEL_DATA_ANIMATION_INDEXES_BY_NAME,cmp) &&
        CALL0(o,system_object_ctor,c);
}
bool marvel_original_animation_ctor(const MarvelOriginalAnimationMetadataConstructorOps *o,const MarvelOriginalAnimationMetadataCall *c)
{return metadata_own(o,c,17048) && collection(o,c,MARVEL_ANIMATION_FRAMES,0) && CALL0(o,system_object_ctor,c);}
bool marvel_original_frame_ctor(const MarvelOriginalAnimationMetadataConstructorOps *o,const MarvelOriginalAnimationMetadataCall *c)
{
    return metadata_own(o,c,17035) && collection(o,c,MARVEL_FRAME_ATTACK_BOXES,0) &&
        collection(o,c,MARVEL_FRAME_VULNERABILITY_BOXES,0) && collection(o,c,MARVEL_FRAME_ANCHOR_POINTS,0) &&
        collection(o,c,MARVEL_FRAME_MESSAGES,0) && collection(o,c,MARVEL_FRAME_ATTACK_BOXES_BY_NAME,0) &&
        collection(o,c,MARVEL_FRAME_VULNERABILITY_BOXES_BY_NAME,0) && collection(o,c,MARVEL_FRAME_ANCHOR_POINTS_BY_NAME,0) &&
        CALL0(o,system_object_ctor,c);
}
#undef CALL
#undef CALL0
