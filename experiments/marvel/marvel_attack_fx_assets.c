#include "marvel_attack_fx_assets.h"
#include "marvel_source_sha256.h"
#include "anim.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static bool bytes(MarvelCookedReader*r,void*out,size_t n){
 MarvelCookedBytes x;if(!marvel_cooked_read_bytes(r,n,&x))return false;
 memcpy(out,x.data,n);return true;
}
static bool read_u32(MarvelCookedReader*r,uint32_t*out){
 uint8_t b[4];if(!bytes(r,b,4))return false;
 *out=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;return true;
}
static bool txt(MarvelCookedReader*r,char out[256]){
 uint32_t n;if(!read_u32(r,&n)||!n||n>=256||!bytes(r,out,n)||memchr(out,0,n))return false;
 out[n]=0;return true;
}
static bool key_eq(MarvelCookedBytes b,const char*s){return b.data&&b.size==strlen(s)&&!memcmp(b.data,s,b.size);}
static bool hash(MarvelCookedBytes x,const uint8_t expected[32]){
 if(!x.data||!x.size)return false;
 uint8_t digest[32];marvel_source_sha256(x.data,x.size,digest);return !memcmp(digest,expected,32);
}
static MarvelAttackFXAsset *row(MarvelAttackFXAssets*o,MarvelCookedBytes key){
 if(!o||!o->receipt_read)return NULL;
 for(size_t i=0;i<o->receipt_count;i++)if(key_eq(key,o->rows[i].receipt.actor_key))return o->rows+i;
 return NULL;
}
bool marvel_attack_fx_assets_read_receipt(MarvelAttackFXAssets*o,MarvelCookedBytes receipt){
 if(!o||o->receipt_read)return false;
 MarvelCookedReader r={.bytes=receipt};uint8_t magic[4];uint32_t version,n;
 if(!bytes(&r,magic,4)||memcmp(magic,"MFXB",4)||!read_u32(&r,&version)||version!=1||
    !read_u32(&r,&n)||(n!=MARVEL_ATTACK_FX_EAGER_COUNT&&n!=MARVEL_ATTACK_FX_ASSET_COUNT))goto fail;
 static const char*keys[]={"FX\\SlowFX","FX\\Webbed","FX\\CosmicHold","FX\\HealthRegen"};
 for(size_t i=0;i<n;i++){
   MarvelAttackFXReceipt*a=&o->rows[i].receipt;uint32_t size,sheets;
   if(!txt(&r,a->actor_key)||strcmp(a->actor_key,keys[i])||!bytes(&r,a->source_actor_sha,32)||
      !txt(&r,a->source_animator_key)||!bytes(&r,a->source_animator_sha,32)||
      !txt(&r,a->native_key)||!bytes(&r,a->native_sha,32)||
      !read_u32(&r,&size)||!size||!read_u32(&r,&sheets)||!sheets||sheets>MARVEL_ATTACK_FX_MAX_SHEETS)goto fail;
   char canonical[256];int wrote=snprintf(canonical,sizeof canonical,"anim/%s.anm",a->source_animator_key);
   if(wrote<0||(size_t)wrote>=sizeof canonical||strcmp(canonical,a->native_key))goto fail;
   a->backing=(MarvelNativeAnimBackingExpected){a->native_key,size,a->sheets,sheets};
   for(size_t j=0;j<sheets;j++){
      uint32_t file,w,h,f,decoded;MarvelNativeAnimSheetExpected*s=&a->sheets[j];
      if(!txt(&r,a->sheet_keys[j])||!bytes(&r,a->sheet_sha[j],32)||!read_u32(&r,&file)||!file||
         !read_u32(&r,&w)||!w||!read_u32(&r,&h)||!h||!read_u32(&r,&f)||!read_u32(&r,&decoded)||!decoded)goto fail;
      a->sheet_file_bytes[j]=file;*s=(MarvelNativeAnimSheetExpected){a->sheet_keys[j],w,h,f,decoded};
   }
 }
 if(r.at!=receipt.size)goto fail;
 o->receipt_count=n;o->receipt_read=true;return true;
fail:memset(o,0,sizeof *o);return false;
}
static bool normalized(MarvelCookedBytes b,const char*s){
 if(!b.data||b.size!=strlen(s))return false;
 for(size_t i=0;i<b.size;i++)if((b.data[i]=='\\'?'/':b.data[i])!=(uint8_t)s[i])return false;
 return true;
}
static bool source_immutable(const MarvelAttackFXImmutableSourceOps*ops,const MarvelAttackFXAsset*a,MarvelCookedBytes actor,MarvelCookedBytes anim,uint64_t gen){
 if(!ops||!ops->owns_immutable_decoded)return false;
 char key[272];int n=snprintf(key,sizeof key,"Actor2d\\%s",a->receipt.actor_key);
 if(n<0||(size_t)n>=sizeof key)return false;
 return ops->owns_immutable_decoded(ops->ctx,key,actor,gen)&&
   ops->owns_immutable_decoded(ops->ctx,a->receipt.source_animator_key,anim,gen);
}
bool marvel_attack_fx_assets_bind_immutable_source(MarvelAttackFXAssets*o,const MarvelAttackFXImmutableSourceOps*ops){
 if(!o||!o->receipt_read||o->immutable_source||!ops||!ops->owns_immutable_decoded)return false;
 for(size_t i=0;i<o->receipt_count;i++){
  const MarvelAttackFXAsset*a=o->rows+i;if(!a->source_exact)continue;
  if(!source_immutable(ops,a,a->source.source,a->source_animator,a->source_generation)||
     !hash(a->source.source,a->receipt.source_actor_sha)||!hash(a->source_animator,a->receipt.source_animator_sha))return false;
  if(a->native_live&&(!a->sealed_native_blob||a->parsed.blob!=a->sealed_native_blob||a->view.blob!=a->sealed_native_blob||
     a->sealed_native_extent!=a->receipt.backing.blob_bytes||a->sealed_parse_generation!=a->parse_generation||
     !hash((MarvelCookedBytes){a->sealed_native_blob,a->sealed_native_extent},a->receipt.native_sha)))return false;
 }
 o->immutable_source=ops;return true;
}
bool marvel_attack_fx_assets_register_source(MarvelAttackFXAssets*o,MarvelCookedBytes key,
     MarvelCookedBytes actor,MarvelCookedBytes animator,uint64_t source_generation){
 MarvelAttackFXAsset*a=row(o,key);
 if(!a||a->source_exact||!source_generation||!hash(actor,a->receipt.source_actor_sha)||
    !hash(animator,a->receipt.source_animator_sha)||
    (o->immutable_source&&!source_immutable(o->immutable_source,a,actor,animator,source_generation)))return false;
 MarvelStage01AttackFXInput source;
 if(!marvel_stage01_attack_fx_input_read(actor,key,&source)||
    !normalized(source.animator_key,a->receipt.source_animator_key))return false;
 /* Keep exact borrowed content bytes and source key immutable; original
  * typed AnimationData converter accepted full source Animator2dData. */
 a->source=source;a->source_animator=animator;a->source_generation=source_generation;a->source_exact=true;return true;
}
static bool read_exact_file(const char*key,size_t expected,const uint8_t want[32],void**out){
 size_t n=0;void*b=dataReadFile(key,&n);
 if(!b||n!=expected||!hash((MarvelCookedBytes){b,n},want)){free(b);return false;}
 *out=b;return true;
}
bool marvel_attack_fx_assets_load_native(MarvelAttackFXAssets*o,MarvelCookedBytes key){
 MarvelAttackFXAsset*a=row(o,key);
 if(!a||!a->source_exact||a->native_live||!hash(a->source.source,a->receipt.source_actor_sha)||
    !hash(a->source_animator,a->receipt.source_animator_sha))return false;
 void*blob=NULL;
 if(!read_exact_file(a->receipt.native_key,a->receipt.backing.blob_bytes,a->receipt.native_sha,&blob))return false;
 if(!animDataParse(&a->parsed,blob,a->receipt.backing.blob_bytes))return false;
 if(!a->parsed.marvelClipMeta||a->parsed.hdr->sheetCount!=a->receipt.backing.sheet_count)goto fail;
 for(size_t i=0;i<a->receipt.backing.sheet_count;i++){
   const char*actual=animString(&a->parsed,a->parsed.sheetNames[i]);void*sheet=NULL;
   if(strcmp(actual,a->receipt.sheet_keys[i])||
      !read_exact_file(actual,a->receipt.sheet_file_bytes[i],a->receipt.sheet_sha[i],&sheet))goto fail;
   free(sheet);
 }
 if(!animLoadSheets(&a->view,&a->parsed,0)||!animLoadAllSheets(&a->view))goto fail_view;
 dataDecodeFinish();
 uint32_t pixels;
 if(!marvel_native_anim_backing_live(&a->view,a->receipt.backing.blob_bytes,a->receipt.native_key,
      &a->receipt.backing,&pixels)||!pixels)goto fail_view;
 if(o->next_identity>UINT64_MAX-3)goto fail_view;
 a->resource_id=++o->next_identity;a->lease=++o->next_identity;a->parse_generation=++o->next_identity;
 a->sealed_native_blob=a->parsed.blob;a->sealed_native_extent=a->receipt.backing.blob_bytes;a->sealed_parse_generation=a->parse_generation;
 a->native_live=true;return true;
fail_view:if(a->view.sheets)animFreeSheets(&a->view);memset(&a->view,0,sizeof a->view);
fail:animDataFree(&a->parsed);return false;
}
bool marvel_attack_fx_assets_read_resource(MarvelAttackFXAssets*o,MarvelCookedBytes key,MarvelStage01AttackFXPoolResource*out){
 MarvelAttackFXAsset*a=row(o,key);
 if(!out||!a||!a->native_live)return false;
 MarvelStage01AttackFXPoolResource v={.input=&a->source,.native_anim=&a->view,.actual_native_key=a->receipt.native_key,
     .expected_backing=&a->receipt.backing,.actual_blob_bytes=a->receipt.backing.blob_bytes,
     .source_owner=a->source_generation,.resource=a->resource_id,.retained_lease=a->lease,.parse_generation=a->parse_generation};
 if(!marvel_attack_fx_assets_owns_resource(o,&v))return false;
 *out=v;return true;
}
bool marvel_attack_fx_assets_owns_resource(MarvelAttackFXAssets*o,const MarvelStage01AttackFXPoolResource*v){
 if(!o||!v||!o->receipt_read)return false;
 for(size_t i=0;i<o->receipt_count;i++){
    MarvelAttackFXAsset*a=o->rows+i;uint32_t pixels;
    if(&a->source!=v->input)continue;
    return a->native_live&&a->source_exact&&v->native_anim==&a->view&&
      v->actual_native_key==a->receipt.native_key&&v->expected_backing==&a->receipt.backing&&
      v->actual_blob_bytes==a->receipt.backing.blob_bytes&&v->source_owner==a->source_generation&&
      v->resource==a->resource_id&&v->retained_lease==a->lease&&v->parse_generation==a->parse_generation&&
      (o->immutable_source?
       (source_immutable(o->immutable_source,a,a->source.source,a->source_animator,a->source_generation)&&
        a->sealed_native_blob&&a->parsed.blob==a->sealed_native_blob&&a->view.blob==a->sealed_native_blob&&
        a->sealed_native_extent==a->receipt.backing.blob_bytes&&a->sealed_parse_generation==a->parse_generation):
       (hash(a->source.source,a->receipt.source_actor_sha)&&hash(a->source_animator,a->receipt.source_animator_sha)&&
        hash((MarvelCookedBytes){a->parsed.blob,a->receipt.backing.blob_bytes},a->receipt.native_sha)))&&
      marvel_native_anim_backing_live(&a->view,v->actual_blob_bytes,v->actual_native_key,v->expected_backing,&pixels)&&pixels!=0;
 }
 return false;
}
void marvel_attack_fx_assets_release(MarvelAttackFXAssets*o){
 if(!o)return;
 for(size_t i=0;i<MARVEL_ATTACK_FX_ASSET_COUNT;i++){
   MarvelAttackFXAsset*a=o->rows+i;
   if(a->view.sheets)animFreeSheets(&a->view);
   if(a->parsed.blob)animDataFree(&a->parsed);
 }
 memset(o,0,sizeof *o);
}
