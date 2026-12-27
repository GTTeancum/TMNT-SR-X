#ifndef MARVEL_INFO_NINE_SOURCE_OWNER_H
#define MARVEL_INFO_NINE_SOURCE_OWNER_H
#include "marvel_warning_nine_source_owner.h"
#include "marvel_info_source_texture.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef struct MarvelInfoNineTexture2D {
 uint64_t identity,content,generation;
 MarvelCookedBytes name,raw,decoded;
 unsigned width,height;
 const MarvelNativeControllerTexture *native;
 bool physical;
} MarvelInfoNineTexture2D;
typedef struct MarvelInfoNineSourceOwner {
 MarvelProductNativeOverlayBoot *boot;
 MarvelProductProcessCtor *process;
 MarvelWarningNineSourceOwner *warning;
 MarvelProductMenuTextureContent *physical_owner;
 const MarvelRecursiveMenuReader *reader;
 const MarvelRecursiveMenuRow *row;
 const MarvelSourceObjectCacheItem *item;
 const MarvelSourceGraphicsResourceLink *link;
 MarvelInfoNineTexture2D texture;
 uint64_t manager_getter[2];
 unsigned phase;
 bool bracket,prepared,failed;
} MarvelInfoNineSourceOwner;
/* Stable source storage before any actual Popup Info source occurrence. */
bool marvel_info_nine_source_prepare(MarvelInfoNineSourceOwner*,MarvelProductNativeOverlayBoot*,MarvelWarningNineSourceOwner*);
/* Exact original #15273 two actual ContextManager getters, actual source
 * Serializing false and retained prior row0/1 rootAdd, then real control
 * content scope. Caller is the real Popup process source loader. */
bool marvel_info_nine_source_begin(MarvelInfoNineSourceOwner*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes);
/* Actual original process cache item and physical file return; allocates
 * stable logical Texture2D identity BEFORE real FNA weak reference. */
bool marvel_info_nine_source_pending(MarvelInfoNineSourceOwner*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes raw,MarvelCookedBytes decoded,uint64_t content,const void**,uint64_t*);
bool marvel_info_nine_source_owns_object(const MarvelInfoNineSourceOwner*,const MarvelProductProcessCtor*,const void*,uint64_t,bool native_complete);
/* Caller passes the actual process-owned registered GraphicsResource
 * link. Only after original #3762 AddWeakReference may physical load. */
bool marvel_info_nine_source_native(MarvelInfoNineSourceOwner*,const MarvelSourceGraphicsResourceLink*);
/* Actual FNA then Paris publication must already have succeeded. */
bool marvel_info_nine_source_finish(MarvelInfoNineSourceOwner*,const void**,uint64_t*,const MarvelNativeControllerTexture**,MarvelProductMenuTextureContent**);
bool marvel_info_nine_source_owns(const MarvelInfoNineSourceOwner*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelNativeControllerTexture*,const MarvelProductMenuTextureContent*);
bool marvel_info_nine_source_abort(MarvelInfoNineSourceOwner*);
#endif
#endif
