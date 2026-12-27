#include "marvel_source_fna_cache.h"
#include <stdlib.h>
#include <string.h>
static bool live(const MarvelSourceFnaCache*c){return c&&c->initialized&&!c->failed&&c->manager&&c->generation&&c->dictionary_identity&&c->disposable_identity&&c->dictionary_identity!=c->disposable_identity&&c->loaded_count==c->disposable_count;}
static bool normalize(const char*k,char out[192]){
 if(!k||!*k||strlen(k)>=192)return false;
 for(size_t i=0;;i++){unsigned ch=(unsigned char)k[i];if(!ch){out[i]=0;return true;}if(ch<32||ch>=127)return false;out[i]=(char)(ch=='\\'?'/':ch);}
}
static unsigned fold(unsigned x){return x>='A'&&x<='Z'?x+32:x;}
static bool equal(const char*a,const char*b){while(*a&&*b&&fold((unsigned char)*a)==fold((unsigned char)*b)){a++;b++;}return !*a&&!*b;}
bool marvel_source_fna_construct(MarvelSourceFnaCache*c,uint64_t manager,uint64_t generation,uint64_t*serial){
 if(!c||c->initialized||c->loaded||c->disposable||!manager||!generation||!serial||*serial>UINT64_MAX-2)return false;
 *c=(MarvelSourceFnaCache){.manager=manager,.generation=generation,.initialized=true};
 c->dictionary_identity=++*serial;c->disposable_identity=++*serial;return true;
}
bool marvel_source_fna_lookup(const MarvelSourceFnaCache*c,const char*k,const MarvelFnaObjectEntry**out){
 char key[192];if(!live(c)||!out||*out||!normalize(k,key))return false;
 for(size_t i=0;i<c->loaded_count;i++){const MarvelFnaObjectEntry*e=c->loaded+i;
  if(!e->key||!e->object||!e->identity||c->disposable[i].object!=e->object||c->disposable[i].identity!=e->identity)return false;
  if(equal(e->key,key)){if(*out)return false;*out=e;}}
 return true;
}
bool marvel_source_fna_publish(MarvelSourceFnaCache*c,const char*k,const void*obj,uint64_t id,MarvelFnaObjectKind kind){
 char key[192];const MarvelFnaObjectEntry*old=NULL;
 if(!live(c)||!normalize(k,key)||!obj||!id||(kind!=MFNA_TEXTURE2D&&kind!=MFNA_EFFECT)||!marvel_source_fna_lookup(c,k,&old)||old)return false;
 for(size_t i=0;i<c->loaded_count;i++)if(c->loaded[i].object==obj||c->loaded[i].identity==id)return false;
 if(c->loaded_count>=1024)return false;
 char*s=malloc(strlen(key)+1);if(!s)return false;strcpy(s,key);
 if(c->loaded_count==c->loaded_capacity){size_t n=c->loaded_capacity?2*c->loaded_capacity:16;void*q=realloc(c->loaded,n*sizeof*c->loaded);if(!q){free(s);return false;}c->loaded=q;c->loaded_capacity=n;}
 if(c->disposable_count==c->disposable_capacity){size_t n=c->disposable_capacity?2*c->disposable_capacity:16;void*q=realloc(c->disposable,n*sizeof*c->disposable);if(!q){free(s);return false;}c->disposable=q;c->disposable_capacity=n;}
 /* Source ReadAsset/RecordDisposable Add before base Load dictionary
    store. Both exact live native source objects are IDisposable. */
 c->disposable[c->disposable_count++]=(MarvelFnaDisposable){obj,id};
 c->loaded[c->loaded_count++]=(MarvelFnaObjectEntry){s,obj,id,kind};return true;
}
bool marvel_source_fna_owns(const MarvelSourceFnaCache*c,const char*k,const void*obj,uint64_t id,MarvelFnaObjectKind kind){
 const MarvelFnaObjectEntry*e=NULL;return marvel_source_fna_lookup(c,k,&e)&&e&&e->object==obj&&e->identity==id&&e->kind==kind;
}
