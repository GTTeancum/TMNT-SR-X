#include "marvel_source_renderer_init_tail.h"
#include <assert.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
/* Isolated host owner-free source math/ordering fixture only, native
   viewport authority is the actual selected runtime backend. */
static int rect[4];static uint64_t dev;
static bool set(uint64_t d,unsigned sw,unsigned sh,int x,int y,int w,int h){
 if(!d||sw!=480||sh!=270||x||y!=60||w!=640||h!=360||dev)return false;
 dev=d;rect[0]=x;rect[1]=y;rect[2]=w;rect[3]=h;return true;
}
static bool read(uint64_t d,int*x,int*y,int*w,int*h){
 if(d!=dev||!d)return false;
 *x=rect[0];*y=rect[1];*w=rect[2];*h=rect[3];return true;
}
int main(void){
 MarvelSourceRendererInitTail s={0};uint64_t serial=0;int platform,renderer;
 assert(!marvel_source_renderer_device_ctor(&s,640,480));
 assert(marvel_source_renderer_init_ctor(&s,&platform,1,&serial));assert(marvel_source_renderer_device_begin(&s));assert(marvel_source_renderer_device_ctor(&s,640,480));
 assert(s.static_sampler[3].filter==0&&s.static_sampler[3].address_u==0&&s.sampler_slot1==s.static_sampler+3);
 assert(!marvel_source_renderer_init_bind(&s,&renderer,s.device_identity));
 assert(marvel_source_renderer_init_bind(&s,&renderer,++serial));
 assert(!marvel_source_renderer_init_sampler1(&s));
 assert(!marvel_source_renderer_init_backbuffer(&s,640,480,480,270,false));
 assert(marvel_source_renderer_init_backbuffer(&s,640,480,480,270,true));
 assert(marvel_source_renderer_init_viewport(&s,480,270,set,read));
 assert(s.default_viewport.x==0&&s.default_viewport.y==60&&s.default_viewport.width==640&&s.default_viewport.height==360);
 assert(s.default_projection[0]==(float)(2.0/640.0)&&s.default_projection[5]==(float)(-2.0/360.0)&&s.default_projection[10]==1&&s.default_projection[12]==-1&&s.default_projection[13]==1&&signbit(s.default_projection[14]));
 assert(!memcmp(s.default_projection,s.current_projection,sizeof s.default_projection));
 assert(marvel_source_renderer_init_sampler1(&s)&&s.modified_samplers[1]&&s.sampler_slot1==s.static_sampler+4);
 assert(!marvel_source_renderer_init_sampler1(&s));
 rect[1]++;assert(!marvel_source_renderer_init_finalize(&s,read));rect[1]--;
 assert(marvel_source_renderer_init_finalize(&s,read));
 puts("actual source viewport/sampler math/order isolated host fixture PASS; no guest/native source authority");
}
