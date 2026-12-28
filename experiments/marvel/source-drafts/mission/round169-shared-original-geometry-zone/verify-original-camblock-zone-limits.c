#include "marvel_original_geometry.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalCamBlock,self);O(MarvelOriginalEngineSettings,settings);O(MarvelOriginalWaypointContainer,waypoint);
static const float ratio[4]={0.4f,0.3f,0.8f,0.1f};
static const MarvelOriginalVector2 expected_corners[4]={{30,30},{190,30},{30,110},{190,110}};
static const MarvelOriginalRectangleEdge edge_order[8]={MARVEL_ORIGINAL_EDGE_LEFT,MARVEL_ORIGINAL_EDGE_TOP,MARVEL_ORIGINAL_EDGE_RIGHT,MARVEL_ORIGINAL_EDGE_TOP,MARVEL_ORIGINAL_EDGE_LEFT,MARVEL_ORIGINAL_EDGE_BOTTOM,MARVEL_ORIGINAL_EDGE_RIGHT,MARVEL_ORIGINAL_EDGE_BOTTOM};
typedef struct F{char trace[128];size_t n,fail;unsigned edges,components,corners,queries,min_count,max_count,zone_reads;float min,max;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool set_min(void*v,const MarvelOriginalCamBlock*s,float x){F*f=v;assert(s==&self);if(!visit(f,'u'))return false;if(!f->min_count)assert(x==1.0f);++f->min_count;f->min=x;return true;}
static bool set_max(void*v,const MarvelOriginalCamBlock*s,float x){F*f=v;assert(s==&self);if(!visit(f,'v'))return false;if(!f->max_count)assert(x==-1.0f);++f->max_count;f->max=x;return true;}
static bool get_min(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;assert(s==&self&&f->queries==4);if(!visit(f,'i'))return false;*out=f->min;return true;}
static bool get_max(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;assert(s==&self&&f->queries==4&&f->min_count==5);if(!visit(f,'a'))return false;*out=f->max;return true;}
static bool min_op(void*v,float old,float r,float*out){F*f=v;assert(old==f->min&&r==ratio[f->min_count-1]);if(!visit(f,'n'))return false;*out=old<r?old:r;return true;}
static bool max_op(void*v,float old,float r,float*out){F*f=v;assert(old==f->max&&r==ratio[f->max_count-1]);if(!visit(f,'x'))return false;*out=old>r?old:r;return true;}
static bool zone(void*v,const MarvelOriginalCamBlock*s,MarvelOriginalRectangle*out){F*f=v;assert(s==&self);if(!visit(f,'z'))return false;++f->zone_reads;*out=(MarvelOriginalRectangle){10,20,200,100};return true;}
static bool empty(void*v,MarvelOriginalRectangle r,bool*out){F*f=v;assert(r.x==10&&r.y==20&&r.width==200&&r.height==100);if(!visit(f,'e'))return false;*out=false;return true;}
static bool position(void*v,const MarvelOriginalCamBlock*s,MarvelOriginalVector3*out){F*f=v;assert(s==&self&&f->zone_reads==2);if(!visit(f,'p'))return false;*out=(MarvelOriginalVector3){0,0,9};return true;}
static bool conv(void*v,float x,int32_t*out){F*f=v;assert(x==0);if(!visit(f,'c'))return false;*out=0;return true;}
static bool get_settings(void*v,const MarvelOriginalEngineSettings**out){F*f=v;if(!visit(f,'s'))return false;*out=&settings;return true;}
static bool res(void*v,const MarvelOriginalEngineSettings*s,MarvelOriginalVector2*out){F*f=v;assert(s==&settings);if(!visit(f,'r'))return false;*out=(MarvelOriginalVector2){40,20};return true;}
static bool scale(void*v,MarvelOriginalVector2 p,float m,MarvelOriginalVector2*out){F*f=v;assert(p.x==40&&p.y==20&&m==0.5f);if(!visit(f,'H'))return false;*out=(MarvelOriginalVector2){20,10};return true;}
static bool edge(void*v,MarvelOriginalRectangle r,MarvelOriginalRectangleEdge e,int32_t*out){F*f=v;assert(e==edge_order[f->edges]&&r.x==10&&r.y==20);if(!visit(f,'E'))return false;++f->edges;switch(e){case MARVEL_ORIGINAL_EDGE_LEFT:*out=r.x;break;case MARVEL_ORIGINAL_EDGE_RIGHT:*out=r.x+r.width;break;case MARVEL_ORIGINAL_EDGE_TOP:*out=r.y;break;case MARVEL_ORIGINAL_EDGE_BOTTOM:*out=r.y+r.height;break;}return true;}
static bool inset(void*v,int32_t n,float h,bool subtract,float*out){F*f=v;assert(f->edges==f->components+1&&h==(f->components%2?10:20));MarvelOriginalRectangleEdge e=edge_order[f->components];assert(subtract==(e==MARVEL_ORIGINAL_EDGE_RIGHT||e==MARVEL_ORIGINAL_EDGE_BOTTOM));if(!visit(f,'I'))return false;++f->components;*out=(float)n+(subtract?-h:h);return true;}
static bool ctor(void*v,float x,float y,MarvelOriginalVector2*out){F*f=v;assert(x==expected_corners[f->corners].x&&y==expected_corners[f->corners].y);if(!visit(f,'C'))return false;++f->corners;*out=(MarvelOriginalVector2){x,y};return true;}
static bool get_waypoint(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaypointContainer**out){F*f=v;assert(s==&self&&f->corners==4);if(!visit(f,'w'))return false;*out=&waypoint;return true;}
static bool closest(void*v,const MarvelOriginalWaypointContainer*w,MarvelOriginalVector2 p,bool flag,float*r,MarvelOriginalVector2*out){F*f=v;assert(w==&waypoint&&!flag&&*r==0.0f&&p.x==expected_corners[f->queries].x&&p.y==expected_corners[f->queries].y);if(!visit(f,'q'))return false;*r=ratio[f->queries++];*out=(MarvelOriginalVector2){-999,-999};return true;}
static const MarvelOriginalCamBlockLimitsOps ops={.zone={.geometry={.source_conv_i4=conv},.get_instance_zone=zone,.source_rectangle_is_empty=empty,.get_engine_settings=get_settings,.get_game_resolution=res,.get_position=position},.set_path_min=set_min,.set_path_max=set_max,.get_path_min=get_min,.get_path_max=get_max,.source_vector2_multiply=scale,.source_rectangle_edge=edge,.source_inset_component=inset,.source_vector2_ctor=ctor,.get_waypoint_container=get_waypoint,.get_closest_pos=closest,.source_math_min=min_op,.source_math_max=max_op};
int main(void){
    const char*full="uvzezpccsrHEIEICEIEICEIEICEIEICwqwqwqwqinuinuinuinuaxvaxvaxvaxv";
    F f={0};unsigned checks=0;assert(marvel_original_camblock_find_zone_limits(&ops,&f,&self));assert(!strcmp(f.trace,full)&&f.min==0.1f&&f.max==0.8f&&f.min_count==5&&f.max_count==5);++checks;
    for(size_t i=1;i<=strlen(full);++i){f=(F){.fail=i};assert(!marvel_original_camblock_find_zone_limits(&ops,&f,&self));assert(f.n==i&&!memcmp(f.trace,full,i));unsigned a=0,b=0;for(size_t j=0;j+1<i;++j){a+=full[j]=='u';b+=full[j]=='v';}assert(f.min_count==a&&f.max_count==b);++checks;}
    printf("PASS %u shared camblock zone-limit checks\n",checks);return 0;
}
