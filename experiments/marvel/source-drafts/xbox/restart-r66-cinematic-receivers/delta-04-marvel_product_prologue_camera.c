#include "marvel_product_prologue_camera.h"
#include "marvel_prologue_source_block_sort.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelProloguePhysicalCamera,native)==0&&offsetof(CameraObject,obj)==0,"actual camera carrier");
static bool fail(MarvelProloguePhysicalCamera*c){if(c){c->failed=true;c->ops->fault(c->ops->ctx,c);}return false;}
static bool live(const MarvelProloguePhysicalCamera*c){
 return c&&c->constructed&&!c->failed&&c->layer&&!c->layer->failed&&c->data&&c->data->typed==c->typed&&c->data->member&&c->data->incarnation&&c->native.obj.name==c->name&&
 (!c->appended||(c->native.obj.index>=0&&c->native.obj.index<c->layer->scene->objectCount&&c->layer->scene->objects[c->native.obj.index]==&c->native.obj));
}
static bool source(MarvelProloguePhysicalCamera*c,MarvelPrologueCameraVisit v,unsigned r){return live(c)&&!c->layer->diagnostic&&c->appended&&c->ops->owns_source(c->ops->ctx,c,v,r);}
static MarvelPrologueCameraList*new_list(void){return calloc(1,sizeof(MarvelPrologueCameraList));}
static bool push(MarvelPrologueCameraList*l,void*p){
 if(!l||!p||l->count>SCENE_MAX_OBJECTS)return false;
 if(l->count==l->capacity){size_t cap=l->capacity?l->capacity*2:4;if(cap>SCENE_MAX_OBJECTS)cap=SCENE_MAX_OBJECTS;if(cap<=l->count)return false;void**v=realloc(l->items,cap*sizeof *v);if(!v)return false;l->items=v;l->capacity=cap;}
 l->items[l->count++]=p;return true;
}
static bool clear_targets(MarvelProloguePhysicalCamera*c){
 if(!c->ops->clear_target_refs(c->ops->ctx,c,&c->targets))return false;
 if(c->targets.count)memset(c->targets.items,0,c->targets.count*sizeof *c->targets.items);
 c->targets.count=0;return true;
}
static bool replace_list(MarvelProloguePhysicalCamera*c,MarvelPrologueCameraList**l){
 MarvelPrologueCameraList*n=new_list();if(!n)return false;
 if(*l){if(!c->ops->release_private_list(c->ops->ctx,c,*l)){free(n);return false;}free((*l)->items);free(*l);}
 *l=n;return true;
}
static bool finitevec(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static void mirror(MarvelProloguePhysicalCamera*c){
 c->motion_native.x=c->motion.position.x;c->motion_native.y=c->motion.position.y;
 c->motion_native.destX=c->motion.destination.x;c->motion_native.destY=c->motion.destination.y;
 c->motion_native.speedX=c->motion.speed.x;c->motion_native.speedY=c->motion.speed.y;
 c->motion_native.forceReset=c->motion.force_reset;
}
bool marvel_product_prologue_camera_set_position(MarvelProloguePhysicalCamera*c,Vec3 v){
 if(!live(c)||(c->layer->diagnostic&&c->appended)||!finitevec(v)||(!c->appended&&(c->layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT||c->layer->constructing_row!=c->typed||!c->ops->owns_source(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)))||
 c->native.obj.pos.x!=c->motion.position.x||c->native.obj.pos.y!=c->motion.position.y||c->native.obj.pos.z!=c->motion.position.z)return false;
 /* #12911 exact release setter compares current Position with itself
    (both differences zero), but actual two GameResolution reads occur. */
 float w,h,j,k;
 if(!c->ops->read_game_resolution(c->ops->ctx,c,&w,&h)||!c->ops->read_game_resolution(c->ops->ctx,c,&j,&k)||!(w>0&&h>0&&j>0&&k>0))return fail(c);
 MarvelOriginalGameCameraBoundaries b={0};MarvelOriginalCameraVec3 out;bool dirty;
 if(!c->ops->position_boundaries(c->ops->ctx,c,&b)||!marvel_original_gamecamera_position_value(&c->motion,&b,(MarvelOriginalCameraVec3){v.x,v.y,v.z},&out,&dirty))return fail(c);
 const Vec3 final={out.x,out.y,out.z};
 if(!c->ops->store_position_dirty(c->ops->ctx,c,final,dirty)||c->native.obj.pos.x!=final.x||c->native.obj.pos.y!=final.y||c->native.obj.pos.z!=final.z)return fail(c);
 c->motion.position=out;mirror(c);return true;
}
bool marvel_product_prologue_camera_set_active(MarvelProloguePhysicalCamera*c,bool active,unsigned round){
 if(!source(c,MARVEL_PROLOGUE_CAMERA_ACTIVE,round)||!c->ops->invalidate(c->ops->ctx,c))return fail(c);
 c->native.obj.active=active;
 if(active){bool current,contains;if(!c->ops->read_actual_active_scene(c->ops->ctx,c,&current)||!current||!c->ops->camera_list_contains(c->ops->ctx,c,&contains))return fail(c);
  return (contains||c->ops->camera_list_add(c->ops->ctx,c))||fail(c);}
 bool current;if(!clear_targets(c)||!c->ops->read_actual_active_scene(c->ops->ctx,c,&current)||(current&&!c->ops->camera_list_remove(c->ops->ctx,c)))return fail(c);
 return true;
}
static bool query_first(MarvelProloguePhysicalCamera*c,MarvelPrologueCameraQuery q,SceneObject**op){
 size_t n;if(!c->ops->query_count(c->ops->ctx,c,q,&n)||n>SCENE_MAX_OBJECTS)return false;
 *op=NULL;return !n||(c->ops->query_item(c->ops->ctx,c,q,0,op)&&*op);
}
static bool read_waypoint(MarvelProloguePhysicalCamera*c){
 SceneObject*o=NULL;c->waypoint=NULL;
 return query_first(c,MARVEL_PROLOGUE_QUERY_WAYPOINT,&o)&&(!o||(c->ops->path_actor(c->ops->ctx,c,o,&c->waypoint)&&marvel_product_prologue_path_is_live(c->waypoint)&&c->waypoint->layer==c->layer&&c->waypoint->typed->type==MARVEL_COOKED_STAGE_WAYPOINTS&&&c->waypoint->native==o));
}
bool marvel_product_prologue_camera_init(MarvelProloguePhysicalCamera*c){
 if(!source(c,MARVEL_PROLOGUE_CAMERA_INIT,0)||c->initialized||c->native.obj.initialized)return fail(c);
 bool editor;if(!c->ops->read_editor(c->ops->ctx,c,&editor)||(!editor&&!read_waypoint(c))||
 !marvel_product_prologue_camera_set_position(c,(Vec3){0,0,c->native.obj.pos.z})||
 !c->ops->base_visit(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_INIT,0,NULL,0,NULL)||!c->native.obj.initialized)return fail(c);
 c->initialized=true;return true;
}
static bool takeover(MarvelProloguePhysicalCamera*c,bool*out){
 if(!c->native.cutscene){*out=false;return true;}
 return c->ops->read_cutscene_takeover(c->ops->ctx,c,c->native.cutscene,out);
}
static bool update_position_zero(MarvelProloguePhysicalCamera*c){
 bool taken;if(!takeover(c,&taken))return false;
 if(taken){c->motion.force_reset=false;mirror(c);return true;}
 float speed;int cheat;
 if(!c->ops->read_speed_ratio(c->ops->ctx,c,&speed)||!isfinite(speed)||speed==0||!c->ops->read_cheat7(c->ops->ctx,c,&cheat)||cheat!=0)return false;
 /* GameCamera2d.UpdatePosition #12942: release Cheat!=1, FollowPause
    or !DoFollow (BeatEmUp camera has actual waypoints + no Targets). */
 if(c->follow_pause||(!c->targets.count&&c->waypoint)){c->motion.force_reset=false;mirror(c);return true;}
 return c->ops->update_position_follow(c->ops->ctx,c,0.f);
}
static bool base_reset(MarvelProloguePhysicalCamera*c){
 /* Actual GameObject2d.Reset may call virtual Active/Position, distinct
    source list/invalidation authority retained by root. */
 if(!c->ops->base_visit(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_RESET,0,NULL,0,NULL)||c->cheat_value||!clear_targets(c))return false;
 memset(c->shake,0,sizeof c->shake);memset(c->shake_per_tick,0,sizeof c->shake_per_tick);memset(c->shake_offset,0,sizeof c->shake_offset);c->shake_timer=0;
 c->motion.locked_zone=(MarvelOriginalCameraRect){0};c->motion.previous=c->motion.destination=c->motion.speed=(MarvelOriginalCameraVec3){0};
 memset(c->motion.follow_destination,0,sizeof c->motion.follow_destination);memset(c->motion.follow_current,0,sizeof c->motion.follow_current);memset(c->motion.follow_speed,0,sizeof c->motion.follow_speed);c->motion.follow_timer=0;
 if(!replace_list(c,&c->group_positions)||!replace_list(c,&c->group_far)||!replace_list(c,&c->group_near))return false;
 c->group_direction=c->motion.horizontal_direction=0;c->group[0]=c->group[1]=0;
 c->motion.min_speed=100;c->motion.max_speed=280;c->motion.accel=400;c->motion.follow_max=60;c->motion.follow_accel=400;c->motion.follow_delay=0;c->custom_deadzone_present=false;
 int cheat;if(!c->ops->read_cheat7(c->ops->ctx,c,&cheat)||cheat!=0)return false;
 c->motion.force_reset=true;c->use_last_vertical_delta=false;mirror(c);
 if(!update_position_zero(c))return false;
 /* #16090 StartFade(0,Black) writes changed and original state1,
    leaves existing duration/timer. #16085 Reset writes all fields. */
 if(c->start_faded_out){c->fader.changed=true;c->fader.state=1;memcpy(c->fader.color,(uint8_t[]){0,0,0,255},4);}
 else c->fader=(MarvelPrologueCameraFader){.color={0,0,0,255}};
 if(!c->ops->fader_write(c->ops->ctx,c,c->start_faded_out))return false;
 c->start_faded_out=false;return true;
}
/* Original #4131 mode1 nonweighted projection of actual source Waypoint
 * positions, cumulative path length and source Normalize/Sign branch. */
bool marvel_product_prologue_camera_flat_point(const MarvelProloguePathActor*w,float x,float y,float*px,float*py,float*ratio,int*direction){
 if(!marvel_product_prologue_path_is_live(w)||!w->native.initialized||!w->points||w->count<2||w->segment_count!=w->count-1||!(w->length>0)||!px||!py||!ratio||!direction||!isfinite(x)||!isfinite(y))return false;
 float best=3.4028234663852886e38f,total=0,along=0;bool found=false;
 for(size_t i=1;i<w->count;++i){
  const MarvelPrologueWaypointInfo*a=w->points+i-1,*b=w->points+i;
  float dx=b->x-a->x,dy=b->y-a->y,len=sqrtf(dx*dx+dy*dy);if(!(len>0)||!isfinite(len))return false;
  float inv=1.f/len,nx=dx*inv,ny=dy*inv;
  float t=fabsf(nx)>fabsf(ny)?(x-a->x)/dx:(y-a->y)/dy;
  if(t<0)t=0;else if(t>1)t=1;
  float u=a->x+dx*t,v=a->y+dy*t,ex=x-u,ey=y-v,d=sqrtf(ex*ex+ey*ey);
  if(d<best){best=d;*px=u;*py=v;along=total+len*t;*direction=(nx>0)-(nx<0);found=true;}
  total+=len;
 }
 if(!found)return false;
 *ratio=along/w->length;return true;
}
static bool compare_live_blocks(void*x,void*a,void*b,int*out){
 MarvelProloguePhysicalCamera*c=x;float left,right;
 if(!c||!a||!b||!out||!c->ops->read_block_ratio(c->ops->ctx,c,a,&left)||!c->ops->read_block_ratio(c->ops->ctx,c,b,&right))return false;
 *out=marvel_prologue_source_float_compare(left,right);return true;
}
static bool rebuild_blocks(MarvelProloguePhysicalCamera*c){
 size_t n;if(!c->ops->query_count(c->ops->ctx,c,MARVEL_PROLOGUE_QUERY_BLOCK,&n)||n>sizeof c->native.blocks/sizeof c->native.blocks[0]||!replace_list(c,&c->blocks))return false;
 for(size_t i=0;i<n;++i){SceneObject*o=NULL;if(!c->ops->query_item(c->ops->ctx,c,MARVEL_PROLOGUE_QUERY_BLOCK,i,&o)||!o||o->kind!=OBJ_CAMBLOCK||!push(c->blocks,o))return false;
  CamBlock*b=(CamBlock*)o;int trigger;
  if(!c->ops->read_block_trigger(c->ops->ctx,c,b,&trigger))return false;
  if(trigger==2){size_t waves;if(!c->ops->read_block_wave_count(c->ops->ctx,c,b,&waves))return false;
   if(waves){bool start;if(!c->ops->read_block_wave0_active(c->ops->ctx,c,b,&start)||(start&&!c->ops->setup_starting_cutscene(c->ops->ctx,c,b)))return false;}}
 }
 /* Actual #11147 comparison invokes both live original ratio getters.
    The original config uses .NET Framework 4.7 small List.Sort. */
 if(!marvel_prologue_source_block_sort(c->blocks->items,n,compare_live_blocks,c))return false;
 c->native.blockCount=(int)n;for(size_t i=0;i<n;++i)c->native.blocks[i]=c->blocks->items[i];return true;
}
static bool sync_waypoint_motion(MarvelProloguePhysicalCamera*c){
 if(!c->waypoint){c->motion_native.waypointCount=0;c->motion_native.pathLength=0;return true;}
 MarvelProloguePathActor*w=c->waypoint;
 if(!marvel_product_prologue_path_is_live(w)||!w->native.initialized||w->count>CAMERA_MAX_WAYPOINTS||w->segment_count+1!=w->count)return false;
 c->motion_native.waypointCount=(int)w->count;c->motion_native.pathLength=w->length;
 for(size_t i=0;i<w->count;++i){c->motion_native.waypoints[i][0]=w->points[i].x;c->motion_native.waypoints[i][1]=w->points[i].y;}
 memcpy(c->motion_native.segments,w->segments,w->segment_count*sizeof *w->segments);return true;
}
bool marvel_product_prologue_camera_reset(MarvelProloguePhysicalCamera*c,unsigned round){
 if(!round||!source(c,MARVEL_PROLOGUE_CAMERA_RESET,round)||!c->initialized||round!=c->resets+1||c->post_resets!=c->resets)return fail(c);
 Vec3 pos=c->native.obj.initialPos;
 if(c->native.cutscene){bool start;if(!c->ops->read_cutscene_start_active(c->ops->ctx,c,c->native.cutscene,&start))return fail(c);
  if(!start)c->native.cutscene=NULL;}
 if(c->native.cutscene){bool taken;if(!c->ops->read_cutscene_takeover(c->ops->ctx,c,c->native.cutscene,&taken))return fail(c);
  if(taken){bool moves;if(!c->ops->read_cutscene_moves_on_start(c->ops->ctx,c,c->native.cutscene,&moves))return fail(c);if(moves)pos=c->native.obj.pos;}}
 if(!base_reset(c)||!marvel_product_prologue_camera_set_position(c,pos))return fail(c);
 c->motion_native.pathRatio=0;c->line_drag_ratio=-1;c->line_drag_segment=0;c->motion_native.dragRatio=-1;c->motion_native.dragSegment=0;memset(c->previous_on_path,0,sizeof c->previous_on_path);
 if(!read_waypoint(c)||!query_first(c,MARVEL_PROLOGUE_QUERY_SEQUENCER,&c->sequencer)||!rebuild_blocks(c)||!sync_waypoint_motion(c))return fail(c);
 if(!c->waypoint){if(c->sequencer){CamBlock*b=NULL;if(!c->ops->sequencer_first_block(c->ops->ctx,c,c->sequencer,&b))return fail(c);if(b){Vec3 p=b->obj.pos;p.z=c->native.obj.pos.z;if(!marvel_product_prologue_camera_set_position(c,p))return fail(c);c->native.obj.initialPos=c->native.obj.pos;c->motion.destination=c->motion.position;}}}
 else{bool taken;if(!takeover(c,&taken))return fail(c);
  if(!taken){size_t n;if(!c->ops->query_count(c->ops->ctx,c,MARVEL_PROLOGUE_QUERY_SPAWN,&n)||n>SCENE_MAX_OBJECTS)return fail(c);
   if(n){float x=0,y=0,ox,oy;
    for(size_t k=0;k<n;++k){SceneObject*o=NULL;MarvelProloguePathActor*p=NULL;if(!c->ops->query_item(c->ops->ctx,c,MARVEL_PROLOGUE_QUERY_SPAWN,k,&o)||!o||!c->ops->path_actor(c->ops->ctx,c,o,&p)||!marvel_product_prologue_path_is_live(p)||p->layer!=c->layer||p->typed->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT||&p->native!=o)return fail(c);x+=o->pos.x;y+=o->pos.y;}
    if(!c->ops->read_scene_offset(c->ops->ctx,c,&ox,&oy)||!isfinite(ox)||!isfinite(oy)||!(c->motion.zoom>0))return fail(c);
    c->motion.force_reset=true;
    float inv=1.f/(float)n;c->group[0]=x*inv;c->group[1]=y*inv;
    float px,py,ratio,gw,gh;int dir;
    if(!c->ops->read_game_resolution(c->ops->ctx,c,&gw,&gh)||!(gw>0&&gh>0)||!marvel_product_prologue_camera_flat_point(c->waypoint,c->group[0],c->group[1],&px,&py,&ratio,&dir))return fail(c);
    c->motion.horizontal_direction=dir;c->motion_native.targetX=c->group[0];c->motion_native.targetY=c->group[1];
    float zinv=1.f/c->motion.zoom;Vec3 dest={px-(c->motion.width*zinv*.5f-ox),py-c->motion.height*zinv*.5f,c->native.obj.pos.z};
    if(!marvel_product_prologue_camera_set_position(c,dest))return fail(c);
    c->native.obj.initialPos=c->native.obj.pos;c->motion.destination=c->motion.position;
   }
  }
 }
 Vec3 forced;if(!c->ops->read_forced_spawn(c->ops->ctx,c,&forced)||!finitevec(forced))return fail(c);
 if(forced.x||forced.y||forced.z){unsigned scene_id;if(!c->ops->read_scene_id(c->ops->ctx,c,&scene_id))return fail(c);
  if(scene_id==0&&c->waypoint){Vec3 again;if(!c->ops->read_forced_spawn(c->ops->ctx,c,&again)||!finitevec(again)||!c->ops->forced_spawn_tail(c->ops->ctx,c,again,scene_id))return fail(c);}}
 c->native.active=NULL;++c->resets;mirror(c);return true;
}
bool marvel_product_prologue_camera_post_reset(MarvelProloguePhysicalCamera*c,unsigned round){
 if(!round||!source(c,MARVEL_PROLOGUE_CAMERA_POST_RESET,round)||round!=c->resets||round!=c->post_resets+1||
 !c->ops->base_visit(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_POST_RESET,0,NULL,0,NULL))return fail(c);
 ++c->post_resets;return true;
}
static bool link(MarvelProloguePhysicalCamera*c){
 if(!c->ops->base_visit(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_LINKS,0,NULL,0,NULL))return false;
 static const int ids[]={15,16,30,67,68};for(size_t k=0;k<sizeof ids/sizeof ids[0];++k)if(!c->ops->link_message(c->ops->ctx,c,ids[k]))return false;return true;
}
static void visit(SceneObject*o,Scene*s,MarvelPrologueCameraVisit v,float dt,SceneObject*x,int m,const void*p){MarvelProloguePhysicalCamera*c=(MarvelProloguePhysicalCamera*)o;if(!c||!c->layer||c->layer->scene!=s||!source(c,v,0)){fail(c);return;}
 if(!(v==MARVEL_PROLOGUE_CAMERA_LINKS?link(c):c->ops->virtual_tail(c->ops->ctx,c,v,dt,x,m,p)))fail(c);
}
static void reset(SceneObject*o,Scene*s){MarvelProloguePhysicalCamera*c=(MarvelProloguePhysicalCamera*)o;if(!c||!c->layer||c->layer->scene!=s){fail(c);return;}(void)marvel_product_prologue_camera_reset(c,c->resets+1);}
static void postreset(SceneObject*o,Scene*s){MarvelProloguePhysicalCamera*c=(MarvelProloguePhysicalCamera*)o;if(!c||!c->layer||c->layer->scene!=s){fail(c);return;}(void)marvel_product_prologue_camera_post_reset(c,c->resets);}
#define V(fn,v) static void fn(SceneObject*o,Scene*s){visit(o,s,v,0,NULL,0,NULL);}
#define T(fn,v) static void fn(SceneObject*o,Scene*s,float dt){visit(o,s,v,dt,NULL,0,NULL);}
T(tick,MARVEL_PROLOGUE_CAMERA_TICK) T(post,MARVEL_PROLOGUE_CAMERA_POST_TICK) V(links,MARVEL_PROLOGUE_CAMERA_LINKS) V(lose,MARVEL_PROLOGUE_CAMERA_LOSE) V(regain,MARVEL_PROLOGUE_CAMERA_REGAIN) V(postregain,MARVEL_PROLOGUE_CAMERA_POST_REGAIN)
static void message(SceneObject*o,Scene*s,SceneObject*x,int m,const void*p){visit(o,s,MARVEL_PROLOGUE_CAMERA_MESSAGE,0,x,m,p);}
static const ObjectVT vt={.reset=reset,.postReset=postreset,.tick=tick,.postTick=post,.message=message,.addMessageLinks=links,.loseFocus=lose,.regainFocus=regain,.postRegainFocus=postregain};
bool marvel_product_prologue_camera_construct(MarvelProloguePhysicalCamera**out,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData*d,const MarvelPrologueCameraOps*o,MarvelPrologueLayerItem*i){
 if(!out||*out||!l||l->failed||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||!d||d->game_object||d->character||!d->saveable||!d->member||!d->incarnation||!o||!o->owns_source||!o->read_base_source||!o->read_editor||!o->read_render_size||!o->read_game_resolution||!o->position_boundaries||!o->store_position_dirty||!o->fault||!i)return false;
 if(l->diagnostic){
  if(!o->diagnostic_ctor_part||!o->diagnostic_construct_base||!o->diagnostic_renderer_present)return false;
 }else if(!o->base_visit||!o->read_base_source||!o->read_editor||!o->read_render_size||!o->read_game_resolution||!o->read_cheat7||!o->read_speed_ratio||!o->query_count||!o->query_item||!o->path_actor||!o->read_cutscene_start_active||!o->read_cutscene_takeover||!o->read_cutscene_moves_on_start||!o->read_block_trigger||!o->read_block_wave_count||!o->read_block_wave0_active||!o->setup_starting_cutscene||!o->read_block_ratio||!o->position_boundaries||!o->store_position_dirty||!o->read_scene_offset||!o->read_forced_spawn||!o->read_scene_id||!o->forced_spawn_tail||!o->sequencer_first_block||!o->fader_write||!o->clear_target_refs||!o->release_private_list||!o->invalidate||!o->camera_list_contains||!o->camera_list_add||!o->camera_list_remove||!o->read_actual_active_scene||!o->link_message||!o->virtual_tail||!o->update_position_follow||!o->owns_target||!o->read_force_reset_single_target||!o->fault||!i)return false;
 const MarvelStage01TypedActor*a=d->typed;if(!a||a!=l->constructing_row||a->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||!a->common.name.data||!a->common.name.size||memchr(a->common.name.data,0,a->common.name.size))return false;
 MarvelProloguePhysicalCamera*c=sceneObjectsAlloc(1,sizeof *c);if(!c)return false;c->layer=l;c->data=d;c->typed=a;c->ops=o;*out=c;
 c->name=malloc(a->common.name.size+1);if(!c->name)return fail(c);memcpy(c->name,a->common.name.data,a->common.name.size);c->name[a->common.name.size]=0;
 if(l->diagnostic){
  /* #4089 actual derived list objects before #12857 base temp lists,
     then Targets, then GameObject2d. No authored Id, Name or Disposed
     store precedes actual base ctor. */
  c->native.obj=(SceneObject){.vt=&vt,.kind=OBJ_CAMERA,.index=-1};
  if(!o->owns_source(o->ctx,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||
     !o->diagnostic_ctor_part(o->ctx,c,MPCC_DEBUG,&c->debug)||
     !(c->debug_weighted=new_list())||!o->diagnostic_ctor_part(o->ctx,c,MPCC_DEBUG_WEIGHTED,c->debug_weighted))return fail(c);
  c->line_drag_ratio=-1;c->screen_bottom=1;c->permit_bound_collisions=true;
  if(!(c->group_positions=new_list())||!o->diagnostic_ctor_part(o->ctx,c,MPCC_GROUP_POSITIONS,c->group_positions)||
     !(c->group_far=new_list())||!o->diagnostic_ctor_part(o->ctx,c,MPCC_GROUP_FAR,c->group_far)||
     !(c->group_near=new_list())||!o->diagnostic_ctor_part(o->ctx,c,MPCC_GROUP_NEAR,c->group_near))return fail(c);
  c->motion.zoom=1.f;
  if(!o->diagnostic_ctor_part(o->ctx,c,MPCC_TARGETS,&c->targets)||!o->diagnostic_construct_base(o->ctx,c)||!c->native.obj.disposed)return fail(c);
  /* #12857 virtual MustFrameActor=null, Size=0, Zoom setter reads
     EditorMode, Fader ctor black, then independent EditorMode getter. */
  bool zoom_editor,editor,present;
  if(!o->read_editor(o->ctx,c,&zoom_editor))return fail(c);
  c->motion.zoom=1.f; /* source setter argument1 regardless true/false */
  c->fader=(MarvelPrologueCameraFader){.color={0,0,0,255}};
  if(!o->diagnostic_ctor_part(o->ctx,c,MPCC_FADER,&c->fader)||!o->read_editor(o->ctx,c,&editor))return fail(c);
  c->start_faded_out=!editor;
  for(unsigned k=0;k<16;++k)c->render_projection[k]=(k%5==0)?1.f:0.f;
  c->motion.force_reset=true;c->motion.follow_max=60;c->motion.follow_accel=400;c->camera_type=0;
  /* Actual original renderer getter is nonnull in this genuine Main
     diagnostic. Read actual ScreenSize from its second singleton getter. */
  if(!o->diagnostic_renderer_present(o->ctx,c,&present)||!present||
     !o->read_render_size(o->ctx,c,&c->motion.width,&c->motion.height)||!(c->motion.width>0&&c->motion.height>0))return fail(c);
  c->camera_type=0; /* outer #4089 after base returns */
 }else{
 c->native.obj=(SceneObject){.vt=&vt,.kind=OBJ_CAMERA,.name=c->name,.index=-1,.active=true,.startActive=true,.disposed=true};
 /* #4089 derived initializers before #12857 base source constructor. */
 c->line_drag_ratio=-1;c->screen_bottom=1;c->permit_bound_collisions=true;
 if(!(c->debug_weighted=new_list())||!(c->group_positions=new_list())||!(c->group_far=new_list())||!(c->group_near=new_list()))return fail(c);
 c->motion.zoom=1;
 if(!o->owns_source(o->ctx,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||!o->base_visit(o->ctx,c,MARVEL_PROLOGUE_CAMERA_CTOR,0,NULL,0,NULL))return fail(c);
 c->fader=(MarvelPrologueCameraFader){.color={0,0,0,255}};
 bool editor;if(!o->read_editor(o->ctx,c,&editor))return fail(c);c->start_faded_out=!editor;c->motion.force_reset=true;c->motion.follow_max=60;c->motion.follow_accel=400;
 for(unsigned k=0;k<16;++k)c->render_projection[k]=(k%5==0)?1.f:0.f;
 if(!o->read_render_size(o->ctx,c,&c->motion.width,&c->motion.height)||!(c->motion.width>0&&c->motion.height>0))return fail(c);
 }
 c->constructed=true;
 if(!o->read_base_source(o->ctx,c)||c->native.obj.name!=c->name||c->native.obj.startActive!=a->common.starts_active||!finitevec(c->native.obj.pos)||c->native.obj.pos.x!=c->motion.position.x||c->native.obj.pos.y!=c->motion.position.y||c->native.obj.pos.z!=c->motion.position.z)return fail(c);
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(l->catalog,a,"BeatEmUpCamera","PermitCameraBoundCollisions"),*b=marvel_stage01_typed_scalar(l->catalog,a,"BeatEmUpCamera","ScreenYNavigatableEstateFromBottom");
 if(!f||f->kind!=MARVEL_ROLE_BOOL||!b||b->kind!=MARVEL_ROLE_F32||b->width!=1||!isfinite(b->value.floatv[0]))return fail(c);
 c->permit_bound_collisions=f->value.flag;c->screen_bottom=b->value.floatv[0];mirror(c);
 c->constructed=true;*i=(MarvelPrologueLayerItem){.data=d,.body=&c->native.obj,.typed=a,.member=d->member,.incarnation=d->incarnation,.saveable=true};return true;
}
bool marvel_product_prologue_camera_owns(const MarvelProloguePhysicalCamera*c,const MarvelPrologueLayerItem*i){return live(c)&&i&&i->data==c->data&&i->body==&c->native.obj&&i->typed==c->typed&&i->member==c->data->member&&i->incarnation==c->data->incarnation&&i->saveable&&!i->pool_object&&i->body->vt==&vt;}
static bool emit(const MarvelProloguePhysicalCamera*c){return live(c)&&!c->appended&&c->layer->phase==MARVEL_PROLOGUE_LAYER_EMIT&&c->layer->constructing_row==c->typed;}
bool marvel_product_prologue_camera_set_game_object(MarvelProloguePhysicalCamera*c){if(!emit(c)||c->data->game_object)return false;c->data->game_object=&c->native.obj;return true;}
bool marvel_product_prologue_camera_set_empty_template(MarvelProloguePhysicalCamera*c){if(!emit(c)||c->data->game_object!=&c->native.obj||!c->data->game_object_template||*c->data->game_object_template)return false;c->data->game_object_template="";return true;}
bool marvel_product_prologue_camera_append(MarvelProloguePhysicalCamera*c){
 if(!emit(c)||c->data->game_object!=&c->native.obj||!c->ops->owns_source(c->ops->ctx,c,MARVEL_PROLOGUE_CAMERA_APPEND,0))return false;
 Scene*s=c->layer->scene;int n=s->objectCount,l=s->levelCount;if(s->started||n>=SCENE_MAX_OBJECTS||l>=SCENE_MAX_OBJECTS)return false;
 sceneAdd(s,&c->native.obj);c->appended=s->objectCount==n+1&&s->levelCount==l+1&&s->objects[n]==&c->native.obj&&s->level[l]==&c->native.obj;return c->appended||fail(c);
}
bool marvel_product_prologue_camera_add_target(MarvelProloguePhysicalCamera*c,SceneObject*t){
 if(!source(c,MARVEL_PROLOGUE_CAMERA_ADD_TARGET,0))return fail(c);if(!t)return true;
 if(!c->ops->owns_target(c->ops->ctx,c,t))return fail(c);
 for(size_t k=0;k<c->targets.count;++k)if(c->targets.items[k]==t)return true;
 if(!push(&c->targets,t))return fail(c);
 bool force;if(!c->ops->read_force_reset_single_target(c->ops->ctx,c,&force))return fail(c);
 if(force&&c->targets.count==1){Vec3 pos;if(!c->ops->read_forced_spawn(c->ops->ctx,c,&pos)||!finitevec(pos))return fail(c);
  if(pos.x||pos.y||pos.z){c->motion.force_reset=true;if(!update_position_zero(c))return fail(c);}}
 if(c->targets.count==1){float w,h;if(!c->ops->read_game_resolution(c->ops->ctx,c,&w,&h))return fail(c);
  bool far=fabsf(t->pos.x-c->native.obj.pos.x)>w;
  if(!far){float w2,h2;if(!c->ops->read_game_resolution(c->ops->ctx,c,&w2,&h2))return fail(c);far=fabsf(t->pos.y-c->native.obj.pos.y)>h2;}
  if(far&&!c->disable_auto_force_reset){c->motion.force_reset=true;if(!update_position_zero(c))return fail(c);}}
 return true;
}
bool marvel_product_prologue_camera_remove_target(MarvelProloguePhysicalCamera*c,SceneObject*t){
 if(!source(c,MARVEL_PROLOGUE_CAMERA_REMOVE_TARGET,0))return fail(c);if(!t)return true;
 for(size_t k=0;k<c->targets.count;++k)if(c->targets.items[k]==t){memmove(c->targets.items+k,c->targets.items+k+1,(c->targets.count-k-1)*sizeof *c->targets.items);c->targets.items[--c->targets.count]=NULL;break;}return true;
}
#endif
