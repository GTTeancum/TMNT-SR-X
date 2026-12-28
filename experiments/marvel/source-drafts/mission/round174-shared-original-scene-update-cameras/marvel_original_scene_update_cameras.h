#ifndef MARVEL_ORIGINAL_SCENE_UPDATE_CAMERAS_H
#define MARVEL_ORIGINAL_SCENE_UPDATE_CAMERAS_H
#include "marvel_original_scene_screen_visibility.h"
typedef struct MarvelOriginalSceneUpdateCameraOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*get_cameras)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_renderer)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_screen_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*set_render_view)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenRect);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*set_zoom)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*set_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*get_scene_camera_type)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*set_camera_type)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*get_current_camera_index)(void *,MarvelOriginalRepresentativeRef,int32_t *);
} MarvelOriginalSceneUpdateCameraOps;
#define MCU_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
static inline bool marvel_original_scene_update_camera_owned(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneUpdateCameraOps *o)
{return o&&o->owns_scene&&marvel_original_representative_valid(scene)&&o->owns_scene(o->ctx,scene);}
static inline bool marvel_original_scene_camera_count(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneUpdateCameraOps *o,int32_t *out)
{
    MarvelOriginalRepresentativeRef list={0};
    return MCU_CALL(get_cameras,scene,&list)&&marvel_original_representative_valid(list)&&
        MCU_CALL(get_count,list,out)&&*out>=0;
}
static inline bool marvel_original_scene_camera_item(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneUpdateCameraOps *o,
    int32_t index,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef list={0};
    return MCU_CALL(get_cameras,scene,&list)&&marvel_original_representative_valid(list)&&
        MCU_CALL(get_item,list,index,out)&&marvel_original_representative_nullable(*out);
}
/* #13239 actual camera viewport setup, not camera movement or renderer.
 * Provider must implement real SetRenderView/Zoom/Position/CameraType
 * source calls. No source activation added. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_update_cameras(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneUpdateCameraOps *o)
{
    if(!marvel_original_scene_update_camera_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec2 offset,screen;
    MarvelOriginalRepresentativeRef renderer={0};int32_t count;
    if(!MCU_CALL(get_vector2_zero,&offset)||!marvel_original_scene_camera_count(scene,o,&count))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    float zoom=count>1?0.5f:1.0f;
    if(!MCU_CALL(get_renderer,&renderer)||!marvel_original_representative_valid(renderer)||
       !MCU_CALL(get_screen_size,renderer,&screen)||!marvel_original_scene_camera_count(scene,o,&count))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    float width=screen.x,height=screen.y;
    if(count>1){height/=2.0f;width/=2.0f;}
    for(int32_t i=0;;++i){
        MarvelOriginalRepresentativeRef camera={0},manager={0},source={0},target={0};
        MarvelOriginalScreenRect view;MarvelOriginalScreenVec3 pos;bool editor;int32_t style;
        if(!marvel_original_scene_camera_count(scene,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)break;
        if(!marvel_original_scene_camera_item(scene,o,i,&camera)||!marvel_original_representative_valid(camera)||
           !marvel_original_screen_conv_i4(offset.x,&view.x)||!marvel_original_screen_conv_i4(offset.y,&view.y)||
           !marvel_original_screen_conv_i4(width,&view.width)||!marvel_original_screen_conv_i4(height,&view.height)||
           !MCU_CALL(set_render_view,camera,view)||
           !MCU_CALL(get_context_manager,&manager)||!marvel_original_representative_valid(manager)||
           !MCU_CALL(get_editor_mode,manager,&editor))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!editor){
            if(!marvel_original_scene_camera_item(scene,o,i,&camera)||!marvel_original_representative_valid(camera)||
               !MCU_CALL(set_zoom,camera,zoom))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
        /* Original source self-assignment uses distinct fresh Item
         * reads: retain setter target before getter source. */
        if(!marvel_original_scene_camera_item(scene,o,i,&target)||!marvel_original_representative_valid(target)||
           !marvel_original_scene_camera_item(scene,o,i,&source)||!marvel_original_representative_valid(source)||
           !MCU_CALL(get_position,source,&pos)||!MCU_CALL(set_position,target,pos))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        offset.x+=width;
        if(offset.x>=screen.x){
            offset.x=0.0f;
            if(!marvel_original_scene_camera_count(scene,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(count==3&&i==1)offset.x+=width;
            offset.y+=height;
        }
        if(!marvel_original_scene_camera_item(scene,o,i,&camera)||!marvel_original_representative_valid(camera)||
           !MCU_CALL(get_scene_camera_type,scene,&style)||!MCU_CALL(set_camera_type,camera,style))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #13108 get_CurrentCamera original backing index reads: negative
 * then range check against actual list.Count, then fresh list and index. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_current_camera(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneUpdateCameraOps *o,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_scene_update_camera_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t index,count;MarvelOriginalRepresentativeRef list={0},camera={0};
    if(!MCU_CALL(get_current_camera_index,scene,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(index<0){*out=camera;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MCU_CALL(get_current_camera_index,scene,&index)||
       !marvel_original_scene_camera_count(scene,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(index>=count){*out=camera;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MCU_CALL(get_cameras,scene,&list)||!marvel_original_representative_valid(list)||
       !MCU_CALL(get_current_camera_index,scene,&index)||
       !MCU_CALL(get_item,list,index,&camera)||!marvel_original_representative_nullable(camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=camera;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCU_CALL
#endif
