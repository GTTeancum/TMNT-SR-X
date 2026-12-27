/* Actual authorized source texture files and exact original callback order,
   test-only cache fixture; no real native lease, manager or GPU. */
#include "marvel_button_texture_source_verify.h"
#include "marvel_controller_source_paths.h"
#include "marvel_source_object_cache.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {MarvelCookedBytes raw;MarvelSourceObjectCacheItem*item;const char*name;unsigned w,h;uint8_t sha[32];} Obj;
typedef struct {const char*root;MarvelSourceObjectCache cache;Obj source[260];size_t visits,unique,hits,normal;MarvelSourceSHA256 order;} Test;
static MarvelCookedBytes raw_file(const char*dir,const char*k){
 char path[1024];int n=snprintf(path,sizeof path,"%s/%s.zxnb",dir,k);assert(n>0&&(size_t)n<sizeof path);
 for(char*p=path+strlen(dir);*p;p++)if(*p=='\\')*p='/';
 FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z+1);assert(b&&fread(b,1,z,f)==(size_t)z&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));return(MarvelCookedBytes){b,(size_t)z};
}
static bool visit(void*u,const char*k,bool normal){
 Test*t=u;char key[192];assert(strlen(k)<sizeof key);for(size_t n=0;n<=strlen(k);n++){unsigned c=k[n];key[n]=c=='\\'?'/':c>='A'&&c<='Z'?c+32:c;}
 const MarvelSourceObjectCacheItem*i=NULL;assert(marvel_source_object_cache_lookup(&t->cache,key,&i));
 if(i){Obj*o=NULL;for(size_t j=0;j<t->unique;j++)if(t->source[j].item==i)o=&t->source[j];assert(o&&i->object==o&&!strcmp(o->name,k));t->hits++;}
 else{
  assert(t->unique<260);Obj*o=&t->source[t->unique];o->name=k;o->raw=raw_file(t->root,k);
  uint8_t decoded[4096],staging[4096];MarvelCookedBytes b={0};MarvelRendererPixelCursor c={o->raw.data,o->raw.size,0};
  assert(marvel_cooked_inflate(mrpc_pull,&c,decoded,sizeof decoded,staging,sizeof staging,&b)==MARVEL_COOKED_INFLATE_OK&&c.at==o->raw.size);
  MarvelRendererPixelCursor v={b.data,b.size,0};MxtSource s={&v,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
  assert(mxt_texture_meta(&s,true,&m)==MXT_OK&&m.format==MXT_COLOR_RGBA8&&m.mip_count==1);
  o->w=m.width;o->h=m.height;marvel_source_sha256(o->raw.data,o->raw.size,o->sha);
  assert(marvel_button_texture_source_verify(o->raw,o->w,o->h));
  assert(!marvel_button_texture_source_verify(o->raw,o->w+1,o->h));
  assert(!marvel_button_texture_source_verify((MarvelCookedBytes){o->raw.data,o->raw.size-1},o->w,o->h));
  ((uint8_t*)o->raw.data)[o->raw.size]=0;assert(!marvel_button_texture_source_verify((MarvelCookedBytes){o->raw.data,o->raw.size+1},o->w,o->h));
  const char*name=strrchr(k,'\\');assert(name&&marvel_source_object_cache_begin(&t->cache,key,name+1,t->unique,&o->item));
  assert(o->item->parent==(t->unique?t->source[t->unique-1].item:NULL));
  assert(marvel_source_object_cache_publish(&t->cache,o->item,o,1+t->unique,1+t->unique));
  t->unique++;
 }
 uint8_t n=normal;assert(marvel_source_sha256_append(&t->order,k,strlen(k)+1)&&marvel_source_sha256_append(&t->order,&n,1));
 t->normal+=normal;t->visits++;return true;
}
int main(int argc,char**argv){
 assert(argc==2);Test*t=calloc(1,sizeof*t);assert(t);t->root=argv[1];assert(marvel_source_object_cache_construct(&t->cache,11,1)&&marvel_source_sha256_begin(&t->order));
 assert(marvel_controller_source_init_visit(visit,t)&&t->visits==480&&t->unique==260&&t->hits==220&&t->normal==229&&t->cache.loaded.count==260&&t->cache.stack.count==260);
 uint8_t order[32];assert(marvel_source_sha256_end(&t->order,order));const char*hex="0123456789abcdef",*expected="56050cd1087793fbe8e0e4a35dc7cc3e803129109388b902b6091ed44075e3be";
 for(unsigned i=0;i<32;i++){assert(expected[2*i]==hex[order[i]>>4]&&expected[2*i+1]==hex[order[i]&15]);}
 for(size_t i=0;i<t->unique;i++){Obj*o=&t->source[i];uint8_t h[32];marvel_source_sha256(o->raw.data,o->raw.size,h);assert(!memcmp(h,o->sha,32)&&o->item==t->cache.stack.rows[i]);free(o->item->children.rows);free(o->item);free((void*)o->raw.data);}
 puts("HOST actual original ButtonRender 480 exact ordered source loads /260 distinct strict original RGBA XNB/220 cache hits/229 normal width visits; 780 shape/truncation/trailing negative tests, source order SHA56050cd1..., test-only cache chain PASS");
 free(t->cache.loaded.rows);free(t->cache.stack.rows);free(t);
}
