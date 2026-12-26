#!/usr/bin/env python3
"""Isolated host fixture for the exact extracted source tail setter.
Mocks native owner and actual setter only. Not a native renderer/guest proof.
Usage: verify_video_focus_sampler_source.py patched-tail-C
"""
from pathlib import Path
import subprocess,sys,tempfile
s=Path(sys.argv[1]).read_text(); start=s.index('static bool sampler(void*u,uint64_t id,bool value)'); left=s.index('{',start);depth=0
for end in range(left,len(s)):
    if s[end]=='{':depth+=1
    elif s[end]=='}':
        depth-=1
        if not depth:break
fn=s[start:end+1]
fixture=r'''#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#define TMNX_MARVEL_ORIGINAL_FORCED_SAMPLER 1
#define MARVEL_BOOT_VIDEO 1
typedef struct { unsigned kind,base_init,base_reset,base_uninit,source_load,regain_focus; bool loaded; uint64_t id; } MarvelStage01NativeBootContextInfo;
typedef struct { bool verified; } Proof;
typedef struct {bool prepared,texture_live;uint64_t context;Proof *source;} MarvelStage01NativeOpeningVideo;
typedef struct {struct {int request;}worker; struct {MarvelStage01NativeBootContextInfo *current;}registry;struct{MarvelStage01NativeOpeningVideo video;}session;} Boot;
typedef struct {Boot *boot;} App;
typedef struct {App *app;bool forced_sampler;unsigned sampler_writes;uint64_t last_sampler_context;} MarvelProductBootContextTailOwner;
static bool live(MarvelProductBootContextTailOwner*t){return t&&t->app&&t->app->boot;}
static bool loader(MarvelProductBootContextTailOwner*t,const int*q){return live(t)&&q==&t->app->boot->worker.request;}
static unsigned calls; static uint64_t current_id;static bool current_sampler;
static bool tmnxRenderOriginalSetForcedSampler(uint64_t id,bool value){calls++;current_id=id;current_sampler=value;return true;}
static bool tmnxRenderOriginalReapplyForcedSampler(uint64_t id){if(current_id!=id||!current_sampler)return false;calls++;return true;}
static bool tmnxRenderOriginalOwnsForcedSampler(uint64_t id,bool value){return current_id==id&&current_sampler==value;}
'''+fn+r'''
int main(void){
 Proof p={.verified=true}; MarvelStage01NativeBootContextInfo c={.id=9,.kind=MARVEL_BOOT_VIDEO,.base_init=1,.base_reset=1};
 Boot b={.registry.current=&c,.session.video={.prepared=true,.texture_live=true,.context=9,.source=&p}};App a={&b};MarvelProductBootContextTailOwner t={.app=&a};
 assert(!sampler(&t,8,true)&&calls==0);
 assert(sampler(&t,9,true)&&calls==1&&t.sampler_writes==1);
 assert(!sampler(&t,9,true)&&calls==1);assert(!sampler(&t,9,false));
 c.source_load=1;
 assert(sampler(&t,9,true)&&calls==2&&t.sampler_writes==2);
 assert(!sampler(&t,9,true)&&calls==2);
 c.regain_focus=1;c.loaded=true;
 assert(!sampler(&t,9,false)&&calls==2);
 c.base_uninit=1;
 assert(sampler(&t,9,false)&&calls==3&&t.sampler_writes==3);
 assert(!sampler(&t,9,false)&&calls==3);
}
'''
with tempfile.TemporaryDirectory() as temp:
 c=Path(temp)/'test.c';exe=Path(temp)/'test';c.write_text(fixture)
 subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(c),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
print('PASS exact source tail permits only Reset:true, RegainFocus:true, Uninit:false; native setter mock only')
