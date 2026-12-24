#include "marvel_product_effect_disc_owner.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
extern FILE *tmnx_fopen(const char*,const char*);
static const char *const keys[]={"Shaders\\IndexedEffect","Shaders\\SimpleShaderEffect","Shaders\\GradientFontEffect",
    "Shaders\\InnerOutlineFontEffect","Shaders\\InnerGlowFontEffect","Shaders\\TintedFlashEffect",
    "Shaders\\IndexedTintedFlashEffect","Shaders\\OutlineEffect","Shaders\\CRTFilterEffect"};
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool fail(MarvelProductEffectDiscOwner*o){if(o)o->failed=true;return false;}
static bool live(MarvelProductEffectDiscOwner*o){
    return o&&o->ready&&!o->failed&&o->ops&&o->globals&&o->globals->prepared&&!o->globals->failed&&
      o->globals->generation==o->generation&&o->globals->serial==o->serial&&o->renderer&&o->generation&&o->serial&&o->manifest.data;
}
static int ordinal(const char*k){if(!k)return -1;for(unsigned i=0;i<MARVEL_SOURCE_EFFECT_COUNT;i++)if(!strcmp(k,keys[i]))return (int)i;return -1;}
static bool digest(MarvelCookedBytes b,const char*s){
    uint8_t expected[32],h[32];if(!b.data||!b.size||!s||strlen(s)!=64)return false;
    for(unsigned i=0;i<32;i++){unsigned n=0;for(unsigned j=0;j<2;j++){char c=s[2*i+j];if(c>='0'&&c<='9')n=n*16+(unsigned)(c-'0');
      else if(c>='a'&&c<='f')n=n*16+(unsigned)(c-'a'+10);else return false;}expected[i]=(uint8_t)n;}
    marvel_source_sha256(b.data,b.size,h);return !memcmp(expected,h,32);
}
static bool global(MarvelProductEffectDiscOwner*o,const char*k){
    return live(o)&&o->ops->owns_global_source_manager(o->ops->ctx,o->generation,k);
}
static bool manifest(void*u,MarvelCookedBytes b,uint64_t gen){
    MarvelProductEffectDiscOwner*o=u;return global(o,"manifest/OriginalEffects.msfx")&&gen==o->generation&&same(b,o->manifest);
}
static bool install_visit(void*u,const char*k,size_t i){
    MarvelProductEffectDiscOwner*o=u;
    if(!global(o,k)||i>=MARVEL_SOURCE_EFFECT_COUNT||ordinal(k)!=(int)i||o->effect.installed!=i)return false;
    if(i<5)return marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_RENDERER_INIT)&&
      o->renderer->prefix_ready&&!o->renderer->tail_ready&&o->renderer->priority_count&&o->globals->buttons&&
      marvel_product_frontend_buttons_owns(o->globals->frontend,o->globals->buttons);
    /* Derived GameContextManager.Init after actual base ContextManager
     * targets, SavingHUD, Popup and loading Animator have initialized. */
    return marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)&&
      o->globals->overlays&&o->globals->overlays->context_initialized&&o->globals->context_audio_class&&o->globals->context_targets&&
      !o->globals->context_tail&&o->renderer->original_context_targets;
}
static bool read_effect(void*u,const char*k,MarvelCookedBytes*out){
    MarvelProductEffectDiscOwner*o=u;int i=ordinal(k);
    if(i<0||!out||!install_visit(o,k,(size_t)i)||o->raw[i].data)return false;
    MarvelOriginalEffectEntry*x=o->effect.entries+i;
    if(!x->extent||x->extent>128u*1024u)return false;
    char path[128];int n=snprintf(path,sizeof path,"D:/Marvel/%s.fxb",k);
    if(n<0||(size_t)n>=sizeof path)return false;
    for(char*p=path+9;*p;p++)if(*p=='\\')*p='/';
    FILE*f=tmnx_fopen(path,"rb");if(!f)return false;
    uint8_t*b=malloc(x->extent);if(!b){fclose(f);return false;}
    bool ok=fread(b,1,x->extent,f)==x->extent&&fgetc(f)==EOF&&!ferror(f);
    if(fclose(f))ok=false;
    uint8_t h[32];if(ok){marvel_source_sha256(b,x->extent,h);ok=!memcmp(h,x->sha,32);}
    if(!ok||!install_visit(o,k,(size_t)i)){free(b);return fail(o);}
    o->raw[i]=(MarvelCookedBytes){b,x->extent};*out=o->raw[i];return true;
}
static bool owns_bytes(void*u,const char*k,MarvelCookedBytes b,uint64_t gen){
    MarvelProductEffectDiscOwner*o=u;int i=ordinal(k);
    /* Exact original bytes were hashed at admission; stable immutable
     * actual retained bytes, no repeated hash per invoked native pixel. */
    return i>=0&&global(o,k)&&gen==o->generation&&same(b,o->raw[i])&&b.size==o->effect.entries[i].extent;
}
static bool sampler_visit(void*u){
    MarvelProductEffectDiscOwner*o=u;
    return global(o,"manifest/OriginalEffects.msfx")&&
      marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_RENDERER_INIT)&&o->renderer->prefix_ready&&
      !o->renderer->tail_ready&&o->renderer->game_scale>0&&o->effect.installed==5;
}
static bool shader_visit(void*u,const char*k,uint64_t id,const MarvelSourceShaderInvocation*x,bool pixel){
    MarvelProductEffectDiscOwner*o=u;
    return global(o,k)&&id&&x&&o->renderer->tail_ready&&
      o->ops->owns_actual_shader_invocation(o->ops->ctx,o->renderer,k,id,x,pixel);
}
bool marvel_product_effect_disc_prepare(MarvelProductEffectDiscOwner*o,const MarvelProductEffectDiscOps*ops,
    MarvelProductGlobalServices*g,MarvelProductBootRenderer*r,uint64_t gen,uint64_t*serial,const char*approved){
    if(!o||o->ready||!ops||!g||!g->prepared||g->failed||g->generation!=gen||g->serial!=serial||!r||!gen||!serial||
       !ops->owns_global_source_manager||!ops->owns_actual_shader_invocation||
       !ops->owns_global_source_manager(ops->ctx,gen,"manifest/OriginalEffects.msfx"))return false;
    size_t n=0;void*b=dataReadFile("manifest/OriginalEffects.msfx",&n);
    MarvelCookedBytes m={b,n};
    if(!digest(m,approved)){free(b);return false;}
    *o=(MarvelProductEffectDiscOwner){.ops=ops,.globals=g,.renderer=r,.manifest=m,.generation=gen,.serial=serial,.ready=true};
    MarvelOriginalEffectOwnerOps v={o,manifest,read_effect,owns_bytes,install_visit,sampler_visit,shader_visit};
    return marvel_original_effect_owner_prepare(&o->effect,m,gen,serial,v)||fail(o);
}
bool marvel_product_effect_disc_install(void*u,const char*k,uint64_t*out){
    MarvelProductEffectDiscOwner*o=u;return live(o)&&marvel_original_effect_install(&o->effect,k,out);
}
bool marvel_product_effect_disc_owns(void*u,const char*k,uint64_t id){
    MarvelProductEffectDiscOwner*o=u;return live(o)&&marvel_original_effect_owns(&o->effect,k,id);
}
bool marvel_product_effect_disc_sampler(void*u,uint64_t*out){
    MarvelProductEffectDiscOwner*o=u;return live(o)&&marvel_original_effect_install_sampler(&o->effect,out);
}
bool marvel_product_effect_disc_owns_sampler(void*u,uint64_t id){
    MarvelProductEffectDiscOwner*o=u;return live(o)&&marvel_original_effect_owns_sampler(&o->effect,id);
}
