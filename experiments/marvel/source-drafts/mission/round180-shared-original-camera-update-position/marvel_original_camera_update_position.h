#ifndef MARVEL_ORIGINAL_CAMERA_UPDATE_POSITION_H
#define MARVEL_ORIGINAL_CAMERA_UPDATE_POSITION_H
#include "marvel_original_beatemup_camera_clamp.h"
typedef struct MarvelOriginalCameraUpdateOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_speed_ratio)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*get_cheat_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_cheat_value)(void *,MarvelOriginalRepresentativeRef,int32_t,int32_t *);
    bool (*get_follow_pause)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual original virtual body, may bind derived helper below. */
    bool (*get_do_follow)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_force_reset)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*update_target_position)(void *,MarvelOriginalRepresentativeRef,float,bool);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*set_previous_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*get_dest_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*get_dest_follow_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*source_to_vector3)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec3 *);
    bool (*source_vector3_add)(void *,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3 *);
    bool (*set_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*set_current_follow_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*apply_camera_movement)(void *,MarvelOriginalRepresentativeRef,float);
} MarvelOriginalCameraUpdateOps;
#define MCU2_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_camera_update_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraUpdateOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
static inline bool marvel_original_camera_update_cheat(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraUpdateOps *o,int32_t *out)
{
    MarvelOriginalRepresentativeRef manager={0};
    return MCU2_CALL(get_cheat_manager,&manager)&&marvel_original_representative_valid(manager)&&MCU2_CALL(get_cheat_value,manager,7,out);
}
/* #12942 base UpdatePosition. Actual source state/provider methods
 * only, no inferred destination, physics or movement solver. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_update_position_base(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraUpdateOps *o,float delta)
{
    if(!marvel_original_camera_update_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef scene={0};float speed;int32_t cheat;bool pause,follow,force;
    if(!MCU2_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MCU2_CALL(get_speed_ratio,scene,&speed))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    delta/=speed;
    if(!marvel_original_camera_update_cheat(camera,o,&cheat))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool skip=cheat==1;
    if(!skip){
        if(!MCU2_CALL(get_follow_pause,camera,&pause))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        skip=pause;
        if(!skip){
            if(!MCU2_CALL(get_do_follow,camera,&follow))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            skip=!follow;
        }
    }
    if(skip){
        if(!MCU2_CALL(set_force_reset,camera,false))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    if(!MCU2_CALL(get_force_reset,camera,&force)||!MCU2_CALL(update_target_position,camera,delta,force)||
       !MCU2_CALL(get_force_reset,camera,&force))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(force||delta==0.0f){
        if(!marvel_original_camera_update_cheat(camera,o,&cheat))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        bool snap=cheat==0;
        if(!snap){
            if(!marvel_original_camera_update_cheat(camera,o,&cheat))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            snap=cheat==4;
        }
        if(snap){
            MarvelOriginalScreenVec3 pos,dest,offset3,sum;MarvelOriginalScreenVec2 offset;
            if(!MCU2_CALL(get_position,camera,&pos)||!MCU2_CALL(set_previous_position,camera,pos)||
               !MCU2_CALL(get_dest_position,camera,&dest)||!MCU2_CALL(get_dest_follow_offset,camera,&offset)||
               !MCU2_CALL(source_to_vector3,offset,&offset3)||!MCU2_CALL(source_vector3_add,dest,offset3,&sum)||
               !MCU2_CALL(set_position,camera,sum)||!MCU2_CALL(set_force_reset,camera,false)||
               !MCU2_CALL(get_dest_follow_offset,camera,&offset)||!MCU2_CALL(set_current_follow_offset,camera,offset))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
        }
    }
    if(!MCU2_CALL(apply_camera_movement,camera,delta))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCU2_CALL

typedef struct MarvelOriginalBeatEmUpUpdateOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    /* Actual binding to R179 same-camera takeover predicate and base
     * update provider. No extra source reads or alternate movement. */
    bool (*bind_takeover)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalBeatEmUpClampOps **);
    bool (*bind_base_update)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalCameraUpdateOps **);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_targets)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*targets_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_waypoints)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_permit_camera_bound_collisions)(void *,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalBeatEmUpUpdateOps;
#define MBU_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_beatemup_update_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpUpdateOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
static inline bool marvel_original_beatemup_update_takeover(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpUpdateOps *o,bool *out)
{
    const MarvelOriginalBeatEmUpClampOps *provider=NULL;
    return MBU_CALL(bind_takeover,camera,&provider)&&
        marvel_original_beatemup_camera_movement_taken_over(camera,provider,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&o->owns_camera(o->ctx,camera);
}
/* #4128 override takeover -> clear ForceReset, else direct base call. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_update_position(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpUpdateOps *o,float delta)
{
    if(!marvel_original_beatemup_update_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool takeover;
    if(!marvel_original_beatemup_update_takeover(camera,o,&takeover))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(takeover){
        if(!MBU_CALL(set_force_reset,camera,false))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else{
        const MarvelOriginalCameraUpdateOps *base=NULL;
        if(!MBU_CALL(bind_base_update,camera,&base)||
           marvel_original_camera_update_position_base(camera,base,delta)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !o->owns_camera(o->ctx,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* Original base #12862: actual Targets.Count>0. Derived #4092 OR
 * actual waypoints==null, only when base false. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_do_follow(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpUpdateOps *o,bool *out)
{
    if(!out||!marvel_original_beatemup_update_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},waypoints={0};int32_t count;
    if(!MBU_CALL(get_targets,camera,&list)||!marvel_original_representative_valid(list)||
       !MBU_CALL(targets_count,list,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(count>0){*out=true;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MBU_CALL(get_waypoints,camera,&waypoints)||!marvel_original_representative_nullable(waypoints))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=!waypoints.object;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #4095 original base #12865 literal true, then takeover false and
 * real PermitCameraBoundCollisions. No collision operation. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_collisions_enabled(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpUpdateOps *o,bool *out)
{
    if(!out||!marvel_original_beatemup_update_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool takeover,permit;
    if(!marvel_original_beatemup_update_takeover(camera,o,&takeover))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(takeover){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MBU_CALL(get_permit_camera_bound_collisions,camera,&permit))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=permit;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MBU_CALL
#endif
