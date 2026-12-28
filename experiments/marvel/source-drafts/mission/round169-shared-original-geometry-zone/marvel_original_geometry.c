#include "marvel_original_geometry.h"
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
