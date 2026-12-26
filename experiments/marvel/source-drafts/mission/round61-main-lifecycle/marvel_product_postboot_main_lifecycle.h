#ifndef MARVEL_PRODUCT_POSTBOOT_MAIN_LIFECYCLE_H
#define MARVEL_PRODUCT_POSTBOOT_MAIN_LIFECYCLE_H
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_native_main_services.h"
typedef struct MarvelProductPostbootMainLifecycleSource {
 void*ctx;
 bool(*owns_actual_application)(void*,const MarvelStage01ProductApplicationOwner*);
 /* Actual retained previous Main completed physical/logical frame fence,
    original loader renderer lock held; do not invent a frame. */
 bool(*read_actual_old_frame)(void*,const MarvelProductMainBootOwner*,uint64_t*);
 bool(*owns_actual_old_frame)(void*,const MarvelProductMainBootOwner*,uint64_t);
} MarvelProductPostbootMainLifecycleSource;
typedef struct MarvelProductPostbootMainControlRetirement {
 const MarvelNativeMenuControl*control;
 uint64_t allocation;
 int64_t disposed_time;
 unsigned unlink_visits;
 bool uninitialized,disposed;
} MarvelProductPostbootMainControlRetirement;
typedef struct MarvelProductPostbootMainLifecycle {
 const MarvelProductPostbootMainLifecycleSource*source;
 MarvelProductPostbootRootBinding*binding;
 MarvelProductNativeMainServices*services;
 MarvelProductNativeOverlayBoot*overlays;
 MarvelProductFrontendDiscProvider*disc;
 MarvelProductContentContext content;
 const MarvelStage01NativeBootContextInfo*old;
 MarvelProductPostbootMainControlRetirement controls[MARVEL_NATIVE_MENU_NODES];
 uint64_t leases[MARVEL_NATIVE_MENU_NODES*5+3],frame;
 size_t controls_done,lease_count;
 unsigned unlink_phase,unloads;
 const MarvelNativeMenuControl*uninit_control;
 bool prepared,base_live,uninit_complete,disposed,consumers_detached,content_unloaded,content_disposed,failed;
} MarvelProductPostbootMainLifecycle;
bool marvel_product_postboot_main_lifecycle_prepare(MarvelProductPostbootMainLifecycle*,MarvelProductPostbootRootBinding*,MarvelProductNativeMainServices*,const MarvelProductPostbootMainLifecycleSource*);
bool marvel_product_postboot_main_lifecycle_uninit(void*,const MarvelStage01NativeBootContextInfo*);
bool marvel_product_postboot_main_lifecycle_dispose(void*,const MarvelStage01NativeBootContextInfo*);
bool marvel_product_postboot_main_lifecycle_unload(void*,const MarvelStage01NativeBootContextInfo*);
bool marvel_product_postboot_main_lifecycle_content_dispose(void*,const MarvelStage01NativeBootContextInfo*);
bool marvel_product_postboot_main_lifecycle_owns_base_visit(void*,uint64_t,MarvelNYNativeContextKind,unsigned);
bool marvel_product_postboot_main_lifecycle_set_channel255(void*,uint64_t,MarvelNYNativeContextKind);
bool marvel_product_postboot_main_lifecycle_owns_channel255(const MarvelProductPostbootMainLifecycle*,uint64_t,unsigned);
bool marvel_product_postboot_main_lifecycle_owns_detached(void*,const MarvelProductMainBootOwner*,uint64_t);
bool marvel_product_postboot_main_lifecycle_owns_content_retirement(void*,const MarvelProductContentContext*,const MarvelRetainedAnimAsset*);
#endif
