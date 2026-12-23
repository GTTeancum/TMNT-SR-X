#ifndef MARVEL_STAGE01_BODY_NAMED_ATTACK_LEASE_H
#define MARVEL_STAGE01_BODY_NAMED_ATTACK_LEASE_H

#include "marvel_attack_lineage_verify.h"
#include "marvel_stage01_body_template_input.h"

typedef struct MarvelStage01BodyNamedAttack {
    MarvelStage01BodyResourceRole role;
    MarvelCookedBytes requested_name;
    const MarvelCookedAttackOccurrence *source; /* null only genuine missing GrabDetection */
    size_t emitted_ordinal;
    const void *native_attack;
    bool present;
} MarvelStage01BodyNamedAttack;

/* Source projection only: match original AttackList.GetAttack(string)
 * #903 Items.Find Name exact System.String.op_Equality (#11059) in the
 * actual accepted ordered catalog; no casefold/name-keyed export.
 * The original chooses the first row, even if later duplicates differ.
 * Input catalog must be real complete typed EOF, not reconstructed rows. */
bool marvel_stage01_body_named_attack_source(const MarvelCookedAttackCatalog *,
    MarvelStage01BodyResourceRole, MarvelCookedBytes requested_name,
    const MarvelCookedAttackOccurrence **);

/* Authenticates an actual lookup result via the existing retained native
 * AttackList mount and real emitted-row lineage. The actual owner must
 * call this with the real native row returned by the original name query
 * (and actual Init or null branch), not a source ordinal guessed to be
 * native. This proves identity and class, not actor attachment, native
 * attack field semantic equivalence, or attack execution. The actual
 * resource lease owner must separately prove those prerequisites. */
bool marvel_stage01_body_named_attack_verify(const MarvelCookedAttackCatalog *,
    const MarvelAttackLineageMount *, MarvelStage01BodyResourceRole,
    MarvelCookedBytes requested_name, size_t emitted_ordinal,
    const void *actual_native_attack, MarvelStage01BodyNamedAttack *);

#endif
