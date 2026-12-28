#ifndef MARVEL_ORIGINAL_CAMERA_RESET_LIFECYCLE_H
#define MARVEL_ORIGINAL_CAMERA_RESET_LIFECYCLE_H
#include "marvel_original_scene_screen_visibility.h"
typedef enum MarvelOriginalCameraVec2Field {
    MARVEL_ORIGINAL_CAMERA_SHAKE_1EA7,
    MARVEL_ORIGINAL_CAMERA_SHAKE_PER_TICK_1EA9,
    MARVEL_ORIGINAL_CAMERA_DEST_FOLLOW_OFFSET_1EAE,
    MARVEL_ORIGINAL_CAMERA_CURRENT_FOLLOW_OFFSET_1EAF,
    MARVEL_ORIGINAL_CAMERA_FOLLOW_OFFSET_SPEED_1EB0,
    MARVEL_ORIGINAL_CAMERA_GROUP_POSITION_1EB6
} MarvelOriginalCameraVec2Field;
typedef enum MarvelOriginalCameraVec3Field {
    MARVEL_ORIGINAL_CAMERA_PREVIOUS_POSITION_1EAB,
    MARVEL_ORIGINAL_CAMERA_DEST_POSITION_1EAC,
    MARVEL_ORIGINAL_CAMERA_SPEED_1EAD
} MarvelOriginalCameraVec3Field;
typedef enum MarvelOriginalCameraFloatField {
    MARVEL_ORIGINAL_CAMERA_SHAKE_TIMER_1EA8,
    MARVEL_ORIGINAL_CAMERA_FOLLOW_ADJUST_TIMER_1EB1
} MarvelOriginalCameraFloatField;
typedef enum MarvelOriginalCameraResetList {
    MARVEL_ORIGINAL_CAMERA_GROUP_POSITIONS_1EB2,
    MARVEL_ORIGINAL_CAMERA_GROUP_FAR_1EB3,
    MARVEL_ORIGINAL_CAMERA_GROUP_NEAR_1EB4
} MarvelOriginalCameraResetList;
typedef struct MarvelOriginalCameraColor {uint8_t r,g,b,a;} MarvelOriginalCameraColor;
typedef struct MarvelOriginalCameraResetOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*set_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*vector3_zero)(void *,MarvelOriginalScreenVec3 *);
    bool (*rectangle_empty)(void *,MarvelOriginalScreenRect *);
    bool (*base_set_position2d)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*base_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*base_reset)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_cheat_field)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_cheat_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_cheat_value)(void *,MarvelOriginalRepresentativeRef,int32_t,int32_t *);
    bool (*set_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*get_targets)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_targets)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_vec2_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraVec2Field,MarvelOriginalScreenVec2);
    bool (*write_vec3_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraVec3Field,MarvelOriginalScreenVec3);
    bool (*write_float_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraFloatField,float);
    bool (*write_locked_zone)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenRect);
    bool (*new_group_list)(void *,MarvelOriginalCameraResetList,MarvelOriginalRepresentativeRef *);
    bool (*write_group_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraResetList,MarvelOriginalRepresentativeRef);
    bool (*write_group_direction)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*set_horizontal_direction)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*set_shake_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*set_min_speed)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_max_speed)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_accel)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_follow_max_speed)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_follow_accel)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_follow_adjust_delay)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_custom_dead_zone_null)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*set_use_last_vertical_delta)(void *,MarvelOriginalRepresentativeRef,bool);
    /* Actual original virtual UpdatePosition; R185 may qualify derived
     * body only when actual class/owner known. No live movement here. */
    bool (*update_position)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_start_faded_out)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_fader)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_black)(void *,MarvelOriginalCameraColor *);
    bool (*start_fade)(void *,MarvelOriginalRepresentativeRef,float,MarvelOriginalCameraColor);
    bool (*reset_fader)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_start_faded_out)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_render_target)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose_render_target)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_render_target_null)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_hud_null)(void *,MarvelOriginalRepresentativeRef);
    bool (*base_uninit)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalCameraResetOps;
#define MCR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_camera_reset_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
static inline bool marvel_original_camera_reset_cheat(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o,int32_t *out)
{
    MarvelOriginalRepresentativeRef manager={0};
    return MCR_CALL(get_cheat_manager,&manager)&&marvel_original_representative_valid(manager)&&MCR_CALL(get_cheat_value,manager,7,out);
}
static inline bool marvel_original_camera_reset_vec2(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o,MarvelOriginalCameraVec2Field field)
{
    MarvelOriginalScreenVec2 zero;
    return MCR_CALL(vector2_zero,&zero)&&MCR_CALL(write_vec2_field,camera,field,zero);
}
static inline bool marvel_original_camera_reset_vec3(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o,MarvelOriginalCameraVec3Field field)
{
    MarvelOriginalScreenVec3 zero;
    return MCR_CALL(vector3_zero,&zero)&&MCR_CALL(write_vec3_field,camera,field,zero);
}
/* Original #12938/12939 exact source defaults. Shared methods, not
 * authored stage settings. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_restore_movement_settings(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o)
{
    if(!marvel_original_camera_reset_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return MCR_CALL(set_min_speed,camera,100.0f)&&MCR_CALL(set_max_speed,camera,280.0f)&&MCR_CALL(set_accel,camera,400.0f)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
static inline MarvelOriginalRepresentativeResult marvel_original_camera_restore_follow_settings(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o)
{
    if(!marvel_original_camera_reset_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return MCR_CALL(set_follow_max_speed,camera,60.0f)&&MCR_CALL(set_follow_accel,camera,400.0f)&&MCR_CALL(set_follow_adjust_delay,camera,0.0f)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #12934 returns prior actual Size. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_set_screen_size(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o,MarvelOriginalScreenVec2 size,MarvelOriginalScreenVec2 *out)
{
    if(!out||!marvel_original_camera_reset_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec2 old;
    if(!MCR_CALL(get_size,camera,&old)||!MCR_CALL(set_size,camera,size))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=old;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #12935 original nonvirtual base Position2D setter then Init. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_init(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o)
{
    if(!marvel_original_camera_reset_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec2 zero;
    return MCR_CALL(vector2_zero,&zero)&&MCR_CALL(base_set_position2d,camera,zero)&&MCR_CALL(base_init,camera)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* Original #12936 base Reset exact order. Fresh group lists allocated
 * each reset, not cleared old temporary backing. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_reset_base(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o)
{
    if(!marvel_original_camera_reset_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec3 old;int32_t cheat_field,cheat;
    MarvelOriginalRepresentativeRef targets={0},list={0},fader={0};
    if(!MCR_CALL(get_position,camera,&old)||!MCR_CALL(base_reset,camera)||!MCR_CALL(get_cheat_field,camera,&cheat_field))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(cheat_field!=0){
        if(!marvel_original_camera_reset_cheat(camera,o,&cheat))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(cheat!=0){
            if(!marvel_original_camera_reset_cheat(camera,o,&cheat))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(cheat!=4&&!MCR_CALL(set_position,camera,old))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
    }
    MarvelOriginalScreenRect empty;MarvelOriginalScreenVec2 zero;
    if(!MCR_CALL(get_targets,camera,&targets)||!marvel_original_representative_valid(targets)||!MCR_CALL(clear_targets,targets)||
       !marvel_original_camera_reset_vec2(camera,o,MARVEL_ORIGINAL_CAMERA_SHAKE_1EA7)||
       !MCR_CALL(write_float_field,camera,MARVEL_ORIGINAL_CAMERA_SHAKE_TIMER_1EA8,0.0f)||
       !marvel_original_camera_reset_vec2(camera,o,MARVEL_ORIGINAL_CAMERA_SHAKE_PER_TICK_1EA9)||
       !MCR_CALL(rectangle_empty,&empty)||!MCR_CALL(write_locked_zone,camera,empty)||
       !marvel_original_camera_reset_vec3(camera,o,MARVEL_ORIGINAL_CAMERA_PREVIOUS_POSITION_1EAB)||
       !marvel_original_camera_reset_vec3(camera,o,MARVEL_ORIGINAL_CAMERA_DEST_POSITION_1EAC)||
       !marvel_original_camera_reset_vec3(camera,o,MARVEL_ORIGINAL_CAMERA_SPEED_1EAD)||
       !marvel_original_camera_reset_vec2(camera,o,MARVEL_ORIGINAL_CAMERA_DEST_FOLLOW_OFFSET_1EAE)||
       !marvel_original_camera_reset_vec2(camera,o,MARVEL_ORIGINAL_CAMERA_CURRENT_FOLLOW_OFFSET_1EAF)||
       !marvel_original_camera_reset_vec2(camera,o,MARVEL_ORIGINAL_CAMERA_FOLLOW_OFFSET_SPEED_1EB0)||
       !MCR_CALL(write_float_field,camera,MARVEL_ORIGINAL_CAMERA_FOLLOW_ADJUST_TIMER_1EB1,0.0f))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int k=0;k<3;++k){
        if(!MCR_CALL(new_group_list,(MarvelOriginalCameraResetList)k,&list)||!marvel_original_representative_valid(list)||
           !MCR_CALL(write_group_list,camera,(MarvelOriginalCameraResetList)k,list))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(!MCR_CALL(write_group_direction,camera,0)||
       !marvel_original_camera_reset_vec2(camera,o,MARVEL_ORIGINAL_CAMERA_GROUP_POSITION_1EB6)||
       !MCR_CALL(set_horizontal_direction,camera,0)||!MCR_CALL(vector2_zero,&zero)||!MCR_CALL(set_shake_offset,camera,zero)||
       marvel_original_camera_restore_movement_settings(camera,o)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       marvel_original_camera_restore_follow_settings(camera,o)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !MCR_CALL(set_custom_dead_zone_null,camera)||!marvel_original_camera_reset_cheat(camera,o,&cheat))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool update=cheat==0;
    if(!update){
        if(!marvel_original_camera_reset_cheat(camera,o,&cheat))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        update=cheat==4;
    }
    if(update&&(!MCR_CALL(set_force_reset,camera,true)||!MCR_CALL(set_use_last_vertical_delta,camera,false)||
       !MCR_CALL(update_position,camera,0.0f)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool faded;
    if(!MCR_CALL(get_start_faded_out,camera,&faded)||!MCR_CALL(get_fader,camera,&fader)||!marvel_original_representative_valid(fader))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(faded){
        MarvelOriginalCameraColor black;
        if(!MCR_CALL(get_black,&black)||!MCR_CALL(start_fade,fader,0.0f,black))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else if(!MCR_CALL(reset_fader,fader))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MCR_CALL(set_start_faded_out,camera,false))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #12940 actual RenderTarget nullable, fresh getter then dispose, null
 * backing, clear Targets, HUD=null, original nonvirtual base Uninit. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_uninit(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *o)
{
    if(!marvel_original_camera_reset_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef render={0},targets={0};
    if(!MCR_CALL(get_render_target,camera,&render)||!marvel_original_representative_nullable(render))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(render.object&&(!MCR_CALL(get_render_target,camera,&render)||!marvel_original_representative_valid(render)||
       !MCR_CALL(dispose_render_target,render)||!MCR_CALL(set_render_target_null,camera)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MCR_CALL(get_targets,camera,&targets)||!marvel_original_representative_valid(targets)||!MCR_CALL(clear_targets,targets)||
       !MCR_CALL(set_hud_null,camera)||!MCR_CALL(base_uninit,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCR_CALL
#endif
