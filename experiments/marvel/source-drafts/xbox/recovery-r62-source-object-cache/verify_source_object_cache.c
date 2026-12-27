#include "marvel_source_object_cache.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
/* Pure source contract fixture; test pointers not product source objects. */
int main(void){
 MarvelSourceObjectCache c={0},foreign={0};MarvelSourceObjectCacheItem *a=NULL,*b=NULL,*z=NULL,*denied=NULL;const MarvelSourceObjectCacheItem*r=NULL;
 int opaque[3]={1,2,3};
 assert(marvel_source_object_cache_construct(&c,11,12));
 assert(marvel_source_object_cache_lookup(&c,"global/enginesettings",&r)&&!r);
 assert(!marvel_source_object_cache_lookup(&c,"Global/EngineSettings",&r));
 assert(marvel_source_object_cache_begin(&c,"global/enginesettings","EngineSettings",30,&a)&&!a->parent&&!a->object);
 assert(marvel_source_object_cache_begin(&c,"source/nested","nested",32,&b)&&b->parent==a&&a->children.count==1&&a->children.rows[0]==b);
 assert(!marvel_source_object_cache_publish(&c,b,&opaque[1],2,31));
 assert(marvel_source_object_cache_publish(&c,b,&opaque[1],2,35)&&b->elapsed_ms==3);
 assert(marvel_source_object_cache_publish(&c,a,&opaque[0],1,37)&&a->elapsed_ms==7);
 assert(c.stack.count==2&&c.stack.rows[1]==b&&c.loaded.count==2&&c.loaded.rows[0]==b&&c.loaded.rows[1]==a);
 assert(marvel_source_object_cache_lookup(&c,"global/enginesettings",&r)&&r==a&&r->object==&opaque[0]&&r->object_identity==1);
 assert(!marvel_source_object_cache_begin(&c,"global/enginesettings","EngineSettings",40,&denied));
 assert(marvel_source_object_cache_begin(&c,"source/next","next",42,&z)&&z->parent==b&&b->children.rows[0]==z);
 assert(marvel_source_object_cache_construct(&foreign,13,12));
 assert(!marvel_source_object_cache_publish(&foreign,z,&opaque[2],3,45));
 assert(!marvel_source_object_cache_publish(&c,z,NULL,3,45));
 assert(!marvel_source_object_cache_publish(&c,z,&opaque[2],0,45));
 assert(marvel_source_object_cache_publish(&c,z,&opaque[2],3,50)&&c.stack.count==3);
 assert(!marvel_source_object_cache_publish(&c,z,&opaque[2],3,51));
 /* Fixture frees only its own allocations; product Unload intentionally unimplemented. */
 for(size_t n=0;n<c.stack.count;n++){free(c.stack.rows[n]->children.rows);free(c.stack.rows[n]);}
 free(c.stack.rows);free(c.loaded.rows);
 puts("PASS source typed ObjectCacheItem/root+child+retained parent stack/ordered publication, negative wrong owner/time/identity/republication/key");
}
