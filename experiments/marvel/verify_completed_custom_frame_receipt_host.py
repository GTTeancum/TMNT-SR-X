#!/usr/bin/env python3
"""Host-only extracted receipt function tests; no actual native frame or
source gameplay claimed. Usage: script.py patched-paris-runtime-owner.c."""
from pathlib import Path
import subprocess, sys, tempfile
s=Path(sys.argv[1]).read_text()
start=s.index('bool marvel_product_paris_runtime_read_completed(')
body=s.index('{',start)
depth=0
for i in range(body,len(s)):
    if s[i]=='{': depth+=1
    elif s[i]=='}':
        depth-=1
        if not depth:break
f=s[start:i+1]
header=r'''
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
typedef struct { unsigned w,h; uint32_t *data; } C3D_RenderTarget;
typedef struct {
 bool failed,worker_live,outer_live,outer_lock,in_frame,original_custom_pass;
 uint64_t completed_frame,completed_context,outer_visit;
 uint32_t completed_pixels,completed_checksum;
 unsigned device_width,device_height,viewport_width,viewport_height;
 void *mutex;
 C3D_RenderTarget *display,*post,*custom_output;
} MarvelProductBootRenderer;
typedef struct { MarvelProductBootRenderer renderer; } Render;
typedef struct {
 bool prepared,outer_live,fixed_live;
 unsigned thread,actual_draws;
 uint64_t outer;
 Render *render;
} Outer;
typedef struct { struct { uint64_t worker;} manager; } Boot;
typedef struct { Boot *boot;} App;
typedef struct { Outer *outer; App *app;} MarvelProductParisRuntimeOwner;
static bool native_open,geometry_ok=true;
static const C3D_RenderTarget *native_current,*native_completed;
static unsigned dw=640,dh=480,vw=640,vh=360;
static unsigned read_custom,read_ordinary;
static unsigned SDL_ThreadID(void){return 4;}
static int SDL_LockMutex(void*p){return !p;}
static int SDL_UnlockMutex(void*p){return !p;}
static bool live(MarvelProductParisRuntimeOwner*r){return r&&r->app&&r->outer;}
static bool tmnxRenderOriginalFrameState(bool*open,const C3D_RenderTarget**current,const C3D_RenderTarget**completed){
 *open=native_open;*current=native_current;*completed=native_completed;return true;
}
static bool tmnxOriginalScanoutGeometry(unsigned a,unsigned b,unsigned*c,unsigned*d,unsigned*e,unsigned*f){
 assert(a==480&&b==270);*c=dw;*d=dh;*e=vw;*f=vh;return geometry_ok;
}
static bool read_target(const C3D_RenderTarget*t,const uint32_t**p,unsigned*w,unsigned*h){
 if(!t||t!=native_completed||!t->data)return false;
 *p=t->data;*w=t->w;*h=t->h;return true;
}
static bool tmnxRenderCompletedOriginalTargetPixels(const C3D_RenderTarget*t,const uint32_t**p,unsigned*w,unsigned*h){
 ++read_ordinary;return read_target(t,p,w,h);
}
static bool tmnxRenderCompletedOriginalCustomPixels(const C3D_RenderTarget*t,const uint32_t**p,unsigned*w,unsigned*h){
 ++read_custom;return read_target(t,p,w,h);
}
static uint32_t hash_target(const C3D_RenderTarget*t){
 uint32_t h=2166136261u;
 for(size_t i=0;i<(size_t)t->w*t->h;i++)for(unsigned j=0;j<4;j++){
  h^=(t->data[i]>>(8*j))&255u;h*=16777619u;
 }
 return h;
}
'''
test=r'''
int main(void){
 C3D_RenderTarget logical={480,270,NULL},physical={640,360,NULL},post={480,270,NULL};
 logical.data=calloc(logical.w*logical.h,sizeof(uint32_t));physical.data=calloc(physical.w*physical.h,sizeof(uint32_t));
 assert(logical.data&&physical.data);
 physical.data[0]=0xff102030;logical.data[0]=0xff302010;
 Render rr={.renderer={.completed_frame=10,.completed_context=2,.outer_visit=4,.device_width=640,.device_height=480,
  .viewport_width=640,.viewport_height=360,.mutex=&rr,.display=&logical,.post=&post,.custom_output=&physical}};
 MarvelProductBootRenderer*b=&rr.renderer;
 Outer o={.prepared=true,.thread=4,.actual_draws=1,.outer=4,.render=&rr};
 Boot boot={0};App a={.boot=&boot};MarvelProductParisRuntimeOwner r={.outer=&o,.app=&a};
 uint64_t frame=0;uint32_t checksum=0,pixels=0;
 native_completed=&logical;b->completed_pixels=480*270;b->completed_checksum=hash_target(&logical);
 assert(marvel_product_paris_runtime_read_completed(&r,2,&frame,&checksum,&pixels)&&frame==10&&pixels==129600&&checksum==b->completed_checksum);
 assert(read_ordinary==1&&read_custom==0);
 b->original_custom_pass=true;native_completed=&physical;b->completed_pixels=640*360;b->completed_checksum=hash_target(&physical);
 assert(marvel_product_paris_runtime_read_completed(&r,2,&frame,&checksum,&pixels)&&frame==10&&pixels==230400&&checksum==b->completed_checksum);
 assert(read_ordinary==1&&read_custom==1);
 #define REJECT() do{frame=999;checksum=888;pixels=777;assert(!marvel_product_paris_runtime_read_completed(&r,2,&frame,&checksum,&pixels));assert(frame==999&&checksum==888&&pixels==777);}while(0)
 native_completed=&logical;REJECT();native_completed=&physical;
 b->original_custom_pass=false;REJECT();b->original_custom_pass=true;
 b->completed_pixels=129600;REJECT();b->completed_pixels=230400;
 b->completed_checksum^=1;REJECT();b->completed_checksum^=1;
 b->device_width=800;REJECT();b->device_width=640;
 vh=270;REJECT();vh=360;
 geometry_ok=false;REJECT();geometry_ok=true;
 b->custom_output=&post;REJECT();b->custom_output=&physical;
 b->completed_context=3;REJECT();b->completed_context=2;
 b->outer_visit=3;REJECT();b->outer_visit=4;
 native_open=true;REJECT();native_open=false;
 native_current=&physical;REJECT();native_current=NULL;
 b->worker_live=true;REJECT();b->worker_live=false;
 boot.manager.worker=9;REJECT();boot.manager.worker=0;
 assert(marvel_product_paris_runtime_read_completed(&r,2,&frame,&checksum,&pixels)&&pixels==230400);
 free(logical.data);free(physical.data);
}
'''
with tempfile.TemporaryDirectory() as tmp:
    d=Path(tmp);c=d/'fixture.c';exe=d/'fixture'
    c.write_text(header+f+test)
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined','-fno-sanitize-recover=all',str(c),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS exact extracted completed receipt ordinary 480x270, custom 640x360, wrong target/geometry/pixels/hash/context/worker negatives; host fixture only')
