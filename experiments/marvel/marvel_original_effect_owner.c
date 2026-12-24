#include "marvel_original_effect_owner.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <math.h>
static const char *const keys[MARVEL_SOURCE_EFFECT_COUNT]={"Shaders\\IndexedEffect","Shaders\\SimpleShaderEffect","Shaders\\GradientFontEffect",
    "Shaders\\InnerOutlineFontEffect","Shaders\\InnerGlowFontEffect","Shaders\\TintedFlashEffect","Shaders\\IndexedTintedFlashEffect",
    "Shaders\\OutlineEffect","Shaders\\CRTFilterEffect"};
static uint32_t u32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static bool fail(MarvelOriginalEffectOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelOriginalEffectOwner*o){return o&&o->prepared&&!o->failed&&o->generation&&o->serial&&o->ops.owns_actual_manifest(o->ops.ctx,o->manifest,o->generation);}
bool marvel_original_effect_owner_prepare(MarvelOriginalEffectOwner*o,MarvelCookedBytes b,uint64_t g,uint64_t*serial,MarvelOriginalEffectOwnerOps ops)
{
    if(!o||o->prepared||!b.data||b.size<12||memcmp(b.data,"MSFX",4)||u32(b.data+4)!=1||u32(b.data+8)!=MARVEL_SOURCE_EFFECT_COUNT||!g||!serial||
       !ops.owns_actual_manifest||!ops.read_actual_effect||!ops.owns_actual_effect_bytes||!ops.owns_actual_install_visit||
       !ops.owns_actual_sampler_visit||!ops.owns_actual_shader_visit||!ops.owns_actual_manifest(ops.ctx,b,g))return false;
    *o=(MarvelOriginalEffectOwner){.ops=ops,.manifest=b,.generation=g,.serial=serial,.prepared=true};
    size_t at=12;
    for(size_t i=0;i<MARVEL_SOURCE_EFFECT_COUNT;i++){
        if(at>b.size||b.size-at<4)return fail(o);size_t n=u32(b.data+at);at+=4;
        if(!n||n!=strlen(keys[i])||n>b.size-at||memcmp(b.data+at,keys[i],n))return fail(o);at+=n;
        if(b.size-at<36)return fail(o);MarvelOriginalEffectEntry*x=o->entries+i;
        x->name=keys[i];x->extent=u32(b.data+at);at+=4;
        if(x->extent<128||x->extent>128*1024||x->extent%4)return fail(o);memcpy(x->sha,b.data+at,32);at+=32;
    }return at==b.size||fail(o);
}
bool marvel_original_effect_install(void*u,const char*n,uint64_t*out)
{
    MarvelOriginalEffectOwner*o=u;
    if(!live(o)||!out||*out||!n||o->installed>=MARVEL_SOURCE_EFFECT_COUNT||*o->serial==UINT64_MAX||
       strcmp(n,keys[o->installed])||!o->ops.owns_actual_install_visit(o->ops.ctx,n,o->installed)||
       (o->installed>=5&&!o->sampler_identity))return false;
    MarvelOriginalEffectEntry*x=o->entries+o->installed;MarvelCookedBytes raw={0};uint8_t sha[32];
    if(x->identity||!o->ops.read_actual_effect(o->ops.ctx,n,&raw)||raw.size!=x->extent||!raw.data||
       !o->ops.owns_actual_effect_bytes(o->ops.ctx,n,raw,o->generation))return fail(o);
    marvel_product_sha256(raw.data,raw.size,sha);
    if(memcmp(sha,x->sha,32)||!marvel_original_effect_decode(&x->program,raw))return fail(o);
    x->identity=++*o->serial;*out=x->identity;o->installed++;return true;
}
bool marvel_original_effect_owns(void*u,const char*n,uint64_t id)
{
    MarvelOriginalEffectOwner*o=u;if(!live(o)||!n||!id)return false;
    for(size_t i=0;i<o->installed;i++){
        MarvelOriginalEffectEntry*x=o->entries+i;
        if(!strcmp(n,x->name)&&id==x->identity&&x->program.accepted&&x->program.vertex.accepted&&x->program.pixel.accepted)
            return o->ops.owns_actual_effect_bytes(o->ops.ctx,n,x->program.raw,o->generation);
    }return false;
}
bool marvel_original_effect_install_sampler(void*u,uint64_t*out)
{
    MarvelOriginalEffectOwner*o=u;
    if(!live(o)||!out||*out||o->installed!=5||o->sampler_identity||*o->serial==UINT64_MAX||!o->ops.owns_actual_sampler_visit(o->ops.ctx))return false;
    o->sampler_identity=++*o->serial;*out=o->sampler_identity;return true;
}
bool marvel_original_effect_owns_sampler(void*u,uint64_t id)
{MarvelOriginalEffectOwner*o=u;return live(o)&&id&&o->sampler_identity==id&&o->installed>=5;}
bool marvel_original_effect_alpha_test(MarvelOriginalEffectOwner*o,uint64_t id,MarvelShaderVec textured,MarvelShaderVec vertex,MarvelShaderVec*out,bool*discarded)
{
    if(!out||!discarded||!marvel_original_effect_owns_sampler(o,id))return false;
    for(unsigned i=0;i<4;i++){if(!isfinite(textured.c[i])||!isfinite(vertex.c[i]))return false;out->c[i]=textured.c[i]*vertex.c[i];}
    *discarded=!(out->c[3]>0.f);return true;
}
const MarvelSourceShaderProgram*marvel_original_effect_program(const MarvelOriginalEffectOwner*o,const char*n,uint64_t id,bool pixel)
{
    if(!marvel_original_effect_owns((void*)o,n,id))return NULL;
    for(size_t i=0;i<o->installed;i++)if(o->entries[i].identity==id)return pixel?&o->entries[i].program.pixel:&o->entries[i].program.vertex;
    return NULL;
}
bool marvel_original_effect_run(MarvelOriginalEffectOwner*o,const char*n,uint64_t id,bool pixel,const MarvelSourceShaderInvocation*x,MarvelSourceShaderResult*out)
{
    const MarvelSourceShaderProgram*p=marvel_original_effect_program(o,n,id,pixel);
    return p&&x&&out&&o->ops.owns_actual_shader_visit(o->ops.ctx,n,id,x,pixel)&&marvel_source_shader_execute(p,x,out);
}
