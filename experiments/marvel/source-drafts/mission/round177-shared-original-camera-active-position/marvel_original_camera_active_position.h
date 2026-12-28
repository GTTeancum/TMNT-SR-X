#ifndef MARVEL_ORIGINAL_CAMERA_ACTIVE_POSITION_H
#define MARVEL_ORIGINAL_CAMERA_ACTIVE_POSITION_H
#include "marvel_original_camera_target_lifecycle.h"
typedef struct MarvelOriginalCameraActiveOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    /* Nonvirtual original GameObject2d.set_Active #9421, including its
     * actual collision invalidation before backing store. */
    bool (*base_set_active)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_cameras)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*contains_camera)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_targets)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_targets)(void *,MarvelOriginalRepresentativeRef);
    /* Actual current Scene ownership mapping. R173 source Add/Remove
     * executes directly, not a duplicate list mutation. */
    bool (*bind_camera_list)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalSceneCameraListOps **);
} MarvelOriginalCameraActiveOps;
#define MAA_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
/* #12917 camera virtual set_Active. Branch on passed value; original
 * base setter is always called even if value is unchanged. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_set_active(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraActiveOps *o,bool active)
{
    if(!o||!o->owns_camera||!marvel_original_representative_valid(camera)||!o->owns_camera(o->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!MAA_CALL(base_set_active,camera,active))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalRepresentativeRef scene={0},list={0};const MarvelOriginalSceneCameraListOps *provider=NULL;bool contains;
    if(active){
        if(!MAA_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
           !MAA_CALL(get_cameras,scene,&list)||!marvel_original_representative_valid(list)||
           !MAA_CALL(contains_camera,list,camera,&contains))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(contains)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
        if(!MAA_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
           !MAA_CALL(bind_camera_list,scene,&provider)||
           marvel_original_scene_add_or_remove_camera(scene,provider,camera,true)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !o->owns_camera(o->ctx,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else{
        if(!MAA_CALL(get_targets,camera,&list)||!marvel_original_representative_valid(list)||
           !MAA_CALL(clear_targets,list)||!MAA_CALL(get_active_scene,&scene)||!marvel_original_representative_nullable(scene))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!scene.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
        if(!MAA_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
           !MAA_CALL(bind_camera_list,scene,&provider)||
           marvel_original_scene_add_or_remove_camera(scene,provider,camera,false)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !o->owns_camera(o->ctx,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MAA_CALL

typedef struct MarvelOriginalCameraPositionOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_resolution)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_disable_auto_force_reset)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_force_reset)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual virtual #12943 two Vector3 operands; base implementation
     * ignores second operand, but an actual override may use it. */
    bool (*clamp_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3 *);
    /* Nonvirtual actual GameObject2d.set_Position #9385. */
    bool (*base_set_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
} MarvelOriginalCameraPositionOps;
#define MCPOS_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
/* Original #12911 set_Position first snapshots CURRENT position, then
 * compares it to fresh actual getters. It does NOT compare requested
 * position to current for the ForceReset threshold. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_set_position(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraPositionOps *o,MarvelOriginalScreenVec3 requested)
{
    if(!o||!o->owns_camera||!marvel_original_representative_valid(camera)||!o->owns_camera(o->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec3 old,current,clamped;MarvelOriginalScreenVec2 resolution;
    MarvelOriginalRepresentativeRef settings={0};bool exceeds,disabled,force;
    if(!MCPOS_CALL(get_position,camera,&old)||!MCPOS_CALL(get_position,camera,&current))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    float distance=fabsf(old.x-current.x);
    if(!MCPOS_CALL(get_engine_settings,&settings)||!marvel_original_representative_valid(settings)||
       !MCPOS_CALL(get_resolution,settings,&resolution))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    exceeds=distance>resolution.x/2.0f;
    if(!exceeds){
        if(!MCPOS_CALL(get_position,camera,&current))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        distance=fabsf(old.y-current.y);
        if(!MCPOS_CALL(get_engine_settings,&settings)||!marvel_original_representative_valid(settings)||
           !MCPOS_CALL(get_resolution,settings,&resolution))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        exceeds=distance>resolution.y/2.0f;
    }
    if(exceeds&&(!MCPOS_CALL(get_disable_auto_force_reset,camera,&disabled)||
       !MCPOS_CALL(set_force_reset,camera,!disabled)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MCPOS_CALL(get_force_reset,camera,&force)||
       !MCPOS_CALL(clamp_position,camera,requested,force?requested:old,&clamped)||
       !MCPOS_CALL(base_set_position,camera,clamped))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCPOS_CALL
#endif
