#include "marvel_particle_assets.h"
#include "marvel_source_sha256.h"
#include "anim.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static bool bytes(MarvelCookedReader*r,void*out,size_t n){MarvelCookedBytes b;if(!marvel_cooked_read_bytes(r,n,&b))return false;memcpy(out,b.data,n);return true;}
static bool number(MarvelCookedReader*r,uint32_t*out){uint8_t b[4];if(!bytes(r,b,4))return false;*out=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;return true;}
static bool txt(MarvelCookedReader*r,char*out){uint32_t n;if(!number(r,&n)||!n||n>=256||!bytes(r,out,n)||memchr(out,0,n))return false;out[n]=0;return true;}
static bool norm(MarvelCookedBytes a,const char*b){
 if(!a.data||a.size!=strlen(b))return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(uint8_t)b[i])return false;
 return true;
}
static bool hash(MarvelCookedBytes a,const uint8_t want[32]){uint8_t h[32];if(!a.data||!a.size)return false;marvel_source_sha256(a.data,a.size,h);return !memcmp(h,want,32);}
static MarvelParticleAssetRow*row(MarvelParticleAssets*o,MarvelCookedBytes k){
 if(!o||!o->receipt_read)return NULL;
 for(size_t i=0;i<3;i++)if(norm(k,o->rows[i].source_key))return o->rows+i;
 return NULL;
}
bool marvel_particle_assets_read_receipt(MarvelParticleAssets*o,MarvelCookedBytes receipt){
 if(!o||o->receipt_read)return false;
 MarvelCookedReader r={.bytes=receipt};uint8_t magic[4];uint32_t v,n;
 if(!bytes(&r,magic,4)||memcmp(magic,"MPAB",4)||!number(&r,&v)||v!=1||!number(&r,&n)||n!=3)goto fail;
 static const char*keys[]={"Animations/Particles/CarDebris/CarDebris","Animations/Particles/Garbage/Garbage","Animations/Particles/BrickDebris/BrickDebris"};
 for(size_t i=0;i<3;i++){
  MarvelParticleAssetRow*a=&o->rows[i];uint32_t extent,sheets;
  if(!txt(&r,a->source_key)||strcmp(a->source_key,keys[i])||!bytes(&r,a->source_sha,32)||
     !txt(&r,a->native_key)||!bytes(&r,a->native_sha,32)||!number(&r,&extent)||!extent||
     !number(&r,&sheets)||!sheets||sheets>16)goto fail;
  char key[256];int len=snprintf(key,sizeof key,"anim/%s.anm",a->source_key);
  if(len<0||(size_t)len>=sizeof key||strcmp(key,a->native_key))goto fail;
  a->backing=(MarvelNativeAnimBackingExpected){a->native_key,extent,a->sheets,sheets};
  for(size_t j=0;j<sheets;j++){
   uint32_t file,w,h,f,decoded;
   if(!txt(&r,a->sheet_keys[j])||!bytes(&r,a->sheet_sha[j],32)||!number(&r,&file)||!file||
      !number(&r,&w)||!w||!number(&r,&h)||!h||!number(&r,&f)||!number(&r,&decoded)||!decoded)goto fail;
   a->sheet_file_bytes[j]=file;a->sheets[j]=(MarvelNativeAnimSheetExpected){a->sheet_keys[j],w,h,f,decoded};
  }
 }
 if(r.at!=receipt.size)goto fail;
 o->receipt_read=true;return true;
fail:memset(o,0,sizeof *o);return false;
}
static bool read_native(const char*k,size_t expected,const uint8_t want[32],void**out){
 size_t n=0;void*p=dataReadFile(k,&n);
 if(!p||n!=expected||!hash((MarvelCookedBytes){p,n},want)){free(p);return false;}
 *out=p;return true;
}
bool marvel_particle_assets_load(MarvelParticleAssets*o,MarvelCookedBytes k,MarvelCookedBytes source){
 MarvelParticleAssetRow*a=row(o,k);
 if(!a||a->live||!hash(source,a->source_sha))return false;
 void*b=NULL;if(!read_native(a->native_key,a->backing.blob_bytes,a->native_sha,&b))return false;
 if(!animDataParse(&a->parsed,b,a->backing.blob_bytes))return false;
 if(!a->parsed.marvelClipMeta||a->parsed.hdr->sheetCount!=a->backing.sheet_count)goto fail;
 for(size_t i=0;i<a->backing.sheet_count;i++){
    const char*key=animString(&a->parsed,a->parsed.sheetNames[i]);void*sheet=NULL;
    if(strcmp(key,a->sheet_keys[i])||!read_native(key,a->sheet_file_bytes[i],a->sheet_sha[i],&sheet))goto fail;
    free(sheet);
 }
 if(!animLoadSheets(&a->view,&a->parsed,0)||!animLoadAllSheets(&a->view))goto fail_view;
 dataDecodeFinish();
 uint32_t bytes;
 if(!marvel_native_anim_backing_live(&a->view,a->backing.blob_bytes,a->native_key,&a->backing,&bytes)||!bytes||
    o->next_identity>UINT64_MAX-3)goto fail_view;
 a->actual_source=source;a->resource=++o->next_identity;a->lease=++o->next_identity;a->generation=++o->next_identity;a->live=true;return true;
fail_view:if(a->view.sheets)animFreeSheets(&a->view);memset(&a->view,0,sizeof a->view);
fail:animDataFree(&a->parsed);return false;
}
bool marvel_particle_assets_read(MarvelParticleAssets*o,MarvelCookedBytes k,MarvelParticleNativeResource*out){
 MarvelParticleAssetRow*a=row(o,k);
 if(!a||!out||!a->live)return false;
 MarvelParticleNativeResource r={&a->view,a->native_key,&a->backing,a->backing.blob_bytes,a->resource,a->lease,a->generation};
 if(!marvel_particle_assets_owns(o,k,&r))return false;
 *out=r;return true;
}
bool marvel_particle_assets_owns(MarvelParticleAssets*o,MarvelCookedBytes k,const MarvelParticleNativeResource*r){
 MarvelParticleAssetRow*a=row(o,k);uint32_t bytes;
 return a&&r&&a->live&&r->view==&a->view&&r->native_key==a->native_key&&r->backing==&a->backing&&
    r->blob_bytes==a->backing.blob_bytes&&r->resource==a->resource&&r->lease==a->lease&&r->generation==a->generation&&
    hash(a->actual_source,a->source_sha)&&hash((MarvelCookedBytes){a->parsed.blob,a->backing.blob_bytes},a->native_sha)&&
    marvel_native_anim_backing_live(r->view,r->blob_bytes,r->native_key,r->backing,&bytes)&&bytes!=0;
}
void marvel_particle_assets_release(MarvelParticleAssets*o){
 if(!o)return;
 for(size_t i=0;i<3;i++){if(o->rows[i].view.sheets)animFreeSheets(&o->rows[i].view);if(o->rows[i].parsed.blob)animDataFree(&o->rows[i].parsed);}
 memset(o,0,sizeof *o);
}
