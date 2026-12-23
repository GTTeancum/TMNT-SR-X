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
bool marvel_retained_anim_release_unloaded(MarvelRetainedAnimOwner*o){
 if(!o)return false;
 for(size_t i=0;i<o->count;i++)if(o->assets[i].live||o->assets[i].parsed.blob||o->assets[i].base.sheets)return false;
 release_receipt(o);return true;
}
void marvel_retained_anim_owner_release(MarvelRetainedAnimOwner*o){
 if(!o)return;
 for(size_t i=0;i<o->count;i++){
  MarvelRetainedAnimAsset*a=o->assets+i;
  if(a->base.sheets)animFreeSheets(&a->base);
  if(a->parsed.blob)animDataFree(&a->parsed);
 }
 release_receipt(o);
}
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
      if(!path_safe(s->key)||strncmp(s->key,a->native_key,nk-4)||!bytes(&r,s->file_sha,32)||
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
bool marvel_retained_anim_load(MarvelRetainedAnimOwner*o,MarvelCookedBytes key,
 MarvelCookedBytes source,uint64_t generation){
 MarvelRetainedAnimAsset*a=row(o,key);
 if(!a||a->live||!generation||!hash(source,a->source_sha))return false;
 void*b=NULL;if(!read_native(a->native_key,a->backing.blob_bytes,a->native_sha,&b))return false;
 if(!animDataParse(&a->parsed,b,a->backing.blob_bytes))return false;
 if(a->parsed.hdr->sheetCount!=a->sheet_count||a->parsed.hdr->paletteRows!=a->source_palette_rows||
    a->parsed.hdr->variantCount!=a->variant_count)goto fail;
 for(size_t i=0;i<a->sheet_count;i++){
    const char*key2=animString(&a->parsed,a->parsed.sheetNames[i]);void*sheet=NULL;
    if(strcmp(key2,a->sheet[i].key)||!read_native(key2,a->sheet[i].file_bytes,a->sheet[i].file_sha,&sheet))goto fail;
    free(sheet);
 }
 if(!animLoadSheets(&a->base,&a->parsed,0)||!animLoadAllSheets(&a->base))goto fail_view;
 dataDecodeFinish();
 uint32_t bytes;
 if(!marvel_native_anim_backing_live(&a->base,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)||!bytes||
   o->next_identity>UINT64_MAX-5-a->parsed.hdr->animCount-a->source_palette_name_count)goto fail_view;
 a->clip_resources=calloc(a->parsed.hdr->animCount,sizeof(uint64_t));
 a->palette_resources=calloc(a->source_palette_name_count?a->source_palette_name_count:1,sizeof(uint64_t));
 if(!a->clip_resources||!a->palette_resources)goto fail_view;
 a->source_data=source;a->source_generation=generation;a->source_artifact=++o->next_identity;
 a->native_artifact=++o->next_identity;a->resource=++o->next_identity;a->lease=++o->next_identity;a->parse_generation=++o->next_identity;
 for(size_t i=0;i<a->parsed.hdr->animCount;i++)a->clip_resources[i]=++o->next_identity;
 for(size_t i=0;i<a->source_palette_name_count;i++)a->palette_resources[i]=++o->next_identity;
 a->live=true;return true;
fail_view:free(a->clip_resources);free(a->palette_resources);a->clip_resources=a->palette_resources=NULL;
 if(a->base.sheets)animFreeSheets(&a->base);
 memset(&a->base,0,sizeof a->base);
fail:animDataFree(&a->parsed);return false;
}
bool marvel_retained_anim_owns(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a){
 if(!o||!o->accepted_manifest||!a)return false;
 bool member=false;
 for(size_t i=0;i<o->count;i++)if(o->assets+i==a){member=true;break;}
 uint32_t bytes;
 return member&&a->live&&a->source_generation&&a->source_artifact&&a->native_artifact&&a->resource&&a->lease&&a->parse_generation&&
    a->source_data.data&&a->source_data.size&&a->base.blob==a->parsed.blob&&a->clip_resources&&a->palette_resources&&
    marvel_native_anim_backing_live(&a->base,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)&&bytes!=0;
}
bool marvel_retained_anim_residency(const MarvelRetainedAnimOwner*o,MarvelRetainedAnimResidency*out){
 if(!o||!out||!o->accepted_manifest||!o->assets)return false;
 MarvelRetainedAnimResidency r={.manifest_assets=o->count};
 for(size_t i=0;i<o->count;i++){
  const MarvelRetainedAnimAsset*a=o->assets+i;uint32_t bytes=0;
  if(!a->live){
   /* A partial native load is not a successful owner census. */
   if(a->parsed.blob||a->base.sheets||a->clip_resources||a->palette_resources)return false;
   continue;
  }
  if(!marvel_retained_anim_owns(o,a)||
     !marvel_native_anim_backing_live(&a->base,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)||!bytes)return false;
  for(size_t j=0;j<i;j++){
   const MarvelRetainedAnimAsset*b=o->assets+j;
   /* The master allocations must be independent of other rows. */
   if(b->live&&(a->parsed.blob==b->parsed.blob||a->base.sheets==b->base.sheets))return false;
  }
  if(a->backing.blob_bytes>UINT64_MAX-r.native_blob_bytes||bytes>UINT64_MAX-r.native_texture_bytes||
     a->source_data.size>UINT64_MAX-r.borrowed_source_bytes||a->sheet_count>SIZE_MAX-r.live_sheets)return false;
  ++r.live_assets;r.live_sheets+=a->sheet_count;
  r.native_blob_bytes+=a->backing.blob_bytes;r.native_texture_bytes+=bytes;r.borrowed_source_bytes+=a->source_data.size;
 }
 *out=r;return true;
}
const MarvelRetainedAnimAsset*marvel_retained_anim_read(MarvelRetainedAnimOwner*o,MarvelCookedBytes key){
 MarvelRetainedAnimAsset*a=row(o,key);return marvel_retained_anim_owns(o,a)?a:NULL;
}
int32_t marvel_retained_anim_source_palette_index(const MarvelRetainedAnimAsset*a,MarvelCookedBytes label){
 if(!a||!a->live||(label.size&&!label.data))return -1;
 for(size_t i=0;i<a->source_palette_name_count;i++){
    const char*n=a->source_palette_names[i];
    if(label.size==strlen(n)&&(!label.size||!memcmp(label.data,n,label.size)))return (int32_t)i;
 }
 return -1;
}
bool marvel_retained_anim_create_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimAsset*a,
 int32_t requested,int32_t variant,MarvelRetainedAnimView*out){
 if(!out||out->live||!marvel_retained_anim_owns(o,a)||variant<0||(size_t)variant>=a->variant_count)return false;
 int32_t effective=requested<0||(size_t)requested>=a->source_palette_rows?0:requested;
 MarvelRetainedAnimView v={.asset=a,.requested_source_palette=requested,.effective_source_palette=effective,
   .variant=variant,.resource=a->resource,.lease=a->lease,.parse_generation=a->parse_generation};
 if(!animLoadSheetsShared(&v.native_view,&a->parsed,effective,&a->base))return false;
 v.live=true;*out=v;
 if(!marvel_retained_anim_owns_view(o,out)){marvel_retained_anim_release_view(out);return false;}
 return true;
}
bool marvel_retained_anim_owns_view(const MarvelRetainedAnimOwner*o,const MarvelRetainedAnimView*v){
 if(!v||!v->live||!marvel_retained_anim_owns(o,v->asset))return false;
 const MarvelRetainedAnimAsset*a=v->asset;uint32_t bytes;
 int32_t expected=v->requested_source_palette<0||(size_t)v->requested_source_palette>=a->source_palette_rows?0:v->requested_source_palette;
 return v->effective_source_palette==expected&&v->resource==a->resource&&v->lease==a->lease&&v->parse_generation==a->parse_generation&&
   v->native_view.sharesSheets&&v->native_view.blob==a->parsed.blob&&v->native_view.sheets==a->base.sheets&&
   v->native_view.paletteRow==v->effective_source_palette&&v->variant>=0&&(size_t)v->variant<a->variant_count&&
   marvel_native_anim_backing_live(&v->native_view,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)&&bytes!=0;
}
void marvel_retained_anim_release_view(MarvelRetainedAnimView*v){
 if(!v)return;
 if(v->native_view.sheets)animFreeSheets(&v->native_view);
 memset(v,0,sizeof *v);
}

static unsigned char lower(unsigned char c){return c>='A'&&c<='Z'?(unsigned char)(c+'a'-'A'):c;}
bool marvel_retained_anim_clip(const MarvelRetainedAnimAsset*a,MarvelCookedBytes key,int32_t*ordinal,uint64_t*resource){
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
bool marvel_retained_anim_palette(const MarvelRetainedAnimAsset*a,MarvelCookedBytes key,int32_t*raw,int32_t*effective,uint64_t*resource){
 if(!a||!a->live||!a->palette_resources||!a->source_palette_rows||!raw||!effective||!resource)return false;
 int32_t i=marvel_retained_anim_source_palette_index(a,key);
 if(i<0||!a->palette_resources[i])return false;
 *raw=i;*effective=(size_t)i>=a->source_palette_rows?0:i;*resource=a->palette_resources[i];return true;
}
