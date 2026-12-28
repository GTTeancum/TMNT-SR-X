#include "marvel_original_spawn_terrain_source.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
/* Pure callback-order/value fixture only. Coordinates below are artificial
   test inputs, never actual source Stage01 points or selected actor data. */
typedef struct F {
 char log[128];size_t n;
 float center_y,x,cam_y;
 int32_t scale,screen_h;
 uint32_t flags[16];size_t flag_i,flag_n;
 int16_t height;
 bool allow,is3d,drop,release_ok;
 size_t center_calls,bottom_calls;
} F;
static void mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;}
static bool scale(void*u,int32_t*out){F*f=u;mark(f,'S');*out=f->scale;return true;}
static bool center(void*u,float*x,float*y){F*f=u;mark(f,'C');++f->center_calls;*x=f->x;*y=f->center_y;return true;}
static bool bottom(void*u,float*y,int32_t*h){F*f=u;mark(f,'B');++f->bottom_calls;*y=f->cam_y;*h=f->screen_h;return true;}
static bool again(void*u){mark(u,'R');return true;}
static bool flag(void*u,float x,float y,uint32_t*out){F*f=u;(void)x;(void)y;mark(f,'F');assert(f->flag_i<f->flag_n);*out=f->flags[f->flag_i++];return true;}
static bool pits(void*u,bool*out){F*f=u;mark(f,'P');*out=f->allow;return true;}
static bool height(void*u,float x,float y,int16_t*out){F*f=u;(void)x;(void)y;mark(f,'H');*out=f->height;return true;}
static bool is3d(void*u,bool*out){F*f=u;mark(f,'I');*out=f->is3d;return true;}
static bool drop(void*u,bool*out){F*f=u;mark(f,'D');*out=f->drop;return true;}
static bool release(void*u){F*f=u;mark(f,'T');return f->release_ok;}
static MarvelOriginalSpawnTerrainSource ops(F*f){return(MarvelOriginalSpawnTerrainSource){f,scale,center,bottom,again,flag,pits,height,is3d,drop,release};}
static void same(const F*f,const char*s){assert(!strcmp(f->log,s));assert(f->center_calls==2&&f->flag_i==f->flag_n);}
int main(void){
 MarvelOriginalSpawnPosition v={0},fallback={7,8,9};
 F a={.center_y=24,.x=20,.scale=8,.screen_h=32,.flags={256,256,256},.flag_n=3,.height=5,.is3d=true,.drop=true};
 MarvelOriginalSpawnTerrainSource o=ops(&a);
 assert(marvel_original_spawn_terrain_source(&o,fallback,&v));
 assert(v.x==20&&v.y==32&&v.z==37);same(&a,"SCCBRFPFFHID");
 /* First candidate has center/plus fail/minus must still be read; next
    candidate uses actual pit-allowed mask, no drop in 2D branch. */
 F b={.center_y=8,.x=20,.scale=8,.screen_h=24,.flags={512,0,512,512,512,512},.flag_n=6,.height=-5,.allow=true};
 o=ops(&b);assert(marvel_original_spawn_terrain_source(&o,fallback,&v));
 assert(v.x==20&&v.y==16&&v.z==0);same(&b,"SCCBRFPFFFPFFHI");
 /* Earlier valid candidate does not end the search while next Y is
    above original center threshold; later valid candidate overwrites it. */
 F multiple={.center_y=8,.x=20,.scale=8,.screen_h=32,
   .flags={256,256,256,0,256,256,256},.flag_n=7,.height=5,.is3d=true};
 o=ops(&multiple);assert(marvel_original_spawn_terrain_source(&o,fallback,&v));
 assert(v.x==20&&v.y==16&&v.z==0);same(&multiple,"SCCBRFPFFHIDFPFPFFHID");
 /* Genuine source fail-release path: no candidate; exact earlier marker
    fallback only after actual Throw returns. Restart bottom before X gate. */
 F c={.center_y=0,.x=0,.scale=8,.screen_h=8,.flags={0,0},.flag_n=2,.release_ok=true};
 o=ops(&c);assert(marvel_original_spawn_terrain_source(&o,fallback,&v));
 assert(v.x==7&&v.y==8&&v.z==9&&c.bottom_calls==2);same(&c,"SCCBRFPFPBT");
 F d={.center_y=0,.x=0,.scale=8,.screen_h=8,.flags={0,0},.flag_n=2};
 o=ops(&d);v=(MarvelOriginalSpawnPosition){3,4,5};
 assert(!marvel_original_spawn_terrain_source(&o,fallback,&v));
 assert(v.x==3&&v.y==4&&v.z==5);same(&d,"SCCBRFPFPBT");
 /* Heightmap invalid sentinel must not create a candidate or reach Is3D. */
 F e={.center_y=0,.x=0,.scale=8,.screen_h=8,.flags={256,256,256,0},.flag_n=4,.height=32767,.release_ok=true};
 o=ops(&e);assert(marvel_original_spawn_terrain_source(&o,fallback,&v));
 assert(v.x==7&&v.y==8&&v.z==9);same(&e,"SCCBRFPFFHFPBT");
 F badscale={.scale=0};o=ops(&badscale);v=(MarvelOriginalSpawnPosition){3,4,5};
 assert(!marvel_original_spawn_terrain_source(&o,fallback,&v));
 assert(v.x==3&&v.y==4&&v.z==5&&!strcmp(badscale.log,"S"));
 puts("PASS inline source terrain getter order, both side flags, conditional drop, sentinel and release fallback; host fixture only");
 return 0;
}
