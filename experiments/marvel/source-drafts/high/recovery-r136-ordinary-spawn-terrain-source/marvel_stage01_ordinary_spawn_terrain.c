#include "marvel_stage01_ordinary_spawn_terrain.h"
#ifdef TMNX_MARVEL_SCENE_ORDINARY_SPAWN_TERRAIN_SOURCE
#include <math.h>
#include <limits.h>
typedef struct TerrainVisit {
 MarvelStage01OrdinarySpawnOwner*owner;
 MarvelSourcePlayer*player;
 const MarvelStage01OrdinarySpawnTerrainOps*ops;
 const void*playfield,*layer;
 const MarvelStage01SourceRegistry*registry;
 const MarvelStage01ProductCommonOwner*common;
 const Scene*scene;
 const CollisionMap*map;
 uint64_t zone,generation,registry_generation;
 bool at,force;
} TerrainVisit;
static bool current(const TerrainVisit*t){
 const MarvelStage01OrdinarySpawnOwner*o=t?t->owner:NULL;
 const MarvelStage01ProductSceneSpawnPlayers*s=o?o->spawn:NULL;
 const MarvelStage01RoomOwner*r=s?s->room:NULL;
 MarvelCommonContext c;
 return t&&o&&o->entered&&o->ops&&o->ops->terrain==t->ops&&t->ops&&s&&s->ordinary==o&&
   marvel_stage01_spawn_owns_ordinary(s,t->player,t->at,t->force)&&
   o->ops->owns(o->ops->ctx,s,t->player)&&r&&!r->failed&&r->room_generation==t->generation&&
   r->selection_observed&&r->selection.original_story_handoff&&r->resources_prepared&&r->scene&&r->scene==t->scene&&r->scene->map==t->map&&
   r->phase>=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&r->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
   s->registry&&s->registry==t->registry&&s->registry->generation==t->registry_generation&&s->registry->room==r&&!s->registry->class_proof&&marvel_stage01_source_registry_active_scene(s->registry,r->scene)&&
   s->common&&s->common==t->common&&!s->common->failed&&!s->common->class_only&&!s->common->pre_context&&s->common->room==r&&
   marvel_stage01_product_common_read_context(s->common,&c)&&!c.editor&&!c.network_connected&&
   c.active_scene==r->scene&&c.room_generation==r->room_generation;
}
static const MarvelTstgFloorView*floor_owner(const TerrainVisit*t){
 if(!current(t)||!t->playfield||!t->layer)return NULL;
 const MarvelStage01RoomOwner*r=t->owner->spawn->room;
 const MarvelTstgFloorView*v=&r->prepared.floor;
 const MarvelStage01NativeContent*c=r->plan?r->plan->original:NULL;const CollisionMap*m=v->map;
 if(!c||!c->has_collision||!c->playfield.is_3d||!m||r->prepared.native_scene!=r->scene||
   r->prepared.native_stage!=r->stage||m!=r->scene->map||m!=t->map||m->width!=c->collision.width||
   m->height!=c->collision.height||m->tileSize!=c->collision.tile_scale||
   m->width<=0||m->height<=0||m->tileSize<=0||m->width>INT_MAX/m->height||
   !t->ops->owns_floor(t->ops->ctx,r,t->playfield,t->layer,v)||!current(t))return NULL;
 return v;
}
static bool same_playfield(TerrainVisit*t){
 const void*p=NULL;
 return current(t)&&t->ops->read_playfield(t->ops->ctx,t->owner->spawn->room->scene,&p)&&
   p&&p==t->playfield&&floor_owner(t);
}
static bool read_scale(void*u,int32_t*out){
 TerrainVisit*t=u;const MarvelStage01OrdinarySpawnTerrainOps*o=t->ops;
 if(!out||!current(t)||t->playfield||t->layer||
    !o->read_playfield(o->ctx,t->owner->spawn->room->scene,&t->playfield)||!t->playfield||!current(t)||
    !o->read_collision_layer(o->ctx,t->playfield,&t->layer)||!t->layer||!current(t)||
    !o->read_tile_scale(o->ctx,t->layer,out))return false;
 const MarvelTstgFloorView*v=floor_owner(t);return v&&*out==v->map->tileSize;
}
static bool actual_camera(TerrainVisit*t,const CameraObject**out){
 if(!out||*out||!current(t)||!t->ops->read_current_camera(t->ops->ctx,t->owner->spawn->room->scene,out)||!*out||!current(t))return false;
 const MarvelStage01RoomOwner*r=t->owner->spawn->room;const MarvelStage01SourceRegistryRow*rr=NULL;
 const CameraObject*a=*out;
 return a==r->camera&&r->camera_id&&r->scene->camera&&a->obj.initialized&&!a->obj.disposed&&
   marvel_stage01_source_registry_find_body(t->owner->spawn->registry,&a->obj,&rr)&&rr&&rr->member_id==r->camera_id&&
   rr->source&&rr->source->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA&&
   a->obj.pos.x==r->scene->camera->x&&a->obj.pos.y==r->scene->camera->y;
}
static bool read_center(void*u,float*x,float*y){
 TerrainVisit*t=u;const CameraObject*a=NULL;
 return x&&y&&actual_camera(t,&a)&&t->ops->read_camera_center(t->ops->ctx,a,x,y)&&current(t);
}
static bool read_bottom(void*u,float*y,int32_t*h){
 TerrainVisit*t=u;const CameraObject*a=NULL;Vec3 p;
 if(!y||!h||!actual_camera(t,&a)||!t->ops->read_camera_position(t->ops->ctx,a,&p)||!current(t)||
    !isfinite(p.x)||!isfinite(p.y)||!isfinite(p.z)||p.x!=a->obj.pos.x||p.y!=a->obj.pos.y||p.z!=a->obj.pos.z||
    !t->ops->read_zone_height(t->ops->ctx,t->zone,h)||!current(t))return false;
 *y=p.y;return true;
}
static bool reacquire(void*u){return same_playfield(u);}
static bool read_flag(void*u,float x,float y,uint32_t*out){
 TerrainVisit*t=u;
 if(!out||!same_playfield(t)||!isfinite(x)||!isfinite(y)||(double)x<INT32_MIN||(double)x>INT32_MAX||
    (double)y<INT32_MIN||(double)y>INT32_MAX)return false;
 /* Existing source Stage01 raw flag receiver, same native floor planes.
    #16552->#16553 raw clamped grid lookup, not diagonal height flags. */
 const MarvelTstgFloorView*v=&t->owner->spawn->room->prepared.floor;const CollisionMap*m=v->map;
 int32_t col=(int32_t)x/m->tileSize,row=(int32_t)y/m->tileSize;
 if(col<0)col=0;else if(col>=m->width)col=m->width-1;
 if(row<0)row=0;else if(row>=m->height)row=m->height-1;
 return marvel_tstg_floor_flags(v,(size_t)row*(size_t)m->width+(size_t)col,out)&&current(t);
}
static bool read_height(void*u,float x,float y,int16_t*out){
 TerrainVisit*t=u;MarvelTstgFloorSample sample;
 if(!out||!same_playfield(t)||!marvel_tstg_world_floor(&t->owner->spawn->room->prepared.floor,x,y,&sample)||!current(t))return false;
 *out=sample.height;return true;
}
static bool read_allow(void*u,bool*out){TerrainVisit*t=u;return out&&current(t)&&t->ops->read_allow_pits(t->ops->ctx,t->owner->spawn->room->scene,out)&&current(t);}
static bool read_is3d(void*u,bool*out){TerrainVisit*t=u;const MarvelStage01OrdinarySpawnSource*x=t->owner->ops;return out&&current(t)&&x->read_is_3d(x->ctx,t->owner->spawn->room->scene,out)&&current(t);}
static bool read_drop(void*u,bool*out){TerrainVisit*t=u;const MarvelStage01OrdinarySpawnSource*x=t->owner->ops;return out&&current(t)&&x->read_should_drop(x->ctx,out)&&current(t);}
static bool release_throw(void*u){TerrainVisit*t=u;return current(t)&&t->ops->visit_release_throw(t->ops->ctx)&&current(t);}
bool marvel_stage01_ordinary_spawn_terrain_position(MarvelStage01OrdinarySpawnOwner*o,MarvelSourcePlayer*p,
 bool at,bool force,uint64_t zone,Vec3 fallback,Vec3*out){
 const MarvelStage01OrdinarySpawnTerrainOps*x=o&&o->ops?o->ops->terrain:NULL;
 if(!out||!p||!zone||!x||!x->ctx||!x->read_playfield||!x->read_collision_layer||!x->read_tile_scale||
    !x->owns_floor||!x->read_current_camera||!x->read_camera_center||!x->read_camera_position||!x->read_zone_height||
    !x->read_allow_pits||!x->visit_release_throw||!o->spawn||!o->spawn->room||!o->spawn->room->scene||!o->spawn->room->scene->map||!o->spawn->registry||!o->spawn->common)return false;
 TerrainVisit t={.owner=o,.player=p,.ops=x,.zone=zone,.generation=o->spawn->room->room_generation,
  .registry=o->spawn->registry,.registry_generation=o->spawn->registry->generation,.common=o->spawn->common,
  .scene=o->spawn->room->scene,.map=o->spawn->room->scene->map,.at=at,.force=force};
 MarvelOriginalSpawnTerrainSource source={&t,read_scale,read_center,read_bottom,reacquire,read_flag,read_allow,read_height,read_is3d,read_drop,release_throw};
 MarvelOriginalSpawnPosition in={fallback.x,fallback.y,fallback.z},v;
 if(!current(&t)||!marvel_original_spawn_terrain_source(&source,in,&v)||!current(&t))return false;
 *out=(Vec3){v.x,v.y,v.z};return true;
}
#endif
