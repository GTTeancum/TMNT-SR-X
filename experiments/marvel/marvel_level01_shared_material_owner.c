#include "marvel_level01_shared_material_owner.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelLevel01SharedMaterialOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelLevel01SharedMaterialOwner*o)
{
    return o&&o->prepared&&!o->failed&&o->master&&o->master->accepted_manifest&&o->visual&&o->visual->accepted&&
        o->visual->source&&o->visual->source->admitted&&o->visual->artifacts.accepted&&o->material_count==16&&
        o->source_generation&&o->visual->materials&&o->visual->material_count==16&&o->visual->receipts.basics.count==60;
}
/* The retained MANB source key is canonical slash form, while the
 * serialized Scene key is authored backslash form. Only translate
 * separators exactly as the original native writer did; no case fold,
 * truncation, resource name alias or missing original source key. */
static bool source_key_exact(MarvelCookedBytes source,const char*canonical)
{
    if(!source.data||!source.size||!canonical||strlen(canonical)!=source.size||
       memchr(source.data,0,source.size))return false;
    for(size_t i=0;i<source.size;i++)if((source.data[i]=='\\'?'/':source.data[i])!=(uint8_t)canonical[i])return false;
    return true;
}
static const MarvelRetainedAnimAsset* asset(const MarvelLevel01SharedMaterialOwner*o,const char*key,const void*blob,size_t n)
{
    const AnimSet*base=marvel_retained_anim_resolve_native_exact(o->master,key,blob,n);
    if(!base)return NULL;
    const MarvelRetainedAnimAsset*r=NULL;
    for(size_t i=0;i<o->master->count;i++){
        const MarvelRetainedAnimAsset*a=o->master->assets+i;
        if(&a->base==base){if(r)return NULL;r=a;}
    }
    return r&&r->source_generation==o->source_generation&&r->source_key&&
        r->source_data.data&&r->source_data.size&&marvel_retained_anim_owns(o->master,r)?r:NULL;
}
static int index_for(const MarvelLevel01SharedMaterialOwner*o,const MarvelStage01BasicReceipt*r)
{
    if(!live(o)||!r||r->native_index>=60||r!=o->visual->receipts.basics.receipts+r->native_index||
       r->source_ordinal>=o->visual->catalog->object_count||!r->material.canonical_native_key||r->variant<0||r->clip<0)return -1;
    int found=-1;
    for(size_t i=0;i<16;i++)if(r->material.set==&o->visual->materials[i].metadata&&
       !strcmp(r->material.canonical_native_key,o->visual->materials[i].key)){if(found>=0)return -1;found=(int)i;}
    return found;
}
static bool material_current(const MarvelLevel01SharedMaterialOwner*o,int index,const MarvelStage01BasicReceipt*r,int32_t*requested)
{
    const MarvelLevel01RetainedMaterial*m=o->visual->materials+index;
    const MarvelRetainedAnimAsset*a=o->materials[index];const MarvelStage01TypedActor*t=o->visual->catalog->objects+r->source_ordinal;
    if(!a||!marvel_retained_anim_owns(o->master,a)||a->source_generation!=o->source_generation||
       strcmp(a->native_key,m->key)||a->backing.blob_bytes!=m->bytes||
       a->base.blob!=a->parsed.blob||!m->metadata.blob||memcmp(a->base.blob,m->metadata.blob,m->bytes)||
       t->is_texture||(t->type!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&t->type!=MARVEL_COOKED_STAGE_BASIC_SHADOW))return false;
    const MarvelCookedRoleField*source=marvel_stage01_typed_scalar(o->visual->catalog,t,"BasicAnimatedGameObject","AnimationSet");
    const MarvelCookedRoleField*palette=marvel_stage01_typed_scalar(o->visual->catalog,t,"BasicAnimatedGameObject","ShaderPaletteIndex");
    if(!source||source->kind!=MARVEL_ROLE_STRING||source->width!=1||!source_key_exact(source->value.text[0],a->source_key)||
       !palette||palette->kind!=MARVEL_ROLE_I32||palette->width!=1||palette->value.intv[0]<0||
       !a->base.hdr||r->clip>=a->base.hdr->animCount||r->variant>=a->base.hdr->variantCount)return false;
    *requested=palette->value.intv[0];
    return r->palette_row<0?!a->base.hdr->paletteRows:r->palette_row==*requested&&r->palette_row<a->base.hdr->paletteRows;
}
static int shadow_clip(const AnimSet*a,MarvelCookedBytes key)
{
    if(!a||!a->hdr)return -1;int found=-1;
    for(unsigned i=0;i<a->hdr->animCount;i++){
        const TanmAnim*x=a->anims+i;if(x->name>=a->hdr->stringBytes||!memchr(a->strings+x->name,0,a->hdr->stringBytes-x->name))return -1;
        if(marvel_cooked_string_equals(key,a->strings+x->name)){if(found>=0||x->frameCount!=1)return -1;found=(int)i;}
    }return found;
}
bool marvel_level01_shared_material_prepare(MarvelLevel01SharedMaterialOwner*o,const MarvelLevel01VisualPackage*v,MarvelRetainedAnimOwner*m,uint64_t generation,
    bool(*actual_sheet)(void*,const MarvelNativeArtifactManifest*,const char*),void*ctx)
{
    if(!o||o->prepared||o->failed||!v||!v->accepted||!v->materials||v->material_count!=16||!v->source||!v->source->admitted||
       !v->artifacts.accepted||!m||!m->accepted_manifest||!generation||!actual_sheet)return false;
    o->visual=v;o->master=m;o->source_generation=generation;o->stage=1;
    for(size_t i=0;i<16;i++){
        o->index=(uint32_t)i;o->stage=2;
        const MarvelLevel01RetainedMaterial*x=v->materials+i;const MarvelRetainedAnimAsset*a=asset(o,x->key,x->metadata.blob,x->bytes);
        if(!a)return fail(o);
        o->stage=3;if(!marvel_native_artifact_verify_anim(&v->artifacts,x->key,a->base.blob,x->bytes,&a->base,actual_sheet,ctx))return fail(o);
        for(size_t j=0;j<i;j++)if(o->materials[j]==a)return fail(o);
        o->materials[i]=a;o->material_count++;
    }
    o->index=16;o->stage=4;
    const char*key="anim/Animations/Shadow/Shadow.anm";size_t n=0;void*raw=dataReadFile(key,&n);
    if(!raw||!n||!marvel_native_artifact_verify(&v->artifacts,key,0,raw,n)){free(raw);return fail(o);}
    o->stage=5;o->shadow=asset(o,key,raw,n);free(raw);o->shadow_extent=n;
    if(!o->shadow||strcmp(o->shadow->source_key,"Animations/Shadow/Shadow")||o->shadow->base.hdr->paletteRows)return fail(o);
    o->stage=6;if(!marvel_native_artifact_verify_anim(&v->artifacts,key,o->shadow->base.blob,n,&o->shadow->base,actual_sheet,ctx))return fail(o);
    o->stage=7;if(!marvel_retained_anim_create_view(m,o->shadow,0,0,&o->shadow_view))return fail(o);
    o->stage=8;o->prepared=true;return live(o)||fail(o);
}
bool marvel_level01_shared_material_bind(MarvelLevel01SharedMaterialOwner*o,const MarvelStage01BasicReceipt*r,const BasicAnim*pending,
    const AnimSet**base,AnimSet**body,AnimSet**blob)
{
    if(o){o->index=r?(uint32_t)r->native_index:UINT32_MAX;o->stage=10;}
    int index=index_for(o,r);int32_t requested=0;
    if(index<0||!pending||pending->obj.initialized||!base||!body||!blob||o->consumers[r->native_index]||
       !material_current(o,index,r,&requested))return fail(o);
    o->stage=11;MarvelRetainedAnimView*v=o->views+r->native_index;
    if(v->live||!marvel_retained_anim_create_view(o->master,o->materials[index],requested,r->variant,v)||
       v->effective_source_palette!=(r->palette_row<0?0:r->palette_row)||
       !animRequiredVariantClipReady(&v->native_view,(unsigned)r->clip,(unsigned)r->variant))return fail(o);
    o->consumers[r->native_index]=pending;o->view_count++;
    *base=&o->materials[index]->base;*body=&v->native_view;*blob=NULL;
    if(o->visual->receipts.basics.records[r->native_index].hasShadow){
        int c=shadow_clip(&o->shadow_view.native_view,r->blob_animation);
        if(c<0||!animRequiredVariantClipReady(&o->shadow_view.native_view,(unsigned)c,0))return fail(o);
        *blob=&o->shadow_view.native_view;
    }
    o->stage=12;return marvel_level01_shared_material_owns(o,r,pending,*base,*body,*blob)||fail(o);
}
bool marvel_level01_shared_material_owns(const MarvelLevel01SharedMaterialOwner*o,const MarvelStage01BasicReceipt*r,const BasicAnim*b,
    const AnimSet*base,const AnimSet*body,const AnimSet*blob)
{
    int index=index_for(o,r);int32_t requested=0;
    if(index<0||!b||o->consumers[r->native_index]!=b||!material_current(o,index,r,&requested))return false;
    const MarvelRetainedAnimView*v=o->views+r->native_index;
    if(v->asset!=o->materials[index]||base!=&v->asset->base||body!=&v->native_view||
       v->requested_source_palette!=requested||v->effective_source_palette!=(r->palette_row<0?0:r->palette_row)||v->variant!=r->variant||
       !marvel_retained_anim_owns_view(o->master,v)||!animRequiredVariantClipReady((AnimSet*)body,(unsigned)r->clip,(unsigned)r->variant))return false;
    if(o->visual->receipts.basics.records[r->native_index].hasShadow){
        int c=shadow_clip(blob,r->blob_animation);
        return blob==&o->shadow_view.native_view&&o->shadow_view.asset==o->shadow&&
          o->shadow->source_generation==o->source_generation&&o->shadow->backing.blob_bytes==o->shadow_extent&&
          marvel_retained_anim_owns_view(o->master,&o->shadow_view)&&c>=0&&animRequiredVariantClipReady((AnimSet*)blob,(unsigned)c,0);
    }return !blob;
}
bool marvel_level01_shared_material_retire(MarvelLevel01SharedMaterialOwner*o,const Scene*scene,const MarvelStage01ClassAdmissionProof*proof,bool actual_render_retired)
{
    if(!live(o)||!actual_render_retired||!scene||scene->objectCount||!proof||proof->prepared||proof->failed||proof->room.scene||proof->room.phase!=MARVEL_STAGE01_ROOM_RETIRED||o->view_count!=60)return false;
    for(size_t i=0;i<60;i++)if(!o->consumers[i]||o->consumers[i]->obj.index!=-1||o->consumers[i]->obj.active||!marvel_retained_anim_owns_view(o->master,o->views+i))return false;
    if(!marvel_retained_anim_owns_view(o->master,&o->shadow_view))return false;
    for(size_t i=0;i<60;i++)marvel_retained_anim_release_view(o->views+i);
    marvel_retained_anim_release_view(&o->shadow_view);
    memset(o,0,sizeof *o);return true;
}
