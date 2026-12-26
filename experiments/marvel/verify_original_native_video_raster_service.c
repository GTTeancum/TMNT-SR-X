/* Source-only HOST fixture of the actual Xbox CPU raster/projection branch.
 * Synthetic ETC1 test blocks (not game data, not a source frame or Xemu).
 * Actual render.c and textures.c, actual native sampler and queue; only
 * hardware clock/present/data/audio service are host fixture stubs. */
#include "render.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t clock_visits;
static unsigned presents,producer_visits;
static bool fixture_source_service(void*u){assert(u==&producer_visits);++producer_visits;return true;}
static unsigned outw,outh;
uint64_t svcGetSystemTick(void){return ++clock_visits;}
void dataDecodeFinish(void){}
void tmnxAudioServiceDuringDraw(void){}
void *linearAlloc(size_t n){return malloc(n);}
void linearFree(void*p){free(p);}
extern void __real_C3D_FrameEnd(uint8_t);
extern void __real_C3D_TexDelete(C3D_Tex*);
void __wrap_C3D_FrameEnd(uint8_t f){__real_C3D_FrameEnd(f);}
static void fixture_present(const uint32_t*p,unsigned w,unsigned h,unsigned pitch,void*ctx){
    assert(p&&pitch==w&&!ctx);++presents;outw=w;outh=h;
}
static void prepare_frame(C3D_RenderTarget*t){
    assert(C3D_FrameBegin(C3D_FRAME_SYNCDRAW));
    C2D_SceneBegin(t);C2D_Prepare();C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_ALL);
    C2D_TargetClear(t,0xff000000u);
}
int main(void){
    assert(C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)&&C2D_Init(C2D_DEFAULT_MAX_OBJECTS));
    tmnxRenderSetPresenter(fixture_present,NULL);
    C3D_Tex tex={0};
    assert(C3D_TexInit(&tex,512,512,GPU_ETC1));
    C3D_TexSetFilter(&tex,GPU_LINEAR,GPU_LINEAR);
    /* Native ETC block layout: visible source texels RGB=(2,2,2);
     * padded right and bottom are white. At bottom y=270 padding
     * starts within the ETC block, use the original flip partition. */
    uint8_t *bytes=tex.data;
    for(unsigned y=0;y<512;y+=8)for(unsigned x=0;x<512;x+=8)
      for(unsigned v=0;v<8;v+=4)for(unsigned u=0;u<8;u+=4){
        unsigned hi=(x+u>=480||y+v>=270)?0xffffff00u:(y+v==268?0x0f0f0f01u:0u);
        bytes[0]=bytes[1]=bytes[2]=bytes[3]=0;
        for(unsigned i=0;i<4;i++)bytes[4+i]=(uint8_t)(hi>>(8*i));
        bytes+=8;
      }
    C3D_TexFlush(&tex);
    Tex3DS_SubTexture sub={480,270,0.f,1.f,480.f/512.f,1.f-270.f/512.f};
    C2D_Image image={&tex,&sub};
    C3D_RenderTarget *direct=C3D_RenderTargetCreate(640,360,GPU_RB_RGBA8,0);
    C3D_RenderTarget *small=C3D_RenderTargetCreate(320,180,GPU_RB_RGBA8,0);
    C3D_RenderTarget *ordinary=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
    assert(direct&&small&&ordinary&&tmnxRenderOriginalSetForcedSampler(42,true));
    assert(!tmnxRenderOriginalCustomProjectionLive());
    prepare_frame(direct);
    assert(!tmnxRenderOriginalCustomProjection(direct,480,270,640,359));
    assert(tmnxRenderOriginalCustomProjection(direct,480,270,640,360));
    assert(tmnxRenderOriginalCustomProjectionLive());
    assert(!tmnxRenderOriginalCustomVideoDraw(43,image,fixture_source_service,&producer_visits));
    sub.width=479;assert(!tmnxRenderOriginalCustomVideoDraw(42,image,fixture_source_service,&producer_visits));sub.width=480;
    assert(!producer_visits);
    assert(!tmnxRenderOriginalCustomVideoDraw(42,image,NULL,&producer_visits));
    assert(tmnxRenderOriginalCustomVideoDraw(42,image,fixture_source_service,&producer_visits));
    /* Before actual ETC decode, after decode, then every16 real rows. */
    assert(producer_visits==25);
    assert(!tmnxRenderOriginalCustomVideoDraw(42,image,fixture_source_service,&producer_visits));
    C3D_FrameEnd(0);
    const uint32_t*p=NULL;unsigned w=0,h=0;
    assert(!tmnxRenderOriginalCustomProjectionLive());
    assert(!tmnxRenderCompletedOriginalTargetPixels(direct,&p,&w,&h));
    assert(tmnxRenderCompletedOriginalCustomPixels(direct,&p,&w,&h)&&w==640&&h==360);
    for(unsigned i=0;i<w*h;i++)assert(p[i]==0xff020202u);
    assert(tmnxRenderPresentCompletedOriginalCustom(direct)&&presents==1&&outw==640&&outh==360);
    prepare_frame(small);
    assert(tmnxRenderOriginalCustomProjection(small,480,270,320,180));
    assert(!tmnxRenderOriginalCustomVideoDraw(42,image,fixture_source_service,&producer_visits)); /* minification forbidden */
    C3D_FrameEnd(0);
    assert(tmnxRenderOriginalSetForcedSampler(42,false));
    prepare_frame(ordinary);
    assert(!tmnxRenderOriginalCustomProjectionLive());
    assert(C2D_DrawRectSolid(1,1,0,2,2,0xffffffffu));
    C3D_FrameEnd(0);
    assert(!tmnxRenderCompletedOriginalCustomPixels(ordinary,&p,&w,&h));
    assert(tmnxRenderCompletedOriginalTargetPixels(ordinary,&p,&w,&h)&&w==480&&h==270);
    assert(p[0]==0xff000000u&&p[w+1]==0xffffffffu&&p[w+3]==0xff000000u);
    assert(tmnxRenderPresentCompletedOriginalTarget(ordinary)&&presents==2&&outw==480&&outh==270);
    /* Generic transformed forced sampler still fails sticky. */
    assert(tmnxRenderOriginalSetForcedSampler(43,true));
    prepare_frame(ordinary);
    assert(C2D_DrawImageAt(image,0,0,0,NULL,.5f,.5f));
    C2D_Flush();
    bool open=false;const C3D_RenderTarget *cur=NULL,*done=NULL;
    assert(!tmnxRenderOriginalFrameState(&open,&cur,&done));
    C3D_FrameEnd(0);
    C3D_RenderTargetDelete(ordinary);C3D_RenderTargetDelete(small);C3D_RenderTargetDelete(direct);
    __real_C3D_TexDelete(&tex);C3D_Fini();C2D_Fini();
    puts("HOST actual raster fixture: 230400 visible clamp pixels, wrong owner/malformed/duplicate/minification rejected, ordinary 480x270 unchanged, 25 bounded producer service visits, generic unsupported sampler still sticky");
    return 0;
}
