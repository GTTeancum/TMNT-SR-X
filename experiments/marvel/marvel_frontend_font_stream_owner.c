#include "marvel_frontend_font_stream_owner.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern FILE *tmnx_fopen(const char*,const char*);
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool normalize(MarvelCookedBytes k,char out[256]){
 if(!k.data||!k.size||k.size>=256)return false;
 size_t part=0;
 for(size_t i=0;i<=k.size;i++){
  unsigned c=i==k.size?0:k.data[i];
  if(i<k.size&&!c)return false;
  if(c=='\\'||c=='/'||!c){
   size_t n=i-part;if(!n||(n==1&&k.data[part]=='.')||(n==2&&k.data[part]=='.'&&k.data[part+1]=='.'))return false;
   out[i]=c?'/':0;part=i+1;
  }else if(c<32||c>=127||c==':'||c=='*'||c=='?'||c=='"'||c=='<'||c=='>'||c=='|')return false;
  else out[i]=(char)c;
 }
 return true;
}
static bool prefix(const char*s,const char*p){return !strncmp(s,p,strlen(p));}
static MarvelFrontendFontSourceKind source_kind(MarvelCookedBytes k,bool decoded){
 char n[256];
 if(!normalize(k,n))return 0;
 if(!decoded)return MARVEL_FONT_SOURCE_TEXTURE_DEFAULT;
 return !strcmp(n,"Global/Fonts")?MARVEL_FONT_SOURCE_LIST_FORCE_GLOBAL:MARVEL_FONT_SOURCE_GAME_DEFAULT;
}
bool marvel_frontend_font_stream_bind_source_route(MarvelFrontendFontStreamOwner*o,const MarvelFrontendFontSourceRoute*r){
 if(!o||o->source_route||o->preparing||o->ready||o->failed||o->receipts||!r||!r->begin_file||!r->accept_file||!r->owns_file)return false;
 o->source_route=r;return true;
}
static bool begin_file(MarvelFrontendFontStreamOwner*o,MarvelCookedBytes k,bool decoded,uint64_t*manager){
 MarvelFrontendFontSourceKind kind=source_kind(k,decoded);
 if(!o||!o->preparing||!kind||!manager)return false;
 *manager=0;
 return !o->source_route||(o->source_route->begin_file(o->source_route->ctx,k,kind,o->generation,manager)&&*manager);
}
static bool remember(MarvelFrontendFontStreamOwner*o,MarvelCookedBytes source_key,MarvelCookedBytes bytes,bool decoded,uint64_t manager){
 char k[256];if(!o||!o->preparing||!normalize(source_key,k)||!bytes.data||!bytes.size||o->count>=o->capacity)return false;
 if(strcmp(k,"Global/Fonts")&&!prefix(k,"Fonts/"))return false;
 for(size_t i=0;i<o->count;i++)if(o->receipts[i].decoded==decoded&&!strcmp(k,o->receipts[i].key))return false;
 MarvelFrontendFontSourceReceipt*r=o->receipts+o->count;
 MarvelFrontendFontSourceKind kind=source_kind(source_key,decoded);
 if(!kind||(o->source_route&&(!manager||!o->source_route->accept_file(o->source_route->ctx,source_key,kind,o->generation,manager,bytes)))||
    (!o->source_route&&manager))return false;
 strcpy(r->key,k);r->decoded=decoded;r->source_bytes=bytes.size;r->manager=manager;r->kind=kind;
 marvel_source_sha256(bytes.data,bytes.size,r->sha256);++o->count;return true;
}
static bool still_owns(void*u,const char*k,const uint8_t sha[32],bool decoded,uint64_t gen){
 MarvelFrontendFontStreamOwner*o=u;char canonical[256];
 if(!o||o->failed||(!o->preparing&&!o->ready)||!k||!sha||gen!=o->generation||!normalize(key(k),canonical))return false;
 for(size_t i=0;i<o->count;i++){
  const MarvelFrontendFontSourceReceipt*r=o->receipts+i;
  if(r->decoded==decoded&&!strcmp(r->key,canonical))return r->source_bytes&&!memcmp(r->sha256,sha,32)&&
     (!o->source_route||(r->manager&&o->source_route->owns_file(o->source_route->ctx,key(k),r->kind,gen,r->manager,sha,r->source_bytes)));
 }
 return false;
}
static bool cooked(MarvelFrontendFontStreamOwner*o,MarvelCookedBytes k,size_t cap,MarvelCookedBytes*out){
 char canonical[256];if(!normalize(k,canonical)||(strcmp(canonical,"Global/Fonts")&&!prefix(canonical,"Fonts/"))||!cap||cap>16u*1024u*1024u)return false;
 uint64_t manager=0;if(!begin_file(o,k,true,&manager))return false;
 uint8_t*b=malloc(cap);if(!b)return false;
 MarvelXboxOwnedFiles file={.compressed_limit=cap};
 MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&file);MarvelCookedBytes actual={0};
 if(marvel_cooked_open_typed(k,&ops,o->path,sizeof o->path,b,cap,o->window,sizeof o->window,&actual)!=MARVEL_COOKED_CONTENT_OK||
    !actual.size||actual.data!=b||!remember(o,k,actual,true,manager)){free(b);return false;}
 /* No source consumer has observed this decoded storage yet. Retain
  * only its exact accepted extent, without invalidating any borrowed row. */
 void*exact=realloc(b,actual.size);if(exact)actual.data=exact;
 *out=actual;return true;
}
static bool raw_page(MarvelFrontendFontStreamOwner*o,const char*k,MarvelCookedBytes*out){
 char name[256];if(!k||!normalize(key(k),name)||!prefix(name,"Fonts/"))return false;
 uint64_t manager=0;if(!begin_file(o,key(k),false,&manager))return false;
 char path[512];int n=snprintf(path,sizeof path,"D:/Marvel/%s.zxnb",name);
 if(n<0||(size_t)n>=sizeof path)return false;
 FILE*f=tmnx_fopen(path,"rb");if(!f)return false;
 if(fseek(f,0,SEEK_END)){fclose(f);return false;}
 long size=ftell(f);
 if(size<=0||size>16*1024*1024||fseek(f,0,SEEK_SET)){fclose(f);return false;}
 uint8_t*b=malloc((size_t)size);if(!b){fclose(f);return false;}
 bool read=fread(b,1,(size_t)size,f)==(size_t)size&&fgetc(f)==EOF&&!ferror(f);
 bool closed=fclose(f)==0;MarvelCookedBytes v={b,(size_t)size};
 if(!read||!closed||!remember(o,key(k),v,false,manager)){free(b);return false;}
 *out=v;return true;
}
static bool digest(const char*h,uint8_t out[32]){
 if(!h||strlen(h)!=64)return false;
 for(size_t i=0;i<32;i++){
  unsigned v=0;
  for(size_t j=0;j<2;j++){char c=h[i*2+j];if(c>='0'&&c<='9')v=v*16+(unsigned)(c-'0');else if(c>='a'&&c<='f')v=v*16+(unsigned)(c-'a'+10);else return false;}
  out[i]=(uint8_t)v;
 }
 return true;
}
static bool manifest(const MarvelFrontendFontManifestSpec*s,MarvelCookedBytes*out){
 uint8_t wanted[32],actual[32];char canonical[256];
 if(!s||!s->native_manifest_key||!normalize(key(s->native_manifest_key),canonical)||!prefix(canonical,"manifest/")||!digest(s->approved_sha256_hex,wanted))return false;
 size_t n=0;void*b=dataReadFile(canonical,&n);if(!b||!n){free(b);return false;}
 marvel_source_sha256(b,n,actual);if(memcmp(wanted,actual,32)){free(b);return false;}
 *out=(MarvelCookedBytes){b,n};return true;
}
static void cleanup(MarvelFrontendFontStreamOwner*o){
 marvel_native_font_manager_release(&o->manager);free((void*)o->actual_list.data);free(o->receipts);memset(o,0,sizeof *o);
}
bool marvel_frontend_font_stream_prepare(MarvelFrontendFontStreamOwner*o,MarvelCookedBytes list_key,uint64_t gen,
 const MarvelFrontendFontManifestSpec*spec,size_t count,size_t total){
 char canonical[256];
 if(!o||o->preparing||o->ready||o->failed||o->receipts||!gen||!spec||!count||count>64||!total||
    !normalize(list_key,canonical)||strcmp(canonical,"Global/Fonts"))return false;
 o->capacity=1+count*65;o->receipts=calloc(o->capacity,sizeof *o->receipts);if(!o->receipts)return false;
 o->generation=gen;o->preparing=true;
 o->authority=(MarvelNativeFontSourceAuthority){o,still_owns};
 if(!cooked(o,list_key,8192,&o->actual_list)||
    !marvel_native_font_manager_prepare(&o->manager,o->actual_list,gen,total)||o->manager.capacity!=count)goto fail;
 MarvelCookedBytes paths[64];MarvelOriginalFontList list;
 if(!marvel_original_font_list_read(o->actual_list,paths,64,&list)||list.count!=count)goto fail;
 for(size_t i=0;i<count;i++){
  MarvelCookedBytes font={0},mf={0};
  if(!cooked(o,paths[i],spec[i].source_decoded_capacity,&font)||!manifest(spec+i,&mf)||
     !marvel_native_font_manager_prepare_next(&o->manager,mf,font,spec[i].cache_budget)){
    free((void*)font.data);free((void*)mf.data);goto fail;
  }
  free((void*)mf.data);MarvelNativePagedFont*f=o->manager.fonts+i;
  bool stream=marvel_native_paged_font_enable_streamed(f,&o->authority);free((void*)font.data);
  if(!stream)goto fail;
  for(size_t page=0;page<f->page_count;page++){
   MarvelCookedBytes raw={0};
   if(!raw_page(o,f->pages[page].source_key,&raw))goto fail;
   bool accepted=marvel_native_paged_font_register_page_streamed(f,page,raw);free((void*)raw.data);
   if(!accepted)goto fail;
   ++o->verified_pages;
  }
  if(!marvel_native_paged_font_compact_source(f))goto fail;
  ++o->verified_fonts;
 }
 if(!marvel_native_font_manager_init(&o->manager))goto fail;
 /* All receipt users query by owner/key/hash; no borrowed entry pointer.
  * Shrink generic preparation capacity to actual immutable source census. */
 if(o->count&&o->count<=SIZE_MAX/sizeof *o->receipts){
  void*exact=realloc(o->receipts,o->count*sizeof *o->receipts);
  if(exact){o->receipts=exact;o->capacity=o->count;}
 }
 o->ready=true;o->preparing=false;return marvel_frontend_font_stream_live(o);
fail:cleanup(o);o->failed=true;return false;
}
bool marvel_frontend_font_stream_add_debug(MarvelFrontendFontStreamOwner*o,const MarvelFrontendFontManifestSpec*spec){
 if(!marvel_frontend_font_stream_live(o)||!spec||o->manager.debug_added||o->manager.frame_open||
   spec->cache_budget>o->manager.total_cache_budget-o->manager.allocated_cache_budget)return false;
 if(o->count>SIZE_MAX/sizeof *o->receipts-65u)return false;
 void*expanded=realloc(o->receipts,(o->count+65u)*sizeof *o->receipts);
 if(!expanded)return false;
 o->receipts=expanded;o->capacity=o->count+65u;o->preparing=true;
 MarvelNativePagedFont*f=o->manager.fonts+o->manager.capacity;
 MarvelCookedBytes font={0},mf={0};
 if(!cooked(o,key("Fonts\\DebugSettings"),spec->source_decoded_capacity,&font)||
    !manifest(spec,&mf)||!marvel_native_paged_font_prepare_debug(f,mf,o->actual_list,font,o->generation,spec->cache_budget)){
  free((void*)font.data);free((void*)mf.data);goto fail;
 }
 free((void*)mf.data);
 bool stream=marvel_native_paged_font_enable_streamed(f,&o->authority);free((void*)font.data);
 if(!stream)goto fail;
 for(size_t page=0;page<f->page_count;page++){
  MarvelCookedBytes raw={0};
  if(!raw_page(o,f->pages[page].source_key,&raw))goto fail;
  bool accepted=marvel_native_paged_font_register_page_streamed(f,page,raw);free((void*)raw.data);
  if(!accepted)goto fail;
  ++o->verified_pages;
 }
 if(!marvel_native_paged_font_compact_source(f)||!marvel_native_font_manager_add_debug_commit(&o->manager,spec->cache_budget))goto fail;
 ++o->verified_fonts;o->preparing=false;
 return marvel_frontend_font_stream_live(o);
fail:
 /* Failed original explicit load is terminal. A source-loaded but not
  * committed reserved slot has no GPU allocation and is released exactly. */
 if(!o->manager.debug_added)marvel_native_paged_font_release_unloaded(f);
 o->preparing=false;o->failed=true;return false;
}
MarvelNativePagedFont*marvel_frontend_font_stream_read(void*u,MarvelCookedBytes id){
 MarvelFrontendFontStreamOwner*o=u;return marvel_frontend_font_stream_live(o)?marvel_native_font_manager_get(&o->manager,id):NULL;
}
bool marvel_frontend_font_stream_live(const MarvelFrontendFontStreamOwner*o){
 return o&&o->ready&&!o->failed&&!o->preparing&&o->generation&&o->verified_fonts==o->manager.capacity&&
    o->count==1+o->verified_fonts+o->verified_pages&&marvel_native_font_manager_live(&o->manager);
}
bool marvel_frontend_font_stream_trim_completed(MarvelFrontendFontStreamOwner*o,void*ctx,uint64_t frame,bool(*owns)(void*,uint64_t)){
 if(!marvel_frontend_font_stream_live(o)||o->manager.frame_open||!frame||!owns||!owns(ctx,frame))return false;
 for(size_t i=0;i<o->manager.capacity;i++)if(!owns(ctx,frame)||!marvel_native_paged_font_trim_after_frame(o->manager.fonts+i,0))return false;
 return marvel_frontend_font_stream_live(o);
}
bool marvel_frontend_font_stream_release(MarvelFrontendFontStreamOwner*o){
 if(!o||o->preparing||o->manager.frame_open)return false;
 cleanup(o);return true;
}
