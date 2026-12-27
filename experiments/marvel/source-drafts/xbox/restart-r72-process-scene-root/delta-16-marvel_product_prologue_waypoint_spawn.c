#include "marvel_product_prologue_waypoint_spawn.h"
#include "marvel_prologue_diagnostic_spawnpoint_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelProloguePathActor,native)==0,"actual physical GameObject2d base");
static bool fail(MarvelProloguePathActor*p){if(p){p->failed=true;p->ops->fault(p->ops->ctx,p);}return false;}
static bool waypoint(const MarvelProloguePathActor*p){return p->typed->type==MARVEL_COOKED_STAGE_WAYPOINTS;}
bool marvel_product_prologue_path_is_live(const MarvelProloguePathActor*p){
 return p&&p->constructed&&!p->failed&&p->layer&&!p->layer->failed&&p->data&&p->data->typed==p->typed&&p->data->member&&p->data->incarnation&&p->native.name==p->name&&
 (!p->appended||(p->native.index>=0&&p->native.index<p->layer->scene->objectCount&&p->layer->scene->objects[p->native.index]==&p->native));
}
static bool init_waypoints(MarvelProloguePathActor*p){
 if(!p->points||p->count<2||p->segments||p->segment_count||p->length)return false;
 p->segments=calloc(p->count-1,sizeof *p->segments);if(!p->segments)return false;
 for(size_t k=1;k<p->count;++k){
  float dx=p->points[k].x-p->points[k-1].x,dy=p->points[k].y-p->points[k-1].y;
  float len=sqrtf(dx*dx+dy*dy);if(!isfinite(len)||!isfinite(p->length+len))return false;
  p->length+=len;
  CameraSegment*s=&p->segments[p->segment_count++];s->length=len;
  if(len>0){float inv=1.f/len;s->dirX=dx*inv;s->dirY=dy*inv;}
 }
 if(!(p->length>0))return false;
 for(size_t k=0;k<p->segment_count;++k){CameraSegment*s=p->segments+k;s->startRatio=k?p->segments[k-1].endRatio:0.f;s->endRatio=s->startRatio+s->length/p->length;}
 return true;
}
static bool init_spawn(MarvelProloguePathActor*p){
 if(p->player_index>=0)return true;
 bool editor;if(!p->ops->read_editor(p->ops->ctx,p,&editor))return false;
 if(editor)return true;
 size_t n;if(!p->ops->read_spawn_count(p->ops->ctx,p,&n)||!n||n>SCENE_MAX_OBJECTS)return false;
 for(int index=0;index<=(int)n;++index){
  bool taken=false,found_self=false;
  for(size_t k=0;k<n;++k){MarvelProloguePathActor*a=NULL;
   if(!p->ops->read_spawn(p->ops->ctx,p,k,&a)||!marvel_product_prologue_path_is_live(a)||!a->appended||a->layer!=p->layer||waypoint(a))return false;
   if(a==p)found_self=true;
   if(a->player_index==index)taken=true;
  }
  if(!found_self)return false;
  if(!taken){p->player_index=index;return true;}
 }
 return false;
}
bool marvel_product_prologue_path_visit(MarvelProloguePathActor*p,MarvelProloguePathVisit v,float dt,SceneObject*s,int m,const void*arg){
 if(!marvel_product_prologue_path_is_live(p)||p->layer->diagnostic||!p->appended||!p->ops->owns_source(p->ops->ctx,p,v))return fail(p);
 if(!p->ops->base_visit(p->ops->ctx,p,v,dt,s,m,arg))return fail(p);
 if(v==MARVEL_PROLOGUE_PATH_INIT&&(!p->native.initialized||!(waypoint(p)?init_waypoints(p):init_spawn(p))))return fail(p);
 return true;
}
static void visit(SceneObject*o,Scene*s,MarvelProloguePathVisit v,float dt,SceneObject*x,int m,const void*p){MarvelProloguePathActor*a=(MarvelProloguePathActor*)o;if(!a||!a->layer||a->layer->scene!=s){fail(a);return;}(void)marvel_product_prologue_path_visit(a,v,dt,x,m,p);}
#define V(fn,v) static void fn(SceneObject*o,Scene*s){visit(o,s,v,0,NULL,0,NULL);}
#define T(fn,v) static void fn(SceneObject*o,Scene*s,float dt){visit(o,s,v,dt,NULL,0,NULL);}
V(reset,MARVEL_PROLOGUE_PATH_RESET) V(postreset,MARVEL_PROLOGUE_PATH_POST_RESET) V(pre,MARVEL_PROLOGUE_PATH_PRE_TICK) T(tick,MARVEL_PROLOGUE_PATH_TICK) T(post,MARVEL_PROLOGUE_PATH_POST_TICK) V(vis,MARVEL_PROLOGUE_PATH_VISIBILITY) V(links,MARVEL_PROLOGUE_PATH_LINKS) V(lose,MARVEL_PROLOGUE_PATH_LOSE) V(regain,MARVEL_PROLOGUE_PATH_REGAIN) V(postregain,MARVEL_PROLOGUE_PATH_POST_REGAIN)
static void message(SceneObject*o,Scene*s,SceneObject*x,int m,const void*p){visit(o,s,MARVEL_PROLOGUE_PATH_MESSAGE,0,x,m,p);}
static const ObjectVT vt={.reset=reset,.postReset=postreset,.preTick=pre,.tick=tick,.postTick=post,.updateVisibility=vis,.message=message,.addMessageLinks=links,.loseFocus=lose,.regainFocus=regain,.postRegainFocus=postregain};
static bool read_waypoints(MarvelProloguePathActor*p){
 const MarvelStage01TypedCatalog*c=p->layer->catalog;const MarvelStage01TypedActor*a=p->typed;
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"WaypointContainer","AllowGoIndicator"),*n=marvel_stage01_typed_scalar(c,a,"WaypointContainer","Waypoints");
 if(!f||f->kind!=MARVEL_ROLE_BOOL||!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count<2||n->value.count>CAMERA_MAX_WAYPOINTS)return false;
 p->allow_go=f->value.flag;p->count=n->value.count;p->points=calloc(p->count,sizeof *p->points);if(!p->points)return false;
 size_t pairs=0;
 for(size_t k=0;k<a->field_count;++k){const MarvelCookedRoleField*r=c->fields+a->first_field+k;
  if(r->depth!=1||strcmp(r->owner,"WaypointInfo"))continue;
  if(r->index[0]!=pairs/2||r->index[0]>=p->count||r->kind!=MARVEL_ROLE_F32||!r->list[0]||strcmp(r->list[0],"Waypoints"))return false;
  MarvelPrologueWaypointInfo*w=p->points+r->index[0];
  if(!(pairs&1)){if(strcmp(r->name,"Position")||r->width!=2||!isfinite(r->value.floatv[0])||!isfinite(r->value.floatv[1]))return false;w->x=r->value.floatv[0];w->y=r->value.floatv[1];}
  else{if(strcmp(r->name,"Tolerance")||r->width!=1||!isfinite(r->value.floatv[0]))return false;w->tolerance=r->value.floatv[0];}
  ++pairs;
 }
 return pairs==p->count*2;
}
/* Diagnostic source #1787: original ctor list exists before Read.
 * Read AllowGoIndicator then count, each exact #1793 source object
 * allocation/base reader/field setters; original List.Add thereafter.
 * p->points is the separate native value mirror, not source object list. */
static bool read_waypoints_diagnostic(MarvelProloguePathActor*p){
 const MarvelStage01TypedCatalog*c=p->layer->catalog;const MarvelStage01TypedActor*a=p->typed;
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"WaypointContainer","AllowGoIndicator"),*n=marvel_stage01_typed_scalar(c,a,"WaypointContainer","Waypoints");
 if(!f||f->kind!=MARVEL_ROLE_BOOL||!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count!=2||
 p->points||p->count||p->source_waypoints.items||p->source_waypoints.count||p->source_waypoints.capacity)return false;
 p->allow_go=f->value.flag;
 p->points=calloc(n->value.count,sizeof *p->points);if(!p->points)return false;
 const MarvelCookedRoleField*xy=NULL;
 for(size_t k=0;k<a->field_count;++k){const MarvelCookedRoleField*r=c->fields+a->first_field+k;
  if(r->depth!=1||strcmp(r->owner,"WaypointInfo"))continue;
  const size_t at=p->source_waypoints.count;
  if(r->index[0]!=at||at>=n->value.count||r->kind!=MARVEL_ROLE_F32||!r->list[0]||strcmp(r->list[0],"Waypoints"))return false;
  if(!xy){if(strcmp(r->name,"Position")||r->width!=2||!isfinite(r->value.floatv[0])||!isfinite(r->value.floatv[1]))return false;xy=r;continue;}
  if(strcmp(r->name,"Tolerance")||r->width!=1||!isfinite(r->value.floatv[0]))return false;
  MarvelPrologueWaypointInfo*w=calloc(1,sizeof *w);if(!w)return false;
  if(!p->ops->diagnostic_read_waypoint(p->ops->ctx,p,at,w,xy,r))return false;
  /* #17248/#17250 are direct backing setters after nested base read. */
  *w=(MarvelPrologueWaypointInfo){xy->value.floatv[0],xy->value.floatv[1],r->value.floatv[0]};
  /* Original Waypoints getter followed by Add, not replacement list. */
  if(!p->ops->diagnostic_add_waypoint(p->ops->ctx,p,at,w,&p->source_waypoints))return false;
  MarvelProloguePathSourceList*l=&p->source_waypoints;
  if(l->count!=at)return false;
  if(l->count==l->capacity){
   size_t cap=l->capacity?l->capacity*2:4;
   if(cap>CAMERA_MAX_WAYPOINTS||cap<=l->count)return false;
   void**items=realloc(l->items,cap*sizeof *items);if(!items)return false;l->items=items;l->capacity=cap;
  }
  l->items[l->count++]=w;p->points[p->count++]=*w;xy=NULL;
 }
 return !xy&&p->count==n->value.count&&p->source_waypoints.count==p->count;
}
bool marvel_product_prologue_path_construct(MarvelProloguePathActor**out,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData*d,const MarvelProloguePathOps*o,MarvelPrologueLayerItem*i){
 if(!out||*out||!l||l->failed||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||!d||d->game_object||d->character||!d->saveable||!d->member||!d->incarnation||!o||!o->owns_source||!o->read_base_source||!o->fault||!i||
 (l->diagnostic?(!o->diagnostic_construct_base):(!o->base_visit||!o->read_editor||!o->read_spawn_count||!o->read_spawn)))return false;
 const MarvelStage01TypedActor*a=d->typed;if(!a||a!=l->constructing_row||(a->type!=MARVEL_COOKED_STAGE_WAYPOINTS&&a->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT)||!a->common.name.data||!a->common.name.size||memchr(a->common.name.data,0,a->common.name.size))return false;
 if(l->diagnostic&&a->type==MARVEL_COOKED_STAGE_WAYPOINTS&&
    (!o->diagnostic_ctor_list||!o->diagnostic_read_waypoint||!o->diagnostic_add_waypoint))return false;
 if(l->diagnostic&&a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT&&
    !marvel_prologue_diagnostic_spawnpoint_row(l->catalog,a))return false;
 MarvelProloguePathActor*p=sceneObjectsAlloc(1,sizeof *p);if(!p)return false;p->layer=l;p->data=d;p->typed=a;p->ops=o;p->player_index=-1;*out=p;
 p->name=malloc(a->common.name.size+1);if(!p->name)return fail(p);memcpy(p->name,a->common.name.data,a->common.name.size);p->name[a->common.name.size]=0;
 if(l->diagnostic){
  /* #17670 PlayerSpawnPoint stores PlayerIndex=-1 before base #9330.
     #1769 Read has no derived fields. #17241 Waypoint alone has Lists. */
  p->native=(SceneObject){.vt=&vt,.kind=waypoint(p)?OBJ_MARVEL_WAYPOINT_CONTAINER:OBJ_MARVEL_PLAYER_SPAWN_POINT,.index=-1};
  if(!o->owns_source(o->ctx,p,MARVEL_PROLOGUE_PATH_CTOR))return fail(p);
  if(waypoint(p)){
   if(!o->diagnostic_ctor_list(o->ctx,p,MPPC_PATH_SEGMENT_LIST,&p->source_segments)||
      !o->diagnostic_ctor_list(o->ctx,p,MPPC_PATH_WAYPOINT_LIST,&p->source_waypoints))return fail(p);
   p->allow_go=true;
  }
  if(!o->diagnostic_construct_base(o->ctx,p)||!p->native.disposed||!o->read_base_source(o->ctx,p)||
     !(waypoint(p)?read_waypoints_diagnostic(p):p->player_index==-1&&!a->field_count))return fail(p);
 }else{
  p->allow_go=true;
  p->native=(SceneObject){.vt=&vt,.kind=OBJ_OTHER,.name=p->name,.index=-1,.active=true,.startActive=true,.disposed=true};
  if(!o->owns_source(o->ctx,p,MARVEL_PROLOGUE_PATH_CTOR)||!o->base_visit(o->ctx,p,MARVEL_PROLOGUE_PATH_CTOR,0,NULL,0,NULL)||
     !o->read_base_source(o->ctx,p)||!(waypoint(p)?read_waypoints(p):a->field_count==0))return fail(p);
 }
 if(p->native.name!=p->name||p->native.startActive!=a->common.starts_active||p->native.pos.x!=a->common.x||p->native.pos.y!=a->common.y||p->native.pos.z!=a->common.z)return fail(p);
 p->constructed=true;
 *i=(MarvelPrologueLayerItem){.data=d,.body=&p->native,.typed=a,.member=d->member,.incarnation=d->incarnation,.saveable=true};return true;
}
bool marvel_product_prologue_path_owns(const MarvelProloguePathActor*p,const MarvelPrologueLayerItem*i){return marvel_product_prologue_path_is_live(p)&&i&&i->data==p->data&&i->body==&p->native&&i->typed==p->typed&&i->member==p->data->member&&i->incarnation==p->data->incarnation&&i->saveable&&!i->pool_object&&i->body->vt==&vt;}
static bool emit(const MarvelProloguePathActor*p){return marvel_product_prologue_path_is_live(p)&&!p->appended&&p->layer->phase==MARVEL_PROLOGUE_LAYER_EMIT&&p->layer->constructing_row==p->typed;}
bool marvel_product_prologue_path_set_game_object(MarvelProloguePathActor*p){if(!emit(p)||p->data->game_object)return false;p->data->game_object=&p->native;return true;}
bool marvel_product_prologue_path_set_empty_template(MarvelProloguePathActor*p){if(!emit(p)||p->data->game_object!=&p->native||!p->data->game_object_template||*p->data->game_object_template)return false;p->data->game_object_template="";return true;}
bool marvel_product_prologue_path_append(MarvelProloguePathActor*p){
 if(!emit(p)||p->data->game_object!=&p->native||!p->ops->owns_source(p->ops->ctx,p,MARVEL_PROLOGUE_PATH_APPEND))return false;
 Scene*s=p->layer->scene;int n=s->objectCount,l=s->levelCount;if(s->started||n>=SCENE_MAX_OBJECTS||l>=SCENE_MAX_OBJECTS)return false;
 sceneAdd(s,&p->native);p->appended=s->objectCount==n+1&&s->levelCount==l+1&&s->objects[n]==&p->native&&s->level[l]==&p->native;return p->appended||fail(p);
}
#endif
