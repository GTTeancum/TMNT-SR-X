#ifndef MARVEL_SETUP_STANDARD_ATTACKS_H
#define MARVEL_SETUP_STANDARD_ATTACKS_H

#include "cooked_scene_read.h"
#include "marvel_player_info_cache.h"

typedef enum MarvelSetupStandardAttackResult {
    MARVEL_SETUP_STANDARD_UNAVAILABLE = 0,
    MARVEL_SETUP_STANDARD_NO_CHARACTER_INFO,
    MARVEL_SETUP_STANDARD_READY_FOR_SCALARS
} MarvelSetupStandardAttackResult;

typedef struct MarvelSetupStandardAttackOps {
    void *ctx;
    bool (*read_cached_character_info)(void *, MarvelSceneIdentity, MarvelSceneIdentity *);
    bool (*read_standard_receiver)(void *, MarvelSceneIdentity, MarvelSceneIdentity *);
    bool (*clear_standard_attacks)(void *, MarvelSceneIdentity receiver);
    bool (*read_authored_attacks)(void *, MarvelSceneIdentity character_info, MarvelSceneIdentity *);
    /* A successful begin transfers one enumerator hold. Failure transfers
     * none. Dispose is the original finally edge, before subsequent setup. */
    bool (*begin_enumerator)(void *, MarvelSceneIdentity authored_list, void **);
    bool (*move_next)(void *, void *enumerator, bool *);
    bool (*get_current)(void *, void *enumerator, MarvelSceneIdentity *);
    void (*dispose_enumerator)(void *, void *enumerator);
    bool (*read_attack_guid)(void *, MarvelSceneIdentity authored_row, MarvelCookedGuid *);
    /* True with zero is an actual typed null (possibly wrong class); false
     * is unavailable or unverified provenance, not a null to append. */
    bool (*resolve_player_attack)(void *, MarvelCookedGuid, MarvelSceneIdentity *);
    bool (*append_standard_attack)(void *, MarvelSceneIdentity receiver, MarvelSceneIdentity attack);
} MarvelSetupStandardAttackOps;

/* Only the base virtual method's prefix. Preserve prior work on failure.
 * The real actor, current catalog and actual attack records must be pinned
 * through the respective synchronous operations. A derived method still
 * runs its own verified suffix even when this base returns NO_CHARACTER_INFO.
 * Caller must not continue to scalar setup on UNAVAILABLE. */
static inline MarvelSetupStandardAttackResult marvel_setup_standard_attacks(
    const MarvelSetupStandardAttackOps *o, MarvelSceneIdentity actor)
{
    MarvelSceneIdentity character_info, receiver, authored;
    if (!o || !actor || !o->read_cached_character_info ||
        !o->read_cached_character_info(o->ctx, actor, &character_info))
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;
    if (!character_info)
        return MARVEL_SETUP_STANDARD_NO_CHARACTER_INFO;

    if (!o->read_cached_character_info(o->ctx, actor, &character_info) ||
        !o->read_standard_receiver ||
        !o->read_standard_receiver(o->ctx, actor, &receiver) || !receiver ||
        !o->clear_standard_attacks || !o->clear_standard_attacks(o->ctx, receiver) ||
        !character_info || !o->read_authored_attacks ||
        !o->read_authored_attacks(o->ctx, character_info, &authored) || !authored ||
        !o->begin_enumerator || !o->dispose_enumerator)
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;

    void *enumerator = NULL;
    if (!o->begin_enumerator(o->ctx, authored, &enumerator) || !enumerator)
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;

    MarvelSetupStandardAttackResult outcome = MARVEL_SETUP_STANDARD_UNAVAILABLE;
    for (;;) {
        bool more;
        MarvelSceneIdentity row, attack;
        MarvelCookedGuid guid;
        if (!o->move_next || !o->move_next(o->ctx, enumerator, &more))
            break;
        if (!more) {
            outcome = MARVEL_SETUP_STANDARD_READY_FOR_SCALARS;
            break;
        }
        if (!o->get_current || !o->get_current(o->ctx, enumerator, &row) ||
            !o->read_standard_receiver(o->ctx, actor, &receiver) ||
            !row || !o->read_attack_guid || !o->read_attack_guid(o->ctx, row, &guid) ||
            !o->resolve_player_attack || !o->resolve_player_attack(o->ctx, guid, &attack) ||
            !receiver || !o->append_standard_attack ||
            !o->append_standard_attack(o->ctx, receiver, attack))
            break;
    }

    o->dispose_enumerator(o->ctx, enumerator);
    return outcome;
}

#endif
