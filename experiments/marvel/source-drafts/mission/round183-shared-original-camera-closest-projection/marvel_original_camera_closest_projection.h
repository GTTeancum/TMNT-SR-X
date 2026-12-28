#ifndef MARVEL_ORIGINAL_CAMERA_CLOSEST_PROJECTION_H
#define MARVEL_ORIGINAL_CAMERA_CLOSEST_PROJECTION_H
#include "marvel_original_camera_line_drag.h"
#include <float.h>
#include <math.h>
typedef struct MarvelOriginalClosestProjectionOps {
    /* Same actual entry providers as R182 mode0. New full method
     * supersedes the narrower mode0 entry adapter; line drag unchanged. */
    MarvelOriginalClosestMode0Ops entry;
    bool (*get_waypoint_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*waypoint_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*waypoint_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*waypoint_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_waypoint_length)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*vector2_ctor)(void *,float,float,MarvelOriginalScreenVec2 *);
    bool (*vector2_component_multiply)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_subtract)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_add)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_multiply_scalar)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*scalar_multiply_vector2)(void *,float,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_divide_scalar)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*vector2_dot)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,float *);
    bool (*vector2_length)(void *,MarvelOriginalScreenVec2,float *);
    bool (*vector2_normalize)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_not_equal)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,bool *);
    bool (*math_sign)(void *,float,int32_t *);
    bool (*set_horizontal_direction)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*get_debug_weighted)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_debug_positions)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*debug_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*debug_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*debug_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*debug_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*debug_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*debug_dispose)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalClosestProjectionOps;
#define MCP3_OWNER() (o->entry.owns_camera(o->entry.ctx,camera))
#define MCP3_CALL(op,...) (o->op&&o->op(o->entry.ctx,__VA_ARGS__)&&MCP3_OWNER())
#define MCP3_ENTRY(op,...) (o->entry.op&&o->entry.op(o->entry.ctx,__VA_ARGS__)&&MCP3_OWNER())
static inline bool marvel_original_closest_waypoint_list(MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestProjectionOps *o,
    MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef w={0};
    return MCP3_ENTRY(get_waypoints,camera,&w)&&marvel_original_representative_valid(w)&&
        MCP3_CALL(get_waypoint_list,w,out)&&marvel_original_representative_valid(*out);
}
static inline bool marvel_original_closest_waypoint_position(MarvelOriginalRepresentativeRef camera,
    const MarvelOriginalClosestProjectionOps *o,int32_t index,MarvelOriginalScreenVec2 *out)
{
    MarvelOriginalRepresentativeRef list={0},row={0};
    return marvel_original_closest_waypoint_list(camera,o,&list)&&MCP3_CALL(waypoint_item,list,index,&row)&&
        marvel_original_representative_valid(row)&&MCP3_CALL(waypoint_position,row,out);
}
static inline bool marvel_original_closest_dot_ratio(MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestProjectionOps *o,
    MarvelOriginalScreenVec2 requested,MarvelOriginalScreenVec2 start,MarvelOriginalScreenVec2 delta,float *out)
{
    MarvelOriginalScreenVec2 diff;float numerator,denominator;
    if(!MCP3_CALL(vector2_subtract,requested,start,&diff)||!MCP3_CALL(vector2_dot,diff,delta,&numerator)||
       !MCP3_CALL(vector2_dot,delta,delta,&denominator))return false;
    *out=numerator/denominator;return true;
}
static inline bool marvel_original_closest_point(MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestProjectionOps *o,
    MarvelOriginalScreenVec2 start,MarvelOriginalScreenVec2 delta,float ratio,bool scalar_first,MarvelOriginalScreenVec2 *out)
{
    MarvelOriginalScreenVec2 scaled;
    return (scalar_first?MCP3_CALL(scalar_multiply_vector2,ratio,delta,&scaled):MCP3_CALL(vector2_multiply_scalar,delta,ratio,&scaled))&&
        MCP3_CALL(vector2_add,start,scaled,out);
}
/* Original distance-to-previous comparison has discarded result; keep
 * actual Zero/Inequality call when reached, not an invented filter. */
static inline bool marvel_original_closest_discard_previous(MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestProjectionOps *o,
    MarvelOriginalScreenVec2 previous,float distance,bool clamped)
{
    MarvelOriginalScreenVec2 zero;bool ignored;
    return clamped||!(distance>0.0f)||(MCP3_ENTRY(vector2_zero,&zero)&&MCP3_CALL(vector2_not_equal,previous,zero,&ignored));
}
/* Distinct debug candidate rules for mode1/3; real 90-degree
 * projected distance is used only to qualify weighted debug point. */
static inline bool marvel_original_closest_debug_distance(MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestProjectionOps *o,
    int32_t mode,MarvelOriginalScreenVec2 requested,MarvelOriginalScreenVec2 start,MarvelOriginalScreenVec2 delta,
    MarvelOriginalScreenVec2 resolution,float *out)
{
    float ratio;MarvelOriginalScreenVec2 point,diff;
    if(!marvel_original_closest_dot_ratio(camera,o,requested,start,delta,&ratio))return false;
    *out=FLT_MAX;
    float low=mode==3?-0.1f:0.0f,high=mode==3?1.1f:1.0f;
    if(!(ratio>=low&&ratio<=high))return true;
    ratio=marvel_source_paris_clamp_single(ratio,0.0f,1.0f);
    if(!marvel_original_closest_point(camera,o,start,delta,ratio,true,&point)||
       !MCP3_CALL(vector2_subtract,requested,point,&diff))return false;
    if(fabsf(diff.x)<resolution.x&&fabsf(diff.y)<resolution.y)
        return MCP3_CALL(vector2_length,diff,out);
    return true;
}
static inline bool marvel_original_closest_weighted_add(MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestProjectionOps *o,
    int32_t mode,MarvelOriginalScreenVec2 point,float weight)
{
    MarvelOriginalRepresentativeRef list={0};MarvelOriginalScreenVec2 weighted;
    /* mode3 calculates weighted temp before reading field; mode1/2
     * load actual list field before multiplication. */
    if(mode==3){
        if(!MCP3_CALL(vector2_multiply_scalar,point,weight,&weighted)||
           !MCP3_CALL(get_debug_weighted,camera,&list))return false;
    }else{
        if(!MCP3_CALL(get_debug_weighted,camera,&list)||
           !MCP3_CALL(vector2_multiply_scalar,point,weight,&weighted))return false;
    }
    return marvel_original_representative_valid(list)&&MCP3_CALL(debug_add,list,weighted)&&
        MCP3_CALL(get_debug_positions,camera,&list)&&marvel_original_representative_valid(list)&&MCP3_CALL(debug_add,list,point);
}
/* Full original #4131: all original projection modes, including source
 * default/nonmatching enum values. Mode0 directly uses R182 #4129. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_get_closest_pos(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalClosestProjectionOps *o,MarvelOriginalScreenVec2 requested,
    int32_t mode,float *ratio_ref,MarvelOriginalScreenVec2 previous,float distance,bool debug,MarvelOriginalScreenVec2 *out)
{
    if(!ratio_ref||!out||!o||!o->entry.owns_camera||!marvel_original_representative_valid(camera)||!MCP3_OWNER())
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef waypoints={0},settings={0},list={0};MarvelOriginalScreenVec2 best,resolution;
    if(!MCP3_ENTRY(get_waypoints,camera,&waypoints)||!marvel_original_representative_nullable(waypoints))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!waypoints.object){
        *ratio_ref=-FLT_MAX;
        if(!MCP3_ENTRY(vector2_zero,&best))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        *out=best;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    float weight_sum=0.0f,best_distance=FLT_MAX,best_length=0.0f,total_length=0.0f;
    bool found=false;
    if(debug&&(!MCP3_ENTRY(clear_debug_positions,camera)||!MCP3_ENTRY(clear_debug_weighted_positions,camera)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *ratio_ref=0.0f;
    if(!MCP3_ENTRY(vector2_zero,&best)||!MCP3_ENTRY(get_engine_settings,&settings)||!marvel_original_representative_valid(settings)||
       !MCP3_ENTRY(get_game_resolution,settings,&resolution))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(mode==3){
        MarvelOriginalScreenVec2 factor;
        if(resolution.x>resolution.y)resolution.x=resolution.y;
        if(resolution.y>resolution.x)resolution.y=resolution.x;
        if(!MCP3_CALL(vector2_ctor,0.8f,0.3f,&factor)||!MCP3_CALL(vector2_component_multiply,resolution,factor,&resolution))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else if(mode==0){
        const MarvelOriginalCameraLineDragOps *line=NULL;
        if(!MCP3_ENTRY(bind_line_drag,camera,&line)||marvel_original_beatemup_get_pos_from_line_drag(camera,line,requested,ratio_ref,&best)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !MCP3_OWNER())return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        *out=best;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    float radius;
    if(!MCP3_CALL(vector2_length,resolution,&radius))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int32_t i=1;;++i){
        int32_t count;
        if(!marvel_original_closest_waypoint_list(camera,o,&list)||!MCP3_CALL(waypoint_count,list,&count)||count<0)
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)break;
        MarvelOriginalScreenVec2 start,end,delta,point,diff,normal;float segment_length,ratio,dist,debug_distance,sign_x;
        bool clamped=false;
        if(!marvel_original_closest_waypoint_position(camera,o,i-1,&start)||
           !marvel_original_closest_waypoint_position(camera,o,i,&end)||
           !MCP3_CALL(vector2_subtract,end,start,&delta)||!MCP3_CALL(vector2_length,delta,&segment_length))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(mode==2){
            if(!marvel_original_closest_dot_ratio(camera,o,requested,start,delta,&ratio))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(!(ratio>=0.0f&&ratio<=1.05f)){total_length+=segment_length;continue;}
            ratio=marvel_source_paris_clamp_single(ratio,0.0f,1.0f);
            sign_x=delta.x;
        }else if(mode==1||mode==3){
            if(mode==1){
                if(!MCP3_CALL(vector2_normalize,delta,&normal))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                ratio=fabsf(normal.x)>fabsf(normal.y)?(requested.x-start.x)/delta.x:(requested.y-start.y)/delta.y;
                sign_x=normal.x;
            }else{
                if(delta.x==0.0f&&delta.y==0.0f)ratio=1.0f;
                else if(delta.x!=0.0f&&fabsf(delta.x)>fabsf(delta.y))ratio=(requested.x-start.x)/delta.x;
                else ratio=(requested.y-start.y)/delta.y;
                sign_x=delta.x;
            }
            if(ratio<0.0f){ratio=0.0f;clamped=true;}
            else if(ratio>1.0f){ratio=1.0f;clamped=true;}
        }else{total_length+=segment_length;continue;}
        if(!marvel_original_closest_point(camera,o,start,delta,ratio,mode==2,&point)||
           !MCP3_CALL(vector2_subtract,requested,point,&diff)||!MCP3_CALL(vector2_length,diff,&dist)||
           !marvel_original_closest_discard_previous(camera,o,previous,distance,mode==2?false:clamped))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(debug){
            debug_distance=dist;
            if(mode!=2&&!marvel_original_closest_debug_distance(camera,o,mode,requested,start,delta,resolution,&debug_distance))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(debug_distance<radius){
                float weight=1.0f-debug_distance/radius;
                if(!marvel_original_closest_weighted_add(camera,o,mode,point,weight))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                weight_sum+=weight;
            }
        }
        /* Original local6 initialized false and never assigned again.
         * Thus strict lower distance wins; equal retains earlier. */
        if(dist<best_distance){
            int32_t sign;
            best=point;best_distance=dist;best_length=total_length+segment_length*ratio;
            if(!MCP3_CALL(math_sign,sign_x,&sign)||!MCP3_CALL(set_horizontal_direction,camera,sign))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            found=true;
        }
        total_length+=segment_length;
    }
    if(!found)*ratio_ref=-FLT_MAX;
    else{
        float length;
        if(!MCP3_ENTRY(get_waypoints,camera,&waypoints)||!marvel_original_representative_valid(waypoints)||
           !MCP3_CALL(get_waypoint_length,waypoints,&length))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        *ratio_ref=best_length/length;
    }
    if(debug){
        int32_t count;
        if(!MCP3_CALL(get_debug_weighted,camera,&list)||!marvel_original_representative_valid(list)||
           !MCP3_CALL(debug_count,list,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(count>1){
            MarvelOriginalScreenVec2 sum,weighted;MarvelOriginalRepresentativeRef e={0};
            if(!MCP3_ENTRY(vector2_zero,&sum)||!MCP3_CALL(get_debug_weighted,camera,&list)||!marvel_original_representative_valid(list)||
               !MCP3_CALL(debug_enumerator,list,&e)||!marvel_original_representative_valid(e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            bool complete=false;
            for(;;){
                bool more;
                if(!MCP3_CALL(debug_next,e,&more))break;
                if(!more){complete=true;break;}
                if(!MCP3_CALL(debug_current,e,&weighted)||!MCP3_CALL(vector2_add,sum,weighted,&sum))break;
            }
            if(!MCP3_OWNER()||!MCP3_CALL(debug_dispose,e)||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(!MCP3_CALL(vector2_divide_scalar,sum,weight_sum,&weighted)||!MCP3_ENTRY(vector2_zero,&sum)||
               marvel_original_beatemup_get_closest_pos(camera,o,weighted,mode==1?2:mode,ratio_ref,sum,0.0f,false,&best)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
               !MCP3_OWNER())return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
    }
    *out=best;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCP3_ENTRY
#undef MCP3_CALL
#undef MCP3_OWNER
#endif
