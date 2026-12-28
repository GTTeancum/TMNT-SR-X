#ifndef MARVEL_ORIGINAL_CAMERA_TARGET_POSITION_H
#define MARVEL_ORIGINAL_CAMERA_TARGET_POSITION_H
#include "marvel_original_camera_update_position.h"
#include "marvel_original_geometry.h"
#include <math.h>
typedef struct MarvelOriginalCameraTargetPositionOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*bind_takeover)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalBeatEmUpClampOps **);
    bool (*get_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_zoom)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*vector2_divide)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*get_waypoints)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_targets)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*targets_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*update_group_target_position)(void *,MarvelOriginalRepresentativeRef,float,bool);
    bool (*write_line_drag_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_pos_on_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*set_previous_pos_on_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_previous_pos_on_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_group_target_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_projection_mode)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_closest_pos)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2,int32_t,float *,
        MarvelOriginalScreenVec2,float,bool,MarvelOriginalScreenVec2 *);
    bool (*set_pos_on_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_debug_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_camera_debug)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*debug_enabled)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*set_flat_pos)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*set_90_pos)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_path_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*waypoint_pos_at_ratio)(void *,MarvelOriginalRepresentativeRef,float,MarvelOriginalScreenVec2 *);
    bool (*get_camera_block)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_path_min)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*get_path_max)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*get_current_speed)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*get_follow_accel)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*set_current_speed)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_max_speed)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*get_waypoint_length)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*vector2_multiply)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*vector2_subtract)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*to_vector3)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec3 *);
    bool (*set_dest_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*set_path_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    /* Actual same retained block lifetime qualified to shared #702
     * provider/context; pointer must be exact same source instance. */
    bool (*bind_zone)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalCamBlockZoneOps **,void **);
    bool (*bind_point_ops)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalGeometryPointOps **,void **);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
} MarvelOriginalCameraTargetPositionOps;
#define MTP_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_target_position_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetPositionOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
static inline bool marvel_original_target_position_at_ratio(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetPositionOps *o,float ratio)
{
    MarvelOriginalRepresentativeRef waypoints={0};MarvelOriginalScreenVec2 pos;
    return MTP_CALL(get_waypoints,camera,&waypoints)&&marvel_original_representative_valid(waypoints)&&
        MTP_CALL(waypoint_pos_at_ratio,waypoints,ratio,&pos)&&MTP_CALL(set_pos_on_path,camera,pos);
}
static inline bool marvel_original_target_position_destination(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetPositionOps *o,
    MarvelOriginalScreenVec2 center,MarvelOriginalScreenVec2 extent)
{
    MarvelOriginalScreenVec2 half,pos;MarvelOriginalScreenVec3 dest;
    return MTP_CALL(vector2_multiply,extent,0.5f,&half)&&MTP_CALL(vector2_subtract,center,half,&pos)&&
        MTP_CALL(to_vector3,pos,&dest)&&MTP_CALL(set_dest_position,camera,dest);
}
/* Actual #4132 complete source body, real retained path fields and
 * source virtual providers. No motion/position store; dest only. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_update_target_position(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetPositionOps *o,float delta,bool force)
{
    if(!marvel_original_target_position_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalBeatEmUpClampOps *take=NULL;bool takeover;
    if(!MTP_CALL(bind_takeover,camera,&take)||
       marvel_original_beatemup_camera_movement_taken_over(camera,take,&takeover)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !o->owns_camera(o->ctx,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(takeover)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    MarvelOriginalScreenVec2 size,extent;float zoom;int32_t count=0;
    MarvelOriginalRepresentativeRef waypoints={0},targets={0},block={0};
    if(!MTP_CALL(get_size,camera,&size)||!MTP_CALL(get_zoom,camera,&zoom)||!MTP_CALL(vector2_divide,size,zoom,&extent)||
       !MTP_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_nullable(waypoints))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(waypoints.object){
        if(!MTP_CALL(get_targets,camera,&targets)||!marvel_original_representative_valid(targets)||
           !MTP_CALL(targets_count,targets,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(waypoints.object&&count>0){
        MarvelOriginalScreenVec2 pos,group,old,zero;float ratio=0.0f,debug_ratio=0.0f;int32_t mode;
        MarvelOriginalRepresentativeRef debug={0},category={0};bool enabled;
        if(!MTP_CALL(update_group_target_position,camera,delta,force)||
           (force&&!MTP_CALL(write_line_drag_ratio,camera,-1.0f))||
           !MTP_CALL(get_pos_on_path,camera,&pos)||!MTP_CALL(set_previous_pos_on_path,camera,pos)||
           !MTP_CALL(get_group_target_position,camera,&group)||!MTP_CALL(get_projection_mode,camera,&mode)||
           !MTP_CALL(get_previous_pos_on_path,camera,&old)||
           !MTP_CALL(get_closest_pos,camera,group,mode,&ratio,old,0.0f,true,&pos)||!MTP_CALL(set_pos_on_path,camera,pos)||
           !MTP_CALL(get_debug_settings,&debug)||!marvel_original_representative_valid(debug)||
           !MTP_CALL(get_camera_debug,debug,&category)||!marvel_original_representative_valid(category)||
           !MTP_CALL(debug_enabled,category,&enabled))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(enabled){
            if(!MTP_CALL(get_group_target_position,camera,&group)||!MTP_CALL(get_vector2_zero,&zero)||
               !MTP_CALL(get_closest_pos,camera,group,1,&debug_ratio,zero,0.0f,false,&pos)||!MTP_CALL(set_flat_pos,camera,pos)||
               !MTP_CALL(get_group_target_position,camera,&group)||!MTP_CALL(get_vector2_zero,&zero)||
               !MTP_CALL(get_closest_pos,camera,group,2,&debug_ratio,zero,0.0f,false,&pos)||!MTP_CALL(set_90_pos,camera,pos))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
        if(ratio<0.0f){
            if(!MTP_CALL(get_path_ratio,camera,&ratio)||!marvel_original_target_position_at_ratio(camera,o,ratio))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
        if(!force){
            float min,max,old_ratio,speed,accel,length,change;
            if(!MTP_CALL(get_camera_block,camera,&block)||!marvel_original_representative_nullable(block))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(block.object){
                if(!MTP_CALL(get_camera_block,camera,&block)||!marvel_original_representative_valid(block)||!MTP_CALL(get_path_min,block,&min)||
                   !MTP_CALL(get_camera_block,camera,&block)||!marvel_original_representative_valid(block)||!MTP_CALL(get_path_max,block,&max))
                    return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                ratio=marvel_source_paris_clamp_single(ratio,min,max);
            }
            if(!MTP_CALL(get_path_ratio,camera,&old_ratio)||!MTP_CALL(get_current_speed,camera,&speed)||
               !MTP_CALL(get_follow_accel,camera,&accel))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            change=ratio-old_ratio;
            speed=change==0.0f?speed-accel*delta:speed+accel*delta;
            if(!MTP_CALL(set_current_speed,camera,speed)||!MTP_CALL(get_current_speed,camera,&speed)||
               !MTP_CALL(get_max_speed,camera,&max)||!MTP_CALL(set_current_speed,camera,marvel_source_paris_clamp_single(speed,0.0f,max))||
               !MTP_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_valid(waypoints)||
               !MTP_CALL(get_waypoint_length,waypoints,&length))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            change*=length;
            if(!MTP_CALL(get_current_speed,camera,&speed))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            float limit=fabsf(speed*delta);
            change=marvel_source_paris_clamp_single(change,-limit,limit);
            if(!MTP_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_valid(waypoints)||
               !MTP_CALL(get_waypoint_length,waypoints,&length)||!MTP_CALL(get_path_ratio,camera,&old_ratio))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            ratio=old_ratio+change/length;
            if(!MTP_CALL(get_path_ratio,camera,&old_ratio))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(ratio<old_ratio){
                if(!MTP_CALL(get_camera_block,camera,&block)||!marvel_original_representative_nullable(block))
                    return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                if(!block.object&&!MTP_CALL(get_path_ratio,camera,&ratio))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            }
            if(!marvel_original_target_position_at_ratio(camera,o,ratio))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
        if(!MTP_CALL(get_pos_on_path,camera,&pos)||!marvel_original_target_position_destination(camera,o,pos,extent)||
           !MTP_CALL(set_path_ratio,camera,ratio)||!MTP_CALL(write_line_drag_ratio,camera,ratio))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    if(!MTP_CALL(get_camera_block,camera,&block)||!marvel_original_representative_nullable(block))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(block.object){
        const MarvelOriginalCamBlockZoneOps *zone_ops=NULL;void *zone_ctx=NULL;
        MarvelOriginalRectangle zone;MarvelOriginalPoint center;MarvelOriginalVector2 center2;
        const MarvelOriginalGeometryPointOps *point_ops=NULL;void *point_ctx=NULL;
        if(!MTP_CALL(get_camera_block,camera,&block)||!marvel_original_representative_valid(block)||
           !MTP_CALL(bind_zone,block,&zone_ops,&zone_ctx)||
           !marvel_original_camblock_get_zone_at_world_pos(zone_ops,zone_ctx,(const MarvelOriginalCamBlock*)block.object,&zone)||
           !o->owns_camera(o->ctx,camera)||!MTP_CALL(bind_point_ops,camera,&point_ops,&point_ctx)||
           !point_ops||!point_ops->source_rectangle_center||!point_ops->source_rectangle_center(point_ctx,zone,&center)||
           !o->owns_camera(o->ctx,camera)||!marvel_original_point_to_vector2(point_ops,point_ctx,center,&center2)||
           !o->owns_camera(o->ctx,camera)||!marvel_original_target_position_destination(camera,o,((MarvelOriginalScreenVec2){center2.x,center2.y}),extent))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else{
        MarvelOriginalScreenVec3 position;
        if(!MTP_CALL(get_position,camera,&position)||!MTP_CALL(set_dest_position,camera,position))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MTP_CALL
#endif
