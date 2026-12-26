#ifndef MARVEL_PRODUCT_POSTBOOT_FRONTEND_LIFECYCLE_H
#define MARVEL_PRODUCT_POSTBOOT_FRONTEND_LIFECYCLE_H
#include "marvel_product_postboot_character_panels.h"
#include "marvel_product_menu_context_binding.h"
typedef struct MarvelProductPostbootFrontendLifecycle MarvelProductPostbootFrontendLifecycle;
typedef struct MarvelProductPostbootFrontendLifecycleSource {
 void *ctx;
 bool (*owns_actual_application)(void*,const MarvelStage01ProductApplicationOwner*);
 /* Real previous completed native frame under source Renderer.Start,
  * exact same old source ContextInfo and loader, not a guessed fence. */
 bool (*read_actual_old_frame)(void*,const MarvelProductPostbootInfo*,uint64_t*);
 bool (*owns_actual_old_frame)(void*,const MarvelProductPostbootInfo*,uint64_t);
 /* Original MissionSelect #1897 / CharacterSelect #1641 subclass tail
  * after actual base MenuContext.Uninit/GameMenu=null. Real subtype
  * graph/container/VO/MultiDash ownership remains separate. */
 bool (*uninit_actual_subtype_tail)(void*,MarvelProductPostbootFrontendLifecycle*);
 bool (*owns_actual_subtype_uninit)(void*,const MarvelProductPostbootFrontendLifecycle*);
 /* Exact local native raw owner set: this lane implements the actual
  * local MMTX owner; any additional concrete raw owner must be explicitly
  * retired by the source subtype provider, never silently ignored. */
 bool (*owns_actual_local_native_set)(void*,const MarvelProductPostbootFrontendLifecycle*);
 bool (*retire_actual_other_local_native)(void*,MarvelProductPostbootFrontendLifecycle*,uint64_t);
} MarvelProductPostbootFrontendLifecycleSource;
typedef struct MarvelProductPostbootControlRetirement {
 const MarvelNativeMenuControl*control;
 uint64_t allocation;
 int64_t disposed_time;
 unsigned unlink_visits;
 bool uninitialized,disposed;
} MarvelProductPostbootControlRetirement;
typedef struct MarvelProductPostbootTreeRetirement {
 MarvelNativeMenuTree *tree;
 MarvelProductMenuPresenterOwner *presenter;
 MarvelProductMenuControlRuntime *controls;
 MarvelProductPostbootControlRetirement rows[MARVEL_NATIVE_MENU_NODES];
 size_t done;
} MarvelProductPostbootTreeRetirement;
struct MarvelProductPostbootFrontendLifecycle {
 const MarvelProductPostbootFrontendLifecycleSource*source;
 MarvelProductPostbootFrontend *front;
 MarvelProductPostbootCharacterPanels *panels;
 MarvelProductFrontendDiscProvider *disc;
 MarvelProductMenuContextBinding *binding;
 MarvelProductMenuTextureContent *local_textures;
 MarvelProductPostbootTreeRetirement trees[5]; /* root plus exactly four actual retained panels */
 const MarvelProductPostbootInfo *old;
 MarvelProductContentContext content;
 const MarvelNativeMenuControl *active_control;
 MarvelProductPostbootControlRetirement *active_row;
 uint64_t leases[MARVEL_NATIVE_MENU_NODES*5*5],frame;
 size_t tree_count,lease_count;
 unsigned unlink_phase,unloads;
 bool prepared,base_live,tail_live,uninit_complete,disposed,consumers_detached,content_unloaded,content_disposed,failed;
};
/* Stable actual source owner pointers. May be prepared before their
 * source ctor; no source context or resource allocated by this call. */
bool marvel_product_postboot_frontend_lifecycle_prepare(MarvelProductPostbootFrontendLifecycle*,MarvelProductPostbootFrontend*,MarvelProductPostbootCharacterPanels*,MarvelProductFrontendDiscProvider*,MarvelProductMenuContextBinding*,MarvelProductMenuTextureContent*,MarvelProductMenuPresenterOwner *const*,MarvelProductMenuControlRuntime *const*,size_t,const MarvelProductPostbootFrontendLifecycleSource*);
bool marvel_product_postboot_frontend_lifecycle_uninit(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_lifecycle_dispose(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_lifecycle_unload(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_lifecycle_content_dispose(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_lifecycle_owns_base_visit(void*,uint64_t,MarvelNYNativeContextKind,unsigned);
bool marvel_product_postboot_frontend_lifecycle_set_channel255(void*,uint64_t,MarvelNYNativeContextKind);
bool marvel_product_postboot_frontend_lifecycle_owns_channel255(const MarvelProductPostbootFrontendLifecycle*,uint64_t,unsigned);
bool marvel_product_postboot_frontend_lifecycle_owns_detached(void*,const MarvelProductPostbootInfo*,uint64_t);
bool marvel_product_postboot_frontend_lifecycle_owns_content_retirement(void*,const MarvelProductContentContext*,const MarvelRetainedAnimAsset*);
#endif
