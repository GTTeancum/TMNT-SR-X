#include "marvel_frontend_retained_anim_owner.h"
#include <stdlib.h>
#include <string.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool actual_source(MarvelFrontendRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 if(!o||!o->ready||!a||(a->paged?!marvel_retained_anim_owns_paged(o->source,a):!marvel_retained_anim_owns(o->source,a)))return false;
 MarvelCookedBytes key={(const uint8_t*)a->source_key,strlen(a->source_key)};
 return o->owns_original_asset(o->content_ctx,key,a->source_data,a->source_generation);
}
bool marvel_frontend_retained_anim_prepare(MarvelFrontendRetainedAnimOwner*o,MarvelRetainedAnimOwner*a,void*u,
 bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),size_t capacity){
 if(!o||o->ready||!a||!a->accepted_manifest||!owns||!capacity||capacity>8192)return false;
 o->entries=calloc(capacity,sizeof *o->entries);if(!o->entries)return false;
 o->source=a;o->content_ctx=u;o->owns_original_asset=owns;o->capacity=capacity;o->ready=true;return true;
}
static MarvelFrontendRetainedAnimEntry*entry(MarvelFrontendRetainedAnimOwner*o,const MarvelFrontendAnimLease*l){
 if(!o||!o->ready||!l||!l->view)return NULL;
 for(size_t i=0;i<o->capacity;i++){
  MarvelFrontendRetainedAnimEntry*e=o->entries+i;
  if(e->used&&l->view==&e->view.native_view&&l->resource==e->lease.resource&&l->lease==e->lease.lease&&
     l->source_generation==e->lease.source_generation&&l->texture_variant==e->lease.texture_variant&&l->palette==e->lease.palette)return e;
 }
 return NULL;
}
bool marvel_frontend_retained_anim_owns(void*u,MarvelCookedBytes key,const MarvelFrontendAnimLease*l){
 MarvelFrontendRetainedAnimOwner*o=u;MarvelFrontendRetainedAnimEntry*e=entry(o,l);
 return e&&eq(e->source_key,key)&&actual_source(o,e->view.asset)&&(e->view.asset->paged?marvel_retained_anim_owns_paged_view(o->source,&e->view):marvel_retained_anim_owns_view(o->source,&e->view));
}
bool marvel_frontend_retained_anim_acquire(void*u,MarvelCookedBytes key,MarvelCookedBytes texture,int32_t palette,MarvelFrontendAnimLease*out){
 MarvelFrontendRetainedAnimOwner*o=u;
 if(!o||!o->ready||!out||!key.data||!key.size||o->source->next_identity==UINT64_MAX)return false;
 /* All current actual typed frontend AnimationTextureIDs are empty;
  * original GetTextureID #16802 returns 0 explicitly. A non-empty reached
  * source suffix/exact filename needs its complete source name→native group
  * association, not a guessed or substituted native texture. */
 if(texture.size)return false;
 const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(o->source,key);
 if(!a)a=marvel_retained_anim_read_paged(o->source,key);
 if(!actual_source(o,a))return false;
 MarvelFrontendRetainedAnimEntry*e=NULL;
 for(size_t i=0;i<o->capacity;i++)if(!o->entries[i].used){e=o->entries+i;break;}
 if(!e)return false;
 uint8_t*owned=malloc(key.size);if(!owned)return false;
 memcpy(owned,key.data,key.size);
 if(a->paged?!marvel_retained_anim_create_paged_view(o->source,a,palette,0,&e->view):!marvel_retained_anim_create_view(o->source,a,palette,0,&e->view)){
  free(owned);return false;
 }
 e->source_key=(MarvelCookedBytes){owned,key.size};e->owned_source_key=owned;e->texture_id=texture;e->lease=(MarvelFrontendAnimLease){.resource=a->resource,.lease=++o->source->next_identity,
   .source_generation=a->source_generation,.view=&e->view.native_view,.texture_variant=0,.palette=(unsigned)e->view.effective_source_palette};
 e->used=true;
 if(!marvel_frontend_retained_anim_owns(o,key,&e->lease)){if(!marvel_retained_anim_release_view_checked(&e->view))return false;free(e->owned_source_key);memset(e,0,sizeof *e);return false;}
 *out=e->lease;return true;
}
bool marvel_frontend_retained_anim_prepare_clip(void*u,const MarvelFrontendAnimLease*l,unsigned clip){
 MarvelFrontendRetainedAnimOwner*o=u;MarvelFrontendRetainedAnimEntry*e=entry(o,l);
 if(!e||!marvel_frontend_retained_anim_owns(o,e->source_key,l))return false;
 bool ok=e->view.asset->paged?marvel_retained_anim_prepare_paged_clip(o->source,&e->view,clip):
    (animLoadRequiredVariantClip(l->view,clip,l->texture_variant)&&animRequiredVariantClipReady(l->view,clip,l->texture_variant));
 return ok&&marvel_frontend_retained_anim_owns(o,e->source_key,l);
}
bool marvel_frontend_retained_anim_release(void*u,const MarvelFrontendAnimLease*l){
 MarvelFrontendRetainedAnimOwner*o=u;MarvelFrontendRetainedAnimEntry*e=entry(o,l);
 if(!e)return false;
 if(!marvel_retained_anim_release_view_checked(&e->view))return false;free(e->owned_source_key);memset(e,0,sizeof *e);return true;
}
bool marvel_frontend_retained_anim_finish(MarvelFrontendRetainedAnimOwner*o){
 if(!o||!o->ready)return false;
 for(size_t i=0;i<o->capacity;i++)if(o->entries[i].used)return false;
 free(o->entries);memset(o,0,sizeof *o);return true;
}
