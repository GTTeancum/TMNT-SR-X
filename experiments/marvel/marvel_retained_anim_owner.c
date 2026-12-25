#include "marvel_retained_anim_owner.h"
#include "marvel_source_sha256.h"
#include "anim.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static bool bytes(MarvelCookedReader*r,void*out,size_t n){MarvelCookedBytes b;if(!marvel_cooked_read_bytes(r,n,&b))return false;memcpy(out,b.data,n);return true;}
static bool number(MarvelCookedReader*r,uint32_t*out){uint8_t b[4];if(!bytes(r,b,4))return false;*out=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;return true;}
static char*txt(MarvelCookedReader*r,bool empty){
 uint32_t n;if(!number(r,&n)||(!n&&!empty)||n>=4096)return NULL;
 char*p=malloc((size_t)n+1);if(!p)return NULL;
 if(!bytes(r,p,n)||memchr(p,0,n)){free(p);return NULL;}p[n]=0;return p;
}
static bool norm(MarvelCookedBytes a,const char*b){
 if(!a.data||a.size!=strlen(b))return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(uint8_t)b[i])return false;
 return true;
}
static bool path_safe(const char*s){
 return s&&*s&&*s!='/'&&!strstr(s,"..")&&!strchr(s,'\\')&&!strchr(s,':');
}
static bool hash(MarvelCookedBytes a,const uint8_t want[32]){
 uint8_t h[32];if(!a.data||!a.size)return false;marvel_source_sha256(a.data,a.size,h);return !memcmp(h,want,32);}
static MarvelRetainedAnimAsset*row(MarvelRetainedAnimOwner*o,MarvelCookedBytes k){
 if(!o||!o->accepted_manifest)return NULL;
 for(size_t i=0;i<o->count;i++)if(norm(k,o->assets[i].source_key))return o->assets+i;
 return NULL;
}
static void release_receipt(MarvelRetainedAnimOwner*o){
 if(!o)return;
 if(o->assets)for(size_t i=0;i<o->count;i++){
   MarvelRetainedAnimAsset*a=&o->assets[i];
   if(a->source_palette_names)for(size_t n=0;n<a->source_palette_name_count;n++)free(a->source_palette_names[n]);
   if(a->sheet)for(size_t n=0;n<a->sheet_count;n++)free(a->sheet[n].key);
   free(a->clip_resources);free(a->palette_resources);free(a->source_palette_names);free(a->sheet);free(a->expected_sheets);free(a->source_key);free(a->native_key);
 }
 free(o->assets);memset(o,0,sizeof *o);
}
static bool marvel_retained_anim_release_unloaded_locked(MarvelRetainedAnimOwner*o){
 if(!o)return false;
 for(size_t i=0;i<o->count;i++)if(o->assets[i].live||o->assets[i].parsed.blob||o->assets[i].base.sheets||o->assets[i].active_views)return false;
 release_receipt(o);return true;
}
static bool marvel_retained_anim_owner_release_checked_locked(MarvelRetainedAnimOwner*o){
 if(!o||(o->count&&!o->assets))return false;
 for(size_t i=0;i<o->count;i++)if(o->assets[i].active_views)return false;
 for(size_t i=0;i<o->count;i++){
  MarvelRetainedAnimAsset*a=o->assets+i;
  if(a->base.sheets)animFreeSheets(&a->base);
  if(a->parsed.blob)animDataFree(&a->parsed);
 }
 release_receipt(o);return true;
}
void marvel_retained_anim_owner_release(MarvelRetainedAnimOwner*o){(void)marvel_retained_anim_owner_release_checked(o);}
bool marvel_retained_anim_manifest_read(MarvelRetainedAnimOwner*o,MarvelCookedBytes manifest){
 if(!o||o->assets||o->accepted_manifest)return false;
 MarvelCookedReader r={.bytes=manifest};uint8_t magic[4];uint32_t v,n;
 if(!bytes(&r,magic,4)||memcmp(magic,"MANB",4)||!number(&r,&v)||v!=1||!number(&r,&n)||!n||n>256)return false;
 o->assets=calloc(n,sizeof *o->assets);if(!o->assets)return false;o->count=n;
 for(size_t i=0;i<n;i++){
   MarvelRetainedAnimAsset*a=o->assets+i;uint32_t extent,rows,variants,names,sheets;
   a->source_key=txt(&r,false);if(!path_safe(a->source_key)||strncmp(a->source_key,"Animations/",11)||
      !bytes(&r,a->source_sha,32))goto fail;
   for(size_t j=0;j<i;j++)if(!strcmp(a->source_key,o->assets[j].source_key))goto fail;
   a->native_key=txt(&r,false);
   if(!path_safe(a->native_key)||!bytes(&r,a->native_sha,32)||!number(&r,&extent)||!extent||
      !number(&r,&rows)||rows>65535||!number(&r,&variants)||!variants||variants>65535||
      !number(&r,&names)||names>4096)goto fail;
   size_t sk=strlen(a->source_key),nk=strlen(a->native_key);
   if(nk!=sk+9||memcmp(a->native_key,"anim/",5)||memcmp(a->native_key+5,a->source_key,sk)||strcmp(a->native_key+5+sk,".anm"))goto fail;
   a->source_palette_rows=rows;a->variant_count=variants;a->source_palette_name_count=names;
   if(names){
      a->source_palette_names=calloc(names,sizeof(char*));if(!a->source_palette_names)goto fail;
      for(size_t j=0;j<names;j++)if(!(a->source_palette_names[j]=txt(&r,true)))goto fail;
   }
   if(!number(&r,&sheets)||!sheets||sheets>256)goto fail;
   a->sheet_count=sheets;a->sheet=calloc(sheets,sizeof *a->sheet);a->expected_sheets=calloc(sheets,sizeof *a->expected_sheets);
   if(!a->sheet||!a->expected_sheets)goto fail;
   a->backing=(MarvelNativeAnimBackingExpected){a->native_key,extent,a->expected_sheets,sheets};
   for(size_t j=0;j<sheets;j++){
      MarvelRetainedAnimSheet*s=a->sheet+j;uint32_t file,w,h,f,decoded;
      s->key=txt(&r,false);
      /* Original native packer emits exact ordinary stem + ordered _N.t3x.
       * A mere prefix admits overlapping or duplicated sheet identities. */
      char suffix[24];int suffix_len=snprintf(suffix,sizeof suffix,"_%u.t3x",(unsigned)j);
      if(!path_safe(s->key)||suffix_len<0||(size_t)suffix_len>=sizeof suffix||
         strlen(s->key)!=nk-4+(size_t)suffix_len||strncmp(s->key,a->native_key,nk-4)||
         strcmp(s->key+nk-4,suffix)||!bytes(&r,s->file_sha,32)||
         !number(&r,&file)||!file||!number(&r,&w)||!w||!number(&r,&h)||!h||
         !number(&r,&f)||!number(&r,&decoded)||!decoded)goto fail;
      s->file_bytes=file;s->expected=(MarvelNativeAnimSheetExpected){s->key,w,h,f,decoded};a->expected_sheets[j]=s->expected;
   }
 }
 if(r.at!=manifest.size)goto fail;
 o->accepted_manifest=true;return true;
fail:release_receipt(o);return false;
}
static bool read_native(const char*k,size_t expected,const uint8_t want[32],void**out){
 size_t n=0;void*p=dataReadFile(k,&n);
 if(!p||n!=expected||!hash((MarvelCookedBytes){p,n},want)){free(p);return false;}*out=p;return true;
}
static bool member(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 if(!o||!o->accepted_manifest||!a)return false;
 for(size_t i=0;i<o->count;i++)if(o->assets+i==a)return true;
 return false;
}
static bool contained(const void*base,size_t bytes,const void*p,size_t count,size_t stride){
 uintptr_t b=(uintptr_t)base,q=(uintptr_t)p;
 if(!base||!p||!bytes||q<b||bytes-1>UINTPTR_MAX-b||count>SIZE_MAX/stride)return false;
 size_t off=(size_t)(q-b);return off<=bytes&&count*stride<=bytes-off;
}
static bool paged_backing(const MarvelRetainedAnimAsset*a,const AnimSet*s,uint32_t*out,size_t*count){
 size_t bytes=a->backing.blob_bytes;
 if(!s||!out||!count||!s->blob||s->hdr!=(const TanmHeader*)s->blob||bytes<sizeof *s->hdr||
    s->hdr->magic!=TANM_MAGIC||(s->hdr->version!=TANM_VERSION&&s->hdr->version!=TANM_MARVEL_VERSION)||
    s->hdr->sheetCount!=a->sheet_count||!s->sheets||!s->sheetState||
    !contained(s->blob,bytes,s->sheetNames,a->sheet_count,sizeof *s->sheetNames)||
    !contained(s->blob,bytes,s->strings,s->hdr->stringBytes,1))return false;
 const C3D_Tex*t=s->sheets;uint32_t sum=0;size_t live=0;
 for(size_t i=0;i<a->sheet_count;i++){
  const MarvelNativeAnimSheetExpected*r=a->expected_sheets+i;uint32_t off=s->sheetNames[i];
  if(!r->canonical_key||off>=s->hdr->stringBytes||!memchr(s->strings+off,0,s->hdr->stringBytes-off)||
     strcmp(s->strings+off,r->canonical_key))return false;
  if(s->sheetState[i]==0){if(t[i].data)return false;continue;}
  if(s->sheetState[i]!=1||!t[i].data||t[i].width!=r->width||t[i].height!=r->height||
     (uint32_t)t[i].fmt!=r->format||t[i].size!=r->decoded_bytes||r->decoded_bytes>UINT32_MAX-sum)return false;
  sum+=r->decoded_bytes;++live;
 }
 *out=sum;*count=live;return true;
}
static bool load(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,MarvelCookedBytes source,uint64_t generation,bool paged){
 MarvelRetainedAnimAsset*a=row(o,key);
 if(!a||a->live||a->active_views||!generation||!hash(source,a->source_sha))return false;
 void*b=NULL;if(!read_native(a->native_key,a->backing.blob_bytes,a->native_sha,&b))return false;
 if(!animDataParse(&a->parsed,b,a->backing.blob_bytes))return false;
 if(a->parsed.hdr->sheetCount!=a->sheet_count||a->parsed.hdr->paletteRows!=a->source_palette_rows||
    a->parsed.hdr->variantCount!=a->variant_count)goto fail;
 for(size_t i=0;i<a->sheet_count;i++){
    const char*key2=animString(&a->parsed,a->parsed.sheetNames[i]);void*sheet=NULL;
    if(strcmp(key2,a->sheet[i].key)||!read_native(key2,a->sheet[i].file_bytes,a->sheet[i].file_sha,&sheet))goto fail;
    free(sheet);
 }
 if(!animLoadSheets(&a->base,&a->parsed,0)||(!paged&&!animLoadAllSheets(&a->base)))goto fail_view;
 dataDecodeFinish();
 uint32_t bytes=0;size_t live=0;
 if((paged?!paged_backing(a,&a->base,&bytes,&live):(!marvel_native_anim_backing_live(&a->base,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)||!bytes))||
   o->next_identity>UINT64_MAX-5-a->parsed.hdr->animCount-a->source_palette_name_count)goto fail_view;
 a->clip_resources=calloc(a->parsed.hdr->animCount,sizeof(uint64_t));
 a->palette_resources=calloc(a->source_palette_name_count?a->source_palette_name_count:1,sizeof(uint64_t));
 if(!a->clip_resources||!a->palette_resources)goto fail_view;
 a->source_data=source;a->source_generation=generation;a->source_artifact=++o->next_identity;
 a->native_artifact=++o->next_identity;a->resource=++o->next_identity;a->lease=++o->next_identity;a->parse_generation=++o->next_identity;
 for(size_t i=0;i<a->parsed.hdr->animCount;i++)a->clip_resources[i]=++o->next_identity;
 for(size_t i=0;i<a->source_palette_name_count;i++)a->palette_resources[i]=++o->next_identity;
 a->live=true;a->paged=paged;return true;
fail_view:free(a->clip_resources);free(a->palette_resources);a->clip_resources=a->palette_resources=NULL;
 if(a->base.sheets)animFreeSheets(&a->base);
 memset(&a->base,0,sizeof a->base);
fail:animDataFree(&a->parsed);return false;
}
static bool marvel_retained_anim_load_locked(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,MarvelCookedBytes source,uint64_t generation){return load(o,key,source,generation,false);}
static bool marvel_retained_anim_load_paged_locked(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,MarvelCookedBytes source,uint64_t generation){return load(o,key,source,generation,true);}
static bool owned_identity(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 return member(o,a)&&a->shared_lock==o->shared_lock&&a->live&&a->source_generation&&a->source_artifact&&a->native_artifact&&a->resource&&a->lease&&a->parse_generation&&
    a->source_data.data&&a->source_data.size&&a->base.blob==a->parsed.blob&&a->clip_resources&&a->palette_resources;
}
static bool marvel_retained_anim_owns_locked(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 uint32_t bytes;
 return owned_identity(o,a)&&!a->paged&&marvel_native_anim_backing_live(&a->base,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)&&bytes!=0;
}
static const AnimSet* marvel_retained_anim_resolve_native_exact_locked(const MarvelRetainedAnimOwner*o,const char*k,const void*b,size_t extent){
 if(!o||!o->accepted_manifest||!k||!*k||!b||!extent)return NULL;
 const MarvelRetainedAnimAsset*a=NULL;
 for(size_t i=0;i<o->count;i++)if(o->assets[i].native_key&&!strcmp(o->assets[i].native_key,k)){
  if(a)return NULL;
  a=o->assets+i;
 }
 if(!a||!marvel_retained_anim_owns(o,a)||a->backing.blob_bytes!=extent||!a->parsed.blob||
    memcmp(a->parsed.blob,b,extent))return NULL;
 return &a->base;
}
static bool marvel_retained_anim_owns_paged_locked(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 uint32_t bytes;size_t count;
 return owned_identity(o,a)&&a->paged&&paged_backing(a,&a->base,&bytes,&count);
}
static const MarvelRetainedAnimAsset* marvel_retained_anim_read_paged_locked(MarvelRetainedAnimOwner*o,MarvelCookedBytes key){
 MarvelRetainedAnimAsset*a=row(o,key);return marvel_retained_anim_owns_paged(o,a)?a:NULL;
}
static bool marvel_retained_anim_promote_paged_locked(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,
 MarvelCookedBytes source,uint64_t generation,void*ctx,
 bool(*owns)(void*,const MarvelRetainedAnimAsset*,MarvelCookedBytes,uint64_t),
 void*renderer,uint64_t frame,bool(*completed)(void*,uint64_t)){
 MarvelRetainedAnimAsset*a=row(o,key);
 if(!a||!owns||!completed||!frame||!generation||a->active_views||
    !marvel_retained_anim_owns_paged(o,a)||a->sheet_count>256||
    source.data!=a->source_data.data||source.size!=a->source_data.size||
    generation!=a->source_generation||!owns(ctx,a,source,generation)||
    !completed(renderer,frame)||!hash(source,a->source_sha))return false;
 /* Full exact original/native artifact was verified at first paged load.
  * Reauthenticate missing files immediately before real native loading. */
 uint8_t prior[256],top[256];uint32_t used[256];
 if(!a->base.sheetState||!a->base.sheetUsed)return false;
 for(size_t i=0;i<a->sheet_count;i++){
  prior[i]=a->base.sheetState[i];top[i]=a->base.sheetTop?a->base.sheetTop[i]:0;
  used[i]=a->base.sheetUsed[i];
  if(prior[i]==0){
   void*blob=NULL;const MarvelRetainedAnimSheet*r=a->sheet+i;
   if(!read_native(r->key,r->file_bytes,r->file_sha,&blob))return false;
   free(blob);
  }else if(prior[i]!=1)return false;
 }
 if(a->active_views||!owns(ctx,a,source,generation)||!completed(renderer,frame))return false;
 /* Use the same actual native sheet decoder as anim.c::loadSheet,
  * but don't invoke the stock global eviction callback: another source
  * lifetime's pages are not ours to evict during this promotion. */
 bool loaded=true;
 for(size_t i=0;i<a->sheet_count&&loaded;i++)if(prior[i]==0){
  C3D_Tex*t=(C3D_Tex*)a->base.sheets+i;
  loaded=dataLoadTextureTop(a->sheet[i].key,t,a->base.sheetTop?&a->base.sheetTop[i]:NULL);
  a->base.sheetState[i]=loaded?1:2;
  a->base.sheetUsed[i]=animFrameStamp();
 }
 dataDecodeFinish();
 uint32_t bytes=0;
 if(loaded&&!a->active_views&&owns(ctx,a,source,generation)&&completed(renderer,frame)&&
    marvel_native_anim_backing_live(&a->base,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)&&bytes){
  a->paged=false;return marvel_retained_anim_owns(o,a);
 }
 /* No consumer has seen the new strict view. Retire only previously
  * nonresident attempts; preserve previously resident backing and stamps.
  * A changed concurrent owner/frame is not safe rollback authority. */
 if(a->active_views||!owns(ctx,a,source,generation)||!completed(renderer,frame))return false;
 for(size_t i=0;i<a->sheet_count;i++){
  if(prior[i]==0){
   C3D_Tex*t=(C3D_Tex*)a->base.sheets+i;
   if(t->data)C3D_TexDelete(t);
   memset(t,0,sizeof *t);a->base.sheetState[i]=0;
  }
  a->base.sheetUsed[i]=used[i];if(a->base.sheetTop)a->base.sheetTop[i]=top[i];
 }
 return false;
}
static bool marvel_retained_anim_residency_locked(const MarvelRetainedAnimOwner*o,MarvelRetainedAnimResidency*out){
 if(!o||!out||!o->accepted_manifest||!o->assets)return false;
 MarvelRetainedAnimResidency r={.manifest_assets=o->count};
 for(size_t i=0;i<o->count;i++){
  const MarvelRetainedAnimAsset*a=o->assets+i;uint32_t bytes=0;
  if(!a->live){
   /* A partial native load is not a successful owner census. */
   if(a->parsed.blob||a->base.sheets||a->clip_resources||a->palette_resources||a->active_views)return false;
   continue;
  }
  size_t resident_sheets=a->sheet_count;
  if(a->paged){if(!marvel_retained_anim_owns_paged(o,a)||!paged_backing(a,&a->base,&bytes,&resident_sheets))return false;}
  else if(!marvel_retained_anim_owns(o,a)||!marvel_native_anim_backing_live(&a->base,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)||!bytes)return false;
  for(size_t j=0;j<i;j++){
   const MarvelRetainedAnimAsset*b=o->assets+j;
   /* The master allocations must be independent of other rows. */
   if(b->live&&(a->parsed.blob==b->parsed.blob||a->base.sheets==b->base.sheets))return false;
  }
  if(a->backing.blob_bytes>UINT64_MAX-r.native_blob_bytes||bytes>UINT64_MAX-r.native_texture_bytes||
     a->source_data.size>UINT64_MAX-r.borrowed_source_bytes||resident_sheets>SIZE_MAX-r.live_sheets)return false;
  ++r.live_assets;r.live_sheets+=resident_sheets;
  r.native_blob_bytes+=a->backing.blob_bytes;r.native_texture_bytes+=bytes;r.borrowed_source_bytes+=a->source_data.size;
 }
 *out=r;return true;
}
static const MarvelRetainedAnimAsset* marvel_retained_anim_read_locked(MarvelRetainedAnimOwner*o,MarvelCookedBytes key){
 MarvelRetainedAnimAsset*a=row(o,key);return marvel_retained_anim_owns(o,a)?a:NULL;
}
static int32_t marvel_retained_anim_source_palette_index_locked(const MarvelRetainedAnimAsset*a,MarvelCookedBytes label){
 if(!a||!a->live||(label.size&&!label.data))return -1;
 for(size_t i=0;i<a->source_palette_name_count;i++){
    const char*n=a->source_palette_names[i];
    if(label.size==strlen(n)&&(!label.size||!memcmp(label.data,n,label.size)))return (int32_t)i;
 }
 return -1;
}
static bool release_view_locked(MarvelRetainedAnimView*);
static bool create_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a,int32_t requested,int32_t variant,MarvelRetainedAnimView*out,bool paged){
 if(!out||out->live||(paged?!marvel_retained_anim_owns_paged(o,a):!marvel_retained_anim_owns(o,a))||variant<0||(size_t)variant>=a->variant_count)return false;
 int32_t effective=requested<0||(size_t)requested>=a->source_palette_rows?0:requested;
 MarvelRetainedAnimView v={.asset=a,.requested_source_palette=requested,.effective_source_palette=effective,
   .variant=variant,.resource=a->resource,.lease=a->lease,.parse_generation=a->parse_generation};
 if(!animLoadSheetsShared(&v.native_view,&a->parsed,effective,&a->base))return false;
 MarvelRetainedAnimAsset*m=NULL;
 for(size_t i=0;i<o->count;i++)if(o->assets+i==a){m=o->assets+i;break;}
 if(!m){animFreeSheets(&v.native_view);return false;}
 v.live=true;v.shared_lock=o->shared_lock;v.registered_master=m;v.next_active=m->active_views;*out=v;m->active_views=out;
 if(paged?!marvel_retained_anim_owns_paged_view(o,out):!marvel_retained_anim_owns_view(o,out)){
  (void)release_view_locked(out);return false;
 }
 return true;
}
static bool marvel_retained_anim_create_view_locked(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a,int32_t p,int32_t v,MarvelRetainedAnimView*out){return create_view(o,a,p,v,out,false);}
static bool marvel_retained_anim_create_paged_view_locked(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a,int32_t p,int32_t v,MarvelRetainedAnimView*out){return create_view(o,a,p,v,out,true);}
static bool owns_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimView*v,bool paged){
 if(!v||!v->live||(paged?!marvel_retained_anim_owns_paged(o,v->asset):!marvel_retained_anim_owns(o,v->asset)))return false;
 const MarvelRetainedAnimAsset*a=v->asset;uint32_t bytes;size_t count;
 if(v->registered_master!=a||v->shared_lock!=o->shared_lock)return false;
 bool registered=false;
 for(const MarvelRetainedAnimView*p=a->active_views;p;p=p->next_active)if(p==v){registered=true;break;}
 if(!registered)return false;
 int32_t expected=v->requested_source_palette<0||(size_t)v->requested_source_palette>=a->source_palette_rows?0:v->requested_source_palette;
 return v->effective_source_palette==expected&&v->resource==a->resource&&v->lease==a->lease&&v->parse_generation==a->parse_generation&&
   v->native_view.sharesSheets&&v->native_view.blob==a->parsed.blob&&v->native_view.sheets==a->base.sheets&&
   v->native_view.paletteRow==v->effective_source_palette&&v->variant>=0&&(size_t)v->variant<a->variant_count&&
   (paged?paged_backing(a,&v->native_view,&bytes,&count):
   (marvel_native_anim_backing_live(&v->native_view,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)&&bytes!=0));
}
static bool marvel_retained_anim_owns_view_locked(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimView*v){return owns_view(o,v,false);}
static bool marvel_retained_anim_owns_paged_view_locked(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimView*v){return owns_view(o,v,true);}
static bool marvel_retained_anim_prepare_paged_clip_locked(const MarvelRetainedAnimOwner*o,MarvelRetainedAnimView*v,unsigned clip){
 if(!marvel_retained_anim_owns_paged_view(o,v))return false;
 AnimSet*s=&v->native_view;const MarvelRetainedAnimAsset*a=v->asset;
 if(clip>=s->hdr->animCount||!s->hdr->variantCount)return false;
 const TanmAnim*c=s->anims+clip;
 if(!c->frameCount||c->firstFrame>s->hdr->frameCount||c->frameCount>s->hdr->frameCount-c->firstFrame||
   (size_t)s->hdr->frameCount>SIZE_MAX/s->hdr->variantCount)return false;
 size_t base=(size_t)v->variant*s->hdr->frameCount;bool checked[256]={0};
 for(size_t i=0;i<c->frameCount;i++){
  const TanmFrameImage*f=s->frameImages+base+c->firstFrame+i;
  if(f->pieceFirst==TANM_NONE){if(f->pieceCount)return false;continue;}
  if(f->pieceFirst>s->hdr->pieceCount||f->pieceCount>s->hdr->pieceCount-f->pieceFirst)return false;
  for(size_t j=0;j<f->pieceCount;j++){
   size_t n=s->pieces[f->pieceFirst+j].sheet;
   if(n>=a->sheet_count||n>=256)return false;
   if(!s->sheetState[n]&&!checked[n]){
    void*blob=NULL;const MarvelRetainedAnimSheet*sheet=a->sheet+n;
    if(!read_native(sheet->key,sheet->file_bytes,sheet->file_sha,&blob))return false;
    free(blob);checked[n]=true;
   }
  }
 }
 return animLoadRequiredVariantClip(s,clip,(unsigned)v->variant)&&marvel_retained_anim_owns_paged_view(o,v)&&
    animRequiredVariantClipReady(s,clip,(unsigned)v->variant);
}
static bool marvel_retained_anim_trim_paged_after_frame_locked(MarvelRetainedAnimOwner*o,uint64_t target,void*renderer,uint64_t frame,bool(*owns_frame)(void*,uint64_t)){
 if(!o||!o->accepted_manifest||!frame||!owns_frame||!owns_frame(renderer,frame))return false;
 uint64_t total=0;
 for(size_t i=0;i<o->count;i++){
  MarvelRetainedAnimAsset*a=o->assets+i;uint32_t bytes;size_t count;
  if(!a->live||!a->paged)continue;
  if(!marvel_retained_anim_owns_paged(o,a)||!a->base.sheetUsed||
     !paged_backing(a,&a->base,&bytes,&count)||bytes>UINT64_MAX-total)return false;
  total+=bytes;
 }
 const uint32_t now=animFrameStamp();
 while(total>target){
  MarvelRetainedAnimAsset*master=NULL;size_t index=0;uint32_t age=0;
  for(size_t i=0;i<o->count;i++){
   MarvelRetainedAnimAsset*a=o->assets+i;if(!a->live||!a->paged)continue;
   for(size_t j=0;j<a->sheet_count;j++)if(a->base.sheetState[j]==1){
    const uint32_t old=now-a->base.sheetUsed[j];
    if(!master||old>age){master=a;index=j;age=old;}
   }
  }
  if(!master||!owns_frame(renderer,frame))return false;
  C3D_Tex*t=(C3D_Tex*)master->base.sheets+index;uint64_t n=master->expected_sheets[index].decoded_bytes;
  if(!n||n>total||!t->data)return false;
  C3D_TexDelete(t);memset(t,0,sizeof *t);master->base.sheetState[index]=0;
  if(master->base.sheetTop)master->base.sheetTop[index]=255;
  total-=n;
 }
 return true;
}
static bool release_view_locked(MarvelRetainedAnimView*v){
 if(!v||!v->live||!v->registered_master||v->registered_master!=v->asset||
   v->shared_lock!=v->registered_master->shared_lock)return false;
 MarvelRetainedAnimAsset*m=v->registered_master;
 MarvelRetainedAnimView**p=&m->active_views;
 while(*p&&*p!=v)p=&(*p)->next_active;
 if(*p!=v)return false;
 *p=v->next_active;
 if(v->native_view.sheets)animFreeSheets(&v->native_view);
 memset(v,0,sizeof *v);return true;
}
static bool marvel_retained_anim_unload_retired_locked(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,void*ctx,bool(*owns_retirement)(void*,const MarvelRetainedAnimAsset*)){
 MarvelRetainedAnimAsset*a=row(o,key);
 if(!owns_retirement||!a||!(a->paged?marvel_retained_anim_owns_paged(o,a):marvel_retained_anim_owns(o,a))||a->active_views||!owns_retirement(ctx,a))return false;
 if(a->active_views||!(a->paged?marvel_retained_anim_owns_paged(o,a):marvel_retained_anim_owns(o,a)))return false;
 animFreeSheets(&a->base);animDataFree(&a->parsed);
 memset(&a->base,0,sizeof a->base);memset(&a->parsed,0,sizeof a->parsed);
 free(a->clip_resources);free(a->palette_resources);a->clip_resources=a->palette_resources=NULL;
 a->source_data=(MarvelCookedBytes){0};a->source_generation=a->source_artifact=a->native_artifact=0;
 a->resource=a->lease=a->parse_generation=0;a->live=a->paged=false;
 return true;
}

static unsigned char lower(unsigned char c){return c>='A'&&c<='Z'?(unsigned char)(c+'a'-'A'):c;}
static bool marvel_retained_anim_clip_locked(const MarvelRetainedAnimAsset*a,MarvelCookedBytes key,int32_t*ordinal,uint64_t*resource){
 if(!a||!a->live||!a->clip_resources||!key.data||!key.size||key.size>=256||!ordinal||!resource)return false;
 char name[256];memcpy(name,key.data,key.size);name[key.size]=0;
 if(memchr(name,0,key.size))return false;
 int32_t found=-1;
 for(size_t i=0;i<a->base.hdr->animCount;i++){
  const char*n=animString(&a->base,a->base.anims[i].name);if(strlen(n)!=key.size)continue;
  bool match=true;for(size_t j=0;j<key.size;j++)if(key.data[j]>=128||lower(key.data[j])!=lower((unsigned char)n[j])){match=false;break;}
  if(match){if(found>=0)return false;found=(int32_t)i;}
 }
 if(found<0||animFind(&a->base,name)!=found||!a->clip_resources[found])return false;
 *ordinal=found;*resource=a->clip_resources[found];return true;
}
static bool marvel_retained_anim_palette_locked(const MarvelRetainedAnimAsset*a,MarvelCookedBytes key,int32_t*raw,int32_t*effective,uint64_t*resource){
 if(!a||!a->live||!a->palette_resources||!a->source_palette_rows||!raw||!effective||!resource)return false;
 int32_t i=marvel_retained_anim_source_palette_index(a,key);
 if(i<0||!a->palette_resources[i])return false;
 *raw=i;*effective=(size_t)i>=a->source_palette_rows?0:i;*resource=a->palette_resources[i];return true;
}

/* Source owner lock is fixed for master lifetime. Operations that return
 * borrowed pointers do not extend resource lifetime; existing actual
 * source/global/context ownership and tracked view requirements remain. */
bool marvel_retained_anim_bind_shared_lock(MarvelRetainedAnimOwner*o,const MarvelRetainedAnimSharedLock*l){
 if(!o||!o->accepted_manifest||!o->assets||o->shared_lock||!l||!l->begin||!l->end)return false;
 for(size_t i=0;i<o->count;i++)if(o->assets[i].live||o->assets[i].active_views||o->assets[i].shared_lock)return false;
 o->shared_lock=l;for(size_t i=0;i<o->count;i++)o->assets[i].shared_lock=l;return true;
}
static bool begin_shared(const MarvelRetainedAnimSharedLock*l){return !l||l->begin(l->ctx);}
static bool end_shared(const MarvelRetainedAnimSharedLock*l){return !l||l->end(l->ctx);}
bool marvel_retained_anim_release_view_checked(MarvelRetainedAnimView*v){
 if(!v||!v->live)return false;
 const MarvelRetainedAnimSharedLock*l=v->shared_lock;
 if(!begin_shared(l))return false;
 bool ok=release_view_locked(v);return end_shared(l)&&ok;
}
void marvel_retained_anim_release_view(MarvelRetainedAnimView*v){(void)marvel_retained_anim_release_view_checked(v);}

bool marvel_retained_anim_release_unloaded(MarvelRetainedAnimOwner*o){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_release_unloaded_locked(o);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_owner_release_checked(MarvelRetainedAnimOwner*o){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_owner_release_checked_locked(o);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_load(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,MarvelCookedBytes source,uint64_t generation){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_load_locked(o,key,source,generation);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_load_paged(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,MarvelCookedBytes source,uint64_t generation){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_load_paged_locked(o,key,source,generation);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_owns(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_owns_locked(o,a);
 return end_shared(l)?result:false;
}

const AnimSet* marvel_retained_anim_resolve_native_exact(const MarvelRetainedAnimOwner*o,const char*k,const void*b,size_t extent){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return NULL;
 const AnimSet* result=marvel_retained_anim_resolve_native_exact_locked(o,k,b,extent);
 return end_shared(l)?result:NULL;
}

bool marvel_retained_anim_owns_paged(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_owns_paged_locked(o,a);
 return end_shared(l)?result:false;
}

const MarvelRetainedAnimAsset* marvel_retained_anim_read_paged(MarvelRetainedAnimOwner*o,MarvelCookedBytes key){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return NULL;
 const MarvelRetainedAnimAsset* result=marvel_retained_anim_read_paged_locked(o,key);
 return end_shared(l)?result:NULL;
}

bool marvel_retained_anim_promote_paged(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,MarvelCookedBytes source,uint64_t generation,void*ctx,bool(*owns)(void*,const MarvelRetainedAnimAsset*,MarvelCookedBytes,uint64_t),void*renderer,uint64_t frame,bool(*completed)(void*,uint64_t)){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_promote_paged_locked(o,key,source,generation,ctx,owns,renderer,frame,completed);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_residency(const MarvelRetainedAnimOwner*o,MarvelRetainedAnimResidency*out){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_residency_locked(o,out);
 return end_shared(l)?result:false;
}

const MarvelRetainedAnimAsset* marvel_retained_anim_read(MarvelRetainedAnimOwner*o,MarvelCookedBytes key){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return NULL;
 const MarvelRetainedAnimAsset* result=marvel_retained_anim_read_locked(o,key);
 return end_shared(l)?result:NULL;
}

int32_t marvel_retained_anim_source_palette_index(const MarvelRetainedAnimAsset*a,MarvelCookedBytes label){
 const MarvelRetainedAnimSharedLock*l=a?a->shared_lock:NULL;
 if(!begin_shared(l))return -1;
 int32_t result=marvel_retained_anim_source_palette_index_locked(a,label);
 return end_shared(l)?result:-1;
}

bool marvel_retained_anim_create_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a,int32_t p,int32_t v,MarvelRetainedAnimView*out){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_create_view_locked(o,a,p,v,out);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_create_paged_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a,int32_t p,int32_t v,MarvelRetainedAnimView*out){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_create_paged_view_locked(o,a,p,v,out);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_owns_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimView*v){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_owns_view_locked(o,v);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_owns_paged_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimView*v){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_owns_paged_view_locked(o,v);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_prepare_paged_clip(const MarvelRetainedAnimOwner*o,MarvelRetainedAnimView*v,unsigned clip){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_prepare_paged_clip_locked(o,v,clip);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_trim_paged_after_frame(MarvelRetainedAnimOwner*o,uint64_t target,void*renderer,uint64_t frame,bool(*owns_frame)(void*,uint64_t)){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_trim_paged_after_frame_locked(o,target,renderer,frame,owns_frame);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_unload_retired(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,void*ctx,bool(*owns_retirement)(void*,const MarvelRetainedAnimAsset*)){
 const MarvelRetainedAnimSharedLock*l=o?o->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_unload_retired_locked(o,key,ctx,owns_retirement);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_clip(const MarvelRetainedAnimAsset*a,MarvelCookedBytes key,int32_t*ordinal,uint64_t*resource){
 const MarvelRetainedAnimSharedLock*l=a?a->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_clip_locked(a,key,ordinal,resource);
 return end_shared(l)?result:false;
}

bool marvel_retained_anim_palette(const MarvelRetainedAnimAsset*a,MarvelCookedBytes key,int32_t*raw,int32_t*effective,uint64_t*resource){
 const MarvelRetainedAnimSharedLock*l=a?a->shared_lock:NULL;
 if(!begin_shared(l))return false;
 bool result=marvel_retained_anim_palette_locked(a,key,raw,effective,resource);
 return end_shared(l)?result:false;
}
