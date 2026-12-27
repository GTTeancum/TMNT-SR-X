#ifndef MARVEL_SAVING_SOURCE_OWNER_H
#define MARVEL_SAVING_SOURCE_OWNER_H
#include "marvel_product_native_overlay_boot.h"
#include "marvel_product_process_ctor.h"
#include "cooked_animation_read.h"
#include "marvel_frontend_retained_anim_owner.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef struct MarvelSavingSourceOwner MarvelSavingSourceOwner;
typedef struct MarvelSavingSourceFrame {
 uint64_t identity,lists[4],dicts[3];
 MarvelCookedFrame source;
 bool read,initialized;
} MarvelSavingSourceFrame;
typedef struct MarvelSavingSourceAnimator {
 uint64_t identity,collections[5],clip_identity,frame_list;
 MarvelCookedBytes decoded,path,filename,name_key;
 uint64_t content;
 MarvelCookedAnimatorMeta meta;
 MarvelCookedClip clip;
 MarvelSavingSourceFrame frame[28];
 const void *textures[1];
 unsigned frame_ctor,frame_count,texture_count,name_count,name_index;
 bool shader_palette_enabled,clip_read,read,clip_initialized,initialized;
} MarvelSavingSourceAnimator;
typedef struct MarvelSavingSourceTexture {
 uint64_t identity,content,resource,lease;
 MarvelCookedBytes raw,decoded,name;
 C3D_Tex native;
 unsigned width,height;
 bool registered,live;
} MarvelSavingSourceTexture;
/* Bind to actual source process and retained early overlay. Root supplies
 * same actual process shared asset lock and source durable ID allocator.
 * The process-owned exact cache callbacks below are defined by the
 * independent actual #9777/#10502/FNA source adapter, never bypassed. */
struct MarvelSavingSourceOwner {
 MarvelProductProcessCtor *process;
 MarvelProductNativeOverlayBoot *boot;
 const MarvelRetainedAnimSharedLock *lock;
 const MarvelRecursiveMenuReader *reader;
 const MarvelRecursiveMenuRow *row;
 MarvelSourceObjectCacheItem *anim_item,*texture_item;
 MarvelSavingSourceAnimator animator;
 MarvelSavingSourceTexture texture;
 MarvelRetainedAnimOwner master;
 MarvelFrontendRetainedAnimOwner views;
 MarvelProductSavingAnimRoute route;
 MarvelFrontendAnimLease lease;
 unsigned phase;
 bool prepared,failed,complete;
};
bool marvel_saving_source_prepare(MarvelSavingSourceOwner*,MarvelProductProcessCtor*,MarvelProductNativeOverlayBoot*,const MarvelRetainedAnimSharedLock*,MarvelCookedBytes);
bool marvel_saving_source_load(MarvelSavingSourceOwner*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes,const void**,uint64_t*,MarvelFrontendAnimLease*);
bool marvel_saving_source_owns(MarvelSavingSourceOwner*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelFrontendAnimLease*);
bool marvel_saving_source_init_data(MarvelSavingSourceOwner*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,const void*,uint64_t,const MarvelFrontendAnimLease*);
bool marvel_saving_source_owns_object(const MarvelSavingSourceOwner*,const MarvelProductProcessCtor*,unsigned,const void*,uint64_t,bool);
bool marvel_saving_source_owns_menu_return(MarvelSavingSourceOwner*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_saving_source_owns_initialized(MarvelSavingSourceOwner*,const MarvelRecursiveMenuRow*,const MarvelFrontendPresentedControl*);
#endif
#endif
