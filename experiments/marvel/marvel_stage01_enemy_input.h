#ifndef MARVEL_STAGE01_ENEMY_INPUT_H
#define MARVEL_STAGE01_ENEMY_INPUT_H
#include "cooked_stage01_roles.h"

/* The original Scene2d row is the construction input, not an arbitrary
 * loose Actor2d template whose name happens to match the authored row. */
typedef struct MarvelStage01EnemySource {
    uint64_t scene_owner, source_generation;
    size_t ordinal;
    MarvelCookedObjectPrefix prefix;
    MarvelCookedReader typed_tail;
} MarvelStage01EnemySource;

typedef enum MarvelStage01EnemyRefKind {
    MARVEL_ENEMY_REF_NONE,
    MARVEL_ENEMY_REF_PRIMARY_ANIMATOR,
    MARVEL_ENEMY_REF_EQUIPMENT_ANIMATOR,
    MARVEL_ENEMY_REF_CLIP,
    MARVEL_ENEMY_REF_SOUND,
    MARVEL_ENEMY_REF_ATTACK,
    MARVEL_ENEMY_REF_LOCAL_ATTACK, /* EnemyAttackID is actor-local settings, not global AttackList */
    MARVEL_ENEMY_REF_ATTACK_GROUP,
    MARVEL_ENEMY_REF_ATTACK_STATE,
    MARVEL_ENEMY_REF_SPAWN_SEQUENCE,
    MARVEL_ENEMY_REF_KNOCKDOWN,
    MARVEL_ENEMY_REF_GROUP,
    MARVEL_ENEMY_REF_ACTOR_KEY,
    MARVEL_ENEMY_REF_FX_KEY,
    MARVEL_ENEMY_REF_SCENE_HANDLE,
    MARVEL_ENEMY_REF_SCENE_NAME
} MarvelStage01EnemyRefKind;

typedef struct MarvelStage01EnemyField {
    MarvelCookedRoleField original; /* preserves all wire components, including empty and unknown */
    MarvelStage01EnemyRefKind dependency; /* source-authored reference, not necessarily reached at Init */
} MarvelStage01EnemyField;

typedef struct MarvelStage01EnemyInput {
    MarvelStage01EnemySource source;
    MarvelCookedStageType type;
    MarvelCookedBytes animator_key;
    MarvelStage01EnemyField *fields;
    size_t field_count;
} MarvelStage01EnemyInput;

/* Commit only for exact supported concrete type and exact row EOF.
 * Caller owns the real Scene bytes and staging fields until released.
 * Output remains unchanged on failure; scratch may be partially written. */
bool marvel_stage01_enemy_input_read(const MarvelStage01EnemySource *,
    MarvelStage01EnemyField *staging,size_t capacity,MarvelStage01EnemyInput *);

typedef enum MarvelStage01LocalAttackResult {
    MARVEL_ENEMY_LOCAL_FOUND, MARVEL_ENEMY_LOCAL_EMPTY,
    MARVEL_ENEMY_LOCAL_MISSING, MARVEL_ENEMY_LOCAL_INVALID
} MarvelStage01LocalAttackResult;

typedef struct MarvelStage01LocalAttack {
    bool melee;
    size_t index; /* exact ordered original EnemyAttackSettings row */
    const MarvelStage01EnemyField *settings_id;
} MarvelStage01LocalAttack;

/* EnemyAttackID.GetAttack #2859: current item's source Enemy owns
 * the MeleeAttacks then RangedAttacks ordered lookup. No global fallback.
 * A source projection does not claim actual cached index or native body. */
MarvelStage01LocalAttackResult marvel_stage01_enemy_local_attack_source(
    const MarvelStage01EnemyInput *, const MarvelStage01EnemyField *,
    MarvelStage01LocalAttack *);

typedef struct MarvelStage01EnemyResourceProof {
    uint64_t resource_id, retained_lease, parse_generation;
    MarvelCookedBytes exact_key;
} MarvelStage01EnemyResourceProof;

typedef struct MarvelStage01EnemyInputOps {
    void *ctx;
    bool (*owns_actual_source_row)(void *,const MarvelStage01EnemyInput *);
    bool (*read_live_primary)(void *,const MarvelStage01EnemyInput *,MarvelStage01EnemyResourceProof *);
    /* The actual class Init owner checks exact field lineage and all
     * reachable dependencies for this concrete original class, including
     * recursively retained resources and exact message/clip readiness;
     * do not require fictional lookups merely because references exist. */
    bool (*owns_reached_init_dependencies)(void *,const MarvelStage01EnemyInput *,
                                            const MarvelStage01EnemyResourceProof *,uint64_t);
} MarvelStage01EnemyInputOps;

/* Revalidate a lease minted by actual native owner, not a hash or path.
 * This does not allocate body, publish Scene membership, or run Init. */
bool marvel_stage01_enemy_input_lease_matches(const MarvelStage01EnemyInput *,
    const MarvelStage01EnemyInputOps *,uint64_t actual_lease);
#endif
