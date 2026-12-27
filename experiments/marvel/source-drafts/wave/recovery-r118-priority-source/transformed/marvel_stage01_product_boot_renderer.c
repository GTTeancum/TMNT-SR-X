#include "marvel_stage01_product_boot_renderer.h"
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
#include "marvel_product_render_priority_source.h"
#endif
#include "marvel_product_boot_shared_identity.h"
#include "marvel_product_postboot_registry.h"
#include "render.h"
#include <math.h>
#include <string.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_process_ctor.h"
#endif
static const char *const effects[]={"Shaders\\IndexedEffect","Shaders\\SimpleShaderEffect","Shaders\\GradientFontEffect",
    "Shaders\\InnerOutlineFontEffect","Shaders\\InnerGlowFontEffect"};
static bool fail(MarvelProductBootRenderer*r){if(r)r->failed=true;return false;}
static bool live(MarvelProductBootRenderer*r){
    return r&&r->prepared&&!r->failed&&r->ops&&r->boot&&r->services&&r->generation&&r->serial&&
      r->ops->owns_actual_epoch(r->ops->ctx,r->generation,r->engine);
}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool backend(bool *open,const C3D_RenderTarget **current,const C3D_RenderTarget **completed){
    return tmnxRenderOriginalFrameState(open,current,completed);
}
static bool font_frame_begin(MarvelProductBootRenderer*r){
    bool open;const C3D_RenderTarget *current,*complete;
    if(!live(r)||r->font_frame||r->in_frame||!backend(&open,&current,&complete)||open)return false;
    MarvelProductFrontendContentOwner*f=r->services->frontend;
    if(!f)return false;
    /* Before actual source LoadFonts the original Debug font and all
     * GameFont lookups are uninitialized, not a fake empty font frame. */
    if(!f->fonts_ready)return !f->fonts.manager.frame_open;
    if(f->generation!=r->generation||!marvel_product_frontend_fonts_owns(f,f->font_receipt)||
       !marvel_native_font_manager_frame_begin(&f->fonts.manager))return false;
    r->font_frame=&f->fonts.manager;return true;
}
static bool font_frame_end(MarvelProductBootRenderer*r){
    if(!r||!r->font_frame)return r!=NULL;
    bool open;const C3D_RenderTarget *current,*complete;
    MarvelProductFrontendContentOwner*f=r->services?r->services->frontend:NULL;
    if(!f||r->font_frame!=&f->fonts.manager||r->in_frame||!backend(&open,&current,&complete)||open||
       !marvel_native_font_manager_frame_end(r->font_frame))return false;
    r->font_frame=NULL;return true;
}
static bool fail_frame(MarvelProductBootRenderer*r){
    /* Never retire resident slices while real GPU work is open. Failed
     * source frame remains failed, even when cleanup can safely unpin. */
    if(r&&!r->in_frame&&r->font_frame)(void)font_frame_end(r);
    return fail(r);
}
static bool texture(MarvelProductBootRenderer*r,MarvelBootTextureId id){
    return r->textures&&r->texture_content&&marvel_native_boot_texture_live(r->textures,id)&&
      r->textures->entries[id].source==r->texture_content&&r->textures->entries[id].generation==r->generation;
}
static bool priority_read(MarvelProductBootRenderer*r){
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
    if(!r->priority_source||!marvel_product_priority_source_load_current(r->priority_source))return false;
#endif
    MarvelCookedBytes raw={0},tag;int32_t count;MarvelCookedReader p={0};
    if(!r->ops->read_actual_priorities(r->ops->ctx,&raw)||!r->ops->owns_actual_priorities(r->ops->ctx,raw,r->generation))return false;
    p.bytes=raw;
    if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityListReadWriter")||
      !marvel_cooked_i32(&p,&count)||count<=0||count>256)return false;
    for(int i=0;i<count;++i){
        MarvelProductBootRendererPriority*q=&r->priorities[i];
        if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityInfoReadWriter")||
           !marvel_cooked_string(&p,&q->description)||!marvel_cooked_flag(&p,&q->background)||
           !marvel_cooked_string(&p,&q->name)||!q->name.size)return false;
        for(int j=0;j<i;++j)if(same(q->name,r->priorities[j].name))return false;
    }
    if(p.at!=raw.size)return false;
    r->priority_count=(size_t)count;r->priorities_source=raw;
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
    if(!r->priority_source||!marvel_product_priority_source_init(r->priority_source,raw))return false;
#endif
    return true;
}
bool marvel_product_boot_renderer_prepare(MarvelProductBootRenderer*r,const MarvelProductBootRendererOps*o,
    MarvelStage01NativeBootRuntime*b,MarvelProductGlobalServices*s,MarvelNativeBootTextureOwner*t,const MarvelControllerOriginalContent*tc,MarvelCookedBytes e,uint64_t g,uint64_t*serial){
    MarvelCookedBootEngineSettings es;
    if(!r||r->prepared||!o||!b||!s||!t||!t->prepared||!tc||!g||!serial||!o->owns_actual_epoch||!o->owns_actual_renderer_visit||
        !o->owns_actual_context_manager_init||!o->read_actual_priorities||!o->owns_actual_priorities||
        !o->read_actual_display_mode||!o->set_actual_backbuffer||!o->install_actual_effect||!o->owns_actual_effect||
        !o->install_actual_sampler_and_alpha_test||!o->owns_sampler_and_alpha_test||!o->owns_actual_outer_tick||
        !o->read_original_render_plan||!o->compose_actual_post_shader||!o->owns_display_shader_identity_copy||
        !o->finish_original_context_composition||!o->finish_original_display_effect_and_debug||
        !o->owns_actual_epoch(o->ctx,g,e)||!marvel_cooked_boot_engine_settings(e,&es)||
        es.logical_resolution[0]!=480||es.logical_resolution[1]!=270)return false;
    SDL_mutex*m=SDL_CreateMutex();if(!m)return false;
    *r=(MarvelProductBootRenderer){.ops=o,.boot=b,.services=s,.engine=e,.settings=es,.generation=g,.serial=serial,
      .mutex=m,.owner_thread=SDL_ThreadID(),.textures=t,.texture_content=tc,.prepared=true};return !!r->owner_thread;
}
static bool source_pixel_load(MarvelProductBootRenderer*r,MarvelBootTextureId i){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(r->services->binary_process)return marvel_product_process_renderer_pixel_load(r->services->binary_process,r,i);
#endif
 return marvel_native_boot_texture_load(r->textures,i,r->texture_content,r->serial);
}
bool marvel_product_boot_renderer_prefix(void*u,uint64_t*out){
    MarvelProductBootRenderer*r=u;bool open;const C3D_RenderTarget *current,*completed;
    if(!live(r)||r->prefix_ready||!out||*out||*r->serial==UINT64_MAX||SDL_ThreadID()!=r->owner_thread||
       !r->ops->owns_actual_renderer_visit(r->ops->ctx,r->services)||
       !C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)||!C2D_Init(C2D_DEFAULT_MAX_OBJECTS)||
       !backend(&open,&current,&completed)||open||
       !source_pixel_load(r,MARVEL_BOOT_PIXEL)||
       !texture(r,MARVEL_BOOT_PIXEL)||r->textures->entries[MARVEL_BOOT_PIXEL].width!=1||r->textures->entries[MARVEL_BOOT_PIXEL].height!=1||
       !source_pixel_load(r,MARVEL_BOOT_CIRCLE)||
       !texture(r,MARVEL_BOOT_CIRCLE)||r->textures->entries[MARVEL_BOOT_CIRCLE].width!=25||r->textures->entries[MARVEL_BOOT_CIRCLE].height!=25)return fail(r);
    /* Original PresentationParameters.RenderTargetUsage=1; native C3D
     * preserves the offscreen target contents until explicit C2D clear. */
    r->render_target_usage=1;r->prefix=++*r->serial;r->prefix_ready=true;*out=r->prefix;return true;
}
bool marvel_product_boot_renderer_tail(void*u,uint64_t*out){
    MarvelProductBootRenderer*r=u;
    if(!live(r)||!r->prefix_ready||r->tail_ready||!out||*out||*r->serial==UINT64_MAX||
       !r->ops->owns_actual_renderer_visit(r->ops->ctx,r->services)||
       !r->services->frontend||!r->services->buttons||
       !marvel_product_frontend_buttons_owns(r->services->frontend,r->services->buttons)||
       !priority_read(r))return fail(r);
    /* Source SpriteBatch constructor owns a real native batch state. */
    C2D_Prepare();
    if(!r->ops->read_actual_display_mode(r->ops->ctx,&r->display_mode)||
      !tmnxOriginalScanoutGeometry(480,270,&r->device_width,&r->device_height,&r->viewport_width,&r->viewport_height)||
      !r->ops->set_actual_backbuffer(r->ops->ctx,r->display_mode!=0,r->device_width,r->device_height))return fail(r);
    for(size_t i=0;i<sizeof effects/sizeof *effects;++i)
      if(!r->ops->install_actual_effect(r->ops->ctx,effects[i],&r->effect[i])||!r->effect[i]||
         !r->ops->owns_actual_effect(r->ops->ctx,effects[i],r->effect[i]))return fail(r);
    if(!tmnxOriginalScanoutGeometry(480,270,&r->device_width,&r->device_height,&r->viewport_width,&r->viewport_height)||
       !r->viewport_width||!r->viewport_height)return fail(r);
    r->game_scale=(float)r->viewport_width/480.f;
    if(r->game_scale<=0||(unsigned)(270.f*r->game_scale)!=r->viewport_height||
       !r->ops->install_actual_sampler_and_alpha_test(r->ops->ctx,&r->sampler_alpha)||!r->sampler_alpha||
       !r->ops->owns_sampler_and_alpha_test(r->ops->ctx,r->sampler_alpha))return fail(r);
    r->tail=++*r->serial;r->tail_ready=true;*out=r->tail;return true;
}
bool marvel_product_boot_renderer_owns_init(void*u,uint64_t prefix,uint64_t tail,uint64_t buttons){
    MarvelProductBootRenderer*r=u;
    if(!live(r)||!r->prefix_ready||!r->tail_ready||r->prefix!=prefix||r->tail!=tail||
       !r->services->frontend||r->services->buttons!=buttons||
       !marvel_product_frontend_buttons_owns(r->services->frontend,buttons)||
       !texture(r,MARVEL_BOOT_PIXEL)||!texture(r,MARVEL_BOOT_CIRCLE)||
       !r->priority_count||!r->ops->owns_actual_priorities(r->ops->ctx,r->priorities_source,r->generation)||
       r->render_target_usage!=1||!r->ops->owns_sampler_and_alpha_test(r->ops->ctx,r->sampler_alpha))return false;
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
    if(!marvel_product_priority_source_ready(r->priority_source))return false;
#endif
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process&&!marvel_product_process_renderer_pixels_own(r->services->binary_process,r))return false;
#endif
    for(size_t i=0;i<sizeof effects/sizeof *effects;++i)
      if(!r->ops->owns_actual_effect(r->ops->ctx,effects[i],r->effect[i]))return false;
    return true;
}
bool marvel_product_boot_renderer_context_targets(MarvelProductBootRenderer*r){
    if(!live(r)||!r->tail_ready||r->original_context_targets||r->post||r->display||
      SDL_ThreadID()!=r->owner_thread||r->outer_live||r->worker_live||
      !r->ops->owns_actual_context_manager_init(r->ops->ctx,r->services))return fail(r);
    r->post=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
    r->display=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
    if(!r->post||!r->display||r->post==r->display||!r->post->depth||!r->display->depth||
      !r->post->frameBuf.colorBuf||!r->display->frameBuf.colorBuf)return fail(r);
    r->original_context_targets=true;return true;
}
bool marvel_product_boot_renderer_bind_postboot(MarvelProductBootRenderer*r,const MarvelProductPostbootRegistry*p){
    MarvelProductPostbootRegistrySnapshot x={0};
    if(!live(r)||!r->tail_ready||!r->original_context_targets||r->postboot_registry||r->outer_live||
       r->worker_live||r->in_frame||r->owner_thread!=SDL_ThreadID()||r->boot->handed_off||
       !p||!p->prepared||!p->app||p->app->boot!=r->boot||p->app->globals!=r->services||
       p->state!=r->boot->source_context_state||!p->loader||p->loader->app!=p->app||p->loader->state!=p->state||
       !marvel_product_postboot_registry_read(p,&x)||!x.loaded||x.source.handed_off||
       x.source.worker||x.source.worker_alive||x.kind!=MARVEL_NY_NATIVE_MAIN_MENU||
       x.source.context!=r->boot->manager.current||!x.source.actual_source_object)return false;
    r->postboot_registry=p;return true;
}
bool marvel_product_boot_renderer_read_postboot(const MarvelProductBootRenderer*r,MarvelProductPostbootRegistrySnapshot*out){
    const MarvelProductPostbootRegistry*p=r?r->postboot_registry:NULL;
    return out&&r&&r->boot&&r->boot->handed_off&&p&&p->prepared&&p->app&&
       p->app->boot==r->boot&&p->app->globals==r->services&&p->state==r->boot->source_context_state&&
       marvel_product_postboot_registry_read(p,out)&&out->source.handed_off&&out->source.generation==r->generation;
}
bool marvel_product_boot_renderer_source_worker(const MarvelProductBootRenderer*r,uint64_t*out){
    if(!r||!r->boot||!out)return false;
    if(!r->boot->handed_off){*out=r->boot->manager.worker;return true;}
    MarvelProductPostbootRegistrySnapshot s={0};
    if(!marvel_product_boot_renderer_read_postboot(r,&s))return false;
    *out=s.source.worker;return true; /* actual _loadingThread pointer not IsAlive */
}
static bool source_worker_owns(MarvelProductBootRenderer*r){
    if(!r->boot->handed_off)return r->boot->manager.worker&&
       marvel_stage01_native_boot_load_on_worker(&r->boot->worker,r->boot->manager.worker,&r->boot->manager.next);
    uint64_t w=0;const MarvelProductPostbootRegistry*p=r->postboot_registry;
    return p&&p->loader&&marvel_product_boot_renderer_source_worker(r,&w)&&w&&
       marvel_product_postboot_loader_owns_worker(p->loader,p->loader->ticket,w);
}
static bool source_context(MarvelProductBootRenderer*r,uint64_t id,bool loaded){
    if(!live(r)||!id)return false;
    if(r->boot->handed_off){
        MarvelProductPostbootRegistrySnapshot x={0};
        return marvel_product_boot_renderer_read_postboot(r,&x)&&x.source.context==id&&x.source.actual_source_object&&
           (!loaded||(!x.source.worker&&x.loaded));
    }
    if(!r->boot->registry.prepared||r->boot->registry.failed||!r->boot->registry.current)return false;
    MarvelStage01NativeBootContextInfo*c=r->boot->registry.current;
    return c->id==id&&c->actual_source_object&&c->registered&&!c->retired&&(!loaded||c->loaded);
}
bool marvel_product_boot_renderer_begin_outer(MarvelProductBootRenderer*r,uint64_t v,float dt){
    if(!live(r)||!r->tail_ready||!r->original_context_targets||!v||v<=r->outer_visit||!isfinite(dt)||dt<0||
      SDL_ThreadID()!=r->owner_thread||r->outer_live||!r->ops->owns_actual_outer_tick(r->ops->ctx,v,dt))return false;
    /* Actual source outer Tick still runs while original loader is live.
     * Only native frame/texture mutation is serialized, never fake a
     * completed frame while the actual worker owns the render backend. */
    int lock=SDL_TryLockMutex(r->mutex);
    if(lock&&lock!=SDL_MUTEX_TIMEDOUT)return fail(r);
    r->outer_lock=!lock;
    if(r->outer_lock&&(r->worker_live||r->in_frame)){SDL_UnlockMutex(r->mutex);r->outer_lock=false;return fail(r);}
    if(!r->outer_lock){uint64_t worker=0;if(!marvel_product_boot_renderer_source_worker(r,&worker)||!worker)return fail(r);}
    r->outer_visit=v;r->outer_dt=dt;r->outer_live=true;return true;
}
bool marvel_product_boot_renderer_end_outer(MarvelProductBootRenderer*r){
    if(!r||!r->outer_live||r->in_frame||r->font_frame||SDL_ThreadID()!=r->owner_thread)return false;
    r->outer_live=false;
    if(r->outer_lock){r->outer_lock=false;return SDL_UnlockMutex(r->mutex)==0;}
    return true;
}
bool marvel_product_boot_renderer_begin_worker(MarvelProductBootRenderer*r){
    uint32_t tid=SDL_ThreadID();
    if(!live(r)||!r->original_context_targets||!tid||tid==r->owner_thread||
      !source_worker_owns(r)||
      SDL_LockMutex(r->mutex))return false;
    if(r->worker_live||r->outer_lock||r->in_frame){SDL_UnlockMutex(r->mutex);return fail(r);}
    r->worker_live=true;r->worker_thread=tid;return true;
}
bool marvel_product_boot_renderer_end_worker(MarvelProductBootRenderer*r){
    if(!r||!r->mutex||!r->worker_live||r->worker_thread!=SDL_ThreadID()||r->in_frame)return false;
    bool source_ok=!r->boot->handed_off||source_worker_owns(r);
    r->worker_live=false;r->worker_thread=0;return SDL_UnlockMutex(r->mutex)==0&&source_ok;
}
bool marvel_product_boot_renderer_owns_frame(void*u,uint64_t v,float dt){
    MarvelProductBootRenderer*r=u;return live(r)&&r->outer_live&&r->owner_thread==SDL_ThreadID()&&
      r->outer_visit==v&&r->outer_dt==dt&&r->ops->owns_actual_outer_tick(r->ops->ctx,v,dt);
}
static bool exclusive(MarvelProductBootRenderer*r){
    uint32_t tid=SDL_ThreadID();
    return (r->outer_live&&r->outer_lock&&tid==r->owner_thread&&!r->worker_live)||(r->worker_live&&tid==r->worker_thread&&!r->outer_lock);
}
bool marvel_product_boot_renderer_owns_texture_update(void*u,uint64_t id){
    MarvelProductBootRenderer*r=u;bool open;const C3D_RenderTarget *a,*b;
    return live(r)&&exclusive(r)&&source_context(r,id,false)&&!r->in_frame&&backend(&open,&a,&b)&&!open;
}
bool marvel_product_boot_renderer_owns_texture_retired(void*u,uint64_t id){
    MarvelProductBootRenderer*r=u;
    return marvel_product_boot_renderer_owns_texture_update(r,id)&&r->worker_live&&r->completed_context==id&&r->completed_frame;
}
static bool rendering(MarvelProductBootRenderer*r,uint64_t id){
    bool open;const C3D_RenderTarget*a,*b;
    return live(r)&&r->outer_live&&exclusive(r)&&source_context(r,id,true)&&r->in_frame&&r->render_current&&r->frame_context==id&&
      backend(&open,&a,&b)&&open&&a==r->context_target;
}
bool marvel_product_boot_renderer_owns_current_draw(MarvelProductBootRenderer*r,uint64_t id){return rendering(r,id);}
bool marvel_product_boot_renderer_logo_geometry(void*u,uint64_t id,MarvelStage01NativeLogoGeometry*g){
    MarvelProductBootRenderer*r=u;
    if(!g||!rendering(r,id)||r->boot->handed_off||r->boot->registry.current->kind!=MARVEL_BOOT_LOGO)return false;
    *g=(MarvelStage01NativeLogoGeometry){480,270,r->game_scale,r->device_width,r->device_height,
      (int32_t)r->viewport_width,(int32_t)r->viewport_height};return true;
}
bool marvel_product_boot_renderer_video_geometry(void*u,uint64_t id,float*w,float*h){
    MarvelProductBootRenderer*r=u;if(!w||!h||!rendering(r,id)||r->boot->handed_off||r->boot->registry.current->kind!=MARVEL_BOOT_VIDEO)return false;
    *w=480;*h=270;return true;
}
bool marvel_product_boot_renderer_clear(void*u,uint64_t id,const uint8_t c[4]){
    MarvelProductBootRenderer*r=u;
    if(!c||!rendering(r,id)||r->cleared_context)return false;
    C2D_TargetClear(r->context_target,C2D_Color32(c[0],c[1],c[2],c[3]));r->cleared_context=id;return true;
}
bool marvel_product_boot_renderer_read_completed_frame(void*u,uint64_t*out){
    MarvelProductBootRenderer*r=u;bool open;const C3D_RenderTarget*a,*b;
    if(!out||!live(r)||!exclusive(r)||r->in_frame||!r->completed_frame||!backend(&open,&a,&b)||open)return false;
    *out=r->completed_frame;return true;
}
bool marvel_product_boot_renderer_owns_logo_retired(void*u,const MarvelStage01NativeLogoContent*c,uint64_t frame){
    MarvelProductBootRenderer*r=u;
    return live(r)&&c==&r->boot->logo_content&&r->worker_live&&r->worker_thread==SDL_ThreadID()&&
      !r->in_frame&&frame==r->completed_frame&&r->completed_context==r->boot->session.logo_context&&frame;
}
bool marvel_product_boot_renderer_begin_context(MarvelProductBootRenderer*r,bool *render_current){
    uint64_t id=0;bool current=false,post=false,display=false,custom=false;
    if(!render_current||!live(r)||!r->original_context_targets||!r->outer_live||r->in_frame||r->font_frame)return false;
    *render_current=false;
    /* Worker resource ownership prevents an actual native render submission;
     * caller retains previous genuine scanout, not a fabricated completed frame. */
    if(!exclusive(r))return false;
    uint64_t worker=0;
    if(!r->ops->read_original_render_plan(r->ops->ctx,&id,&current,&post,&display,&custom)||
      !marvel_product_boot_renderer_source_worker(r,&worker)||
      (current&&(!source_context(r,id,true)||worker)))return fail(r);
    r->frame_context=id;r->render_current=current;r->original_post_shader=post;r->original_display_shader=display;
    r->original_custom_pass=custom;
    if(custom){
      /* Source direct output, not either ContextManager source target.
       * Actual HAL output viewport exactly matches the carrier dimensions.
       * Allocate only on reached true virtual custom pass. */
      unsigned dw,dh,vw,vh;
      if(post||display||!id||!tmnxOriginalScanoutGeometry(480,270,&dw,&dh,&vw,&vh)||
         dw!=r->device_width||dh!=r->device_height||vw!=r->viewport_width||vh!=r->viewport_height||
         !vw||!vh)return fail(r);
      if(!r->custom_output)r->custom_output=C3D_RenderTargetCreate(vw,vh,GPU_RB_RGBA8,0);
      if(!r->custom_output||r->custom_output==r->post||r->custom_output==r->display||
         r->custom_output->logicalW!=(int)vw||r->custom_output->logicalH!=(int)vh)return fail(r);
      r->context_target=r->custom_output;
    }else r->context_target=post?r->post:r->display;
    if(!font_frame_begin(r))return fail_frame(r);
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return fail_frame(r);
    r->in_frame=true;r->display_frame=!post;r->cleared_context=0;
    C2D_SceneBegin(r->context_target);C2D_Prepare();C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_ALL);
    if(custom&&!tmnxRenderOriginalCustomProjection(r->context_target,480,270,r->viewport_width,r->viewport_height))return fail_frame(r);
    *render_current=current;return true;
}
bool marvel_product_boot_renderer_end_context(MarvelProductBootRenderer*r){
    if(!live(r)||!r->in_frame||!exclusive(r)||(r->render_current&&r->cleared_context!=r->frame_context))return fail_frame(r);
    /* Without source PostShader the original ContextManager draws
     * RenderBehindFade/FadeFX/RenderUI directly to display before pop. */
    if(!r->original_post_shader&&!r->ops->finish_original_context_composition(r->ops->ctx,r->context_target,r->frame_context,false)){
      C3D_FrameEnd(0);r->in_frame=false;return fail_frame(r);
    }
    C3D_FrameEnd(0);r->in_frame=false;
    const uint32_t*p;unsigned w,h;
    return ((r->original_custom_pass?
      tmnxRenderCompletedOriginalCustomPixels(r->context_target,&p,&w,&h):
      tmnxRenderCompletedOriginalTargetPixels(r->context_target,&p,&w,&h))&&p&&
      w==(r->original_custom_pass?r->viewport_width:480)&&h==(r->original_custom_pass?r->viewport_height:270))||fail_frame(r);
}
bool marvel_product_boot_renderer_present(MarvelProductBootRenderer*r){
    if(!live(r)||!r->outer_live||!exclusive(r)||r->in_frame||!r->context_target)return fail_frame(r);
    if(r->original_post_shader){
        /* Actual source PostShader effect adapter performs true Post→Display
         * copy/composition, no unshaded substitute. */
        if(!r->ops->compose_actual_post_shader(r->ops->ctx,r->post,r->display,r->frame_context)||
           !C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return fail_frame(r);
        r->in_frame=true;r->display_frame=true;C2D_SceneBegin(r->display);C2D_Prepare();
        C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_ALL);
        bool ok=r->ops->finish_original_context_composition(r->ops->ctx,r->display,r->frame_context,true);
        C3D_FrameEnd(0);r->in_frame=false;if(!ok)return fail_frame(r);
    }
    if(!r->original_custom_pass&&!r->original_display_shader&&!r->ops->owns_display_shader_identity_copy(r->ops->ctx,r->frame_context))return fail_frame(r);
    /* Actual source DisplayShader and debug source Render leaves; callback
     * must execute them for reached original source state, not report a
     * no-op if source requires a native effect. */
    C3D_RenderTarget*output=r->original_custom_pass?r->custom_output:r->display;
    if(!r->ops->finish_original_display_effect_and_debug(r->ops->ctx,output,r->frame_context,r->original_display_shader))return fail_frame(r);
    const uint32_t*p=NULL;unsigned w,h;
    if(r->original_custom_pass){
      if(!tmnxRenderCompletedOriginalCustomPixels(output,&p,&w,&h)||!p||w!=r->viewport_width||h!=r->viewport_height||
         !tmnxRenderPresentCompletedOriginalCustom(output))return fail_frame(r);
    }else if(!tmnxRenderCompletedOriginalTargetPixels(output,&p,&w,&h)||!p||w!=480||h!=270||
       !tmnxRenderPresentCompletedOriginalTarget(output))return fail_frame(r);
    if(!font_frame_end(r))return fail_frame(r);
    uint64_t identity=0;
    if(!marvel_product_boot_next_identity(r->boot->source_context_state,r->serial,&identity))return fail_frame(r);
    uint32_t hash=2166136261u;for(size_t i=0;i<(size_t)w*h;++i)
      for(unsigned j=0;j<4;++j){hash^=(p[i]>>(8*j))&255u;hash*=16777619u;}
    r->completed_checksum=hash;r->completed_pixels=w*h;r->completed_context=r->frame_context;r->completed_frame=identity;r->completed_outer_visit=r->outer_visit;
    r->completed_rendered_current=r->render_current;
    if(r->render_current){r->last_rendered_current_frame=identity;r->last_rendered_current_context=r->frame_context;}
    r->cleared_context=0;r->frame_context=0;r->context_target=NULL;return true;
}
