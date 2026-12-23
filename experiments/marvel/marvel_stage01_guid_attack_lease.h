#ifndef MARVEL_STAGE01_GUID_ATTACK_LEASE_H
#define MARVEL_STAGE01_GUID_ATTACK_LEASE_H
#include "marvel_attack_lineage_verify.h"
#include "cooked_stage01_roles.h"

typedef enum MarvelStage01GlobalAttackCast {
    MARVEL_ATTACK_CAST_BASE, MARVEL_ATTACK_CAST_MELEE, MARVEL_ATTACK_CAST_ENEMY,
    MARVEL_ATTACK_CAST_PLAYER, MARVEL_ATTACK_CAST_PROJECTILE
} MarvelStage01GlobalAttackCast;

typedef enum MarvelStage01GuidAttackResult {
    MARVEL_GUID_ATTACK_FOUND, MARVEL_GUID_ATTACK_EMPTY,
    MARVEL_GUID_ATTACK_MISSING, MARVEL_GUID_ATTACK_WRONG_CLASS, MARVEL_GUID_ATTACK_INVALID
} MarvelStage01GuidAttackResult;

typedef struct MarvelStage01GuidAttackSource {
    MarvelCookedGuid final_id;
    const MarvelCookedAttackOccurrence *occurrence;
    MarvelStage01GlobalAttackCast cast;
} MarvelStage01GuidAttackSource;

/* Authored global reference only: preserve the indexed GUID and every
 * serialized override in the caller's typed field. AttackID #1031 sets
 * final GUID #2; DerivedAttackID<> #1097 invokes it then sets #3.
 * Base AttackID.GetAttack #871 uses actual final ID and global AttackList;
 * cast #872/#1482 occurs AFTER first source GUID lookup. */
MarvelStage01GuidAttackResult marvel_stage01_guid_attack_source(
    const MarvelCookedAttackCatalog *,const MarvelCookedRoleField *,
    MarvelStage01GlobalAttackCast actual_getter_cast,MarvelStage01GuidAttackSource *);

/* Verify only actual present resolved native row of genuine retained
 * producer/loader. No source ordinal -> native index assumption, no
 * fabrication of missing/null or live attack Init proof. */
bool marvel_stage01_guid_attack_verify(const MarvelCookedAttackCatalog *,
    const MarvelCookedRoleField *,MarvelStage01GlobalAttackCast,
    const MarvelAttackLineageMount *,size_t emitted_ordinal,
    const void *live_native_row,MarvelStage01GuidAttackSource *);
#endif
