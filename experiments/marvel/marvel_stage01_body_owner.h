#ifndef MARVEL_STAGE01_BODY_OWNER_H
#define MARVEL_STAGE01_BODY_OWNER_H
#include "marvel_stage01_character_info.h"
#include "marvel_stage01_source_players.h"
#include "marvel_body_retained_anim_bridge.h"
#include "marvel_grab_menu_runtime.h"
#include "marvel_attack_fx_runtime.h"
#include "marvel_stage01_body_named_attack_lease.h"
enum { MARVEL_BODY_OWNER_SLOTS=2,MARVEL_BODY_OWNER_DRAW_VIEWS=8 };
typedef struct MarvelStage01BodyOwner MarvelStage01BodyOwner;
typedef struct MarvelStage01BodyOwnerSourceOps {
 void *ctx;
 /* Actual global original ContentManager source ownership, not a receipt.
  * Both exact body actor template ID/key and source bytes remain retained. */
 bool (*owns_template)(void*,uint64_t character,uint64_t template_id,MarvelCookedBytes key,MarvelCookedBytes actual_decoded,uint64_t content_owner);
 bool (*owns_asset)(void*,MarvelCookedBytes key,MarvelCookedBytes actual_decoded,uint64_t generation);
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
 MarvelStage01BodyOwnerDraw draws[MARVEL_BODY_OWNER_DRAW_VIEWS];
 uint64_t lease_id;
 bool source_ready,live;
} MarvelStage01BodyOwnerSlot;
struct MarvelStage01BodyOwner {
 MarvelSourcePlayerManager *players;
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
 MarvelStage01BodyOwnerSlot slots[MARVEL_BODY_OWNER_SLOTS];
 bool prepared;
};
bool marvel_stage01_body_owner_prepare(MarvelStage01BodyOwner*,MarvelSourcePlayerManager*,MarvelRetainedAnimOwner*,MarvelAttackFXRuntime*,MarvelGrabMenuRuntime*,const MarvelStage01BodyOwnerSourceOps*,uint64_t *durable_serial);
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
