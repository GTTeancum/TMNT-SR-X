#ifndef MARVEL_SETUP_STANDARD_ATTACKS_H
#define MARVEL_SETUP_STANDARD_ATTACKS_H

#include <stddef.h>
#include "marvel_player_info_cache.h"

typedef enum MarvelSetupStandardAttackResult {
    MARVEL_SETUP_STANDARD_UNAVAILABLE = 0,
    MARVEL_SETUP_STANDARD_NO_CHARACTER_INFO,
    MARVEL_SETUP_STANDARD_READY_FOR_POWER_LIST
} MarvelSetupStandardAttackResult;

typedef enum MarvelSetupMeleeField {
    MARVEL_SETUP_HEAVY_SWING, MARVEL_SETUP_HEAVY_SWING_CHARGED,
    MARVEL_SETUP_AIR_ATTACK, MARVEL_SETUP_TACKLE, MARVEL_SETUP_DODGE_TACKLE
} MarvelSetupMeleeField;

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
    /* Read the row's actual AttackID and invoke its typed PlayerAttackStats
     * lookup, including original cached index/name state. Class mismatch
     * fails; only a genuine null lookup result may be appended as zero.
     * An unqualified native GUID/name stand-in must refuse. */
    bool (*resolve_row_player_attack)(void *, MarvelSceneIdentity authored_row,
                                      MarvelSceneIdentity *);
    bool (*append_standard_attack)(void *, MarvelSceneIdentity receiver, MarvelSceneIdentity attack);
    bool (*resolve_finisher_player_attack)(void *, MarvelSceneIdentity character_info,
                                          MarvelSceneIdentity *);
    bool (*write_finisher)(void *, MarvelSceneIdentity actor, MarvelSceneIdentity attack);
    bool (*read_melee_attack_id)(void *, MarvelSceneIdentity character_info,
                                 MarvelSetupMeleeField, MarvelSceneIdentity *);
    bool (*resolve_player_attack_id)(void *, MarvelSceneIdentity id, MarvelSceneIdentity *);
    bool (*read_attack_id_is_empty)(void *, MarvelSceneIdentity id, bool *);
    bool (*read_live_tackle)(void *, MarvelSceneIdentity actor, MarvelSceneIdentity *);
    bool (*write_melee_attack)(void *, MarvelSceneIdentity actor, MarvelSetupMeleeField,
                               MarvelSceneIdentity attack);
} MarvelSetupStandardAttackOps;

/* Only the base virtual method's prefix. Preserve prior work on failure.
 * The real actor, current catalog and actual attack records must be pinned
 * through their respective synchronous operations, including the retained
 * positive-path CharacterInfo through the finisher step. A derived method still
 * runs its own verified suffix even when this base returns NO_CHARACTER_INFO.
 * Caller must not continue to later scalars on UNAVAILABLE. */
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

    bool list_completed = false;
    for (;;) {
        bool more;
        MarvelSceneIdentity row, attack;
        if (!o->move_next || !o->move_next(o->ctx, enumerator, &more))
            break;
        if (!more) {
            list_completed = true;
            break;
        }
        if (!o->get_current || !o->get_current(o->ctx, enumerator, &row) ||
            !o->read_standard_receiver(o->ctx, actor, &receiver) ||
            !row || !o->resolve_row_player_attack ||
            !o->resolve_row_player_attack(o->ctx, row, &attack) ||
            !receiver || !o->append_standard_attack ||
            !o->append_standard_attack(o->ctx, receiver, attack))
            break;
    }

    o->dispose_enumerator(o->ctx, enumerator);
    if (!list_completed)
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;

    /* First scalar uses the earlier retained CharacterInfo, not the actor's
     * latest cache. Successful null still writes the finisher slot. */
    MarvelSceneIdentity finisher;
    if (!o->resolve_finisher_player_attack ||
        !o->resolve_finisher_player_attack(o->ctx, character_info, &finisher) ||
        !o->write_finisher || !o->write_finisher(o->ctx, actor, finisher))
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;
    static const MarvelSetupMeleeField fields[] = {
        MARVEL_SETUP_HEAVY_SWING, MARVEL_SETUP_HEAVY_SWING_CHARGED,
        MARVEL_SETUP_AIR_ATTACK, MARVEL_SETUP_TACKLE
    };
    MarvelSceneIdentity id, attack;
    for (size_t i = 0; i < sizeof fields / sizeof fields[0]; ++i) {
        if (!o->read_melee_attack_id ||
            !o->read_melee_attack_id(o->ctx, character_info, fields[i], &id) || !id ||
            !o->resolve_player_attack_id ||
            !o->resolve_player_attack_id(o->ctx, id, &attack) || !o->write_melee_attack ||
            !o->write_melee_attack(o->ctx, actor, fields[i], attack))
            return MARVEL_SETUP_STANDARD_UNAVAILABLE;
    }

    bool empty;
    if (!o->read_melee_attack_id(o->ctx, character_info, MARVEL_SETUP_DODGE_TACKLE, &id) ||
        !id || !o->read_attack_id_is_empty || !o->read_attack_id_is_empty(o->ctx, id, &empty))
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;
    if (empty) {
        /* Original empty-ID branch copies the currently stored Tackle,
         * including null. It does not retain the old DodgeTackle value. */
        if (!o->read_live_tackle || !o->read_live_tackle(o->ctx, actor, &attack))
            return MARVEL_SETUP_STANDARD_UNAVAILABLE;
    } else if (!o->read_melee_attack_id(o->ctx, character_info, MARVEL_SETUP_DODGE_TACKLE, &id) ||
               !id || !o->resolve_player_attack_id(o->ctx, id, &attack)) {
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;
    }
    if (!o->write_melee_attack(o->ctx, actor, MARVEL_SETUP_DODGE_TACKLE, attack))
        return MARVEL_SETUP_STANDARD_UNAVAILABLE;

    return MARVEL_SETUP_STANDARD_READY_FOR_POWER_LIST;
}

#endif
