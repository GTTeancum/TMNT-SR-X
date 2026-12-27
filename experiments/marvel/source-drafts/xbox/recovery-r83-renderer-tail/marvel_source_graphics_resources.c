#include "marvel_source_graphics_resources.h"
#include <stdlib.h>
static bool live(const MarvelSourceGraphicsResources*g){
 return g&&g->initialized&&!g->failed&&g->actual_device&&g->device_identity&&g->generation&&g->serial&&
  g->list_identity&&g->lock_identity&&g->lock&&g->owner_thread&&g->owner_thread==SDL_ThreadID();
}
bool marvel_source_graphics_resources_ctor(MarvelSourceGraphicsResources*g,const void*d,uint64_t did,uint64_t gen,uint64_t*serial){
 if(!g||g->initialized||!d||!did||!gen||!serial||*serial>UINT64_MAX-2||!SDL_ThreadID())return false;
 uint64_t list=++*serial;SDL_mutex*m=SDL_CreateMutex();if(!m)return false;
 *g=(MarvelSourceGraphicsResources){.actual_device=d,.device_identity=did,.generation=gen,.serial=serial,.list_identity=list,
  .lock_identity=++*serial,.lock=m,.owner_thread=SDL_ThreadID(),.initialized=true};return true;
}
bool marvel_source_graphics_resources_add(MarvelSourceGraphicsResources*g,const void*obj,uint64_t id,MarvelSourceGraphicsResourceLink*l){
 if(!live(g)||!obj||!id||!l||l->device||l->graphics_device||l->device_identity||l->self_reference||*g->serial==UINT64_MAX)return false;
 /* Actual GraphicsResource property backing, separate new WeakReference. */
 MarvelSourceGraphicsWeakReference*w=malloc(sizeof *w);if(!w)return false;
 *w=(MarvelSourceGraphicsWeakReference){.target=obj,.source_identity=id,.identity=++*g->serial};l->graphics_device=g->actual_device;l->device_identity=g->device_identity;l->device=g;l->self_reference=w;
 if(SDL_LockMutex(g->lock)){g->failed=true;return false;}
 bool ok=true;for(size_t i=0;i<g->count;i++)if(g->rows[i]->target==obj||g->rows[i]->source_identity==id||g->rows[i]->identity==w->identity)ok=false;
 if(ok&&g->count==g->capacity){
  size_t n=g->capacity?g->capacity*2:4;
  if(n<g->capacity||n>SIZE_MAX/sizeof *g->rows)ok=false;
  else{void*p=realloc(g->rows,n*sizeof *g->rows);if(!p)ok=false;else{g->rows=p;g->capacity=n;}}
 }
 if(ok)g->rows[g->count++]=w;
 if(SDL_UnlockMutex(g->lock))ok=false;
 if(!ok)g->failed=true;return ok;
}
bool marvel_source_graphics_resources_owns(MarvelSourceGraphicsResources*g,const void*obj,uint64_t id,const MarvelSourceGraphicsResourceLink*l){
 if(!live(g)||!obj||!id||!l||l->device!=g||l->graphics_device!=g->actual_device||l->device_identity!=g->device_identity||!l->self_reference||
    l->self_reference->target!=obj||l->self_reference->source_identity!=id||!l->self_reference->identity||SDL_LockMutex(g->lock))return false;
 bool ok=false;for(size_t i=0;i<g->count;i++)if(g->rows[i]==l->self_reference){ok=true;break;}
 return !SDL_UnlockMutex(g->lock)&&ok;
}
bool marvel_source_graphics_resources_count(MarvelSourceGraphicsResources*g,size_t*out){
 if(!live(g)||!out||SDL_LockMutex(g->lock))return false;
 *out=g->count;return !SDL_UnlockMutex(g->lock);
}
