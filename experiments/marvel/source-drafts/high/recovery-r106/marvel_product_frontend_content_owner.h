#ifndef MARVEL_PRODUCT_FRONTEND_CONTENT_OWNER_H
#define MARVEL_PRODUCT_FRONTEND_CONTENT_OWNER_H
#include "marvel_original_localization.h"
#include "marvel_frontend_font_stream_owner.h"
#include "marvel_frontend_raw_content_owner.h"
#include "marvel_frontend_retained_anim_owner.h"
/* Actual original ContextManager selection. The source resolver, not a
 * canonical path or a native manifest, decides the ContentManager. */
typedef struct MarvelProductContentContext {
 uint64_t context,manager;
 bool global;
} MarvelProductContentContext;
typedef struct MarvelProductAnimatorSource {
 MarvelCookedBytes key,decoded;
 MarvelProductContentContext owner;
 uint64_t source_generation;
} MarvelProductAnimatorSource;
typedef enum MarvelProductResourceStep {
 MARVEL_PRODUCT_RESOURCE_BUTTON_RENDER_INIT,
 MARVEL_PRODUCT_RESOURCE_LOC_INIT,
 MARVEL_PRODUCT_RESOURCE_RENDERER_LOAD_FONTS
} MarvelProductResourceStep;
typedef struct MarvelProductFrontendContentOps {
 void *ctx;
 bool (*owns_epoch)(void*,uint64_t);
 /* Actual in-flight source GlobalBootOrder operation, not an asset receipt. */
 bool (*owns_reached_resource_step)(void*,MarvelProductResourceStep);
 bool (*read_cooked)(void*,const char*,MarvelCookedBytes*,uint64_t*);
 bool (*owns_cooked)(void*,const char*,MarvelCookedBytes,uint64_t);
 bool (*read_actual_os_locale)(void*,MarvelCookedBytes*);
 bool (*owns_actual_language_change)(void*,int);
 bool (*set_actual_japanese)(void*,bool);
 bool (*send_actual_language_changed)(void*);
 bool (*owns_native_manifest)(void*,const MarvelRetainedAnimOwner*,uint64_t);
 bool (*read_actual_context)(void*,MarvelProductContentContext*);
 /* Executes reached original LoadContent selection (actual global
  * preloaded asset or current ContextManager). Both returned original
  * bytes and their actual independent content manager remain borrowed. */
 bool (*resolve_animator)(void*,const MarvelProductContentContext*,MarvelCookedBytes,MarvelProductAnimatorSource*);
 bool (*owns_animator)(void*,const MarvelProductAnimatorSource*);
 /* Same actual source content-manager occurrence already loaded by
  * original room/global source owner of this exact native master. Never
  * admit a diagnostic master or different retained source generation. */
 bool (*owns_adopted_master)(void*,const MarvelProductAnimatorSource*,const MarvelRetainedAnimAsset*);
 /* Actual original LoadContent/native loader boundary, including allowed
  * GPU allocation for strict backing. Metadata-only paged load has its
  * independent actual source loader authorization. */
 bool (*owns_native_load_boundary)(void*,const MarvelProductAnimatorSource*,bool paged);
 bool (*owns_context)(void*,const MarvelProductContentContext*);
 bool (*owns_view_release)(void*,const MarvelProductContentContext*,const MarvelFrontendAnimLease*);
 /* Actual source Context.Uninit/Dispose and no remaining native/raw
  * consumers, plus actual renderer completed-frame authority. */
 bool (*owns_context_retired)(void*,const MarvelProductContentContext*,const MarvelRetainedAnimAsset*);
 bool (*owns_completed_frame)(void*,uint64_t);
 /* Original actual same retained ContentManager occurrence, no prior
  * paged renderer/raw consumers, at actual transition. */
 bool (*owns_promotion)(void*,const MarvelProductAnimatorSource*,const MarvelRetainedAnimAsset*);
 bool (*owns_global_retired)(void*,uint64_t);
} MarvelProductFrontendContentOps;
typedef struct MarvelProductAnimatorRecord {
 const MarvelRetainedAnimAsset *asset;
 MarvelProductAnimatorSource source;
 uint8_t *owned_key;
 /* Established only by the complete original Animator2dData.Init name
  * table verification. Exact native parse incarnation is immutable. */
 uint64_t metadata_parse,metadata_artifact,metadata_lease;
 const void *metadata_hdr,*metadata_anims;
 bool live;
} MarvelProductAnimatorRecord;
typedef struct MarvelProductFrontendLeaseRecord {
 MarvelFrontendAnimLease lease;
 MarvelProductContentContext consumer;
 bool live;
} MarvelProductFrontendLeaseRecord;
typedef struct MarvelProductFrontendSharedLock {
 void *ctx;
 bool (*begin)(void*);
 bool (*end)(void*);
} MarvelProductFrontendSharedLock;
typedef struct MarvelProductFrontendContentOwner {
 const MarvelProductFrontendContentOps *ops;
 const MarvelProductFrontendSharedLock *shared_lock;
 uint64_t generation,loc_receipt,font_receipt,button_receipt,*serial;
 MarvelOriginalLocOwner loc;
 MarvelOriginalLocRuntimeOps loc_ops;
 MarvelFrontendFontStreamOwner fonts;
 MarvelNativeControllerOwner controllers;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 const MarvelNativeControllerSourceLoadOps*source_buttons;
 struct MarvelProductButtonTextureSource*button_source_owner;
#endif
 MarvelFrontendRawContentOwner raw_buttons;
 MarvelRetainedAnimOwner *master; /* independently approved SAME master as room when original ownership survives */
 MarvelFrontendRetainedAnimOwner views;
 MarvelProductAnimatorRecord *assets;
 size_t asset_count;
 MarvelProductFrontendLeaseRecord *leases;
 size_t lease_count;
 char missing_loc[512];
 const char *original_root;
 bool prepared,failed,loc_ready,fonts_ready,buttons_ready;
} MarvelProductFrontendContentOwner;
bool marvel_product_frontend_content_prepare(MarvelProductFrontendContentOwner*,const MarvelProductFrontendContentOps*,
 uint64_t source_generation,uint64_t *actual_serial,const char* original_root,MarvelRetainedAnimOwner* shared_master,size_t view_capacity,
 MarvelCookedBytes controller_manifest,const uint8_t approved_controller_sha[32]);
/* Single actual ProcessCtor asset-registry recursive lock for source
 * lookup + shared master/native view mutations. Source global identity
 * allocation must occur before acquiring this lock; no source callback
 * may acquire the global dictionary identity lock in reverse order. */
bool marvel_product_frontend_bind_shared_lock(MarvelProductFrontendContentOwner*,const MarvelProductFrontendSharedLock*);
/* Call only at actual reached source boundaries. No SaveGame readonly
 * scope, no source player choice or legal consent is implied. */
bool marvel_product_frontend_loc_init(MarvelProductFrontendContentOwner*,uint64_t*);
bool marvel_product_frontend_loc_change(MarvelProductFrontendContentOwner*,int actual_index);
bool marvel_product_frontend_fonts_init(MarvelProductFrontendContentOwner*,const MarvelFrontendFontManifestSpec*,size_t,size_t,uint64_t*);
/* Actual normal source FontList forced-global and default-overload
 * GameFontInfo/ReloadableTexture source manager occurrences. */
bool marvel_product_frontend_bind_font_source_route(MarvelProductFrontendContentOwner*,const MarvelFrontendFontSourceRoute*);
bool marvel_product_frontend_fonts_init_with_debug(MarvelProductFrontendContentOwner*,const MarvelFrontendFontManifestSpec*,size_t,const MarvelFrontendFontManifestSpec*,size_t,uint64_t*);
/* Invoke at actual Renderer.Init -> ButtonRender.Init, before later source Renderer.LoadFonts. */
bool marvel_product_frontend_buttons_init(MarvelProductFrontendContentOwner*,uint64_t*);
bool marvel_product_frontend_loc_owns(const MarvelProductFrontendContentOwner*,uint64_t);
bool marvel_product_frontend_fonts_owns(const MarvelProductFrontendContentOwner*,uint64_t);
bool marvel_product_frontend_buttons_owns(const MarvelProductFrontendContentOwner*,uint64_t);
bool marvel_product_frontend_read_loc(void*,MarvelCookedBytes,MarvelCookedBytes*);
MarvelNativePagedFont *marvel_product_frontend_read_font(void*,MarvelCookedBytes);
const MarvelControllerOriginalContent *marvel_product_frontend_button_source(const MarvelProductFrontendContentOwner*);
/* Existing presenter callbacks, now actual normal ContextManager-aware. */
bool marvel_product_frontend_anim_acquire(void*,MarvelCookedBytes,MarvelCookedBytes,int32_t,MarvelFrontendAnimLease*);
bool marvel_product_frontend_anim_owns(void*,MarvelCookedBytes,const MarvelFrontendAnimLease*);
bool marvel_product_frontend_anim_prepare_clip(void*,const MarvelFrontendAnimLease*,unsigned);
bool marvel_product_frontend_anim_release(void*,const MarvelFrontendAnimLease*);
/* Original CharacterInfo.Init -> Animator2dData.Init: exact retained source
 * data, complete native animation name index and metadata, NO texture
 * residency or per-control view. Original ContextManager decides the actual
 * source global/content manager route; no source class/pool readiness. */
const MarvelRetainedAnimAsset *marvel_product_frontend_anim_require_paged_metadata(MarvelProductFrontendContentOwner*,MarvelCookedBytes);
bool marvel_product_frontend_anim_owns_metadata(MarvelProductFrontendContentOwner*,MarvelCookedBytes,const MarvelRetainedAnimAsset*);
/* Same qualified metadata incarnation for repeated original body property
 * reads. Still verifies actual source ownership and every actual native
 * present sheet; not an alternative initial name-index qualification. */
bool marvel_product_frontend_anim_owns_metadata_identity(MarvelProductFrontendContentOwner*,MarvelCookedBytes,const MarvelRetainedAnimAsset*);
const MarvelRetainedAnimAsset *marvel_product_frontend_anim_require_strict(MarvelProductFrontendContentOwner*,MarvelCookedBytes,uint64_t completed_frame);
bool marvel_product_frontend_retire_context(MarvelProductFrontendContentOwner*,const MarvelProductContentContext*,uint64_t completed_frame);
bool marvel_product_frontend_trim_completed(MarvelProductFrontendContentOwner*,uint64_t completed_frame);
/* Only after actual global session retirement. Caller must retire all
 * actual source/guest consumers first. Master may contain external room
 * assets and is never universally freed by this frontend owner. */
bool marvel_product_frontend_content_release(MarvelProductFrontendContentOwner*,uint64_t completed_frame);
/* Source context-owned menu raw texture content, independent of global
 * ButtonRender. No texture loaded until original reached control request. */
typedef struct MarvelProductMenuTextureContent {
 MarvelProductFrontendContentOwner *global;
 MarvelProductContentContext context;
 MarvelNativeMenuTextureOwner textures;
 MarvelFrontendRawContentOwner raw;
 void *source_route_ctx;
 bool (*owns_reached_global_raw)(void*,const MarvelProductContentContext*,MarvelCookedBytes);
 bool prepared,failed,global_lifetime;
} MarvelProductMenuTextureContent;
bool marvel_product_menu_texture_prepare(MarvelProductMenuTextureContent*,MarvelProductFrontendContentOwner*,const MarvelProductContentContext*,MarvelCookedBytes,const uint8_t approved_sha[32]);
/* Early original Popup/MultiDash/DLC has no CurrentContextInfo:
 * default LoadContent selects actual Global manager. Use one retained
 * global texture owner and never retire it as a local ContextInfo. */
bool marvel_product_menu_texture_prepare_global(MarvelProductMenuTextureContent*,MarvelProductFrontendContentOwner*,const MarvelProductContentContext*,MarvelCookedBytes,const uint8_t[32],void*,bool(*)(void*,const MarvelProductContentContext*,MarvelCookedBytes));
bool marvel_product_menu_texture_retire_global(MarvelProductMenuTextureContent*,uint64_t);
bool marvel_product_menu_texture_load(MarvelProductMenuTextureContent*,MarvelCookedBytes,const MarvelNativeControllerTexture**);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* First actual original Popup Warning source file, then import of the
 * same retained compressed occurrence. No second raw source visit. */
bool marvel_product_menu_texture_read_warning_raw(MarvelProductMenuTextureContent*,MarvelCookedBytes*,uint64_t*);
bool marvel_product_menu_texture_load_retained_warning(MarvelProductMenuTextureContent*,MarvelCookedBytes,uint64_t,const MarvelNativeControllerTexture**);
bool marvel_product_menu_texture_read_info_raw(MarvelProductMenuTextureContent*,MarvelCookedBytes*,uint64_t*);
bool marvel_product_menu_texture_load_retained_info(MarvelProductMenuTextureContent*,MarvelCookedBytes,uint64_t,const MarvelNativeControllerTexture**);
#endif
bool marvel_product_menu_texture_retire(MarvelProductMenuTextureContent*,uint64_t completed_frame);
#endif
