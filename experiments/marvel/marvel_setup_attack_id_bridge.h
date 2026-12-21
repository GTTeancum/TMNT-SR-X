#ifndef MARVEL_SETUP_ATTACK_ID_BRIDGE_H
#define MARVEL_SETUP_ATTACK_ID_BRIDGE_H

#include "marvel_attack_id_runtime_lookup.h"

/* Adapter for existing SetupAttacks callbacks. The product still owns the
 * exact typed authored references and real live AttackList. A cooked GUID
 * or serialized row ordinal must never be treated as the mutable AttackID. */
typedef struct MarvelSetupAttackIdBridge {
    void *owner;
    const MarvelAttackIdRuntimeOps *lookup;
    bool (*read_row_attack_id)(void *, MarvelSceneIdentity row, MarvelSceneIdentity *);
    bool (*read_character_finisher_id)(void *, MarvelSceneIdentity character_info, MarvelSceneIdentity *);
} MarvelSetupAttackIdBridge;

static inline bool marvel_setup_resolve_authored_attack(const MarvelSetupAttackIdBridge *b,
    MarvelSceneIdentity row, MarvelSceneIdentity *out)
{
    MarvelSceneIdentity id;
    return b && b->lookup && b->read_row_attack_id && row && out &&
        b->read_row_attack_id(b->owner, row, &id) && id &&
        marvel_lookup_player_attack_id(b->lookup, id, out);
}

static inline bool marvel_setup_resolve_authored_finisher(const MarvelSetupAttackIdBridge *b,
    MarvelSceneIdentity info, MarvelSceneIdentity *out)
{
    MarvelSceneIdentity id;
    return b && b->lookup && b->read_character_finisher_id && info && out &&
        b->read_character_finisher_id(b->owner, info, &id) && id &&
        marvel_lookup_player_attack_id(b->lookup, id, out);
}

#endif
