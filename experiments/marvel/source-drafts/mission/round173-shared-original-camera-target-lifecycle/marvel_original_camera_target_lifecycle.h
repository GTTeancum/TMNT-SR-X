#ifndef MARVEL_ORIGINAL_CAMERA_TARGET_LIFECYCLE_H
#define MARVEL_ORIGINAL_CAMERA_TARGET_LIFECYCLE_H
#include "marvel_original_scene_screen_visibility.h"
#include <math.h>
typedef struct MarvelOriginalCameraTargetOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_targets)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*remove)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*force_reset_on_single_target)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_forced_spawn_pos)(void *,MarvelOriginalScreenVec3 *);
    bool (*get_vector3_zero)(void *,MarvelOriginalScreenVec3 *);
    bool (*vector3_not_equal)(void *,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3,bool *);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*update_position)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_game_resolution)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*disable_auto_force_reset)(void *,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalCameraTargetOps;
#define MCT_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_camera_target_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
static inline bool marvel_original_camera_target_count(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetOps *o,int32_t *count)
{
    MarvelOriginalRepresentativeRef targets={0};
    return MCT_CALL(get_targets,camera,&targets)&&marvel_original_representative_valid(targets)&&
        MCT_CALL(count,targets,count)&&*count>=0;
}
static inline bool marvel_original_camera_target_force_reset(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetOps *o)
{return MCT_CALL(set_force_reset,camera,true)&&MCT_CALL(update_position,camera,0.0f);}
/* Original #12959 first-target reset. Actual ordered X then Y, first X
 * exceed skips Y. NaN compares false, never forced reset from itself. */
static inline bool marvel_original_camera_target_axis_exceeds(MarvelOriginalRepresentativeRef camera,
    MarvelOriginalRepresentativeRef target,const MarvelOriginalCameraTargetOps *o,bool y,bool *out)
{
    MarvelOriginalScreenVec3 target_pos,camera_pos;MarvelOriginalScreenVec2 resolution;
    MarvelOriginalRepresentativeRef settings={0};
    if(!MCT_CALL(get_position,target,&target_pos)||!MCT_CALL(get_position,camera,&camera_pos))return false;
    float distance=fabsf(y?target_pos.y-camera_pos.y:target_pos.x-camera_pos.x);
    if(!MCT_CALL(get_engine_settings,&settings)||!marvel_original_representative_valid(settings)||
       !MCT_CALL(get_game_resolution,settings,&resolution))return false;
    *out=distance>(y?resolution.y:resolution.x);return true;
}
static inline MarvelOriginalRepresentativeResult marvel_original_camera_add_target(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetOps *o,MarvelOriginalRepresentativeRef target)
{
    if(!marvel_original_camera_target_owned(camera,o)||!marvel_original_representative_nullable(target))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!target.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    MarvelOriginalRepresentativeRef targets={0};bool contains,force;int32_t count;
    if(!MCT_CALL(get_targets,camera,&targets)||!marvel_original_representative_valid(targets)||
       !MCT_CALL(contains,targets,target,&contains))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(contains)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MCT_CALL(get_targets,camera,&targets)||!marvel_original_representative_valid(targets)||
       !MCT_CALL(add,targets,target)||!MCT_CALL(force_reset_on_single_target,camera,&force))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(force){
        if(!marvel_original_camera_target_count(camera,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(count==1){
            MarvelOriginalScreenVec3 forced,zero;bool unequal;
            if(!MCT_CALL(get_forced_spawn_pos,&forced)||!MCT_CALL(get_vector3_zero,&zero)||
               !MCT_CALL(vector3_not_equal,forced,zero,&unequal))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(unequal&&!marvel_original_camera_target_force_reset(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
    }
    /* Always fresh Count, even after earlier UpdatePosition changed state. */
    if(!marvel_original_camera_target_count(camera,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(count==1){
        bool exceeds,disabled;
        if(!marvel_original_camera_target_axis_exceeds(camera,target,o,false,&exceeds))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!exceeds&&!marvel_original_camera_target_axis_exceeds(camera,target,o,true,&exceeds))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(exceeds){
            if(!MCT_CALL(disable_auto_force_reset,camera,&disabled))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(!disabled&&!marvel_original_camera_target_force_reset(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #12960 null target return, actual list Remove and ignore bool. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_remove_target(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetOps *o,MarvelOriginalRepresentativeRef target)
{
    if(!marvel_original_camera_target_owned(camera,o)||!marvel_original_representative_nullable(target))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!target.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    MarvelOriginalRepresentativeRef list={0};bool ignored;
    if(!MCT_CALL(get_targets,camera,&list)||!marvel_original_representative_valid(list)||
       !MCT_CALL(remove,list,target,&ignored))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCT_CALL

typedef struct MarvelOriginalSceneCameraListOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_cameras)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*remove)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*set_adjust_cameras)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalSceneCameraListOps;
#define MSCAM_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
/* #13211/#13212 share actual scene camera collection, both set
 * _adjustCameras=true even duplicate Add or absent Remove. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_add_or_remove_camera(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneCameraListOps *o,MarvelOriginalRepresentativeRef camera,bool add)
{
    if(!o||!o->owns_scene||!marvel_original_representative_valid(scene)||!marvel_original_representative_nullable(camera)||!o->owns_scene(o->ctx,scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0};bool contains,ignored;
    if(!MSCAM_CALL(get_cameras,scene,&list)||!marvel_original_representative_valid(list))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(add){
        if(!MSCAM_CALL(contains,list,camera,&contains))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!contains&&(!MSCAM_CALL(get_cameras,scene,&list)||!marvel_original_representative_valid(list)||
           !MSCAM_CALL(add,list,camera)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else if(!MSCAM_CALL(remove,list,camera,&ignored))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MSCAM_CALL(set_adjust_cameras,scene,true))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSCAM_CALL
#endif
