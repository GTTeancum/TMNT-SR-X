/* Actual source LogoScreen artwork scope ONLY. No registered global boot
 * ContextManager, no source PlaySound occurrence, no video EOF/consent/input,
 * no transition. Renders one original selected diagnostic logo occurrence
 * at its original authored geometry on the real native source viewport. */
#include "marvel_stage01_native_logo_content.h"
#include "marvel_owned_files.h"
#include "cooked_boot_settings.h"
#include "anim.h"
#include "render.h"
#include "pal.h"
#include <stdlib.h>
#include <string.h>
#ifndef MARVEL_LOGO_VISUAL_INDEX
#define MARVEL_LOGO_VISUAL_INDEX 1
#endif
#if MARVEL_LOGO_VISUAL_INDEX<0 || MARVEL_LOGO_VISUAL_INDEX>2
#error Original LogoScreen defines exactly three actual rows
#endif
volatile uint32_t marvel_smoke_record[32];
static uint64_t serial;
static MarvelStage01NativeLogoContent *owner;
static const uint8_t anim_sha[32]={
    0xd6,0x86,0x84,0x11,0xd9,0xef,0x07,0x12,0xaa,0x1b,0x3a,0x5e,0xc3,0x4a,0x0d,0x51,
    0x93,0x79,0xec,0x92,0x39,0xe6,0x95,0x54,0xbb,0x77,0x78,0x1f,0xc7,0x2a,0xb1,0x57};
static const uint8_t static_sha[32]={
    0x73,0xa2,0xd5,0x8b,0xcc,0xe6,0x39,0x87,0xd9,0x55,0x1f,0xc5,0xbc,0x48,0x07,0x55,
    0xcc,0x6d,0x01,0x68,0xa4,0x60,0x9e,0x99,0x33,0xfa,0x39,0xdf,0x22,0x35,0x5c,0x88};
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool read_source(const char*k,MarvelCookedBytes*out){
    size_t capacity=256*1024;uint8_t*b=malloc(capacity),window[4096];char path[256];
    if(!b)return false;
    MarvelXboxOwnedFiles f={.compressed_limit=capacity};MarvelCookedFileOps o=marvel_xbox_owned_file_ops(&f);
    MarvelCookedBytes result={0};
    if(marvel_cooked_open_typed(key(k),&o,path,sizeof path,b,capacity,window,sizeof window,&result)!=MARVEL_COOKED_CONTENT_OK||
       !result.size||result.data!=b){free(b);return false;}*out=result;return true;
}
static void report(void){
    if(owner){marvel_smoke_record[5]=owner->phase;marvel_smoke_record[6]=owner->loaded;
        marvel_smoke_record[7]=owner->masters.count;marvel_smoke_record[8]=owner->prepared;
        marvel_smoke_record[9]=owner->static_texture.live;marvel_smoke_record[10]=owner->visual.prepared;}
}
int main(void){
    marvel_smoke_record[0]=0x4d415256;marvel_smoke_record[1]=0x424f4f54;marvel_smoke_record[2]=1;
    marvel_smoke_record[3]=0x4c4f4731; /* LOG1 */
    marvel_smoke_record[4]=MARVEL_LOGO_VISUAL_INDEX;
    gfxInitDefault();
    if(!aptMainLoop()||!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)||!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))goto failed;
    C2D_Prepare();if(!palInit())goto failed;marvel_smoke_record[2]=2;
    MarvelCookedBytes engine={0},game={0};MarvelCookedBootEngineSettings e={0};MarvelSourceBootFrontendFields fields={0};
    if(!read_source("Global\\EngineSettings",&engine)||!marvel_cooked_boot_engine_settings(engine,&e)||
       e.logical_resolution[0]!=480||e.logical_resolution[1]!=270||
       !read_source("Global\\GameSettings",&game)||!marvel_source_boot_frontend_fields_read(game,&fields))goto failed;
    marvel_smoke_record[11]=fields.ready;marvel_smoke_record[12]=0; /* no global context */
    owner=calloc(1,sizeof *owner);if(!owner)goto failed;marvel_smoke_record[2]=3;
    if(!marvel_stage01_native_logo_content_prepare(owner,"manifest/OriginalLogoAnimations.manb",anim_sha,
        "manifest/OriginalLogoStatic.mltx",static_sha,++serial))goto failed;
    report();marvel_smoke_record[2]=4;
    const MarvelSourceLogoInfo*l=marvel_source_original_logos+MARVEL_LOGO_VISUAL_INDEX;
    MarvelFrontendAnimLease lease={0};Animator actor={0};
    if(l->animated){
        if(!marvel_frontend_retained_anim_acquire(&owner->animations,key(l->path),(MarvelCookedBytes){0},0,&lease)||
            !marvel_frontend_retained_anim_owns(&owner->animations,key(l->path),&lease)||!lease.view||
            lease.view->hdr->animCount!=1||lease.view->hdr->msgCount||lease.texture_variant||lease.palette)goto failed;
        animatorInit(&actor,lease.view);animatorSetAnim(&actor,0);actor.visible=true;actor.paused=false;
        if(!animatorRequireMarvelClip(&actor,0))goto failed;
        /* Fixed explicit ART-scope sample of actual original animation at
         * 2.5s (150 native original Animator ticks), not a source context
         * elapsed time nor a fabricated source navigation step. */
        for(unsigned i=0;i<150;i++)animatorTick(&actor,1.f/60.f);
        if(animatorMarvelMessageFault(&actor)||!marvel_frontend_retained_anim_prepare_clip(&owner->animations,&lease,0))goto failed;
        marvel_smoke_record[13]=animatorFrame(&actor);marvel_smoke_record[14]=lease.view->hdr->animCount;
        marvel_smoke_record[15]=lease.view->hdr->msgCount;marvel_smoke_record[16]=150;
    }else{
        if(!marvel_native_logo_texture_load(&owner->static_texture,&owner->static_source,&serial)||
            !marvel_native_logo_texture_live(&owner->static_texture))goto failed;
        marvel_smoke_record[17]=(uint32_t)owner->static_texture.width;marvel_smoke_record[18]=(uint32_t)owner->static_texture.height;
    }
    C3D_RenderTarget*t=tmnxRenderOriginalTop(480,270);if(!t||!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))goto failed;
    uint32_t bg=C2D_Color32(l->clear[0],l->clear[1],l->clear[2],l->clear[3]);
    C2D_TargetClear(t,bg);C2D_SceneBegin(t);bool drew=true;
    if(l->animated){
        animDrawFrameColored(lease.view,lease.texture_variant,animatorFrame(&actor),l->position[0],l->position[1],0,false,-1,0xffffffffu);
    }else{
        /* Scope's actual native renderer logical viewport is 480x270,
         * device and viewport are identical within its source target.
         * Original HD viewportWidth/1920 and center origin. Physical
         * scanout fit is the separate native Xbox presentation. */
        float scale=480.f/1920.f,w=owner->static_texture.width*scale*l->scale,h=owner->static_texture.height*scale*l->scale;
        drew=marvel_native_logo_texture_draw(&owner->static_texture,(MarvelNativeMenuRect){240.f-w*.5f,135.f-h*.5f,w,h},0,0xffffffffu);
    }
    C3D_FrameEnd(0);if(!drew)goto failed;
    const uint32_t*p=NULL;unsigned w=0,h=0;
    if(!tmnxRenderOriginalTopPixels(t,&p,&w,&h)||!p||w!=480||h!=270)goto failed;
    uint32_t n=0,hash=2166136261u;
    for(size_t i=0;i<(size_t)w*h;i++){
        uint32_t color=p[i];n+=color!=bg;
        for(unsigned j=0;j<4;j++){hash^=(color>>(8*j))&255u;hash*=16777619u;}
    }
    marvel_smoke_record[19]=w;marvel_smoke_record[20]=h;marvel_smoke_record[21]=n;marvel_smoke_record[22]=hash;
    if(!n||owner->visual.prepared)goto failed;
    report();marvel_smoke_record[2]=5;marvel_smoke_record[1]=0x4c4f4144;
    for(;;)svcSleepThread(100000000LL);
failed:
    report();marvel_smoke_record[1]=0x4641494c;
    for(;;)svcSleepThread(100000000LL);
}
