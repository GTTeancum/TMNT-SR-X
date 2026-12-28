#include "marvel_original_geometry.h"
#include "marvel_original_camblock_wave.h"
#include <stddef.h>
#include <limits.h>
static int32_t unchecked_add_i4(int32_t a,int32_t b)
{
    uint32_t n=(uint32_t)a+(uint32_t)b;
    return n<=INT32_MAX?(int32_t)n:-(int32_t)(UINT32_MAX-n)-1;
}
bool marvel_original_to_origin_rectangle(const MarvelOriginalGeometryOps *o,void *ctx,MarvelOriginalVector2 v,MarvelOriginalRectangle *out)
{
    int32_t x,y;
    MarvelOriginalRectangle r;
    if(!o||!out||!o->source_conv_i4||!o->source_conv_i4(ctx,v.x,&x)||!o->source_conv_i4(ctx,v.y,&y)||!o->source_rectangle_ctor||!o->source_rectangle_ctor(ctx,0,0,x,y,&r))return false;
    *out=r;return true;
}
bool marvel_original_offset_rectangle_vector3(const MarvelOriginalGeometryOps *o,void *ctx,MarvelOriginalRectangle r,MarvelOriginalVector3 v,MarvelOriginalRectangle *out)
{
    int32_t x,y;
    if(!o||!out||!o->source_conv_i4||!o->source_conv_i4(ctx,v.x,&x))return false;
    r.x=unchecked_add_i4(r.x,x);
    if(!o->source_conv_i4(ctx,v.y,&y))return false;
    r.y=unchecked_add_i4(r.y,y);
    *out=r;return true;
}
bool marvel_original_camblock_get_zone(const MarvelOriginalCamBlockZoneOps *o,void *ctx,const MarvelOriginalCamBlock *self,MarvelOriginalRectangle *out)
{
    MarvelOriginalRectangle r;
    bool empty;
    const MarvelOriginalEngineSettings *settings=NULL;
    MarvelOriginalVector2 resolution;
    if(!o||!self||!out||!o->get_instance_zone||!o->get_instance_zone(ctx,self,&r)||!o->source_rectangle_is_empty||!o->source_rectangle_is_empty(ctx,r,&empty))return false;
    if(!empty){if(!o->get_instance_zone(ctx,self,&r))return false;*out=r;return true;}
    if(!o->get_engine_settings||!o->get_engine_settings(ctx,&settings)||!settings||!o->get_game_resolution||!o->get_game_resolution(ctx,settings,&resolution))return false;
    return marvel_original_to_origin_rectangle(&o->geometry,ctx,resolution,out);
}
bool marvel_original_camblock_get_zone_at_world_pos(const MarvelOriginalCamBlockZoneOps *o,void *ctx,const MarvelOriginalCamBlock *self,MarvelOriginalRectangle *out)
{
    MarvelOriginalRectangle r;
    MarvelOriginalVector3 pos;
    if(!out||!marvel_original_camblock_get_zone(o,ctx,self,&r)||!o->get_position||!o->get_position(ctx,self,&pos))return false;
    return marvel_original_offset_rectangle_vector3(&o->geometry,ctx,r,pos,out);
}

static bool inset_corner(const MarvelOriginalCamBlockLimitsOps *o,void *ctx,MarvelOriginalRectangle r,MarvelOriginalVector2 half,MarvelOriginalRectangleEdge xedge,MarvelOriginalRectangleEdge yedge,MarvelOriginalVector2 *out)
{
    int32_t x,y;
    float fx,fy;
    if(!o->source_rectangle_edge||!o->source_rectangle_edge(ctx,r,xedge,&x)||!o->source_inset_component||!o->source_inset_component(ctx,x,half.x,xedge==MARVEL_ORIGINAL_EDGE_RIGHT,&fx)||!o->source_rectangle_edge||!o->source_rectangle_edge(ctx,r,yedge,&y)||!o->source_inset_component(ctx,y,half.y,yedge==MARVEL_ORIGINAL_EDGE_BOTTOM,&fy)||!o->source_vector2_ctor||!o->source_vector2_ctor(ctx,fx,fy,out))return false;
    return true;
}
bool marvel_original_camblock_find_zone_limits(const MarvelOriginalCamBlockLimitsOps *o,void *ctx,const MarvelOriginalCamBlock *self)
{
    MarvelOriginalRectangle r;
    MarvelOriginalVector2 resolution,half,corners[4],unused;
    const MarvelOriginalEngineSettings *settings=NULL;
    float ratios[4]={0.0f,0.0f,0.0f,0.0f};
    if(!o||!self||!o->set_path_min||!o->set_path_min(ctx,self,1.0f)||!o->set_path_max||!o->set_path_max(ctx,self,-1.0f)||!marvel_original_camblock_get_zone_at_world_pos(&o->zone,ctx,self,&r)||!o->zone.get_engine_settings||!o->zone.get_engine_settings(ctx,&settings)||!settings||!o->zone.get_game_resolution||!o->zone.get_game_resolution(ctx,settings,&resolution)||!o->source_vector2_multiply||!o->source_vector2_multiply(ctx,resolution,0.5f,&half))return false;
    if(!inset_corner(o,ctx,r,half,MARVEL_ORIGINAL_EDGE_LEFT,MARVEL_ORIGINAL_EDGE_TOP,&corners[0])||!inset_corner(o,ctx,r,half,MARVEL_ORIGINAL_EDGE_RIGHT,MARVEL_ORIGINAL_EDGE_TOP,&corners[1])||!inset_corner(o,ctx,r,half,MARVEL_ORIGINAL_EDGE_LEFT,MARVEL_ORIGINAL_EDGE_BOTTOM,&corners[2])||!inset_corner(o,ctx,r,half,MARVEL_ORIGINAL_EDGE_RIGHT,MARVEL_ORIGINAL_EDGE_BOTTOM,&corners[3]))return false;
    for(unsigned i=0;i<4;++i){
        const MarvelOriginalWaypointContainer *w=NULL;
        if(!o->get_waypoint_container||!o->get_waypoint_container(ctx,self,&w)||!w||!o->get_closest_pos||!o->get_closest_pos(ctx,w,corners[i],false,&ratios[i],&unused))return false;
    }
    for(unsigned i=0;i<4;++i){
        float old,new_value;
        if(!o->get_path_min||!o->get_path_min(ctx,self,&old)||!o->source_math_min||!o->source_math_min(ctx,old,ratios[i],&new_value)||!o->set_path_min(ctx,self,new_value))return false;
    }
    for(unsigned i=0;i<4;++i){
        float old,new_value;
        if(!o->get_path_max||!o->get_path_max(ctx,self,&old)||!o->source_math_max||!o->source_math_max(ctx,old,ratios[i],&new_value)||!o->set_path_max(ctx,self,new_value))return false;
    }
    return true;
}

bool marvel_original_point_to_vector2(const MarvelOriginalGeometryPointOps *o,void *ctx,MarvelOriginalPoint p,MarvelOriginalVector2 *out)
{
    float x,y;MarvelOriginalVector2 value;
    if(!o||!out||!o->source_conv_r4_i4||!o->source_conv_r4_i4(ctx,p.x,&x)||!o->source_conv_r4_i4(ctx,p.y,&y)||!o->source_vector2_ctor||!o->source_vector2_ctor(ctx,x,y,&value))return false;
    *out=value;return true;
}
bool marvel_original_rectangle_corner(const MarvelOriginalGeometryPointOps *o,void *ctx,MarvelOriginalRectangle r,MarvelOriginalRectangleEdge xe,MarvelOriginalRectangleEdge ye,MarvelOriginalVector2 *out)
{
    int32_t x,y;float fx,fy;MarvelOriginalVector2 value;
    if(!o||!out||!o->source_rectangle_edge||!o->source_rectangle_edge(ctx,r,xe,&x)||!o->source_conv_r4_i4||!o->source_conv_r4_i4(ctx,x,&fx)||!o->source_rectangle_edge(ctx,r,ye,&y)||!o->source_conv_r4_i4(ctx,y,&fy)||!o->source_vector2_ctor||!o->source_vector2_ctor(ctx,fx,fy,&value))return false;
    *out=value;return true;
}
static bool path_center(const MarvelOriginalGeometryPointOps *o,void *ctx,MarvelOriginalRectangle r,MarvelOriginalVector2 *out)
{
    MarvelOriginalPoint p;
    return o->source_rectangle_center&&o->source_rectangle_center(ctx,r,&p)&&marvel_original_point_to_vector2(o,ctx,p,out);
}
static bool path_waypoint(const MarvelOriginalCamBlockPathOps *o,void *ctx,const MarvelOriginalCamBlock *self,const MarvelOriginalWaypointContainer **w)
{
    *w=NULL;return o->limits.get_waypoint_container&&o->limits.get_waypoint_container(ctx,self,w);
}
bool marvel_original_camblock_update_path_trigger_pos(const MarvelOriginalCamBlockPathOps *o,void *ctx,const MarvelOriginalCamBlock *self)
{
    const MarvelOriginalContextManager *cm=NULL;
    const MarvelOriginalWaypointContainer *w=NULL;
    bool serializing;
    if(!o||!self||!o->get_context_manager||!o->get_context_manager(ctx,&cm)||!cm||!o->get_serializing||!o->get_serializing(ctx,cm,&serializing))return false;
    if(serializing)return true;
    if(!path_waypoint(o,ctx,self,&w))return false;
    if(!w){
        const MarvelOriginalScene2d *scene=NULL;
        if(!o->get_active_scene||!o->get_active_scene(ctx,&scene))return false;
        if(scene){
            const MarvelOriginalWaypointSequence *seq=NULL;
            const MarvelOriginalGameObject2d *first=NULL;
            if(!o->get_active_scene(ctx,&scene)||!scene||!o->get_waypoint_objects||!o->get_waypoint_objects(ctx,scene,&seq)||!seq||!o->first_or_default||!o->first_or_default(ctx,seq,&first)||!o->cast_waypoint||!o->cast_waypoint(ctx,first,&w)||!o->set_waypoint_container||!o->set_waypoint_container(ctx,self,w))return false;
        }
    }
    if(!path_waypoint(o,ctx,self,&w))return false;
    if(!w)return true;
    MarvelOriginalGeometryPointOps p={o->source_rectangle_center,o->limits.source_rectangle_edge,o->source_conv_r4_i4,o->limits.source_vector2_ctor};
    MarvelOriginalRectangle r;
    MarvelOriginalVector2 center,pos,selected,corner,delta,scaled,probe;
    float *ref=NULL,mid,ratio=0.0f;
    int32_t trigger;
    if(!o->write_midpoint_ratio||!o->write_midpoint_ratio(ctx,self,0.0f)||!marvel_original_camblock_get_zone_at_world_pos(&o->limits.zone,ctx,self,&r)||!path_waypoint(o,ctx,self,&w)||!path_center(&p,ctx,r,&center)||!o->midpoint_ratio_ref||!o->midpoint_ratio_ref(ctx,self,&ref)||!ref||!w||!o->limits.get_closest_pos||!o->limits.get_closest_pos(ctx,w,center,false,ref,&pos)||!o->write_path_pos||!o->write_path_pos(ctx,self,pos)||!o->get_trigger_point||!o->get_trigger_point(ctx,self,&trigger))return false;
    if(trigger==1){
        if(!o->read_midpoint_ratio||!o->read_midpoint_ratio(ctx,self,&mid)||!o->write_path_ratio||!o->write_path_ratio(ctx,self,mid))return false;
    }else{
        static const MarvelOriginalRectangleEdge x[4]={MARVEL_ORIGINAL_EDGE_LEFT,MARVEL_ORIGINAL_EDGE_RIGHT,MARVEL_ORIGINAL_EDGE_LEFT,MARVEL_ORIGINAL_EDGE_RIGHT};
        static const MarvelOriginalRectangleEdge y[4]={MARVEL_ORIGINAL_EDGE_TOP,MARVEL_ORIGINAL_EDGE_TOP,MARVEL_ORIGINAL_EDGE_BOTTOM,MARVEL_ORIGINAL_EDGE_BOTTOM};
        if(!o->read_midpoint_ratio||!o->read_midpoint_ratio(ctx,self,&mid)||!path_center(&p,ctx,r,&selected))return false;
        for(unsigned i=0;i<4;++i){
            if(!marvel_original_rectangle_corner(&p,ctx,r,x[i],y[i],&corner)||!path_waypoint(o,ctx,self,&w)||!w||!o->limits.get_closest_pos(ctx,w,corner,false,&ratio,&pos))return false;
            if(i!=0&&!(ratio>=0.0f))continue;
            if(!o->read_midpoint_ratio(ctx,self,&mid))return false;
            if(ratio<mid)selected=corner;
        }
        if(!path_center(&p,ctx,r,&center)||!o->source_vector2_subtract||!o->source_vector2_subtract(ctx,center,selected,&delta)||!o->limits.source_vector2_multiply||!o->limits.source_vector2_multiply(ctx,delta,0.66f,&scaled)||!o->source_vector2_add||!o->source_vector2_add(ctx,selected,scaled,&probe)||!path_waypoint(o,ctx,self,&w)||!o->path_ratio_ref||!o->path_ratio_ref(ctx,self,&ref)||!ref||!w||!o->limits.get_closest_pos(ctx,w,probe,false,ref,&pos)||!o->write_path_pos(ctx,self,pos))return false;
    }
    return marvel_original_camblock_find_zone_limits(&o->limits,ctx,self);
}

static bool camblock_reset_source(const MarvelOriginalCamBlockResetOps *o,const MarvelOriginalWaveDuplicateGroupOps *duplicates,void *ctx,MarvelOriginalCamBlock *self)
{
    const MarvelOriginalContextManager *cm=NULL;
    MarvelOriginalWaveContent *post=NULL;
    MarvelOriginalSourceFSM *fsm=NULL;
    bool editor;
    if(!o||!self||!o->base_game_object_reset||!o->base_game_object_reset(ctx,self)||!o->path.get_context_manager||!o->path.get_context_manager(ctx,&cm)||!cm||!o->get_editor_mode||!o->get_editor_mode(ctx,cm,&editor))return false;
    if(!editor){
        const MarvelOriginalScene2d *scene=NULL;
        const MarvelOriginalGameObjectSequence *seq=NULL;
        const MarvelOriginalGameObject2d *first=NULL;
        if(!o->path.get_active_scene||!o->path.get_active_scene(ctx,&scene)||!scene||!o->get_auto_scroll_objects||!o->get_auto_scroll_objects(ctx,scene,&seq)||!seq||!o->path.first_or_default||!o->path.first_or_default(ctx,seq,&first)||!o->write_is_auto_scroll_level||!o->write_is_auto_scroll_level(ctx,self,first!=NULL))return false;
    }
    if(!o->write_intro_played||!o->write_intro_played(ctx,self,false)||!o->get_post_reset_list||!o->get_post_reset_list(ctx,self,&post)||!post||!o->clear_object_list||!o->clear_object_list(ctx,post)||!marvel_original_camblock_update_path_trigger_pos(&o->path,ctx,self))return false;
    if(duplicates){
        if(!marvel_original_camblock_handle_multiple_instance_groups(duplicates,self))return false;
    }else if(!o->handle_multiple_instance_of_groups||!o->handle_multiple_instance_of_groups(ctx,self))return false;
    return o->get_fsm&&o->get_fsm(ctx,self,&fsm)&&fsm&&o->fsm_set_state&&o->fsm_set_state(ctx,fsm,0);
}
bool marvel_original_camblock_reset(const MarvelOriginalCamBlockResetOps *o,void *ctx,MarvelOriginalCamBlock *self)
{
    return camblock_reset_source(o,NULL,ctx,self);
}
bool marvel_original_camblock_reset_composed(const MarvelOriginalCamBlockResetOps *o,const MarvelOriginalWaveDuplicateGroupOps *duplicates,void *ctx,MarvelOriginalCamBlock *self)
{
    if(!o||!duplicates||!self||duplicates->duplicate.wave.ctx!=ctx||
       !o->path.get_context_manager||duplicates->get_context_manager!=o->path.get_context_manager||
       !o->get_editor_mode||duplicates->get_editor_mode!=o->get_editor_mode)return false;
    return camblock_reset_source(o,duplicates,ctx,self);
}
