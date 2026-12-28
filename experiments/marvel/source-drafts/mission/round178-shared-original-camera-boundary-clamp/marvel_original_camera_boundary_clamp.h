#ifndef MARVEL_ORIGINAL_CAMERA_BOUNDARY_CLAMP_H
#define MARVEL_ORIGINAL_CAMERA_BOUNDARY_CLAMP_H
#include "marvel_original_scene_screen_visibility.h"
#include "marvel_source_input_action_value.h"
typedef struct MarvelOriginalCameraBoundaryOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_cheat_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_cheat_value)(void *,MarvelOriginalRepresentativeRef,int32_t,int32_t *);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_lock_camera)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_camera_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_zoom)(void *,MarvelOriginalRepresentativeRef,float *);
    /* Actual external XNA value operators and framework Math.Max: do
     * not guess reciprocal, rounding, NaN, or signed zero behavior. */
    bool (*vector2_divide_scalar)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*get_scene_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_collision_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_tile_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_tile_scale)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*vector2_multiply_scalar)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*math_max_single)(void *,float,float,float *);
} MarvelOriginalCameraBoundaryOps;
#define MCB_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
/* Original base #12943 ClampPositionToBoundaries(requested,previous).
 * The base method does not read arg2; actual virtual overrides retain
 * their own method behavior. This computes a value only, no position
 * store, physics, camera activation, or fallback bounds. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_clamp_position_base(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraBoundaryOps *o,
    MarvelOriginalScreenVec3 requested,MarvelOriginalScreenVec3 previous,MarvelOriginalScreenVec3 *out)
{
    (void)previous;
    if(!out||!o||!o->owns_camera||!marvel_original_representative_valid(camera)||!o->owns_camera(o->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef cheat={0},scene={0},playfield={0},layer={0};
    int32_t value,tile_scale;bool locked;
    if(!MCB_CALL(get_cheat_manager,&cheat)||!marvel_original_representative_valid(cheat)||
       !MCB_CALL(get_cheat_value,cheat,7,&value))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(value==4){*out=requested;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MCB_CALL(get_active_scene,&scene)||!marvel_original_representative_nullable(scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!scene.object){*out=requested;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MCB_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MCB_CALL(get_editor_lock_camera,scene,&locked))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!locked){*out=requested;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MCB_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MCB_CALL(get_playfield,scene,&playfield)||!marvel_original_representative_nullable(playfield))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!playfield.object){*out=requested;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    MarvelOriginalScreenVec2 size,view,offset,tile,bounds,maximum;float zoom;
    if(!MCB_CALL(get_camera_size,camera,&size)||!MCB_CALL(get_zoom,camera,&zoom)||
       !MCB_CALL(vector2_divide_scalar,size,zoom,&view)||
       !MCB_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MCB_CALL(get_scene_offset,scene,&offset))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    view.x-=offset.x*2.0f;
    if(!MCB_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MCB_CALL(get_scene_offset,scene,&offset))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    view.y-=offset.y*2.0f;
    if(!MCB_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MCB_CALL(get_playfield,scene,&playfield)||!marvel_original_representative_valid(playfield)||
       !MCB_CALL(get_collision_layer,playfield,&layer)||!marvel_original_representative_valid(layer)||
       !MCB_CALL(get_tile_size,layer,&tile)||!MCB_CALL(get_tile_scale,layer,&tile_scale)||
       !MCB_CALL(vector2_multiply_scalar,tile,(float)tile_scale,&bounds)||
       !MCB_CALL(math_max_single,0.0f,bounds.x-view.x,&maximum.x)||
       !MCB_CALL(math_max_single,0.0f,bounds.y-view.y,&maximum.y))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    requested.x=marvel_source_paris_clamp_single(requested.x,0.0f,maximum.x);
    requested.y=marvel_source_paris_clamp_single(requested.y,0.0f,maximum.y);
    requested.z=0.0f;
    *out=requested;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCB_CALL
#endif
