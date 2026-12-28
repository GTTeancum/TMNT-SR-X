#include "marvel_original_geometry.h"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalCamBlock,self);O(MarvelOriginalContextManager,cm);O(MarvelOriginalScene2d,scene);O(MarvelOriginalWaypointSequence,seq);O(MarvelOriginalGameObject2d,obj);O(MarvelOriginalWaypointContainer,waypoint);O(MarvelOriginalEngineSettings,settings);
typedef struct F{char trace[256];size_t n,fail;bool serializing,active,cast_null,has_waypoint,in_limits;int32_t trigger;float mid,path,min,max;unsigned queries,lqueries,pos_writes;float *corner_ref;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define CHECK_SELF assert(s==&self)
static bool context(void*v,const MarvelOriginalContextManager**out){F*f=v;if(!visit(f,'C'))return false;*out=&cm;return true;}
static bool serial(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm);if(!visit(f,'S'))return false;*out=f->serializing;return true;}
static bool get_waypoint(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaypointContainer**out){F*f=v;CHECK_SELF;if(!visit(f,'w'))return false;*out=f->has_waypoint?&waypoint:NULL;return true;}
static bool active(void*v,const MarvelOriginalScene2d**out){F*f=v;if(!visit(f,'a'))return false;*out=f->active?&scene:NULL;return true;}
static bool objects(void*v,const MarvelOriginalScene2d*p,const MarvelOriginalWaypointSequence**out){F*f=v;assert(p==&scene);if(!visit(f,'g'))return false;*out=&seq;return true;}
static bool first(void*v,const MarvelOriginalWaypointSequence*p,const MarvelOriginalGameObject2d**out){F*f=v;assert(p==&seq);if(!visit(f,'f'))return false;*out=f->cast_null?NULL:&obj;return true;}
static bool cast(void*v,const MarvelOriginalGameObject2d*p,const MarvelOriginalWaypointContainer**out){F*f=v;assert(p==(f->cast_null?NULL:&obj));if(!visit(f,'k'))return false;*out=p?&waypoint:NULL;return true;}
static bool set_waypoint(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaypointContainer*w){F*f=v;CHECK_SELF;if(!visit(f,'h'))return false;f->has_waypoint=w!=NULL;return true;}
static bool mid_write(void*v,const MarvelOriginalCamBlock*s,float x){F*f=v;CHECK_SELF;assert(x==0);if(!visit(f,'m'))return false;f->mid=x;return true;}
static bool mid_read(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;CHECK_SELF;if(!visit(f,'d'))return false;*out=f->mid;return true;}
static bool mid_ref(void*v,const MarvelOriginalCamBlock*s,float**out){F*f=v;CHECK_SELF;if(!visit(f,'b'))return false;*out=&f->mid;return true;}
static bool path_ref(void*v,const MarvelOriginalCamBlock*s,float**out){F*f=v;CHECK_SELF;if(!visit(f,'B'))return false;*out=&f->path;return true;}
static bool path_write(void*v,const MarvelOriginalCamBlock*s,float x){F*f=v;CHECK_SELF;if(!visit(f,'R'))return false;f->path=x;return true;}
static bool pos_write(void*v,const MarvelOriginalCamBlock*s,MarvelOriginalVector2 p){F*f=v;CHECK_SELF;assert(p.x==-999);if(!visit(f,'P'))return false;++f->pos_writes;return true;}
static bool trigger(void*v,const MarvelOriginalCamBlock*s,int32_t*out){F*f=v;CHECK_SELF;if(!visit(f,'t'))return false;*out=f->trigger;return true;}
static bool zone(void*v,const MarvelOriginalCamBlock*s,MarvelOriginalRectangle*out){F*f=v;CHECK_SELF;if(!visit(f,'z'))return false;*out=(MarvelOriginalRectangle){10,20,200,100};return true;}
static bool empty(void*v,MarvelOriginalRectangle r,bool*out){F*f=v;assert(r.x==10&&r.y==20);if(!visit(f,'e'))return false;*out=false;return true;}
static bool position(void*v,const MarvelOriginalCamBlock*s,MarvelOriginalVector3*out){F*f=v;CHECK_SELF;if(!visit(f,'p'))return false;*out=(MarvelOriginalVector3){0,0,0};return true;}
static bool conv_i4(void*v,float x,int32_t*out){F*f=v;assert(x==0);if(!visit(f,'c'))return false;*out=0;return true;}
static bool center(void*v,MarvelOriginalRectangle r,MarvelOriginalPoint*out){F*f=v;if(!visit(f,'n'))return false;*out=(MarvelOriginalPoint){r.x+r.width/2,r.y+r.height/2};return true;}
static bool edge(void*v,MarvelOriginalRectangle r,MarvelOriginalRectangleEdge e,int32_t*out){F*f=v;if(!visit(f,'E'))return false;switch(e){case MARVEL_ORIGINAL_EDGE_LEFT:*out=r.x;break;case MARVEL_ORIGINAL_EDGE_RIGHT:*out=r.x+r.width;break;case MARVEL_ORIGINAL_EDGE_TOP:*out=r.y;break;case MARVEL_ORIGINAL_EDGE_BOTTOM:*out=r.y+r.height;break;}return true;}
static bool conv_r4(void*v,int32_t x,float*out){F*f=v;if(!visit(f,'r'))return false;*out=(float)x;return true;}
static bool ctor(void*v,float x,float y,MarvelOriginalVector2*out){F*f=v;if(!visit(f,'V'))return false;*out=(MarvelOriginalVector2){x,y};return true;}
static bool sub(void*v,MarvelOriginalVector2 a,MarvelOriginalVector2 b,MarvelOriginalVector2*out){F*f=v;assert(a.x==110&&a.y==70&&b.x==210&&b.y==120);if(!visit(f,'-'))return false;*out=(MarvelOriginalVector2){a.x-b.x,a.y-b.y};return true;}
static bool mult(void*v,MarvelOriginalVector2 p,float m,MarvelOriginalVector2*out){F*f=v;assert(m==(f->in_limits?0.5f:0.66f));if(!visit(f,'H'))return false;*out=(MarvelOriginalVector2){p.x*m,p.y*m};return true;}
static bool add(void*v,MarvelOriginalVector2 a,MarvelOriginalVector2 b,MarvelOriginalVector2*out){F*f=v;assert(a.x==210&&a.y==120);if(!visit(f,'+'))return false;*out=(MarvelOriginalVector2){a.x+b.x,a.y+b.y};return true;}
static bool closest(void*v,const MarvelOriginalWaypointContainer*w,MarvelOriginalVector2 p,bool flag,float*r,MarvelOriginalVector2*out){F*f=v;assert(w==&waypoint&&!flag);if(!visit(f,'q'))return false;if(f->in_limits){assert(*r==0);*r=(float)++f->lqueries*0.1f;}else if(f->queries==0){assert(r==&f->mid&&*r==0&&p.x==110&&p.y==70);*r=0.5f;++f->queries;}else if(f->queries<=4){static const MarvelOriginalVector2 corners[]={{10,20},{210,20},{10,120},{210,120}};const float values[]={-0.3f,-0.1f,NAN,0.4f};unsigned i=f->queries-1;assert(p.x==corners[i].x&&p.y==corners[i].y);if(i==0){assert(*r==0);f->corner_ref=r;}else assert(r==f->corner_ref&&(i==3?isnan(*r):*r==values[i-1]));*r=values[i];++f->queries;}else{assert(r==&f->path&&fabsf(p.x-144.0f)<0.001f&&fabsf(p.y-87.0f)<0.001f);*r=0.25f;++f->queries;}*out=(MarvelOriginalVector2){-999,-999};return true;}
static bool set_min(void*v,const MarvelOriginalCamBlock*s,float x){F*f=v;CHECK_SELF;if(!visit(f,'u'))return false;f->in_limits=true;f->min=x;return true;}
static bool set_max(void*v,const MarvelOriginalCamBlock*s,float x){F*f=v;CHECK_SELF;if(!visit(f,'v'))return false;f->max=x;return true;}
static bool get_min(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;CHECK_SELF;if(!visit(f,'i'))return false;*out=f->min;return true;}
static bool get_max(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;CHECK_SELF;if(!visit(f,'j'))return false;*out=f->max;return true;}
static bool min_op(void*v,float a,float b,float*out){F*f=v;if(!visit(f,'l'))return false;*out=a<b?a:b;return true;}
static bool max_op(void*v,float a,float b,float*out){F*f=v;if(!visit(f,'L'))return false;*out=a>b?a:b;return true;}
static bool get_settings(void*v,const MarvelOriginalEngineSettings**out){F*f=v;if(!visit(f,'s'))return false;*out=&settings;return true;}
static bool res(void*v,const MarvelOriginalEngineSettings*p,MarvelOriginalVector2*out){F*f=v;assert(p==&settings);if(!visit(f,'G'))return false;*out=(MarvelOriginalVector2){40,20};return true;}
static bool inset(void*v,int32_t e,float h,bool minus,float*out){F*f=v;if(!visit(f,'I'))return false;*out=(float)e+(minus?-h:h);return true;}
static const MarvelOriginalCamBlockPathOps ops={.limits={.zone={.geometry={.source_conv_i4=conv_i4},.get_instance_zone=zone,.source_rectangle_is_empty=empty,.get_engine_settings=get_settings,.get_game_resolution=res,.get_position=position},.set_path_min=set_min,.set_path_max=set_max,.get_path_min=get_min,.get_path_max=get_max,.source_vector2_multiply=mult,.source_rectangle_edge=edge,.source_inset_component=inset,.source_vector2_ctor=ctor,.get_waypoint_container=get_waypoint,.get_closest_pos=closest,.source_math_min=min_op,.source_math_max=max_op},.source_rectangle_center=center,.source_conv_r4_i4=conv_r4,.get_context_manager=context,.get_serializing=serial,.get_active_scene=active,.get_waypoint_objects=objects,.first_or_default=first,.cast_waypoint=cast,.set_waypoint_container=set_waypoint,.write_midpoint_ratio=mid_write,.read_midpoint_ratio=mid_read,.midpoint_ratio_ref=mid_ref,.path_ratio_ref=path_ref,.write_path_ratio=path_write,.write_path_pos=pos_write,.get_trigger_point=trigger,.source_vector2_subtract=sub,.source_vector2_add=add};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,float expected_path,unsigned pos_writes){assert(marvel_original_camblock_update_path_trigger_pos(&ops,&f,&self)==ok);assert(!strcmp(f.trace,trace)&&f.pos_writes==pos_writes);if(ok&&pos_writes)assert(f.path==expected_path&&f.mid==0.5f&&f.lqueries==4);++checks;}
int main(void){
    const char*suffix="uvzezpccsGHEIEIVEIEIVEIEIVEIEIVwqwqwqwqiluiluiluilujLvjLvjLvjLv";
    char middle[256]="CSwwmzezpccwnrrVbqPtdR";strcat(middle,suffix);
    char full[256]="CSwwmzezpccwnrrVbqPtdnrrVErErVwqdErErVwqErErVwqErErVwqdnrrV-H+wBqP";strcat(full,suffix);
    expect((F){.serializing=true},"CS",true,0,0);
    expect((F){0},"CSwaw",true,0,0);
    expect((F){.active=true,.cast_null=true},"CSwaagfkhw",true,0,0);
    expect((F){.has_waypoint=true,.trigger=1},middle,true,0.5f,1);
    expect((F){.has_waypoint=true},full,true,0.25f,2);
    char acquired[256]="CSwaagfkhw";strcat(acquired,middle+4);expect((F){.active=true,.trigger=1},acquired,true,0.5f,1);
    for(size_t i=1;i<=strlen(full);++i){char p[256]={0};memcpy(p,full,i);unsigned writes=0;for(size_t j=0;j+1<i;++j)writes+=full[j]=='P';expect((F){.has_waypoint=true,.fail=i},p,false,0,writes);}
    printf("PASS %u shared camera-block path checks\n",checks);return 0;
}
