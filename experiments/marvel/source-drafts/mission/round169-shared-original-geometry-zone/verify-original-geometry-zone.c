#include "marvel_original_geometry.h"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static const MarvelOriginalCamBlock self={1};
struct MarvelOriginalEngineSettings{int token;};static const MarvelOriginalEngineSettings settings={1};
typedef struct F{char trace[64];size_t n,fail;unsigned zone_reads;bool empty,null_settings;MarvelOriginalRectangle first,second;MarvelOriginalVector2 resolution;MarvelOriginalVector3 pos;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool same(MarvelOriginalRectangle a,MarvelOriginalRectangle b){return a.x==b.x&&a.y==b.y&&a.width==b.width&&a.height==b.height;}
static bool conv(void*v,float x,int32_t*out){F*f=v;if(!visit(f,'c'))return false;assert(isfinite(x)&&(double)x>=INT32_MIN&&(double)x<=INT32_MAX);*out=(int32_t)x;return true;}
static bool ctor(void*v,int32_t x,int32_t y,int32_t w,int32_t h,MarvelOriginalRectangle*out){F*f=v;assert(x==0&&y==0);if(!visit(f,'C'))return false;*out=(MarvelOriginalRectangle){x,y,w,h};return true;}
static bool get_zone(void*v,const MarvelOriginalCamBlock*s,MarvelOriginalRectangle*out){F*f=v;assert(s==&self);if(!visit(f,'z'))return false;*out=f->zone_reads++?f->second:f->first;return true;}
static bool empty(void*v,MarvelOriginalRectangle r,bool*out){F*f=v;assert(same(r,f->first));if(!visit(f,'e'))return false;*out=f->empty;return true;}
static bool get_settings(void*v,const MarvelOriginalEngineSettings**out){F*f=v;if(!visit(f,'s'))return false;*out=f->null_settings?NULL:&settings;return true;}
static bool get_res(void*v,const MarvelOriginalEngineSettings*p,MarvelOriginalVector2*out){F*f=v;assert(p==&settings);if(!visit(f,'r'))return false;*out=f->resolution;return true;}
static bool get_pos(void*v,const MarvelOriginalCamBlock*p,MarvelOriginalVector3*out){F*f=v;assert(p==&self);if(!visit(f,'p'))return false;*out=f->pos;return true;}
static const MarvelOriginalCamBlockZoneOps ops={.geometry={conv,ctor},.get_instance_zone=get_zone,.source_rectangle_is_empty=empty,.get_engine_settings=get_settings,.get_game_resolution=get_res,.get_position=get_pos};
static unsigned checks;static const MarvelOriginalRectangle sentinel={-77,-88,-99,-111};
static void expect(F f,bool world,const char*trace,bool ok,MarvelOriginalRectangle result){MarvelOriginalRectangle out=sentinel;bool got=world?marvel_original_camblock_get_zone_at_world_pos(&ops,&f,&self,&out):marvel_original_camblock_get_zone(&ops,&f,&self,&out);assert(got==ok&&!strcmp(f.trace,trace)&&same(out,result));++checks;}
int main(void){
    F f={.first={1,2,3,4},.second={INT32_MAX,INT32_MIN,55,66},.resolution={123.75f,45.99f},.pos={1.9f,-1.9f,NAN}};
    expect(f,false,"zez",true,f.second);
    expect(f,true,"zezpcc",true,(MarvelOriginalRectangle){INT32_MIN,INT32_MAX,55,66});
    f.empty=true;
    expect(f,false,"zesrccC",true,(MarvelOriginalRectangle){0,0,123,45});
    expect(f,true,"zesrccCpcc",true,(MarvelOriginalRectangle){1,-1,123,45});
    f.null_settings=true;expect(f,true,"zes",false,sentinel);
    f.null_settings=false;
    const char*full="zesrccCpcc";
    for(size_t i=1;i<=strlen(full);++i){char p[64]={0};memcpy(p,full,i);f.fail=i;expect(f,true,p,false,sentinel);}
    f.empty=false;full="zezpcc";
    for(size_t i=1;i<=strlen(full);++i){char p[64]={0};memcpy(p,full,i);f.fail=i;expect(f,true,p,false,sentinel);}
    f=(F){0};MarvelOriginalRectangle out=sentinel;
    assert(marvel_original_offset_rectangle_vector3(&ops.geometry,&f,(MarvelOriginalRectangle){7,8,9,10},(MarvelOriginalVector3){-2.75f,3.875f,INFINITY},&out)&&same(out,(MarvelOriginalRectangle){5,11,9,10})&&!strcmp(f.trace,"cc"));++checks;
    f=(F){0};out=sentinel;
    assert(marvel_original_to_origin_rectangle(&ops.geometry,&f,(MarvelOriginalVector2){-12.75f,9.5f},&out)&&same(out,(MarvelOriginalRectangle){0,0,-12,9})&&!strcmp(f.trace,"ccC"));++checks;
    printf("PASS %u shared geometry-zone checks\n",checks);return 0;
}
