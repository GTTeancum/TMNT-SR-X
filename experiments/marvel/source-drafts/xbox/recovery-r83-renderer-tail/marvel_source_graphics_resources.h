#ifndef MARVEL_SOURCE_GRAPHICS_RESOURCES_H
#define MARVEL_SOURCE_GRAPHICS_RESOURCES_H
#include <SDL_mutex.h>
#include <SDL_thread.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef struct MarvelSourceGraphicsResources MarvelSourceGraphicsResources;
typedef struct MarvelSourceGraphicsWeakReference {
 const void*target;
 uint64_t source_identity,identity;
} MarvelSourceGraphicsWeakReference;
typedef struct MarvelSourceGraphicsResourceLink {
 MarvelSourceGraphicsResources*device;
 const void*graphics_device;uint64_t device_identity;
 MarvelSourceGraphicsWeakReference*self_reference;
} MarvelSourceGraphicsResourceLink;
struct MarvelSourceGraphicsResources {
 const void*actual_device;
 uint64_t device_identity,generation,*serial,list_identity,lock_identity;
 SDL_mutex*lock;SDL_threadID owner_thread;
 MarvelSourceGraphicsWeakReference**rows;
 size_t count,capacity;
 bool initialized,failed;
};
/* FNA #3349 actual early List<WeakReference>, resourcesLock; #3393
   GraphicsDevice field/selfReference then #3353 Add under Monitor.
   Current source prefix all target objects physically retained; no
   GC/dispose/removal or fake complete SpriteBatch claims. */
bool marvel_source_graphics_resources_ctor(MarvelSourceGraphicsResources*,const void*,uint64_t,uint64_t,uint64_t*);
bool marvel_source_graphics_resources_add(MarvelSourceGraphicsResources*,const void*,uint64_t,MarvelSourceGraphicsResourceLink*);
bool marvel_source_graphics_resources_owns(MarvelSourceGraphicsResources*,const void*,uint64_t,const MarvelSourceGraphicsResourceLink*);
bool marvel_source_graphics_resources_count(MarvelSourceGraphicsResources*,size_t*);
#endif
