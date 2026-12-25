#ifndef MARVEL_NATIVE_ATTACK_OWNER_H
#define MARVEL_NATIVE_ATTACK_OWNER_H
#include "combat.h"
#include "cooked_game_settings.h"
#include "marvel_stage01_guid_attack_lease.h"

/* Original full typed rows retained beside native LvlAttack identity
 * projection. This list is for exact source Init/getter admission ONLY;
 * never pass it to stock DamageInfo/attack execution before the derived
 * Marvel product consumer supports all required semantics. */
typedef struct MarvelNativeAttackOwner MarvelNativeAttackOwner;
typedef struct MarvelNativeAttackOwnerOps {
    void *ctx;
    bool (*owns_original_globals)(void *,MarvelCookedBytes attack_source,
        MarvelCookedBytes settings_source,uint64_t source_generation);
    /* Real original global GameObjectPoolManager.AddPool path; preserve
     * exact order, size and persistent flag. Must actually register/retain
     * native source-authored pool; not just verify file names. */
    bool (*add_original_fx_pool)(void *,MarvelCookedBytes,int32_t size,bool persistent);
    bool (*owns_registered_fx_pool)(void *,MarvelCookedBytes,int32_t size,bool persistent);
} MarvelNativeAttackOwnerOps;

typedef struct MarvelAttackFXRequirement {MarvelCookedBytes key;int32_t size;bool persistent;} MarvelAttackFXRequirement;

typedef struct MarvelOriginalProjectileSetupStep {
    size_t source_row,source_step;
    MarvelCookedBytes exact_source;
    MarvelCookedGuid final_id;
    size_t found_ordinal;
    const AttackStats *projectile; /* actual isinst result, not stock execution permission */
    bool setup_visited;
} MarvelOriginalProjectileSetupStep;
typedef struct MarvelOriginalAttackSetupReceipt {
    const MarvelNativeAttackOwner *owner;
    uint64_t source_generation;
    size_t row_visits, melee_rows, nonempty_rows, step_visits, resolved, pool_visits;
} MarvelOriginalAttackSetupReceipt;
typedef struct MarvelOriginalAttackSetupOps {
    void *ctx;
    /* Genuine AttackListPreload worker, already published same singleton. */
    bool (*owns_reached_setup)(void*,const MarvelNativeAttackOwner*,bool force);
} MarvelOriginalAttackSetupOps;

struct MarvelNativeAttackOwner {
    MarvelCookedAttackCatalog catalog;
    MarvelCookedAttackOccurrence *rows;
    MarvelCookedBytes settings_source;
    MarvelCookedStage01Globals globals;
    MarvelCookedDamageType *damages;
    size_t damage_count;
    MarvelCookedKnockdownType *knockdowns;
    size_t knockdown_count;
    MarvelAttackEmissionObservation *append;
    uint8_t *emitted,*mounted;
    size_t bytes;
    AttackList list;
    MarvelAttackLineageOps lineage_ops;
    MarvelAttackLineageMount lineage;
    const MarvelNativeAttackOwnerOps *ops;
    uint64_t source_generation;
    MarvelAttackFXRequirement *fx_requirements;
    size_t fx_requirement_count,fx_requirement_capacity; /* immutable source closure after Init */
    MarvelOriginalProjectileSetupStep *setup_steps;
    size_t setup_step_count,load_init_pool_visits;
    const MarvelOriginalAttackSetupOps *setup_ops;
    MarvelOriginalAttackSetupReceipt setup_receipt;
    bool mounted_exact,init_started,setup_started;
    _Atomic bool init_complete,setup_loaded;
};

/* Host/guest source preparation: create actual native class/name/direct
 * fields and TATK v1 ordered append relation, then native AttackList mount.
 * Keep original typed payloads alive; no name-key collapse, no stock file.
 * Native unsupported combat fields are sentinel/unconsumed, not defaults.
 * Owner must be zeroed and stable in memory; release on any failure. */
bool marvel_native_attack_owner_prepare(MarvelNativeAttackOwner *,
    MarvelCookedBytes attack_source,MarvelCookedBytes game_settings_source);
void marvel_native_attack_owner_release(MarvelNativeAttackOwner *);

/* Non-editor AttackList.Init #896 visits all original rows in order.
 * AttackStats.Init #983 resolves exact final DamageType and adds reached
 * SlowedFX then CosmicHoldFX pool. No rollback of actual prior AddPool;
 * on failure owner stays uninitialized, do not retry without source owner. */
/* Source LoadContent publishes this same immutable owner BEFORE original
 * Init. Worker can enter original Setup(false) as soon as singleton is visible.
 * No source _loaded flag is set by publication or Init. */
bool marvel_native_attack_owner_publish_source(MarvelNativeAttackOwner *,
    const MarvelNativeAttackOwnerOps *,uint64_t actual_source_generation);
bool marvel_native_attack_owner_setup(MarvelNativeAttackOwner *,
    const MarvelOriginalAttackSetupOps *,bool force,const MarvelOriginalAttackSetupReceipt **);
bool marvel_native_attack_owner_setup_live(const MarvelNativeAttackOwner *,
    const MarvelOriginalAttackSetupReceipt *);
bool marvel_native_attack_owner_init(MarvelNativeAttackOwner *,
    const MarvelNativeAttackOwnerOps *,uint64_t actual_source_generation);
bool marvel_native_attack_owner_still_live(const MarvelNativeAttackOwner *);
/* Actual immutable published singleton, not complete global Load.Init or
 * a qualified room/combat owner. No AddPool or source getter occurrence. */
bool marvel_native_attack_owner_published_live(const MarvelNativeAttackOwner *);
bool marvel_native_attack_owner_peek_named_published(const MarvelNativeAttackOwner *,
    MarvelCookedBytes name,size_t *emitted_ordinal,const AttackStats **);
/* A real source Character constructor/Init getter can overlap original
 * Load.Init. The caller proves the exact reached source subject/reference.
 * Row-local GetAttack runs original Init before cast, never whole-list fake. */
typedef struct MarvelOriginalAttackGetterOps {
    void *ctx;
    bool (*owns_reached_reference)(void*,const MarvelNativeAttackOwner*,const MarvelCookedRoleField*,MarvelStage01GlobalAttackCast);
    bool (*owns_reached_name)(void*,const MarvelNativeAttackOwner*,MarvelCookedBytes);
} MarvelOriginalAttackGetterOps;
bool marvel_native_attack_owner_read_reached(const MarvelNativeAttackOwner *,
    const MarvelCookedRoleField *,MarvelStage01GlobalAttackCast,const MarvelOriginalAttackGetterOps *,
    size_t *,const AttackStats **);
bool marvel_native_attack_owner_read_named_reached(const MarvelNativeAttackOwner *,
    MarvelCookedBytes,const MarvelOriginalAttackGetterOps *,size_t *,const AttackStats **);

/* Getter-specific behaviors, exact source ID/name lookup before cast.
 * On successful found real native pointer, original Init ran again.
 * Actual empty/missing return true NULL; unsupported cast/failure false.
 * This is not permission to use native stock damage evaluator. */
bool marvel_native_attack_owner_read(const MarvelNativeAttackOwner *,
    const MarvelCookedRoleField *,MarvelStage01GlobalAttackCast,
    size_t *emitted_ordinal,const AttackStats **);
/* Retained asset identity query ONLY; original getter Init side effect
 * must still occur later at actual Player.Init/Reset source boundary. */
bool marvel_native_attack_owner_peek_named(const MarvelNativeAttackOwner *,MarvelCookedBytes,size_t *,const AttackStats **);
bool marvel_native_attack_owner_read_named(const MarvelNativeAttackOwner *,
    MarvelCookedBytes name,size_t *emitted_ordinal,const AttackStats **);
#endif
