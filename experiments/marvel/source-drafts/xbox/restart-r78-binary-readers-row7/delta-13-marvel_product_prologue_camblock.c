#include "marvel_product_prologue_camblock.h"
#include "marvel_prologue_source_block_sort.h"
#include "marvel_prologue_diagnostic_camblock_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <math.h>
#include <float.h>
#include <limits.h>
_Static_assert(offsetof(MarvelProloguePhysicalCamBlock,native)==0&&offsetof(CamBlock,obj)==0,"actual native CamBlock body");
static bool fail(MarvelProloguePhysicalCamBlock*b){if(b){b->failed=true;b->current_member=NULL;b->current_message=0;b->ops->fault(b->ops->ctx,b);}return false;}
static bool live(const MarvelProloguePhysicalCamBlock*b){
 return b&&b->constructed&&!b->failed&&b->layer&&!b->layer->failed&&b->data&&b->data->typed==b->typed&&b->data->member&&b->data->incarnation&&b->native.obj.name==b->name&&
 (!b->appended||(b->native.obj.index>=0&&b->native.obj.index<b->layer->scene->objectCount&&b->layer->scene->objects[b->native.obj.index]==&b->native.obj));
}
static bool source(MarvelProloguePhysicalCamBlock*b,MarvelPrologueCamBlockVisit v,unsigned r){return live(b)&&!b->layer->diagnostic&&b->appended&&b->ops->owns_source(b->ops->ctx,b,v,r);}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool same_guid(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static const MarvelCookedRoleField*scalar(MarvelProloguePhysicalCamBlock*b,const char*n,MarvelCookedRoleValueKind k,size_t w){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(b->layer->catalog,b->typed,"CameraBlockTrigger",n);
 return f&&f->kind==k&&f->width==w?f:NULL;
}
static const MarvelCookedRoleField*nested(MarvelProloguePhysicalCamBlock*b,const char*list,size_t row,const char*owner,const char*n,MarvelCookedRoleValueKind kind,size_t width){
 const MarvelCookedRoleField*out=NULL;for(size_t k=0;k<b->typed->field_count;++k){const MarvelCookedRoleField*f=b->layer->catalog->fields+b->typed->first_field+k;
  if(f->depth==1&&f->index[0]==row&&f->list[0]&&!strcmp(f->list[0],list)&&!strcmp(f->owner,owner)&&!strcmp(f->name,n)){
   if(out||f->kind!=kind||f->width!=width)return NULL;out=f;}}
 return out;
}
static bool list_count(MarvelProloguePhysicalCamBlock*b,const char*n,size_t*out){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(b->layer->catalog,b->typed,"CameraBlockTrigger",n);
 if(!f||f->kind!=MARVEL_ROLE_LIST_COUNT||f->value.count>SCENE_MAX_OBJECTS)return false;
 *out=f->value.count;return true;
}
static bool group_key(const MarvelCookedRoleField*f,MarvelPrologueGroupId*out){
 if(!f||!marvel_cooked_string_equals(f->wire_type,"ParisSerializer.GroupIDReadWriter"))return false;
 out->id=f->value.text[0];return !out->id.size||out->id.data;
}
static bool update_path(MarvelProloguePhysicalCamBlock*b);
static bool decode(MarvelProloguePhysicalCamBlock*b){
 const MarvelStage01TypedCatalog*c=b->layer->catalog;const MarvelStage01TypedActor*a=b->typed;
 if(a->first_field>c->field_count||a->field_count>c->field_count-a->first_field)return false;
 const MarvelCookedRoleField*f=scalar(b,"CameoToFreeHandle",MARVEL_ROLE_GUID,1);if(!f)return false;
 if(b->layer->diagnostic&&(!b->ops->diagnostic_read_cameo(b->ops->ctx,b,&b->source_read_cameo,f)||
    !same_guid(b->source_read_cameo,f->value.guid[0])))return false;
 b->cameo=f->value.guid[0];
#define F(name,member) do{f=scalar(b,name,MARVEL_ROLE_F32,1);if(!f||!isfinite(f->value.floatv[0]))return false;b->member=f->value.floatv[0];}while(0)
#define I(name,member) do{f=scalar(b,name,MARVEL_ROLE_I32,1);if(!f)return false;b->member=f->value.intv[0];}while(0)
#define B(name,member) do{f=scalar(b,name,MARVEL_ROLE_BOOL,1);if(!f)return false;b->member=f->value.flag;}while(0)
 F("DelayStart",delay_start);
 if(!list_count(b,"EndOfBlockActivation",&b->end_count))return false;
 if(b->layer->diagnostic&&b->end_count)return false;
 if(b->end_count){b->ends=calloc(b->end_count,sizeof *b->ends);if(!b->ends)return false;}
 for(size_t j=0;j<b->end_count;++j){const MarvelCookedRoleField*g=nested(b,"EndOfBlockActivation",j,"EndBlockInfo","Group",MARVEL_ROLE_STRING,1),*s=nested(b,"EndOfBlockActivation",j,"EndBlockInfo","StartActive",MARVEL_ROLE_BOOL,1);
  if(!group_key(g,&b->ends[j].group)||!s)return false;b->ends[j].start_active=s->value.flag;}
 B("HasSurvivalBoss",has_survival_boss);f=scalar(b,"InstanceZone",MARVEL_ROLE_I32,4);if(!f)return false;
 b->instance_zone=(Rect){f->value.intv[0],f->value.intv[1],f->value.intv[2],f->value.intv[3]};
 B("IsManagedManually",is_managed_manually);F("MaxFlightDelay",max_flight_delay);I("MaxInFlight",max_in_flight);F("MinFlightDelay",min_flight_delay);B("NeverUnlockCamera",never_unlock);I("TriggerPoint",trigger_point);
 /* Original #1187 setter #693 stores even same zero, then source #734.
    In diagnostic Read only, actual source getters/lookup are mandatory.
    No pretend Serializing, no Init segments; raw authored Waypoints
    and actual zero source Length yield CLR float INF/NaN/-FLT_MAX. */
 if(b->layer->diagnostic){
   if(b->diagnostic_path_attempted||b->diagnostic_path_complete||b->diagnostic_path_inflight)return false;
   b->diagnostic_path_attempted=true;b->diagnostic_path_inflight=true;bool ok=update_path(b);b->diagnostic_path_inflight=false;
   if(!ok)return false;b->diagnostic_path_complete=true;
 }
 F("WanderScreenOffsetPositionBottom",wander_bottom);F("WanderScreenOffsetPositionMiddle",wander_middle);F("WanderScreenOffsetPositionTop",wander_top);
#undef F
#undef I
#undef B
 if(!list_count(b,"Waves",&b->wave_count)||!b->wave_count)return false;
 b->waves=calloc(b->wave_count,sizeof *b->waves);if(!b->waves)return false;b->wave_capacity=b->wave_count;
 for(size_t j=0;j<b->wave_count;++j){
  MarvelPrologueWave*w=b->waves+j;
  const MarvelCookedRoleField*d=nested(b,"Waves",j,"WaveInfo","AvailableDifficulty",MARVEL_ROLE_I32,1),*delay=nested(b,"Waves",j,"WaveInfo","DelayToNextWave",MARVEL_ROLE_F32,1),*thr=nested(b,"Waves",j,"WaveInfo","EnemyThresholdToNextWave",MARVEL_ROLE_I32,1),*g=nested(b,"Waves",j,"WaveInfo","Group",MARVEL_ROLE_STRING,1),*s=nested(b,"Waves",j,"WaveInfo","StartActive",MARVEL_ROLE_BOOL,1);
  if(!d||!delay||!isfinite(delay->value.floatv[0])||!thr||!s||!group_key(g,&w->group))return false;
  if(b->layer->diagnostic){
   if(j>=sizeof b->source_wave_objects/sizeof b->source_wave_objects[0]||b->source_wave_objects[j])return false;
   MarvelPrologueDiagnosticWave*q=calloc(1,sizeof *q);if(!q)return false;b->source_wave_objects[j]=q;
   /* #810 new default GroupID, difficulty default 7, Object ctor.
      #1223 base reader then three setters, independent #1895 GroupID,
      final StartActive, then #1187 List.Add into existing source List. */
   if(!b->ops->diagnostic_wave_part(b->ops->ctx,b,j,q,MPBW_GROUP_CTOR,NULL))return false;
   q->wave.difficulty=7;
   if(!b->ops->diagnostic_wave_part(b->ops->ctx,b,j,q,MPBW_BASE_READ,NULL))return false;
   q->wave.difficulty=d->value.intv[0];q->wave.delay=delay->value.floatv[0];q->wave.threshold=thr->value.intv[0];
   if(!b->ops->diagnostic_wave_part(b->ops->ctx,b,j,q,MPBW_GROUP_READ,g)||
      !equal(q->read_group.id,g->value.text[0])||q->read_group.actual_group||q->read_group.typed_group)return false;
   q->wave.group=q->read_group;q->wave.start_active=s->value.flag;
   if(!b->ops->diagnostic_wave_part(b->ops->ctx,b,j,q,MPBW_ADD,NULL)||b->source_waves.count!=j)return false;
   if(b->source_waves.count==b->source_waves.capacity){
    size_t old=b->source_waves.capacity,cap=old?old*2:4;
    if(cap>8)return false;void**items=realloc(b->source_waves.items,cap*sizeof *items);if(!items)return false;
    memset(items+old,0,(cap-old)*sizeof *items);b->source_waves.items=items;b->source_waves.capacity=cap;
   }
   b->source_waves.items[b->source_waves.count++]=q;*w=q->wave;
  }else{
   w->difficulty=d->value.intv[0];w->delay=delay->value.floatv[0];w->threshold=thr->value.intv[0];w->start_active=s->value.flag;
  }
 }
 b->native.managedManually=b->is_managed_manually;return true;
}
static bool clear_refs(MarvelProloguePhysicalCamBlock*b,MarvelPrologueCameraList*l){
 if(!b->ops->clear_refs(b->ops->ctx,b,l))return false;
 if(l->count)memset(l->items,0,l->count*sizeof *l->items);l->count=0;return true;
}
static bool push_ref(MarvelPrologueCameraList*l,SceneObject*o){
 if(!l||!o||l->count>=SCENE_MAX_OBJECTS)return false;
 if(l->count==l->capacity){size_t cap=l->capacity?l->capacity*2:4;if(cap>SCENE_MAX_OBJECTS)cap=SCENE_MAX_OBJECTS;void**p=realloc(l->items,cap*sizeof *p);if(!p)return false;l->items=p;l->capacity=cap;}
 l->items[l->count++]=o;return true;
}
static bool range(float v){return isfinite(v)&&v>=-2147483648.f&&v<2147483648.f;}
static bool zone_values(MarvelProloguePhysicalCamBlock*b,Rect*out){
 if(!b||!out)return false;
 Rect z=b->instance_zone;
 /* FNA Rectangle.IsEmpty means all four fields zero. */
 if(!z.x&&!z.y&&!z.w&&!z.h){float w,h;if(!b->ops->read_resolution(b->ops->ctx,b,&w,&h)||!range(w)||!range(h)||!(w>0&&h>0))return false;z=(Rect){0,0,(int)w,(int)h};}
 if(!range(b->native.obj.pos.x)||!range(b->native.obj.pos.y)||z.w<0||z.h<0)return false;
 int64_t x=(int64_t)z.x+(int)b->native.obj.pos.x,y=(int64_t)z.y+(int)b->native.obj.pos.y;
 if(x<INT_MIN||x>INT_MAX||y<INT_MIN||y>INT_MAX||x+z.w>INT_MAX||y+z.h>INT_MAX)return false;
 *out=(Rect){(int)x,(int)y,z.w,z.h};return true;
}
bool marvel_product_prologue_camblock_zone(MarvelProloguePhysicalCamBlock*b,Rect*out){
 return live(b)&&!b->layer->diagnostic&&b->appended&&zone_values(b,out);
}
static bool path_zone(MarvelProloguePhysicalCamBlock*b,Rect*out){
 return b->layer->diagnostic?(b->diagnostic_path_inflight&&zone_values(b,out)):
    marvel_product_prologue_camblock_zone(b,out);
}
static float dot(float x,float y,float u,float v){volatile float a=x*u,d=y*v;return a+d;}
/* Actual #17237 false (nonflat) projection. Out-of-segment gives
   literal -FLT_MAX; constructor Length==0 source float semantics kept. */
static bool closest(const MarvelProloguePathActor*w,float x,float y,Vec3*out,float*ratio){
 if(!marvel_product_prologue_path_is_live(w)||!w->points||w->count<2||!out||!ratio||!isfinite(x)||!isfinite(y))return false;
 float walked=0,best=FLT_MAX,along=0;bool found=false;*out=(Vec3){0};
 for(size_t i=1;i<w->count;++i){const MarvelPrologueWaypointInfo*a=w->points+i-1,*q=w->points+i;float dx=q->x-a->x,dy=q->y-a->y,den=dot(dx,dy,dx,dy),len=sqrtf(den);
  if(!isfinite(den)||!isfinite(len))return false;
  if(den>0){float raw=dot(x-a->x,y-a->y,dx,dy)/den;if(raw>=0.f&&raw<=1.05f){float t=raw>1.f?1.f:raw;volatile float vx=dx*t,vy=dy*t,step=len*t;float px=a->x+vx,py=a->y+vy,dist=dot(x-px,y-py,x-px,y-py);
    if(dist<best){best=dist;along=walked+step;*out=(Vec3){px,py,0};found=true;}}}
  walked+=len;
 }
 *ratio=!found?-FLT_MAX:w->length==0.f?(along==0.f?NAN:INFINITY):along/w->length;
 return true;
}
static float minsource(float a,float b){return isnan(a)?a:isnan(b)?b:a<b?a:b;}
static float maxsource(float a,float b){return isnan(a)?a:isnan(b)?b:a>b?a:b;}
static bool update_path(MarvelProloguePhysicalCamBlock*b){
 bool serializing;if(!b->ops->read_serializing(b->ops->ctx,b,&serializing))return false;if(serializing)return true;
 if(!b->waypoint){bool active;if(!b->ops->read_active_scene(b->ops->ctx,b,&active))return false;
  if(active&&(!b->ops->first_waypoint(b->ops->ctx,b,&b->waypoint)||(b->waypoint&&(!marvel_product_prologue_path_is_live(b->waypoint)||b->waypoint->layer!=b->layer||b->waypoint->typed->type!=MARVEL_COOKED_STAGE_WAYPOINTS))))return false;}
 if(!b->waypoint)return true;
 b->midpoint_ratio=0;
 Rect z;if(!path_zone(b,&z))return false;
 float cx=(float)(z.x+z.w/2),cy=(float)(z.y+z.h/2);
 if(!closest(b->waypoint,cx,cy,&b->path_position,&b->midpoint_ratio))return false;
 if(b->trigger_point==1)b->path_ratio=b->midpoint_ratio;
 else{
  float px=cx,py=cy,r=0;Vec3 unused;
  const float xs[4]={(float)z.x,(float)(z.x+z.w),(float)z.x,(float)(z.x+z.w)},ys[4]={(float)z.y,(float)z.y,(float)(z.y+z.h),(float)(z.y+z.h)};
  for(unsigned i=0;i<4;++i){if(!closest(b->waypoint,xs[i],ys[i],&unused,&r))return false;if((i==0||r>=0.f)&&r<b->midpoint_ratio){px=xs[i];py=ys[i];}}
  volatile float dx=(cx-px)*.66f,dy=(cy-py)*.66f;
  if(!closest(b->waypoint,px+dx,py+dy,&b->path_position,&b->path_ratio))return false;
 }
 /* #735 actual second Zone getter then independent GameResolution. */
 b->path_min=1.f;b->path_max=-1.f;
 float w,h;if(!path_zone(b,&z)||!b->ops->read_resolution(b->ops->ctx,b,&w,&h)||!(w>0&&h>0))return false;
 w*=.5f;h*=.5f;
 const float xs[4]={z.x+w,z.x+z.w-w,z.x+w,z.x+z.w-w},ys[4]={z.y+h,z.y+h,z.y+z.h-h,z.y+z.h-h};
 float ratios[4];Vec3 unused;
 for(unsigned i=0;i<4;++i)if(!closest(b->waypoint,xs[i],ys[i],&unused,ratios+i))return false;
 for(unsigned i=0;i<4;++i)b->path_min=minsource(b->path_min,ratios[i]);
 for(unsigned i=0;i<4;++i)b->path_max=maxsource(b->path_max,ratios[i]);
 return true;
}
bool marvel_product_prologue_camblock_read_ratio(MarvelProloguePhysicalCamBlock*b,float*out){
 if(!out||!source(b,MARVEL_PROLOGUE_BLOCK_PATH_RATIO,0))return false;
 /* #714 bgt.un skips NaN as well as positive values; <=", not !(>).
    Original zero and negative are recomputed through actual #734. */
 if(b->path_ratio<=0.f&&!update_path(b))return fail(b);
 *out=b->path_ratio;return true;
}
bool marvel_product_prologue_camblock_compare(MarvelProloguePhysicalCamBlock*a,MarvelProloguePhysicalCamBlock*b,int*out){
 if(!out||!a||!b||a->layer!=b->layer)return false;float x,y;
 if(!marvel_product_prologue_camblock_read_ratio(a,&x)||!marvel_product_prologue_camblock_read_ratio(b,&y))return false;
 *out=marvel_prologue_source_float_compare(x,y);return true;
}
static bool get_group(MarvelProloguePhysicalCamBlock*b,MarvelPrologueGroupId*g,const void**out){
 *out=NULL;if(!g->id.size)return true;
 if(!g->actual_group){
  if(!b->ops->lookup_group(b->ops->ctx,b,g->id,&g->actual_group,&g->typed_group))return false;
  if(!g->actual_group){if(g->typed_group)return false;return b->ops->owns_missing_group(b->ops->ctx,b,g->id);}
 }
 if(!g->typed_group||!equal(g->typed_group->name,g->id)||!b->ops->owns_group(b->ops->ctx,b,g->actual_group,g->typed_group))return false;
 bool found=false;for(size_t k=0;k<b->layer->catalog->group_count;++k)if(g->typed_group==b->layer->catalog->groups+k){found=true;break;}
 if(!found)return false;*out=g->actual_group;return true;
}
static bool duplicate(MarvelProloguePhysicalCamBlock*b,size_t i){for(size_t j=0;j<b->wave_count;++j)if(j!=i&&equal(b->waves[j].group.id,b->waves[i].group.id))return true;return false;}
static bool indexed_duplicate(const MarvelProloguePhysicalCamBlock*b,size_t i){for(size_t j=0;j<b->duplicate_count;++j)if(b->duplicate_indexes[j]==i)return true;return false;}
static bool add_duplicate(MarvelProloguePhysicalCamBlock*b,size_t i){
 if(b->duplicate_count==b->duplicate_capacity){size_t cap=b->duplicate_capacity?b->duplicate_capacity*2:4;if(cap<b->duplicate_capacity)return false;size_t*p=realloc(b->duplicate_indexes,cap*sizeof *p);if(!p)return false;b->duplicate_indexes=p;b->duplicate_capacity=cap;}
 b->duplicate_indexes[b->duplicate_count++]=i;return true;
}
typedef struct Needed {MarvelPrologueGroupId*g;size_t count;} Needed;
static bool multiple_groups(MarvelProloguePhysicalCamBlock*b){
 bool editor;if(!b->ops->read_editor(b->ops->ctx,b,&editor))return false;if(editor)return true;
 Needed*n=calloc(b->wave_count,sizeof *n);if(!n)return false;size_t count=0;bool ok=true;
 for(size_t i=0;i<b->wave_count&&ok;++i){if(indexed_duplicate(b,i))continue;
  for(size_t j=i+1;j<b->wave_count;++j){MarvelPrologueWave*a=b->waves+i,*v=b->waves+j;
   if(equal(a->group.id,v->group.id)&&(a->difficulty&v->difficulty)){
    size_t k=0;while(k<count&&!equal(n[k].g->id,a->group.id))++k;
    if(k==count){n[count++]=(Needed){&a->group,1};}else ++n[k].count;
    if(!add_duplicate(b,j)){ok=false;break;}
   }
  }
 }
 for(size_t i=0;i<count&&ok;++i)ok=b->ops->add_instanced_group_pool(b->ops->ctx,b,n[i].g,n[i].count);
 free(n);return ok;
}
static bool difficulty(MarvelProloguePhysicalCamBlock*b,int*out){
 size_t count;bool cheat;if(!b->ops->read_player_count(b->ops->ctx,b,&count)||!b->ops->read_cheat10_active(b->ops->ctx,b,&cheat))return false;
 if(cheat){int v;if(!b->ops->read_cheat10_value(b->ops->ctx,b,&v))return false;if(v>=1&&v<=3){*out=1<<(v-1);return true;}}
 int max;if(!b->ops->read_max_players(b->ops->ctx,b,&max)||max<0)return false;if(count>(size_t)max)count=(size_t)max;
 *out=count<=1?1:count<=3?2:4;return true;
}
static bool lookup_member(MarvelProloguePhysicalCamBlock*b,MarvelCookedGuid guid,MarvelPrologueBlockMember*out){
 memset(out,0,sizeof *out);if(!b->ops->lookup_data(b->ops->ctx,b,guid,out))return false;
 if(!out->data)return !out->body&&!out->member&&!out->incarnation&&b->ops->owns_missing_data(b->ops->ctx,b,guid);
 return out->body&&out->member&&out->incarnation&&same_guid(out->guid,guid)&&b->ops->owns_member(b->ops->ctx,b,out);
}
static bool send(MarvelProloguePhysicalCamBlock*b,const MarvelPrologueBlockMember*m,int msg){
 if(b->current_member||!m->data||!b->ops->owns_member(b->ops->ctx,b,m))return false;
 b->current_member=m;b->current_message=msg;bool ok=b->ops->send_member_message(b->ops->ctx,b,m,msg);b->current_member=NULL;b->current_message=0;return ok;
}
bool marvel_product_prologue_camblock_owns_message(const MarvelProloguePhysicalCamBlock*b,const MarvelPrologueBlockMember*m,int msg){
 return live(b)&&b->current_member==m&&b->current_message==msg&&(msg==35||msg==36)&&(b->phase==MARVEL_PROLOGUE_BLOCK_POST_RESET||b->phase==MARVEL_PROLOGUE_BLOCK_TOGGLE_END)&&b->ops->owns_member(b->ops->ctx,b,m);
}
static bool members_count(MarvelProloguePhysicalCamBlock*b,MarvelPrologueGroupId*g,const void*p,size_t*out){
 return b->ops->group_count(b->ops->ctx,b,p,out)&&g->typed_group&&*out==g->typed_group->member_count;
}
static bool member_guid(MarvelProloguePhysicalCamBlock*b,MarvelPrologueGroupId*g,const void*p,size_t j,MarvelCookedGuid*out){
 return g->typed_group&&j<g->typed_group->member_count&&g->typed_group->first_member+j<b->layer->catalog->member_count&&
 b->ops->group_member(b->ops->ctx,b,p,j,out)&&same_guid(*out,b->layer->catalog->members[g->typed_group->first_member+j]);
}
static bool reset_waves(MarvelProloguePhysicalCamBlock*b){
 bool active;if(!b->ops->read_active_scene(b->ops->ctx,b,&active)||!active)return false;int diff;if(!difficulty(b,&diff))return false;
 for(size_t i=0;i<b->wave_count;++i){MarvelPrologueWave*w=b->waves+i;bool auth;
  if(!b->ops->read_authority(b->ops->ctx,b,&auth))return false;
  if(auth)w->disabled=false;
  if(w->disabled||(w->start_active&&!(w->difficulty&diff)))w->disabled=true;
  if(duplicate(b,i))continue;
  const void*g=NULL;if(!get_group(b,&w->group,&g))return false;if(!g)continue;
  bool keep=w->start_active&&!w->disabled&&!b->native.debugDisabled;size_t n;if(!members_count(b,&w->group,g,&n))return false;
  for(size_t j=0;j<n;++j){MarvelCookedGuid guid;MarvelPrologueBlockMember m;
   if(!member_guid(b,&w->group,g,j,&guid)||!lookup_member(b,guid,&m))return false;
   if(!m.data)continue;bool preserve=keep,breakable;
   if(!b->ops->is_breakable(b->ops->ctx,b,&m,&breakable))return false;
   if(breakable&&!b->ops->read_member_start_active(b->ops->ctx,b,&m,&preserve))return false;
   if(!preserve&&(!b->ops->set_member_active(b->ops->ctx,b,&m,false)||!b->ops->set_member_start_active(b->ops->ctx,b,&m,false)))return false;
   if(!send(b,&m,35))return false;
  }
 }
 return true;
}
static bool toggle_end(MarvelProloguePhysicalCamBlock*b,bool completed){
 if(!live(b)||b->layer->diagnostic||!b->appended)return false;
 bool active;if(!b->ops->read_active_scene(b->ops->ctx,b,&active)||!active)return false;
 for(size_t i=0;i<b->end_count;++i){MarvelPrologueEndBlock*e=b->ends+i;const void*g=NULL;if(!get_group(b,&e->group,&g)||!g)return false;size_t n;if(!members_count(b,&e->group,g,&n))return false;
  for(size_t j=0;j<n;++j){MarvelCookedGuid guid;MarvelPrologueBlockMember m;bool a;
   if(!member_guid(b,&e->group,g,j,&guid)||!lookup_member(b,guid,&m))return false;
   if(!m.data)continue;
   if(!b->ops->set_member_active(b->ops->ctx,b,&m,completed||e->start_active)||!b->ops->read_member_active(b->ops->ctx,b,&m,&a)||(a&&!send(b,&m,completed?36:35)))return false;
  }
 }
 return true;
}
bool marvel_product_prologue_camblock_toggle_end(MarvelProloguePhysicalCamBlock*b,bool completed){
 if(!source(b,MARVEL_PROLOGUE_BLOCK_TOGGLE_END,0)||b->current_member)return false;
 MarvelPrologueCamBlockVisit prior=b->phase;b->phase=MARVEL_PROLOGUE_BLOCK_TOGGLE_END;
 bool ok=toggle_end(b,completed);b->phase=prior;return ok||fail(b);
}
bool marvel_product_prologue_camblock_init(MarvelProloguePhysicalCamBlock*b){
 if(!source(b,MARVEL_PROLOGUE_BLOCK_INIT,0)||b->initialized||b->phase)return fail(b);b->phase=MARVEL_PROLOGUE_BLOCK_INIT;
 if(!b->ops->base_visit(b->ops->ctx,b,b->phase,0,NULL,0,NULL)||!b->native.obj.initialized)return fail(b);
 /* #1187 does not read WavesFor1Player; current source list empty.
    Reject unsupported actual runtime mutation rather than clone WaveInfo. */
 if(b->single_count)return fail(b);
 ++b->single_clear_visits;
 for(unsigned j=0;j<4;++j){if(!b->ops->add_state(b->ops->ctx,b,j))return fail(b);++b->state_count;}
 if(!update_path(b))return fail(b);
 b->phase=0;b->initialized=true;return true;
}
bool marvel_product_prologue_camblock_reset(MarvelProloguePhysicalCamBlock*b,unsigned round){
 if(!round||!source(b,MARVEL_PROLOGUE_BLOCK_RESET,round)||!b->initialized||b->phase||round!=b->resets+1||b->post_resets!=b->resets)return fail(b);
 b->phase=MARVEL_PROLOGUE_BLOCK_RESET;bool editor;
 if(!b->ops->base_visit(b->ops->ctx,b,b->phase,0,NULL,0,NULL)||!b->ops->read_editor(b->ops->ctx,b,&editor)||(!editor&&!b->ops->read_autoscroll_exists(b->ops->ctx,b,&b->is_autoscroll)))return fail(b);
 b->native.hasPlayedIntroWave=false;
 if(!clear_refs(b,&b->post_reset_queue)||!update_path(b)||!multiple_groups(b)||!b->ops->set_state(b->ops->ctx,b,0))return fail(b);
 bool state;if(!b->ops->owns_state(b->ops->ctx,b,0,&state)||!state)return fail(b);
 b->native.state=0;b->phase=0;b->resets=round;return true;
}
bool marvel_product_prologue_camblock_post_reset(MarvelProloguePhysicalCamBlock*b,unsigned round){
 if(!round||!source(b,MARVEL_PROLOGUE_BLOCK_POST_RESET,round)||b->phase||round!=b->resets||round!=b->post_resets+1)return fail(b);
 b->phase=MARVEL_PROLOGUE_BLOCK_POST_RESET;bool editor;
 if(!b->ops->base_visit(b->ops->ctx,b,b->phase,0,NULL,0,NULL)||!clear_refs(b,&b->wave_content))return fail(b);
 b->native.contentCount=0;b->native.currentWaveIndex=0;
 if(!b->ops->read_editor(b->ops->ctx,b,&editor)||(!editor&&(!reset_waves(b)||!toggle_end(b,false))))return fail(b);
 b->phase=0;b->post_resets=round;return true;
}
bool marvel_product_prologue_camblock_add_to_wave(MarvelProloguePhysicalCamBlock*b,SceneObject*o){
 if(!source(b,MARVEL_PROLOGUE_BLOCK_ADD_TO_WAVE,0)||!o||!b->ops->owns_wave_object(b->ops->ctx,b,o)||!push_ref(&b->wave_content,o))return fail(b);
 /* Actual source list.Add not a dedup. Native body mirror explicit only
    when physical native content capacity can preserve identical list. */
 if(b->wave_content.count>sizeof b->native.content/sizeof b->native.content[0])return fail(b);
 b->native.content[b->wave_content.count-1]=o;b->native.contentCount=(int)b->wave_content.count;
 bool auth;if(!b->ops->read_authority(b->ops->ctx,b,&auth)||(auth&&!b->ops->send_wave_added(b->ops->ctx,b,o)))return fail(b);
 return true;
}
bool marvel_product_prologue_camblock_trigger(MarvelProloguePhysicalCamBlock*b){
 if(!source(b,MARVEL_PROLOGUE_BLOCK_TRIGGER,0))return false;bool auth,idle;
 if(!b->ops->read_authority(b->ops->ctx,b,&auth))return fail(b);if(!auth||!b->native.obj.active)return true;
 if(!b->ops->owns_state(b->ops->ctx,b,0,&idle))return fail(b);if(!idle)return true;
 MarvelProloguePhysicalCamera*c=NULL;if(!b->ops->read_current_camera(b->ops->ctx,b,&c))return fail(b);if(!c)return true;
 bool accepted;if(c->layer!=b->layer||!b->ops->trigger_camera_block(b->ops->ctx,b,c,&accepted)||(accepted&&!b->ops->change_state(b->ops->ctx,b,1)))return fail(b);return true;
}
bool marvel_product_prologue_camblock_uninit(MarvelProloguePhysicalCamBlock*b){
 if(!source(b,MARVEL_PROLOGUE_BLOCK_UNINIT,0)||b->phase||!b->initialized)return false;
 b->phase=MARVEL_PROLOGUE_BLOCK_UNINIT;
 if(!b->ops->base_visit(b->ops->ctx,b,b->phase,0,NULL,0,NULL))return fail(b);
 b->waypoint=NULL;
 if(!clear_refs(b,&b->wave_content)||!clear_refs(b,&b->post_reset_queue))return fail(b);
 b->native.contentCount=0;b->initialized=false;b->phase=0;return true;
}
static bool receive(MarvelProloguePhysicalCamBlock*b,SceneObject*sender,int msg,const void*payload){
 if(!b->ops->base_visit(b->ops->ctx,b,MARVEL_PROLOGUE_BLOCK_MESSAGE,0,sender,msg,payload))return false;
 if(msg==11)return marvel_product_prologue_camblock_trigger(b);
 if(msg==67||msg==68||msg==71||msg==72||msg==73){
  int remote;if(!b->ops->read_remote_role(b->ops->ctx,b,&remote))return false;
  if(remote==1)return b->ops->virtual_tail(b->ops->ctx,b,MARVEL_PROLOGUE_BLOCK_MESSAGE,0,sender,msg,payload);
 }
 return true; /* original #741 all other cases and nonremote literal returns */
}
static void visit(SceneObject*o,Scene*s,MarvelPrologueCamBlockVisit v,float dt,SceneObject*x,int m,const void*p){
 MarvelProloguePhysicalCamBlock*b=(MarvelProloguePhysicalCamBlock*)o;if(!b||!b->layer||b->layer->scene!=s||!source(b,v,0)||b->phase){fail(b);return;}b->phase=v;bool ok=false;
 if(v==MARVEL_PROLOGUE_BLOCK_LINKS)ok=b->ops->base_visit(b->ops->ctx,b,v,0,NULL,0,NULL)&&b->ops->link_message(b->ops->ctx,b,67)&&b->ops->link_message(b->ops->ctx,b,68);
 else if(v==MARVEL_PROLOGUE_BLOCK_TICK){ok=b->ops->base_visit(b->ops->ctx,b,v,dt,x,m,p);if(ok&&b->allowed_to_fly_timer>0)b->allowed_to_fly_timer-=dt;if(ok)ok=b->ops->tick_fsm(b->ops->ctx,b,dt);}
 else if(v==MARVEL_PROLOGUE_BLOCK_MESSAGE)ok=receive(b,x,m,p);
 else ok=b->ops->virtual_tail(b->ops->ctx,b,v,dt,x,m,p);
 b->phase=0;if(!ok)fail(b);
}
static void reset(SceneObject*o,Scene*s){MarvelProloguePhysicalCamBlock*b=(MarvelProloguePhysicalCamBlock*)o;if(!b||!b->layer||b->layer->scene!=s){fail(b);return;}(void)marvel_product_prologue_camblock_reset(b,b->resets+1);}
static void postreset(SceneObject*o,Scene*s){MarvelProloguePhysicalCamBlock*b=(MarvelProloguePhysicalCamBlock*)o;if(!b||!b->layer||b->layer->scene!=s){fail(b);return;}(void)marvel_product_prologue_camblock_post_reset(b,b->resets);}
#define V(fn,v) static void fn(SceneObject*o,Scene*s){visit(o,s,v,0,NULL,0,NULL);}
#define T(fn,v) static void fn(SceneObject*o,Scene*s,float dt){visit(o,s,v,dt,NULL,0,NULL);}
V(pre,MARVEL_PROLOGUE_BLOCK_PRE_TICK) T(tick,MARVEL_PROLOGUE_BLOCK_TICK) T(post,MARVEL_PROLOGUE_BLOCK_POST_TICK) V(links,MARVEL_PROLOGUE_BLOCK_LINKS) V(lose,MARVEL_PROLOGUE_BLOCK_LOSE) V(regain,MARVEL_PROLOGUE_BLOCK_REGAIN) V(postregain,MARVEL_PROLOGUE_BLOCK_POST_REGAIN)
static void message(SceneObject*o,Scene*s,SceneObject*x,int m,const void*p){visit(o,s,MARVEL_PROLOGUE_BLOCK_MESSAGE,0,x,m,p);}
static const ObjectVT vt={.reset=reset,.postReset=postreset,.preTick=pre,.tick=tick,.postTick=post,.message=message,.addMessageLinks=links,.loseFocus=lose,.regainFocus=regain,.postRegainFocus=postregain};
bool marvel_product_prologue_camblock_construct(MarvelProloguePhysicalCamBlock**out,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData*d,const MarvelPrologueCamBlockOps*o,MarvelPrologueLayerItem*i){
 if(!out||*out||!l||l->failed||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||!d||d->game_object||d->character||!d->saveable||!d->member||!d->incarnation||!o||!o->owns_source||!o->read_base_source||!o->fault||!i)return false;
 if(l->diagnostic){
  if(!o->diagnostic_ctor_part||!o->diagnostic_construct_base||!o->diagnostic_read_cameo||!o->diagnostic_wave_part||
     !o->read_serializing||!o->read_active_scene||!o->first_waypoint||!o->read_resolution||
     !marvel_prologue_diagnostic_camblock_profile(l->catalog,d->typed))return false;
 }else if(!o->base_visit||!o->read_base_source||!o->read_serializing||!o->read_active_scene||!o->first_waypoint||!o->read_resolution||!o->read_editor||!o->read_autoscroll_exists||!o->add_state||!o->set_state||!o->owns_state||!o->read_authority||!o->read_remote_role||!o->read_player_count||!o->read_cheat10_active||!o->read_cheat10_value||!o->read_max_players||!o->lookup_group||!o->owns_group||!o->owns_missing_group||!o->group_count||!o->group_member||!o->lookup_data||!o->owns_member||!o->owns_missing_data||!o->is_breakable||!o->read_member_start_active||!o->read_member_active||!o->set_member_active||!o->set_member_start_active||!o->send_member_message||!o->add_instanced_group_pool||!o->clear_refs||!o->link_message||!o->owns_wave_object||!o->send_wave_added||!o->read_current_camera||!o->trigger_camera_block||!o->change_state||!o->tick_fsm||!o->virtual_tail)return false;
 const MarvelStage01TypedActor*a=d->typed;if(!a||a!=l->constructing_row||a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||!a->common.name.data||!a->common.name.size||memchr(a->common.name.data,0,a->common.name.size))return false;
 MarvelProloguePhysicalCamBlock*b=sceneObjectsAlloc(1,sizeof *b);if(!b)return false;b->layer=l;b->data=d;b->typed=a;b->ops=o;*out=b;
 b->name=malloc(a->common.name.size+1);if(!b->name)return fail(b);memcpy(b->name,a->common.name.data,a->common.name.size);b->name[a->common.name.size]=0;
 if(l->diagnostic){
  b->native.obj=(SceneObject){.vt=&vt,.kind=OBJ_CAMBLOCK,.index=-1};
  if(!o->owns_source(o->ctx,b,MARVEL_PROLOGUE_BLOCK_CTOR,0)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_FSM,&b->source_fsm))return fail(b);
  /* ParisEngine #9747 exact source FSM ctor sets three 255 state
     fields before allocating the empty source state dictionary. */
  b->source_fsm.current=b->source_fsm.next=b->source_fsm.previous=255;b->native.state=255;
  if(!o->diagnostic_ctor_part(o->ctx,b,MPBC_FSM_STATES,&b->source_fsm.states)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_WAVE_CONTENT,&b->wave_content)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_POST_RESET,&b->post_reset_queue))return fail(b);
  b->path_position=(Vec3){0};
  if(!o->diagnostic_ctor_part(o->ctx,b,MPBC_FLIGHT,&b->enemies_in_flight)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_DUPLICATES,&b->source_duplicates)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_WAVES,&b->source_waves)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_SINGLE_WAVES,&b->source_single)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_ENDS,&b->source_ends)||
     !o->diagnostic_ctor_part(o->ctx,b,MPBC_CAMEO,&b->source_ctor_cameo)||
     !o->diagnostic_construct_base(o->ctx,b)||!b->native.obj.disposed||
     !o->read_base_source(o->ctx,b))return fail(b);
 }else{
  b->native.obj=(SceneObject){.vt=&vt,.kind=OBJ_CAMBLOCK,.name=b->name,.index=-1,.active=true,.startActive=true,.disposed=true};b->native.state=255;
  if(!o->owns_source(o->ctx,b,MARVEL_PROLOGUE_BLOCK_CTOR,0)||!o->base_visit(o->ctx,b,MARVEL_PROLOGUE_BLOCK_CTOR,0,NULL,0,NULL)||
     !o->read_base_source(o->ctx,b))return fail(b);
 }
 if(b->native.obj.name!=b->name||b->native.obj.startActive!=a->common.starts_active||b->native.obj.pos.x!=a->common.x||b->native.obj.pos.y!=a->common.y||b->native.obj.pos.z!=a->common.z)return fail(b);
 if(!decode(b))return fail(b);
 b->constructed=true;*i=(MarvelPrologueLayerItem){.data=d,.body=&b->native.obj,.typed=a,.member=d->member,.incarnation=d->incarnation,.saveable=true};return true;
}
bool marvel_product_prologue_camblock_owns(const MarvelProloguePhysicalCamBlock*b,const MarvelPrologueLayerItem*i){return live(b)&&i&&i->data==b->data&&i->body==&b->native.obj&&i->typed==b->typed&&i->member==b->data->member&&i->incarnation==b->data->incarnation&&i->saveable&&!i->pool_object&&i->body->vt==&vt;}
static bool emit(const MarvelProloguePhysicalCamBlock*b){return live(b)&&!b->appended&&b->layer->phase==MARVEL_PROLOGUE_LAYER_EMIT&&b->layer->constructing_row==b->typed;}
bool marvel_product_prologue_camblock_set_game_object(MarvelProloguePhysicalCamBlock*b){if(!emit(b)||b->data->game_object)return false;b->data->game_object=&b->native.obj;return true;}
bool marvel_product_prologue_camblock_set_empty_template(MarvelProloguePhysicalCamBlock*b){if(!emit(b)||b->data->game_object!=&b->native.obj||!b->data->game_object_template||*b->data->game_object_template)return false;b->data->game_object_template="";return true;}
bool marvel_product_prologue_camblock_append(MarvelProloguePhysicalCamBlock*b){
 if(!emit(b)||b->data->game_object!=&b->native.obj||!b->ops->owns_source(b->ops->ctx,b,MARVEL_PROLOGUE_BLOCK_APPEND,0))return false;
 Scene*s=b->layer->scene;int n=s->objectCount,l=s->levelCount;if(s->started||n>=SCENE_MAX_OBJECTS||l>=SCENE_MAX_OBJECTS)return false;
 sceneAdd(s,&b->native.obj);b->appended=s->objectCount==n+1&&s->levelCount==l+1&&s->objects[n]==&b->native.obj&&s->level[l]==&b->native.obj;return b->appended||fail(b);
}
#endif
