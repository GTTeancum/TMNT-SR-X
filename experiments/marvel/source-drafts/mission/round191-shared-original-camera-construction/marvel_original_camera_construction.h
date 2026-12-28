#ifndef MARVEL_ORIGINAL_CAMERA_CONSTRUCTION_H
#define MARVEL_ORIGINAL_CAMERA_CONSTRUCTION_H
#include "marvel_original_beatemup_camera_reset.h"
#include "marvel_original_camera_view_setters.h"
typedef struct MarvelOriginalCameraConstructorOps {
    void *ctx;
    bool (*owns)(void *,MarvelOriginalRepresentativeRef);
    bool (*store_zoom_field)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*new_targets)(void *,MarvelOriginalRepresentativeRef *);
    bool (*store_targets)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*base_game_object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_must_frame_actor_null)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_color_fade)(void *,MarvelOriginalRepresentativeRef *);
    bool (*set_fader)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual copied XNA Matrix value token, not a renderer allocation. */
    bool (*get_matrix_identity)(void *,MarvelOriginalRepresentativeRef *);
    bool (*set_render_projection)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*set_camera_type)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*get_renderer)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_renderer_screen_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_game_object_log)(void *,MarvelOriginalRepresentativeRef *);
    bool (*warn_renderer_not_initialized)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalCameraConstructorOps;
#define MCCON_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns(o->ctx,camera))
#define MCCON_VALID(r) marvel_original_representative_valid(r)
static inline bool mcc_ctor_editor(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraConstructorOps *o,bool *out)
{
    MarvelOriginalRepresentativeRef context={0};
    return MCCON_CALL(get_context_manager,&context)&&MCCON_VALID(context)&&MCCON_CALL(get_editor_mode,context,out);
}
/* Original ParisEngine #12857 constructor, before and after nonvirtual
 * GameObject2d .ctor, shared R186 fields and R176 actual Zoom setter. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_construct(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraConstructorOps *o,
    const MarvelOriginalCameraResetOps *r,const MarvelOriginalCameraViewOps *view)
{
    if(!o||!o->owns||!MCCON_VALID(camera)||!o->owns(o->ctx,camera)||!r||r->ctx!=o->ctx||!view||view->ctx!=o->ctx||
       !marvel_original_camera_reset_owned(camera,r)||!marvel_original_camera_view_owned(camera,view))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},fader={0},matrix={0},renderer={0},log={0};
    MarvelOriginalScreenRect empty;MarvelOriginalScreenVec2 zero,size;bool editor;
#define RCC(op,...) (r->op&&r->op(r->ctx,__VA_ARGS__)&&marvel_original_camera_reset_owned(camera,r)&&o->owns(o->ctx,camera))
    if((!marvel_original_camera_reset_vec2(camera,r,MARVEL_ORIGINAL_CAMERA_SHAKE_1EA7)||!o->owns(o->ctx,camera))||
       (!marvel_original_camera_reset_vec2(camera,r,MARVEL_ORIGINAL_CAMERA_SHAKE_PER_TICK_1EA9)||!o->owns(o->ctx,camera))||
       !RCC(rectangle_empty,&empty)||!RCC(write_locked_zone,camera,empty)||
       (!marvel_original_camera_reset_vec3(camera,r,MARVEL_ORIGINAL_CAMERA_PREVIOUS_POSITION_1EAB)||!o->owns(o->ctx,camera))||
       (!marvel_original_camera_reset_vec3(camera,r,MARVEL_ORIGINAL_CAMERA_DEST_POSITION_1EAC)||!o->owns(o->ctx,camera))||
       (!marvel_original_camera_reset_vec3(camera,r,MARVEL_ORIGINAL_CAMERA_SPEED_1EAD)||!o->owns(o->ctx,camera))||
       (!marvel_original_camera_reset_vec2(camera,r,MARVEL_ORIGINAL_CAMERA_DEST_FOLLOW_OFFSET_1EAE)||!o->owns(o->ctx,camera))||
       (!marvel_original_camera_reset_vec2(camera,r,MARVEL_ORIGINAL_CAMERA_CURRENT_FOLLOW_OFFSET_1EAF)||!o->owns(o->ctx,camera))||
       (!marvel_original_camera_reset_vec2(camera,r,MARVEL_ORIGINAL_CAMERA_FOLLOW_OFFSET_SPEED_1EB0)||!o->owns(o->ctx,camera))||!o->owns(o->ctx,camera))
        goto incomplete;
    for(int k=0;k<3;++k){
        if(!RCC(new_group_list,(MarvelOriginalCameraResetList)k,&list)||!MCCON_VALID(list)||
           !RCC(write_group_list,camera,(MarvelOriginalCameraResetList)k,list))goto incomplete;
    }
    if((!marvel_original_camera_reset_vec2(camera,r,MARVEL_ORIGINAL_CAMERA_GROUP_POSITION_1EB6)||!o->owns(o->ctx,camera))||!o->owns(o->ctx,camera)||
       !MCCON_CALL(store_zoom_field,camera,1.0f)||!MCCON_CALL(new_targets,&list)||!MCCON_VALID(list)||!MCCON_CALL(store_targets,camera,list)||
       !MCCON_CALL(base_game_object_ctor,camera)||!MCCON_CALL(set_must_frame_actor_null,camera)||
       !RCC(vector2_zero,&zero)||!RCC(set_size,camera,zero)||
       marvel_original_camera_set_zoom(camera,view,1.0f)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->owns(o->ctx,camera)||
       !MCCON_CALL(new_color_fade,&fader)||!MCCON_VALID(fader)||!MCCON_CALL(set_fader,camera,fader)||
       !mcc_ctor_editor(camera,o,&editor)||!RCC(set_start_faded_out,camera,!editor)||
       !MCCON_CALL(get_matrix_identity,&matrix)||!MCCON_VALID(matrix)||!MCCON_CALL(set_render_projection,camera,matrix)||
       !RCC(set_force_reset,camera,true)||!RCC(set_use_last_vertical_delta,camera,false)||!RCC(set_hud_null,camera)||
       !RCC(set_follow_max_speed,camera,60.0f)||!RCC(set_follow_accel,camera,400.0f)||
       !RCC(vector2_zero,&zero)||!RCC(set_shake_offset,camera,zero)||!MCCON_CALL(set_camera_type,camera,0)||
       !MCCON_CALL(get_renderer,&renderer)||!marvel_original_representative_nullable(renderer))
        goto incomplete;
    if(renderer.object){
        if(!MCCON_CALL(get_renderer,&renderer)||!MCCON_VALID(renderer)||!MCCON_CALL(get_renderer_screen_size,renderer,&size)||
           !RCC(set_size,camera,size))goto incomplete;
    }else if(!MCCON_CALL(get_game_object_log,&log)||!MCCON_VALID(log)||!MCCON_CALL(warn_renderer_not_initialized,log))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
#undef RCC
}
typedef enum MarvelOriginalBeatCameraCtorVec2Field {
    MBCCTOR_POS_ON_PATH_9EE,MBCCTOR_PREVIOUS_POS_ON_PATH_9EF,MBCCTOR_POS_PATH_FLAT_9F0,MBCCTOR_POS_PATH_90_9F1,
    MBCCTOR_LINE_PROJECTION_9F4,MBCCTOR_LINE_SEARCH_9F5
} MarvelOriginalBeatCameraCtorVec2Field;
typedef enum MarvelOriginalBeatCameraCtorListField {MBCCTOR_DEBUG_POS_9F2,MBCCTOR_DEBUG_WEIGHTED_9F3} MarvelOriginalBeatCameraCtorListField;
typedef struct MarvelOriginalBeatCameraConstructorOps {
    void *ctx;
    bool (*owns)(void *,MarvelOriginalRepresentativeRef);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*store_vec2)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalBeatCameraCtorVec2Field,MarvelOriginalScreenVec2);
    bool (*new_debug_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*store_debug_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalBeatCameraCtorListField,MarvelOriginalRepresentativeRef);
    bool (*store_line_drag_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*store_screen_y_navigatable_estate)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*store_permit_camera_bound_collisions)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*clear_camblock_list)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalBeatCameraConstructorOps;
#define MBCTOR_CALL(op,...) (d->op&&d->op(d->ctx,__VA_ARGS__)&&d->owns(d->ctx,camera))
static inline bool mbctor_vec2(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatCameraConstructorOps *d,MarvelOriginalBeatCameraCtorVec2Field f)
{
    MarvelOriginalScreenVec2 z;
    return MBCTOR_CALL(vector2_zero,&z)&&MBCTOR_CALL(store_vec2,camera,f,z);
}
/* Original Game.exe #4089 .ctor; derived fields precede base .ctor,
 * then actual repeated CameraType=0 nonvirtual setter. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_construct(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatCameraConstructorOps *d,const MarvelOriginalCameraConstructorOps *o,
    const MarvelOriginalCameraResetOps *r,const MarvelOriginalCameraViewOps *view)
{
    if(!d||!d->owns||!MCCON_VALID(camera)||!d->owns(d->ctx,camera)||!o||o->ctx!=d->ctx||!o->owns||
       !r||r->ctx!=d->ctx||!view||view->ctx!=d->ctx)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0};
    for(int k=0;k<4;++k)if(!mbctor_vec2(camera,d,(MarvelOriginalBeatCameraCtorVec2Field)k))goto incomplete;
    for(int k=0;k<2;++k)if(!MBCTOR_CALL(new_debug_list,&list)||!MCCON_VALID(list)||
       !MBCTOR_CALL(store_debug_list,camera,(MarvelOriginalBeatCameraCtorListField)k,list))goto incomplete;
    if(!mbctor_vec2(camera,d,MBCCTOR_LINE_PROJECTION_9F4)||!mbctor_vec2(camera,d,MBCCTOR_LINE_SEARCH_9F5)||
       !MBCTOR_CALL(store_line_drag_ratio,camera,-1.0f)||!MBCTOR_CALL(store_screen_y_navigatable_estate,camera,1.0f)||
       !MBCTOR_CALL(store_permit_camera_bound_collisions,camera,true)||
       marvel_original_camera_construct(camera,o,r,view)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!d->owns(d->ctx,camera)||
       !MCCON_CALL(set_camera_type,camera,0)||!d->owns(d->ctx,camera))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* Original #4110 Init: editor skips actual type lookup; base R186 Init
 * always follows. Real R187 generic cache/first lookup, not duplicate. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_init(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraConstructorOps *o,
    const MarvelOriginalBeatResetOps *d,const MarvelOriginalCameraResetOps *r)
{
    if(!o||!o->owns||!MCCON_VALID(camera)||!o->owns(o->ctx,camera)||!d||d->ctx!=o->ctx||!d->owns||
       !d->owns(d->ctx,camera)||!r||r->ctx!=o->ctx)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool editor;
    if(!mcc_ctor_editor(camera,o,&editor)||(!editor&&!mbr_first(camera,d,MBR_TYPE_WAYPOINT_CONTAINER_20,MBR_WAYPOINTS))||
       marvel_original_camera_init(camera,r)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->owns(o->ctx,camera)||!d->owns(d->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* Original #4113 Uninit: direct base then null waypoint/sequencer,
 * optional retained camBlocks.Clear, then null block/cutscene. Does not
 * null camBlocks itself. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_uninit(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatCameraConstructorOps *d,
    const MarvelOriginalBeatResetOps *b,const MarvelOriginalCameraResetOps *r)
{
    if(!d||!d->owns||!MCCON_VALID(camera)||!d->owns(d->ctx,camera)||!b||b->ctx!=d->ctx||!b->owns||!b->owns(b->ctx,camera)||
       !r||r->ctx!=d->ctx)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},null={0};
#define DBC(op,...) (b->op&&b->op(b->ctx,__VA_ARGS__)&&b->owns(b->ctx,camera)&&d->owns(d->ctx,camera))
    if(marvel_original_camera_uninit(camera,r)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!d->owns(d->ctx,camera)||
       !DBC(set_ref,camera,MBR_WAYPOINTS,null)||!DBC(set_ref,camera,MBR_SEQUENCER,null)||!DBC(get_ref,camera,MBR_CAMBLOCKS,&list)||
       !marvel_original_representative_nullable(list)||(list.object&&!MBCTOR_CALL(clear_camblock_list,list))||
       !DBC(set_ref,camera,MBR_CAMERA_BLOCK,null)||!DBC(set_ref,camera,MBR_CURRENT_CUTSCENE,null))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
#undef DBC
}
#undef MBCTOR_CALL
#undef MCCON_CALL
#undef MCCON_VALID
#endif
