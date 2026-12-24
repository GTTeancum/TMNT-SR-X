/* Real native original CharacterManager scoped source worker, no user
 * selection, no EULA/normal Boot or source world Scene. */
#include <3ds.h>
#include <windows.h>
#include <hal/video.h>
#include <nxdk/mount.h>
#include <SDL.h>
#include <string.h>
#include <stdlib.h>
#include "marvel_stage01_all_hero_worker_preflight.h"
#include "marvel_native_memory_snapshot.h"
#include "render.h"
volatile uint32_t marvel_smoke_record[128];
typedef struct Scope { C3D_RenderTarget *target; uint64_t storage; SDL_threadID main; bool live; } Scope;
static Scope actual;
static bool owned(void*u,uint64_t id){
    Scope*s=u;return s==&actual&&s->live&&id==s->storage&&nxIsDriveMounted('U');
}
static bool renderer(void*u,float*w,float*h){
    Scope*s=u;
    if(!s||s!=&actual||!s->live||!w||!h||!s->target||!s->target->frameBuf.colorBuf||!s->target->depth||
       s->target->logicalW!=480||s->target->logicalH!=270||s->target->frameBuf.width!=480||s->target->frameBuf.height!=270)return false;
    *w=(float)s->target->logicalW;*h=(float)s->target->logicalH;return true;
}
static bool load(void*u,bool paged){
    Scope*s=u;float w,h;bool open;const C3D_RenderTarget *a,*b;
    (void)paged;
    /* The actual source worker owns its source scope in the driver.
     * Native backend here must have genuine initialized target/lifetime.
     * No source frame is being submitted in this pre-context diagnostic. */
    return renderer(s,&w,&h)&&nxIsDriveMounted('D')&&tmnxRenderOriginalFrameState(&open,&a,&b)&&!open;
}
static void fault(void*u,const char*why){
    if(u!=&actual||!why)return;
    char text[160]={0};size_t n=strlen(why);if(n>=sizeof text)n=sizeof text-1;memcpy(text,why,n);
    for(unsigned i=0;i<40;i++)memcpy((void*)(marvel_smoke_record+72+i),text+i*4,4);
}
static void memory(unsigned base){
    MarvelNativeMemorySnapshot m={0};
    if(marvel_native_memory_snapshot(&m)){
        /* Actual native independent measurements, not sum-of-gauges. */
        marvel_smoke_record[base]=m.total_pages;
        marvel_smoke_record[base+1]=m.available_pages;
        marvel_smoke_record[base+2]=m.texture_allocated;
        marvel_smoke_record[base+3]=m.render_allocated;
    }
}
int main(void){
    volatile uint32_t*w=marvel_smoke_record;w[0]=0x4d415256;w[1]=0x424f4f54;w[2]=1;w[3]=0x48363031; /* H601 */
    gfxInitDefault();
    if(!aptMainLoop()||!nxIsDriveMounted('D')||!nxIsDriveMounted('U')||
       !C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)||!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))goto failed;
    actual.target=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
    if(!actual.target)goto failed;
    actual.storage=1;actual.main=SDL_ThreadID();actual.live=true;
    float x,y;if(!renderer(&actual,&x,&y)||!owned(&actual,actual.storage))goto failed;
    w[2]=2;memory(56);
    static MarvelAllHeroWorkerNativeOps ops;
    ops=(MarvelAllHeroWorkerNativeOps){.ctx=&actual,.storage=actual.storage,.owns_native_storage=owned,
       .read_original_renderer_size=renderer,.owns_native_load=load,.fault=fault};
    MarvelAllHeroWorkerPreflight*s=marvel_all_hero_worker_create(&ops,w+64);
    if(!s)goto failed;
    MarvelProductHeroPreloadReceipt r={0};w[2]=3;
    bool ok=marvel_all_hero_worker_run(s,&r);
    w[8]=r.metadata_classes;w[9]=r.template_count;w[10]=r.body_count;w[11]=r.initialized;w[12]=r.disposed;
    w[13]=r.inactive;w[14]=r.physical_states;w[15]=r.actual_rocket_pools;w[16]=r.actual_rocket_bodies;
    w[17]=r.paged_primary;w[18]=r.strict_primary;w[19]=r.source_content_bytes;w[20]=(uint32_t)r.source_generation;w[21]=(uint32_t)r.worker_id;
    w[22]=r.completed;for(unsigned i=0;i<15;i++){w[24+i]=r.per_class[i];w[40+i]=r.per_class_states[i];}
    memory(60);
    if(!ok||!r.completed||r.metadata_classes!=15||r.template_count!=15||r.body_count!=60||r.initialized!=60||r.disposed!=60||r.inactive!=60||
       !r.worker_id||r.worker_id==actual.main)goto failed;
    w[2]=4;w[1]=0x4c4f4144;while(1)Sleep(1000);
failed:w[1]=0x4641494c;while(1)Sleep(1000);
}
