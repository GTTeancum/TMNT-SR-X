#ifndef MARVEL_ORIGINAL_CAMERA_LINE_DRAG_H
#define MARVEL_ORIGINAL_CAMERA_LINE_DRAG_H
#include "marvel_original_camera_boundary_clamp.h"
typedef struct MarvelOriginalCameraLineDragOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_center_pos)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_path_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*get_waypoints)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_segment_info)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*segment_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*segment_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*segment_start)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*segment_end)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*segment_direction)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_line_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*set_line_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_line_segment)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*set_line_segment)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*get_pos_at_ratio)(void *,MarvelOriginalRepresentativeRef,float,MarvelOriginalScreenVec2 *);
    bool (*vector2_ctor)(void *,float,float,MarvelOriginalScreenVec2 *);
    bool (*vector2_subtract)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_dot)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,float *);
    bool (*scalar_times_vector2)(void *,float,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_add)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*set_search_pos)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*set_projection)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_projection)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*vector2_length)(void *,MarvelOriginalScreenVec2,float *);
    bool (*math_sign)(void *,float,int32_t *);
    bool (*get_waypoint_length)(void *,MarvelOriginalRepresentativeRef,float *);
} MarvelOriginalCameraLineDragOps;
#define MLD_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_line_drag_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraLineDragOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
static inline bool marvel_original_line_drag_get_segments(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraLineDragOps *o,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef waypoints={0};
    return MLD_CALL(get_waypoints,camera,&waypoints)&&marvel_original_representative_valid(waypoints)&&
        MLD_CALL(get_segment_info,waypoints,out)&&marvel_original_representative_valid(*out);
}
static inline bool marvel_original_line_drag_count(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraLineDragOps *o,int32_t *out)
{
    MarvelOriginalRepresentativeRef segments={0};
    return marvel_original_line_drag_get_segments(camera,o,&segments)&&MLD_CALL(segment_count,segments,out)&&*out>=0;
}
static inline bool marvel_original_line_drag_current_segment(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraLineDragOps *o,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef segments={0};int32_t index;
    return marvel_original_line_drag_get_segments(camera,o,&segments)&&MLD_CALL(get_line_segment,camera,&index)&&
        MLD_CALL(segment_item,segments,index,out)&&marvel_original_representative_valid(*out);
}
/* Original #4129 GetPosFromLineDrag, actual ref ratio argument receives
 * partial original writes even if later callbacks fail. out is committed
 * only on complete original return. No actual position/physics change. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_get_pos_from_line_drag(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraLineDragOps *o,
    MarvelOriginalScreenVec2 requested,float *ratio_ref,MarvelOriginalScreenVec2 *out)
{
    if(!ratio_ref||!out||!marvel_original_line_drag_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec2 result;float ratio,line_ratio;
    MarvelOriginalRepresentativeRef waypoints={0},segment={0};int32_t count=0;
    if(!MLD_CALL(get_center_pos,camera,&result)||!MLD_CALL(get_path_ratio,camera,&ratio))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *ratio_ref=ratio;
    if(!MLD_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_nullable(waypoints))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(waypoints.object&&!marvel_original_line_drag_count(camera,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(waypoints.object&&count>0){
        if(!MLD_CALL(get_line_ratio,camera,&line_ratio))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(line_ratio<0.0f){
            if(!MLD_CALL(get_path_ratio,camera,&ratio)||!MLD_CALL(set_line_ratio,camera,ratio)||
               !marvel_original_line_drag_count(camera,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            for(int32_t i=count-1;i>=0;--i){
                MarvelOriginalRepresentativeRef segments={0};float start;
                if(!MLD_CALL(get_line_ratio,camera,&line_ratio)||!marvel_original_line_drag_get_segments(camera,o,&segments)||
                   !MLD_CALL(segment_item,segments,i,&segment)||!marvel_original_representative_valid(segment)||
                   !MLD_CALL(segment_start,segment,&start))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                if(line_ratio>=start){
                    if(!MLD_CALL(set_line_segment,camera,i))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                    break;
                }
            }
        }
        MarvelOriginalScreenVec2 anchor,direction,orthogonal,temp,projection,difference;float y,dot,length;
        if(!MLD_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_valid(waypoints)||
           !MLD_CALL(get_line_ratio,camera,&line_ratio)||!MLD_CALL(get_pos_at_ratio,waypoints,line_ratio,&anchor)||
           !marvel_original_line_drag_current_segment(camera,o,&segment)||!MLD_CALL(segment_direction,segment,&direction))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        y=-direction.y;
        if(!marvel_original_line_drag_current_segment(camera,o,&segment)||!MLD_CALL(segment_direction,segment,&direction)||
           !MLD_CALL(vector2_ctor,y,direction.x,&orthogonal)||!MLD_CALL(vector2_subtract,requested,anchor,&temp)||
           !MLD_CALL(vector2_dot,temp,orthogonal,&dot)||!MLD_CALL(scalar_times_vector2,dot,orthogonal,&temp)||
           !MLD_CALL(set_search_pos,camera,requested)||!MLD_CALL(vector2_add,temp,anchor,&projection)||
           !MLD_CALL(set_projection,camera,projection)||!MLD_CALL(get_projection,camera,&projection)||
           !MLD_CALL(vector2_subtract,requested,projection,&difference)||!MLD_CALL(vector2_length,difference,&length))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(length>0.0f){
            float magnitude=length-0.0f,way_length,start,end;int32_t sign,dir_sign,index;
            if(!MLD_CALL(math_sign,difference.x,&sign)||!marvel_original_line_drag_current_segment(camera,o,&segment)||
               !MLD_CALL(segment_direction,segment,&direction)||!MLD_CALL(math_sign,direction.x,&dir_sign))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(sign!=dir_sign)magnitude=-magnitude;
            if(!MLD_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_valid(waypoints)||
               !MLD_CALL(get_waypoint_length,waypoints,&way_length))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            *ratio_ref+=magnitude/way_length;
            if(!marvel_original_line_drag_current_segment(camera,o,&segment)||!MLD_CALL(segment_start,segment,&start)||
               !marvel_original_line_drag_current_segment(camera,o,&segment)||!MLD_CALL(segment_end,segment,&end))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            *ratio_ref=marvel_source_paris_clamp_single(*ratio_ref,start,end);
            if(!marvel_original_line_drag_current_segment(camera,o,&segment)||!MLD_CALL(segment_end,segment,&end))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(*ratio_ref>=end){
                if(!MLD_CALL(get_line_segment,camera,&index)||!marvel_original_line_drag_count(camera,o,&count))
                    return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                if(index<count-1){
                    if(!MLD_CALL(get_line_segment,camera,&index)||index==INT32_MAX||!MLD_CALL(set_line_segment,camera,index+1))
                        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                }
            }else{
                if(!marvel_original_line_drag_current_segment(camera,o,&segment)||!MLD_CALL(segment_start,segment,&start))
                    return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                if(*ratio_ref<=start){
                    if(!MLD_CALL(get_line_segment,camera,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                    if(index>0){
                        if(!MLD_CALL(get_line_segment,camera,&index)||index==INT32_MIN||!MLD_CALL(set_line_segment,camera,index-1))
                            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                    }
                }
            }
            if(!MLD_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_valid(waypoints)||
               !MLD_CALL(get_pos_at_ratio,waypoints,*ratio_ref,&result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
    }
    if(!MLD_CALL(set_line_ratio,camera,*ratio_ref))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MLD_CALL

typedef struct MarvelOriginalClosestMode0Ops {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_waypoints)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*clear_debug_positions)(void *,MarvelOriginalRepresentativeRef);
    bool (*clear_debug_weighted_positions)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_game_resolution)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*bind_line_drag)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalCameraLineDragOps **);
} MarvelOriginalClosestMode0Ops;
#define MCM0_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
/* Exact #4131 mode 0 entry through IL00cc only. Other modes require
 * separate original implementation; reject before source callbacks. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_get_closest_pos_mode0(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestMode0Ops *o,MarvelOriginalScreenVec2 requested,
    int32_t mode,float *ratio_ref,bool debug,MarvelOriginalScreenVec2 *out)
{
    if(mode!=0||!ratio_ref||!out||!o||!o->owns_camera||!marvel_original_representative_valid(camera)||!o->owns_camera(o->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef waypoints={0},settings={0};MarvelOriginalScreenVec2 zero,resolution,result;
    if(!MCM0_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_nullable(waypoints))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!waypoints.object){
        *ratio_ref=-3.4028234663852886e+38f;
        if(!MCM0_CALL(vector2_zero,&zero))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        *out=zero;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    if(debug&&(!MCM0_CALL(clear_debug_positions,camera)||!MCM0_CALL(clear_debug_weighted_positions,camera)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *ratio_ref=0.0f;
    if(!MCM0_CALL(vector2_zero,&zero)||!MCM0_CALL(get_engine_settings,&settings)||!marvel_original_representative_valid(settings)||
       !MCM0_CALL(get_game_resolution,settings,&resolution))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    const MarvelOriginalCameraLineDragOps *provider=NULL;
    if(!MCM0_CALL(bind_line_drag,camera,&provider)||
       marvel_original_beatemup_get_pos_from_line_drag(camera,provider,requested,ratio_ref,&result)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !o->owns_camera(o->ctx,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCM0_CALL
#endif
