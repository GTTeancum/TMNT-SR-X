/* Host-only source lock fixture on actual original private MANB structure.
 * No native texture, actor, source-thread or live renderer claim. */
#define _POSIX_C_SOURCE 200809L
#include "marvel_retained_anim_owner.h"
#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Lock {
 pthread_mutex_t mutex;
 pthread_t owner;
 size_t begin,end,depth,max_depth;
 bool deny;
} Lock;
static bool enter(void*u){
 Lock*l=u;if(l->deny)return false;if(pthread_mutex_lock(&l->mutex))return false;
 pthread_t me=pthread_self();if(l->depth)assert(pthread_equal(l->owner,me));else l->owner=me;
 ++l->begin;++l->depth;if(l->depth>l->max_depth)l->max_depth=l->depth;return true;
}
static bool leave(void*u){
 Lock*l=u;assert(l->depth&&pthread_equal(l->owner,pthread_self()));++l->end;--l->depth;
 return pthread_mutex_unlock(&l->mutex)==0;
}
static void*worker(void*u){
 MarvelRetainedAnimOwner*m=u;
 for(size_t k=0;k<10000;k++){
  const MarvelRetainedAnimAsset*a=m->assets+k%m->count;MarvelCookedBytes key={(const uint8_t*)a->source_key,strlen(a->source_key)};
  assert(!marvel_retained_anim_read(m,key)); /* nested actual owns lock, unloaded */
  assert(marvel_retained_anim_source_palette_index(a,key)==-1);
 }
 return NULL;
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 MarvelRetainedAnimOwner m={0};assert(marvel_retained_anim_manifest_read(&m,(MarvelCookedBytes){b,(size_t)n})&&m.count==100);
 Lock l={0};pthread_mutexattr_t attr;assert(!pthread_mutexattr_init(&attr)&&!pthread_mutexattr_settype(&attr,PTHREAD_MUTEX_RECURSIVE)&&!pthread_mutex_init(&l.mutex,&attr)&&!pthread_mutexattr_destroy(&attr));
 MarvelRetainedAnimSharedLock ops={&l,enter,leave};assert(marvel_retained_anim_bind_shared_lock(&m,&ops)&&!marvel_retained_anim_bind_shared_lock(&m,&ops));
 for(size_t i=0;i<m.count;i++)assert(m.assets[i].shared_lock==&ops&&!m.assets[i].live);
 pthread_t a,c;assert(!pthread_create(&a,NULL,worker,&m)&&!pthread_create(&c,NULL,worker,&m)&&!pthread_join(a,NULL)&&!pthread_join(c,NULL));
 assert(l.begin==60000&&l.end==60000&&!l.depth&&l.max_depth==2);
 l.deny=true;assert(!marvel_retained_anim_release_unloaded(&m)&&m.accepted_manifest&&m.count==100);
 l.deny=false;assert(marvel_retained_anim_release_unloaded(&m)&&!m.assets&&!m.shared_lock&&l.begin==60001&&l.end==60001&&!l.depth);
 assert(!pthread_mutex_destroy(&l.mutex));free(b);
 puts("Actual MANB100 structure, two real host threads, 60,001 balanced recursive lock visits, max depth2, denied retirement safely preserved source owner. No native residency.");
}
