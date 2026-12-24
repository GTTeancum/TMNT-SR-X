#ifndef MARVEL_LEVEL01_ORIGINAL_BASIC_SHADOW_FLOOR_H
#define MARVEL_LEVEL01_ORIGINAL_BASIC_SHADOW_FLOOR_H
#include "marvel_stage01_room_owner.h"
#include <math.h>
#include "marvel_tstg_body_floor.h"
#include "fx.h"
/* Actual source BasicShadowAnimatedGameObject.PostTick uses source
 * RigidBody.FindFloorHeight3D(ShadowDetectionZone,Position2D).Height.
 * Source HeightmapInfo.Empty ctor default height0, flag256. Typed
 * source receipt already bound to actual native Scene map; no stock
 * physicsFindFloor, raw pointer reconstruction or generated floor. */
static inline bool marvel_level01_original_basic_shadow_floor(const MarvelStage01RoomOwner*r,
    const Scene*s,const BasicAnim*b,float*out)
{
    if(!r||!s||!b||!out||r->failed||r->scene!=s||r->prepared.native_scene!=s||
       r->prepared.native_stage!=r->stage||!r->stage||!r->room_generation||
       !s->map||r->prepared.floor.map!=s->map||b->scene!=s||!b->data||!b->data->hasShadow||
       b->obj.kind!=OBJ_BASICANIM||b->data->shadowFloorHeightOverride>-1||
       !isfinite(b->obj.pos.x)||!isfinite(b->obj.pos.y))return false;
    const Rect*z=&b->data->shadowDetectionZone;MarvelTstgFloorSample point;
    MarvelTstgBodyFloorResult result=marvel_tstg_body_floor(&r->prepared.floor,(BodyBox){z->x,z->y,z->w,z->h},b->obj.pos.x,b->obj.pos.y,&point);
    if(result==MARVEL_TSTG_BODY_FLOOR_UNAVAILABLE)return false;
    *out=result==MARVEL_TSTG_BODY_FLOOR_ACTUAL_EMPTY?0.f:(float)point.height;return true;
}
#endif
