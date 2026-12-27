#include "marvel_source_object_cache.h"
#include <stdlib.h>
#include <string.h>
static bool plain_key(const char*k,size_t n){
 if(!k||!n||n>=192)return false;
 for(size_t i=0;i<n;i++)if((unsigned char)k[i]<32||(unsigned char)k[i]>=127||(k[i]>='A'&&k[i]<='Z')||k[i]=='\\')return false;
 return true;
}
static const char reloadable_suffix[]="Reloadable";
static bool key_valid(const char*k){
 if(!k)return false;
 size_t n=strlen(k),s=sizeof reloadable_suffix-1;
 return plain_key(k,n)||(n>s&&n<192&&!memcmp(k+n-s,reloadable_suffix,s)&&plain_key(k,n-s));
}
bool marvel_source_object_cache_reloadable_key(const char*k,char out[192]){
 if(!k||!out)return false;
 size_t n=strlen(k),s=sizeof reloadable_suffix-1;
 if(!plain_key(k,n)||n+s>=192)return false;
 memcpy(out,k,n);memcpy(out+n,reloadable_suffix,s+1);return true;
}
static bool fail(MarvelSourceObjectCache*c){if(c)c->failed=true;return false;}
static bool live(const MarvelSourceObjectCache*c){return c&&c->initialized&&!c->failed&&c->manager&&c->generation;}
static bool reserve(MarvelSourceObjectCacheList*l){
 if(!l||l->count>l->capacity||l->capacity>4096)return false;
 if(l->count<l->capacity)return l->rows!=NULL;
 size_t n=l->capacity?l->capacity*2:8;
 if(n>4096)return false;
 void*p=realloc(l->rows,n*sizeof*l->rows);if(!p)return false;
 l->rows=p;l->capacity=n;return true;
}
static bool owns(const MarvelSourceObjectCache*c,const MarvelSourceObjectCacheItem*i){
 unsigned count=0;for(size_t n=0;n<c->stack.count;n++)if(c->stack.rows[n]==i)count++;
 return count==1;
}
bool marvel_source_object_cache_owns_item(const MarvelSourceObjectCache*c,const MarvelSourceObjectCacheItem*i){return live(c)&&i&&owns(c,i);}
bool marvel_source_object_cache_construct(MarvelSourceObjectCache*c,uint64_t m,uint64_t g){
 if(!c||c->initialized||c->failed||c->manager||c->generation||c->loaded.rows||c->loaded.count||c->stack.rows||c->stack.count||!m||!g)return false;
 /* Distinct instantiated dictionary and List backing in #9766. The
    empty list may share CLR array storage; native backing is lazy. */
 *c=(MarvelSourceObjectCache){.manager=m,.generation=g,.initialized=true};return true;
}
bool marvel_source_object_cache_lookup(const MarvelSourceObjectCache*c,const char*k,const MarvelSourceObjectCacheItem**out){
 if(!live(c)||!key_valid(k)||!out||*out)return false;
 for(size_t n=0;n<c->loaded.count;n++){
  const MarvelSourceObjectCacheItem*i=c->loaded.rows[n];
  if(!i||!owns(c,i)||!i->object||!i->object_identity)return false;
  if(!strcmp(i->key,k)){if(*out)return false;*out=i;}
 }
 return true;
}
bool marvel_source_object_cache_begin(MarvelSourceObjectCache*c,const char*k,const char*name,uint64_t started,MarvelSourceObjectCacheItem**out){
 const MarvelSourceObjectCacheItem*old=NULL;
 if(!live(c)||!out||*out||!name||!*name||strlen(name)>=192||strchr(name,'/')||strchr(name,'\\')||
    !marvel_source_object_cache_lookup(c,k,&old)||old)return false;
 /* #9777 0x17f LastOrDefault (not an inferred empty parent), 0x191
    append child weak ref, 0x1a3 append stack, 0x1b0 set parent weak ref.
    No pop operation in the successful original Load body. */
 MarvelSourceObjectCacheItem*parent=c->stack.count?c->stack.rows[c->stack.count-1]:NULL;
 if(parent&&!owns(c,parent))return fail(c);
 MarvelSourceObjectCacheItem*i=calloc(1,sizeof*i);
 if(!i)return fail(c);
 if(!reserve(&c->stack)||(parent&&!reserve(&parent->children))){free(i);return fail(c);}
 memcpy(i->key,k,strlen(k)+1);memcpy(i->name,name,strlen(name)+1);i->started_ms=started;
 if(parent)parent->children.rows[parent->children.count++]=i;
 c->stack.rows[c->stack.count++]=i;i->parent=parent;*out=i;
 return true;
}
bool marvel_source_object_cache_publish(MarvelSourceObjectCache*c,MarvelSourceObjectCacheItem*i,const void*object,uint64_t id,uint64_t finished){
 const MarvelSourceObjectCacheItem*old=NULL;
 if(!live(c)||!i||!owns(c,i)||!object||!id||i->object||i->object_identity||finished<i->started_ms||
    !marvel_source_object_cache_lookup(c,i->key,&old)||old)return false;
 /* Source 0x247 sets Obj; 0x24e..0x27c removes dead weak refs. All
    supported children remain strongly held by the actual stack; reject
    an unowned weak target rather than inventing collection state. */
 for(size_t n=0;n<i->children.count;n++)if(!owns(c,i->children.rows[n])||i->children.rows[n]->parent!=i)return fail(c);
 if(!reserve(&c->loaded))return fail(c);
 i->object=object;i->object_identity=id;c->loaded.rows[c->loaded.count++]=i;
 i->elapsed_ms=finished-i->started_ms;return true;
}
