#ifndef MARVEL_WARNING_NINE_SOURCE_OWNER_H
#define MARVEL_WARNING_NINE_SOURCE_OWNER_H
#include "marvel_saving_source_owner.h"
#include "marvel_warning_source_texture.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef struct MarvelWarningNineTexture2D {
 uint64_t identity,content,generation;
 MarvelCookedBytes name,raw,decoded;
 unsigned width,height;
 const MarvelNativeControllerTexture *native;
 bool physical;
} MarvelWarningNineTexture2D;
typedef struct MarvelWarningNineSourceOwner {
 MarvelProductNativeOverlayBoot *boot;
 MarvelProductProcessCtor *process;
 MarvelSavingSourceOwner *saving;
 MarvelProductMenuTextureContent *physical_owner;
 const MarvelRecursiveMenuReader *reader;
 const MarvelRecursiveMenuRow *row;
 const MarvelSourceObjectCacheItem *item;
 const MarvelSourceGraphicsResourceLink *link;
 MarvelWarningNineTexture2D texture;
 uint64_t manager_getter[2];
 unsigned phase;
 bool bracket,prepared,failed;
} MarvelWarningNineSourceOwner;
/* Stable source storage before any actual Popup Warning source occurrence. */
bool marvel_warning_nine_source_prepare(MarvelWarningNineSourceOwner*,MarvelProductNativeOverlayBoot*,MarvelSavingSourceOwner*);
/* Exact original #15273 two actual ContextManager getters, actual source
 * Serializing false and retained prior row0/rootAdd, then real control
 * content scope. Caller is the real Popup process source loader. */
bool marvel_warning_nine_source_begin(MarvelWarningNineSourceOwner*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes);
/* Actual original process cache item and physical file return; allocates
 * stable logical Texture2D identity BEFORE real FNA weak reference. */
bool marvel_warning_nine_source_pending(MarvelWarningNineSourceOwner*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes raw,MarvelCookedBytes decoded,uint64_t content,const void**,uint64_t*);
bool marvel_warning_nine_source_owns_object(const MarvelWarningNineSourceOwner*,const MarvelProductProcessCtor*,const void*,uint64_t,bool native_complete);
/* Caller passes the actual process-owned registered GraphicsResource
 * link. Only after original #3762 AddWeakReference may physical load. */
bool marvel_warning_nine_source_native(MarvelWarningNineSourceOwner*,const MarvelSourceGraphicsResourceLink*);
/* Actual FNA then Paris publication must already have succeeded. */
bool marvel_warning_nine_source_finish(MarvelWarningNineSourceOwner*,const void**,uint64_t*,const MarvelNativeControllerTexture**,MarvelProductMenuTextureContent**);
bool marvel_warning_nine_source_owns(const MarvelWarningNineSourceOwner*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelNativeControllerTexture*,const MarvelProductMenuTextureContent*);
bool marvel_warning_nine_source_abort(MarvelWarningNineSourceOwner*);
#endif
#endif
