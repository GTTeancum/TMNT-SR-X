#ifndef MARVEL_POPUP_WARNING_PREFIX_OWNER_H
#define MARVEL_POPUP_WARNING_PREFIX_OWNER_H
#include "marvel_warning_nine_source_owner.h"
#include "marvel_original_product_message_system.h"
#include "marvel_prologue_process_scene_root.h"
#if defined(TMNX_MARVEL_MAIN_GAMEMENU_SOURCE) && defined(TMNX_MARVEL_PROLOGUE_PROCESS_SCENE_STATIC)
typedef struct MarvelPopupWarningPrefixOwner MarvelPopupWarningPrefixOwner;
/* Actual process-owned #9777 nested cache source visit. These callbacks
   must operate on the same retained Warning source owner / physical raw
   cache and original FNA device, not a separately decoded substitute. */
typedef struct MarvelPopupWarningProcessOps {
 void *ctx;
 bool (*begin)(void*,MarvelPopupWarningPrefixOwner*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,MarvelSourceObjectCacheItem**);
 bool (*read)(void*,MarvelPopupWarningPrefixOwner*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes*,MarvelCookedBytes*,uint64_t*);
 bool (*register_texture)(void*,MarvelPopupWarningPrefixOwner*,const MarvelSourceObjectCacheItem*,const void*,uint64_t,const MarvelSourceGraphicsResourceLink**);
 bool (*publish)(void*,MarvelPopupWarningPrefixOwner*,const MarvelSourceObjectCacheItem*,const void*,uint64_t);
 bool (*abort)(void*,MarvelPopupWarningPrefixOwner*);
} MarvelPopupWarningProcessOps;
struct MarvelPopupWarningPrefixOwner {
 MarvelProductNativeOverlayBoot *boot;
 MarvelSavingSourceOwner *saving;
 MarvelPrologueProcessSceneRoot *scene;
 MarvelOriginalProductMessageSystem *messages;
 const MarvelPopupWarningProcessOps *process_ops;
 MarvelWarningNineSourceOwner warning;
 MarvelSourceNewGuidOwner guid;
 MarvelCookedGuid ctor[3];
 const MarvelRecursiveMenuReader *guid_reader;
 const MarvelRecursiveMenuRow *guid_row;
 unsigned guid_visits,unlink_visits,writer_visits;
 bool prepared,getter_complete,blocked_info,failed;
};
bool marvel_popup_warning_prefix_prepare(MarvelPopupWarningPrefixOwner*,MarvelProductNativeOverlayBoot*,MarvelSavingSourceOwner*,MarvelPrologueProcessSceneRoot*,MarvelOriginalProductMessageSystem*,const MarvelPopupWarningProcessOps*);
bool marvel_popup_warning_prefix_getter(MarvelPopupWarningPrefixOwner*,const MarvelProductNativeOverlayBoot*,const MarvelOriginalEarlyPopupCtor*);
bool marvel_popup_warning_prefix_owns_recursive(const MarvelPopupWarningPrefixOwner*,const MarvelRecursiveMenuReader*);
bool marvel_popup_warning_prefix_new_guid(MarvelPopupWarningPrefixOwner*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedGuid*);
bool marvel_popup_warning_prefix_unlink(MarvelPopupWarningPrefixOwner*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*);
bool marvel_popup_warning_prefix_write_reader(MarvelPopupWarningPrefixOwner*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,const MarvelOriginalBinaryReader*);
bool marvel_popup_warning_prefix_load_nine(MarvelPopupWarningPrefixOwner*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes,const void**,uint64_t*,const MarvelNativeControllerTexture**,MarvelProductMenuTextureContent**);
bool marvel_popup_warning_prefix_owns_nine(const MarvelPopupWarningPrefixOwner*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelNativeControllerTexture*,const MarvelProductMenuTextureContent*);
/* Only while first unsupported Info setter is actually reached, before
   failure unwinds. Capture diagnostics then; never return success for Info. */
bool marvel_popup_warning_prefix_owns_info_gate(const MarvelPopupWarningPrefixOwner*);
#endif
#endif
