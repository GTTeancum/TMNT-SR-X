#ifndef MARVEL_ORIGINAL_CAMERA_VIEW_SETTERS_H
#define MARVEL_ORIGINAL_CAMERA_VIEW_SETTERS_H
#include "marvel_original_scene_update_cameras.h"
typedef struct MarvelOriginalCameraViewOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*store_zoom)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_renderer)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_total_scale)(void *,MarvelOriginalRepresentativeRef,float *);
    /* Actual copied source Viewport value; the provider's value token
     * retains unchanged fields, not an invented render target/layout. */
    bool (*get_render_view)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*viewport_set_x)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*viewport_set_y)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*viewport_set_width)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*viewport_set_height)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*set_render_view)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*set_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
} MarvelOriginalCameraViewOps;
#define MCV_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_camera_view_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraViewOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
/* Original #12861 setter does its own fresh EditorMode check. The
 * requested factor is stored ONLY in editor; gameplay stores 1.0. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_set_zoom(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraViewOps *o,float requested)
{
    if(!marvel_original_camera_view_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef manager={0};bool editor;
    if(!MCV_CALL(get_context_manager,&manager)||!marvel_original_representative_valid(manager)||
       !MCV_CALL(get_editor_mode,manager,&editor)||!MCV_CALL(store_zoom,camera,editor?requested:1.0f))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #12949 SetRenderView: scale integer operands into a copied actual
 * viewport, store it, then source Size uses unscaled width/height. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_set_render_view(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraViewOps *o,MarvelOriginalScreenRect input)
{
    if(!marvel_original_camera_view_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef renderer={0},viewport={0};float scale;int32_t value;
    if(!MCV_CALL(get_renderer,&renderer)||!marvel_original_representative_valid(renderer)||
       !MCV_CALL(get_total_scale,renderer,&scale)||!MCV_CALL(get_render_view,camera,&viewport)||
       !marvel_original_representative_valid(viewport)||
       !marvel_original_screen_conv_i4((float)input.x*scale,&value)||!MCV_CALL(viewport_set_x,viewport,value)||
       !marvel_original_screen_conv_i4((float)input.y*scale,&value)||!MCV_CALL(viewport_set_y,viewport,value)||
       !marvel_original_screen_conv_i4((float)input.width*scale,&value)||!MCV_CALL(viewport_set_width,viewport,value)||
       !marvel_original_screen_conv_i4((float)input.height*scale,&value)||!MCV_CALL(viewport_set_height,viewport,value)||
       !MCV_CALL(set_render_view,camera,viewport)||
       !MCV_CALL(set_size,camera,((MarvelOriginalScreenVec2){(float)input.width,(float)input.height})))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCV_CALL

typedef struct MarvelOriginalSceneCameraAdjustRef {
    MarvelOriginalRepresentativeRef scene;
    const void *adjust_backing;
} MarvelOriginalSceneCameraAdjustRef;
typedef struct MarvelOriginalSceneCameraAdjustOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalSceneCameraAdjustRef *);
    bool (*get_adjust)(void *,const MarvelOriginalSceneCameraAdjustRef *,bool *);
    bool (*set_adjust)(void *,const MarvelOriginalSceneCameraAdjustRef *,bool);
    /* Actual ownership mapping only for R174 same Scene update. */
    bool (*bind_update)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalSceneUpdateCameraOps **);
} MarvelOriginalSceneCameraAdjustOps;
static inline bool marvel_original_scene_camera_adjust_owned(const MarvelOriginalSceneCameraAdjustRef *r,const MarvelOriginalSceneCameraAdjustOps *o)
{return r&&o&&o->owns&&marvel_original_representative_valid(r->scene)&&r->adjust_backing&&o->owns(o->ctx,r);}
#define MCA_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_scene_camera_adjust_owned(r,o))
/* Original #13205 IL02e2-02f7 only. Same actual flag as R173; true
 * is cleared before UpdateCameras, no second clear afterward. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_adjust_cameras_if_requested(
    const MarvelOriginalSceneCameraAdjustRef *r,const MarvelOriginalSceneCameraAdjustOps *o)
{
    if(!marvel_original_scene_camera_adjust_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool requested;
    if(!MCA_CALL(get_adjust,r,&requested))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(requested){
        const MarvelOriginalSceneUpdateCameraOps *provider=NULL;
        if(!MCA_CALL(set_adjust,r,false)||!MCA_CALL(bind_update,r->scene,&provider)||
           marvel_original_scene_update_cameras(r->scene,provider)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !marvel_original_scene_camera_adjust_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCA_CALL
#endif
