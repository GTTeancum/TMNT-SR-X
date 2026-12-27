#include "marvel_prologue_named_content_file.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "cooked_content_source.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include <stdlib.h>
#include <string.h>
typedef struct NamedSpec {
 const char *key,*raw,*decoded;
 size_t raw_size,decoded_size;
} NamedSpec;
static const NamedSpec specs[]={
 {"Level/Scene2d/LevelPrologue/LevelPrologue","051d28fa4c0a8940c754d0915be5b7cd83896464634cb7b5fc69818fef184401","b3982ecce2792ea1edc48349e832d25a7f2896f4fd5b83208874cd9400e222a4",10049,220321},
 {"Level/Playfield/LevelPrologue/LevelPrologue","320ec66f87051a22a2a3b5e07acc3f896f043629d133753539162aa0493d3b6f","36723d3e2e5246e87d6f3f4316f9e521865069188229483b09b931134af185a0",2084,51833}
};
static const NamedSpec *spec(MarvelPrologueNamedContentKind k){return k>=MARVEL_PROLOGUE_NAMED_SCENE&&k<=MARVEL_PROLOGUE_NAMED_PLAYFIELD?specs+(unsigned)k-1:NULL;}
const char *marvel_prologue_named_content_key(MarvelPrologueNamedContentKind k){const NamedSpec*s=spec(k);return s?s->key:NULL;}
static bool eq_digest(const char*hex,const uint8_t h[32]){
 static const char alphabet[]="0123456789abcdef";
 for(unsigned i=0;i<32;i++)if(hex[2*i]!=alphabet[h[i]>>4]||hex[2*i+1]!=alphabet[h[i]&15])return false;return true;
}
typedef struct NamedPull {
 MarvelXboxOwnedFiles native;
 MarvelCookedFileOps original;
 MarvelSourceSHA256 sha;
 const NamedSpec *spec;
 uint8_t digest[32];
 bool complete;
} NamedPull;
static bool open_file(void*u,const char*path,void**h){
 NamedPull*p=u;
 /* The upstream normalizer also independently proves path safety. Do not
    permit another file or extension, even if the raw bytes were identical. */
 size_t key_n=strlen(p->spec->key),n=strlen(path);
 return n==key_n+5&&!memcmp(path,p->spec->key,key_n)&&!strcmp(path+key_n,".zpbn")&&
  marvel_source_sha256_begin(&p->sha)&&p->original.open_relative(p->original.ctx,path,h);
}
static bool pull_file(void*u,void*h,void*b,size_t n,size_t*out){
 NamedPull*p=u;
 return p->original.pull(p->original.ctx,h,b,n,out)&&(!*out||marvel_source_sha256_append(&p->sha,b,*out));
}
static void close_file(void*u,void*h){NamedPull*p=u;p->original.close(p->original.ctx,h);}
static bool check_file(void*u){
 NamedPull*p=u;return p->original.visit_ok&&p->original.visit_ok(p->original.ctx)&&
  p->native.bytes_read==p->spec->raw_size&&marvel_source_sha256_end(&p->sha,p->digest)&&
  (p->complete=eq_digest(p->spec->raw,p->digest));
}
bool marvel_prologue_named_content_open(MarvelPrologueNamedContentFile*f,MarvelPrologueNamedContentKind kind){
 const NamedSpec*s=spec(kind);
 if(!s||!f||f->accepted||f->decoded.data||f->kind)return false;
 NamedPull p={.native={.compressed_limit=s->raw_size},.spec=s};p.original=marvel_xbox_owned_file_ops(&p.native);
 MarvelCookedFileOps file={&p,open_file,pull_file,close_file,check_file};
 uint8_t*b=malloc(s->decoded_size+1);uint8_t window[4096],digest[32];char path[192];MarvelCookedBytes decoded={0};
 if(!b)return false;
 MarvelCookedBytes key={(const uint8_t*)s->key,strlen(s->key)};
 if(marvel_cooked_open_typed(key,&file,path,sizeof path,b,s->decoded_size+1,window,sizeof window,&decoded)!=MARVEL_COOKED_CONTENT_OK||
    !p.complete||decoded.data!=b||decoded.size!=s->decoded_size){free(b);return false;}
 marvel_source_sha256(decoded.data,decoded.size,digest);
 if(!eq_digest(s->decoded,digest)){free(b);return false;}
 *f=(MarvelPrologueNamedContentFile){.kind=kind,.decoded=decoded,.raw_size=s->raw_size,.accepted=true};
 memcpy(f->raw_sha,p.digest,32);memcpy(f->decoded_sha,digest,32);return true;
}
bool marvel_prologue_named_content_owns(const MarvelPrologueNamedContentFile*f,MarvelPrologueNamedContentKind k,MarvelCookedBytes b){
 const NamedSpec*s=spec(k);
 return s&&f&&f->accepted&&f->kind==k&&b.data&&b.data==f->decoded.data&&b.size==f->decoded.size&&b.size==s->decoded_size&&
        f->raw_size==s->raw_size&&eq_digest(s->raw,f->raw_sha)&&eq_digest(s->decoded,f->decoded_sha);
}
void marvel_prologue_named_content_release(MarvelPrologueNamedContentFile*f){if(f&&f->accepted){free((void*)f->decoded.data);*f=(MarvelPrologueNamedContentFile){0};}}
#endif
