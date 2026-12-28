#ifndef MARVEL_ORIGINAL_BEATEMUP_CAMERA_CLAMP_H
#define MARVEL_ORIGINAL_BEATEMUP_CAMERA_CLAMP_H
#include "marvel_original_camera_boundary_clamp.h"
typedef enum MarvelOriginalCameraZoneEdge {
    MARVEL_ORIGINAL_ZONE_LEFT,MARVEL_ORIGINAL_ZONE_RIGHT,
    MARVEL_ORIGINAL_ZONE_TOP,MARVEL_ORIGINAL_ZONE_BOTTOM
} MarvelOriginalCameraZoneEdge;
typedef struct MarvelOriginalBeatEmUpClampOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_camera_block)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_current_cutscene)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_takeover_camera)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_zoom)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*vector2_divide_scalar)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_scene_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    /* Actual original #702 CameraBlockTrigger.ZoneAtWorldPos. */
    bool (*get_zone_world)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenRect *);
    /* Actual XNA Rectangle property, evaluated only when reached. */
    bool (*get_zone_edge)(void *,MarvelOriginalScreenRect,MarvelOriginalCameraZoneEdge,int32_t *);
    /* Actual base camera source owner mapping for #12943 R178. */
    bool (*bind_base_clamp)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalCameraBoundaryOps **);
} MarvelOriginalBeatEmUpClampOps;
#define MBC_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_beatemup_clamp_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpClampOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
/* #4093 InCutscene purely reads current reference; #4096 reads it
 * again only if InCutscene true, then actual TakeoverCamera getter. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_movement_taken_over(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpClampOps *o,bool *out)
{
    if(!out||!marvel_original_beatemup_clamp_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef cutscene={0};bool takeover;
    if(!MBC_CALL(get_current_cutscene,camera,&cutscene)||!marvel_original_representative_nullable(cutscene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!cutscene.object){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MBC_CALL(get_current_cutscene,camera,&cutscene)||!marvel_original_representative_valid(cutscene)||
       !MBC_CALL(get_takeover_camera,cutscene,&takeover))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=takeover;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #4125 ClampToCameraBlock uses directional rejection: retain previous
 * axis when moving out past corresponding edge, not clamp to edge. */
static inline bool marvel_original_beatemup_clamp_axis(MarvelOriginalRepresentativeRef camera,
    const MarvelOriginalBeatEmUpClampOps *o,MarvelOriginalScreenRect zone,
    MarvelOriginalCameraZoneEdge low,MarvelOriginalCameraZoneEdge high,float extent,float previous,float *value)
{
    int32_t edge;
    if(*value<previous){
        if(!MBC_CALL(get_zone_edge,zone,low,&edge))return false;
        if(*value<(float)edge){*value=previous;return true;}
    }
    if(*value>previous){
        if(!MBC_CALL(get_zone_edge,zone,high,&edge))return false;
        if(*value+extent>(float)edge)*value=previous;
    }
    return true;
}
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_clamp_to_camera_block(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpClampOps *o,
    MarvelOriginalScreenVec3 requested,MarvelOriginalScreenVec3 previous,MarvelOriginalScreenVec3 *out)
{
    if(!out||!marvel_original_beatemup_clamp_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec2 size,extent,offset;float zoom;
    MarvelOriginalRepresentativeRef scene={0},block={0};MarvelOriginalScreenRect zone;
    if(!MBC_CALL(get_size,camera,&size)||!MBC_CALL(get_zoom,camera,&zoom)||
       !MBC_CALL(vector2_divide_scalar,size,zoom,&extent)||
       !MBC_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MBC_CALL(get_scene_offset,scene,&offset))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    extent.x-=offset.x*2.0f;
    if(!MBC_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MBC_CALL(get_scene_offset,scene,&offset))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    extent.y-=offset.y*2.0f;
    if(!MBC_CALL(get_camera_block,camera,&block)||!marvel_original_representative_valid(block)||
       !MBC_CALL(get_zone_world,block,&zone)||
       !marvel_original_beatemup_clamp_axis(camera,o,zone,MARVEL_ORIGINAL_ZONE_LEFT,MARVEL_ORIGINAL_ZONE_RIGHT,extent.x,previous.x,&requested.x)||
       !marvel_original_beatemup_clamp_axis(camera,o,zone,MARVEL_ORIGINAL_ZONE_TOP,MARVEL_ORIGINAL_ZONE_BOTTOM,extent.y,previous.y,&requested.y))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=requested;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* Actual Game.exe #4126 override. Optional block-specific result then
 * unconditional original nonvirtual base #12943, same previous arg. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_camera_clamp_position(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalBeatEmUpClampOps *o,
    MarvelOriginalScreenVec3 requested,MarvelOriginalScreenVec3 previous,MarvelOriginalScreenVec3 *out)
{
    if(!out||!marvel_original_beatemup_clamp_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef block={0};bool takeover;MarvelOriginalScreenVec3 intermediate=requested,result;
    if(!MBC_CALL(get_camera_block,camera,&block)||!marvel_original_representative_nullable(block))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(block.object){
        if(marvel_original_beatemup_camera_movement_taken_over(camera,o,&takeover)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!takeover&&marvel_original_beatemup_clamp_to_camera_block(camera,o,requested,previous,&intermediate)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    const MarvelOriginalCameraBoundaryOps *base=NULL;
    if(!MBC_CALL(bind_base_clamp,camera,&base)||
       marvel_original_camera_clamp_position_base(camera,base,intermediate,previous,&result)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !o->owns_camera(o->ctx,camera))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MBC_CALL
#endif
