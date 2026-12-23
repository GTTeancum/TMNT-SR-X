#ifndef MARVEL_ATTACK_FX_ASSETS_H
#define MARVEL_ATTACK_FX_ASSETS_H
#include "marvel_stage01_attack_fx_pool.h"
enum { MARVEL_ATTACK_FX_EAGER_COUNT=3,MARVEL_ATTACK_FX_ASSET_COUNT=4,MARVEL_ATTACK_FX_MAX_SHEETS=16 };
typedef struct MarvelAttackFXReceipt {
    char actor_key[256],source_animator_key[256],native_key[256];
    uint8_t source_actor_sha[32],source_animator_sha[32],native_sha[32];
    uint8_t sheet_sha[MARVEL_ATTACK_FX_MAX_SHEETS][32];
    size_t sheet_file_bytes[MARVEL_ATTACK_FX_MAX_SHEETS];
    char sheet_keys[MARVEL_ATTACK_FX_MAX_SHEETS][256];
    MarvelNativeAnimSheetExpected sheets[MARVEL_ATTACK_FX_MAX_SHEETS];
    MarvelNativeAnimBackingExpected backing;
} MarvelAttackFXReceipt;
/* The actual source content owner authenticates its own previously read
 * immutable decoded occurrence and generation, not a proposed digest.
 * Return false if source mount/storage was retired or changed. */
typedef struct MarvelAttackFXImmutableSourceOps {
    void *ctx;
    bool (*owns_immutable_decoded)(void*,const char* original_key,MarvelCookedBytes,uint64_t);
} MarvelAttackFXImmutableSourceOps;
typedef struct MarvelAttackFXAsset {
    MarvelAttackFXReceipt receipt;
    MarvelStage01AttackFXInput source;
    MarvelCookedBytes source_animator;
    AnimSet parsed,view;
    uint64_t source_generation,resource_id,lease,parse_generation;
    /* Actual private loader-owned native artifact accepted by SHA and
     * parsed in this allocation. Sealed metadata never mutated in place. */
    const void *sealed_native_blob;
    size_t sealed_native_extent;
    uint64_t sealed_parse_generation;
    bool source_exact,native_live;
} MarvelAttackFXAsset;
typedef struct MarvelAttackFXAssets {
    MarvelAttackFXAsset rows[MARVEL_ATTACK_FX_ASSET_COUNT];
    uint64_t next_identity;
    size_t receipt_count;
    const MarvelAttackFXImmutableSourceOps *immutable_source;
    bool receipt_read;
} MarvelAttackFXAssets;
/* Generated receipt retained and accepted by actual source pack owner.
 * Bounded exact parse; no path guessing. Fresh stable zeroed struct. */
bool marvel_attack_fx_assets_bind_immutable_source(MarvelAttackFXAssets*,const MarvelAttackFXImmutableSourceOps*);
bool marvel_attack_fx_assets_read_receipt(MarvelAttackFXAssets *,MarvelCookedBytes receipt);
/* Exact original source body and Animator2dData bytes from real product
 * content resolver, not original executable execution. The separately
 * accepted converter authenticates the complete source Animator hash. */
bool marvel_attack_fx_assets_register_source(MarvelAttackFXAssets *,
    MarvelCookedBytes key,MarvelCookedBytes actor,MarvelCookedBytes animator,
    uint64_t actual_content_generation);
/* Actual native file read+SHA-256, parse, exact native sheet read+SHA,
 * real animLoadSheets/animLoadAllSheets and C3D backing. Native files must
 * live on immutable accepted data root for this resource lifetime. */
bool marvel_attack_fx_assets_load_native(MarvelAttackFXAssets *,MarvelCookedBytes key);
/* Stable borrowed resource view of actual loaded generation only. */
bool marvel_attack_fx_assets_read_resource(MarvelAttackFXAssets *,MarvelCookedBytes key,
     MarvelStage01AttackFXPoolResource *);
bool marvel_attack_fx_assets_owns_resource(MarvelAttackFXAssets *,const MarvelStage01AttackFXPoolResource *);
/* Only after all actual global FX pool members are deregistered/unbound. */
void marvel_attack_fx_assets_release(MarvelAttackFXAssets *);
#endif
