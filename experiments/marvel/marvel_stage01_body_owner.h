#ifndef MARVEL_STAGE01_BODY_OWNER_H
#define MARVEL_STAGE01_BODY_OWNER_H
#include "marvel_stage01_character_info.h"
#include "marvel_stage01_source_players.h"
#include "marvel_body_retained_anim_bridge.h"
#include "marvel_grab_menu_runtime.h"
#include "marvel_attack_fx_runtime.h"
#include "marvel_stage01_body_named_attack_lease.h"
enum { MARVEL_BODY_OWNER_SLOTS=15,MARVEL_BODY_OWNER_DRAW_VIEWS=8 };
typedef struct MarvelStage01BodyOwner MarvelStage01BodyOwner;
typedef struct MarvelStage01BodyOwnerSourceOps {
 void *ctx;
 /* Actual global original ContentManager source ownership, not a receipt.
  * Both exact body actor template ID/key and source bytes remain retained. */
 bool (*owns_template)(void*,uint64_t character,uint64_t template_id,MarvelCookedBytes key,MarvelCookedBytes actual_decoded,uint64_t content_owner);
 bool (*owns_asset)(void*,MarvelCookedBytes key,MarvelCookedBytes actual_decoded,uint64_t generation);
 /* Actual original global ContentManager metadata owner and source class
  * Init scope: independently authenticates this paged source/native asset.
  * No texture residency required until actual source draw. */
 bool (*owns_paged_body_asset)(void*,const MarvelStage01BodyInput*,const MarvelRetainedAnimAsset*);
 /* Exact class-specific source assets (e.g. Rocket's two actual original
  * ParticleFX projects/animators); source Init still calls real AddPool. */
 bool (*owns_class_resources)(void*,const MarvelStage01BodyInput*);
 /* Actual reached source renderer clip/variant boundary, not preloading all
  * global original hero art. */
 bool (*owns_reached_draw)(void*,const MarvelStage01BodyInput*,const AnimSet*,unsigned variant,unsigned clip);
 /* Original CharacterManager.Setup is a global worker independent of
  * the PlayerManager singleton constructor occurrence. Canonical catalog/CharacterInfo
  * source owners, independent of any selected HeroInfo or PlayerManager. */
 bool (*owns_catalog)(void*,const MarvelSourceCharacterCatalog*);
 bool (*owns_character)(void*,const MarvelSourceCharacterCatalog*,const MarvelStage01CharacterInfo*);

} MarvelStage01BodyOwnerSourceOps;
typedef struct MarvelStage01BodyOwnerDraw {
 MarvelStage01BodySelectedRequest request;
 MarvelRetainedAnimView view;
 bool used;
} MarvelStage01BodyOwnerDraw;
typedef struct MarvelStage01BodyOwnerSlot {
 MarvelStage01BodyOwner *owner;
 const MarvelStage01CharacterInfo *character;
 MarvelStage01BodyInput input;
 MarvelCookedRoleField *fields;
 MarvelStage01BodyNativeRegistry registry;
 MarvelStage01BodyNativeResourceView rows[MARVEL_STAGE01_BODY_RESOURCES];
 MarvelStage01NativeResourceProof proof;
 MarvelStage01BodyLease lease;
 MarvelStage01BodyGlobals globals;
 MarvelStage01BodyNamedAttack named[2];
 uint64_t attack_resource[2],attack_lease[2];
 MarvelStage01BodyOwnerDraw *draws; /* actual selected views allocated on demand */
 uint64_t lease_id;
 bool source_ready,live;
} MarvelStage01BodyOwnerSlot;
struct MarvelStage01BodyOwner {
 MarvelSourcePlayerManager *players; /* absent during actual CharacterManager.Setup */
 const MarvelSourceCharacterCatalog *catalog;
 uint64_t catalog_manager;
 MarvelRetainedAnimOwner *animations;
 MarvelAttackFXRuntime *attack_fx;
 MarvelGrabMenuRuntime *grab_menu;
 const MarvelStage01BodyOwnerSourceOps *source;
 uint64_t *serial,generation;
 /* Immutable, exact same retained source Attack/GameSettings occurrence.
  * Parsed once after true owner qualification, live pool/asset identity
  * still checked every resource lease visit. */
 const MarvelNativeAttackOwner *globals_attack_owner;
 MarvelCookedBytes globals_attack_source,globals_settings_source,globals_special_hud;
 int32_t globals_shadow;
 bool globals_ready;
 MarvelStage01BodyOwnerSlot *slots; /* stable actual 15 source slots on heap */
 bool prepared,source_metadata,catalog_only_origin;
};
bool marvel_stage01_body_owner_prepare(MarvelStage01BodyOwner*,MarvelSourcePlayerManager*,MarvelRetainedAnimOwner*,MarvelAttackFXRuntime*,MarvelGrabMenuRuntime*,const MarvelStage01BodyOwnerSourceOps*,uint64_t *durable_serial);
/* Actual product CharacterManager original detached source pool metadata
 * mode, not the isolated full-resident Nova/Spider diagnostic. Requires
 * independent source global asset and later draw authority. */
bool marvel_stage01_body_owner_prepare_paged(MarvelStage01BodyOwner*,MarvelSourcePlayerManager*,MarvelRetainedAnimOwner*,MarvelAttackFXRuntime*,MarvelGrabMenuRuntime*,const MarvelStage01BodyOwnerSourceOps*,uint64_t *durable_serial);
/* Real original product CharacterManager.Setup (all15 canonical retained
 * source rows; no PlayerManager/GetSingleton visit). Source template/native
 * leases remain actual independently owned by canonical catalog. */
bool marvel_stage01_body_owner_prepare_catalog_paged(MarvelStage01BodyOwner*,const MarvelSourceCharacterCatalog*,MarvelRetainedAnimOwner*,MarvelAttackFXRuntime*,MarvelGrabMenuRuntime*,const MarvelStage01BodyOwnerSourceOps*,uint64_t *durable_serial);
/* One-time attach of genuinely constructed original PlayerManager after
 * actual catalog attachment and source worker completion. Its original ctor
 * may be earlier (e.g. Popup Init -> ResetController). Requires complete
 * same canonical catalog and retained source worker/pool lifetime,
 * empty normal source Manager (not class-only diagnostic), no open source
 * batch or selected views, no body/resource reinitialization/adoption.
 * Actual source constructor owner callback proves original ctor lineage
 * and current source attachment boundary, never a second ctor. */
bool marvel_stage01_body_owner_attach_player_manager(MarvelStage01BodyOwner*,MarvelSourcePlayerManager*,void*,
 bool(*owns_actual_constructor)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*));

/* Real source reached native animator draw: exact same source master or
 * actual retained selected-body view, exact clip/variant. No blanket art
 * promotion. Call before renderer samples actual native texture sheets. */
bool marvel_stage01_body_owner_prepare_native_clip(MarvelStage01BodyOwner*,const MarvelStage01BodyOwnerSlot*,
 MarvelStage01BodyResourceRole,MarvelCookedBytes exact_key,const AnimSet*,unsigned variant,unsigned clip);
/* Explicit class-only source owner transition. The old detached class
 * prerequisite Manager has no live native body/pool/batch or selected view
 * consumer. The independent actual class Scene owner authenticates the new
 * original empty Manager ctor (not merely Count=0), same canonical catalog
 * and source lifetime. Requalify all real retained body resources. No player
 * added/selected and no copied CharacterInfo or native allocation. */
bool marvel_stage01_body_owner_rebind_empty_manager(MarvelStage01BodyOwner*,MarvelSourcePlayerManager *replacement,
 void *transition_ctx,bool (*owns_transition)(void *,const MarvelStage01BodyOwner *,
   const MarvelSourcePlayerManager *old,const MarvelSourcePlayerManager *replacement));
/* Strict original body plus canonical retained CharacterInfo and all real
 * native dependencies. No native Player allocation, original getter Init,
 * controller, Scene/pool registration, or forced source roster. */
bool marvel_stage01_body_owner_load(MarvelStage01BodyOwner*,const MarvelStage01CharacterInfo*,uint64_t actual_template_id,MarvelCookedBytes body_source);
const MarvelStage01BodyOwnerSlot *marvel_stage01_body_owner_find(const MarvelStage01BodyOwner*,uint64_t character_info,uint64_t template_id);
bool marvel_stage01_body_owner_owns(const MarvelStage01BodyOwner*,const MarvelStage01BodyOwnerSlot*);
bool marvel_stage01_body_owner_selected(MarvelStage01BodyOwner*,const MarvelStage01BodySelectedRequest*,MarvelStage01BodySelectedView*);
void marvel_stage01_body_owner_release(MarvelStage01BodyOwner*);
#endif
