#include "marvel_stage01_frontend_scope_native_frame.h"
#include "render.h"
#include <math.h>
static bool fail(MarvelFrontendScopeNativeFrame*f){if(f)f->failed=true;return false;}
static bool actual(MarvelFrontendScopeNativeFrame*f){
    return f&&!f->failed&&f->source&&f->disc&&f->disc->ready&&!f->disc->failed&&
        f->source->content==&f->disc->data&&f->source->generation==f->disc->generation&&
        marvel_frontend_scope_data_ready(f->source)&&f->fonts&&f->fonts->generation==f->disc->generation&&
        marvel_frontend_font_stream_live(f->fonts);
}
static bool owns(void*ctx,const char*k,MarvelCookedBytes b,uint64_t gen){
    MarvelFrontendScopeNativeFrame*f=ctx;return actual(f)&&marvel_frontend_scope_disc_owns_cstr(f->disc,k,b,gen);
}
static bool lang(void*ctx,const MarvelOriginalLocOwner*l,int*out){
    MarvelFrontendScopeNativeFrame*f=ctx;return actual(f)&&marvel_frontend_scope_disc_language(f->disc,l,out);
}
static bool alpha(void*ctx,bool*out){
    MarvelFrontendScopeNativeFrame*f=ctx;
    /* Original ordinary Menu renderer Begin source AlphaBlend. Scoped
     * source view is independent of any Scene lighting/opaque render pass. */
    if(!actual(f)||!out)return false;*out=true;return true;
}
static bool keep(void*ctx,bool*out,float*w,float*h){
    MarvelFrontendScopeNativeFrame*f=ctx;
    if(!actual(f)||!f->source->character||!out||!w||!h)return false;
    /* Original ButtonRender backing field CLR false. Source IL complete
     * setter calls only MainHUD.Render true/restore; no gameplay HUD or
     * other source context exists in this independent scoped view. */
    *out=false;*w=f->source->engine.logical_resolution[0];*h=f->source->engine.logical_resolution[1];return true;
}
static bool line(void*ctx,float x,float y,float bx,float by,unsigned width,uint32_t rgba,float z){
    MarvelFrontendScopeNativeFrame*f=ctx;
    return actual(f)&&f->in_frame&&!f->source->character&&tmnxRenderOriginalSolidLine(x,y,bx,by,width,rgba,z);
}
bool marvel_frontend_scope_native_frame_prepare(MarvelFrontendScopeNativeFrame*f,
    MarvelFrontendScopeDiscOwner*d,MarvelFrontendScopeDataOwner*s,MarvelFrontendFontStreamOwner*fonts,
    MarvelFrontendRawContentOwner*raw,MarvelNativeMenuTextureOwner*menu,const MarvelNativeControllerOwner*controller,uint64_t*serial){
    if(!f||f->phase||f->ready||f->failed||!d||!s||!fonts||!serial)return fail(f);
    f->disc=d;f->source=s;f->fonts=fonts;f->phase=1;
    if(!actual(f)||s->engine.logical_resolution[0]!=480.f||s->engine.logical_resolution[1]!=270.f)return fail(f);
    f->content_ops=(MarvelFrontendDisplayContentOps){.ctx=f,.owns_cooked=owns,.read_scope_language=lang,.read_original_alpha_blend=alpha,
        .read_button_keep_in_view=keep,.draw_actual_source_line=line};
    if(!marvel_frontend_display_content_prepare(&f->content,&s->scope,&f->content_ops,d->generation,
        s->engine_bytes,s->priorities,&d->locale,fonts,&d->animations,raw,menu,controller))return fail(f);
    const MarvelFrontendScopeDisplayResources*r=marvel_frontend_display_content_resources(&f->content);
    if(!r||!marvel_frontend_scope_display_prepare(&f->display,r,&s->scope,s->character?s->panel_ptrs:NULL,
        s->character?&s->display_controller:NULL,s->character?&s->hero_grid:NULL,serial))return fail(f);
    f->phase=2;
    f->target=tmnxRenderOriginalTop((unsigned)s->engine.logical_resolution[0],(unsigned)s->engine.logical_resolution[1]);
    if(!f->target)return fail(f);f->phase=3;f->ready=true;return true;
}
bool marvel_frontend_scope_native_frame_draw(MarvelFrontendScopeNativeFrame*f,float dt){
    if(!actual(f)||!f->ready||f->in_frame||!f->target||!isfinite(dt)||dt<0)return fail(f);
    if(!marvel_frontend_scope_display_tick(&f->display,dt)||
        !marvel_native_font_manager_frame_begin(&f->fonts->manager))return fail(f);
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){
        (void)marvel_native_font_manager_frame_end(&f->fonts->manager);return fail(f);
    }
    f->in_frame=true;
    C2D_TargetClear(f->target,C2D_Color32(0,0,0,255));C2D_SceneBegin(f->target);
    bool drawn=marvel_frontend_scope_display_draw(&f->display);
    C3D_FrameEnd(0);f->in_frame=false;
    if(!marvel_native_font_manager_frame_end(&f->fonts->manager)||!drawn)return fail(f);
    f->phase=4;
    const uint32_t*p=NULL;unsigned w=0,h=0;
    if(!tmnxRenderOriginalTopPixels(f->target,&p,&w,&h)||!p||w!=480||h!=270)return fail(f);
    uint32_t changed=0,hash=2166136261u;
    for(size_t i=0;i<(size_t)w*h;++i){
        uint32_t v=p[i];if(v!=0xff000000u)++changed;
        for(unsigned j=0;j<4;++j){hash^=(v>>(8*j))&255u;hash*=16777619u;}
    }
    f->logical_width=w;f->logical_height=h;f->nonclear_pixels=changed;f->rgba_checksum=hash;
    f->completed=changed>0&&f->display.drawn_text>0&&
        (f->source->character?f->display.drawn_panels==4:f->display.drawn_lines==20);
    if(!f->completed)return fail(f);f->phase=5;return true;
}
bool marvel_frontend_scope_native_frame_release(MarvelFrontendScopeNativeFrame*f){
    if(!f||f->in_frame||!f->display.resources||!marvel_frontend_scope_display_release(&f->display))return fail(f);
    f->ready=false;return true;
}
