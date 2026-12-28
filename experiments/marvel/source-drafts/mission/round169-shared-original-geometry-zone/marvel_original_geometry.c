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
