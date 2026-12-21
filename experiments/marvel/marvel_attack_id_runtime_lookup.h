#ifndef MARVEL_ATTACK_ID_RUNTIME_LOOKUP_H
#define MARVEL_ATTACK_ID_RUNTIME_LOOKUP_H

#include <stdint.h>
#include "cooked_scene_read.h"
#include "marvel_scene_participants.h"

/* Use the actual AttackID occurrence/value held for this lookup, including
 * its cached fields, and the live manager that owns the ordered typed rows.
 * No callback here is allowed to replace this with a stock name lookup or
 * a side effect-free catalog classification. The caller owns the relevant
 * lifetime and exact writer/native-row provenance. */
typedef struct MarvelAttackIdRuntimeOps {
    void *ctx;
    bool (*read_index)(void *, MarvelSceneIdentity id, int32_t *);
    bool (*write_index)(void *, MarvelSceneIdentity id, int32_t);
    bool (*read_name_cache)(void *, MarvelSceneIdentity id, MarvelSceneIdentity *);
    bool (*name_is_empty)(void *, MarvelSceneIdentity name, bool *);
    bool (*clear_name_cache)(void *, MarvelSceneIdentity id);
    bool (*read_manager_singleton)(void *, MarvelSceneIdentity *);
    /* Exactly the original name-lookup arm, including row Init on a hit. */
    bool (*lookup_cached_name)(void *, MarvelSceneIdentity manager, MarvelSceneIdentity name,
                               MarvelSceneIdentity *);
    bool (*read_attack_guid)(void *, MarvelSceneIdentity attack, MarvelCookedGuid *);
    bool (*write_virtual_id)(void *, MarvelSceneIdentity id, MarvelCookedGuid);
    bool (*read_virtual_id)(void *, MarvelSceneIdentity id, MarvelCookedGuid *);
    bool (*read_is_empty)(void *, MarvelSceneIdentity id, bool *);
    bool (*find_guid_index)(void *, MarvelSceneIdentity manager, MarvelCookedGuid, int32_t *);
    bool (*read_items)(void *, MarvelSceneIdentity manager, MarvelSceneIdentity *);
    bool (*read_count)(void *, MarvelSceneIdentity items, int32_t *);
    bool (*read_item)(void *, MarvelSceneIdentity items, int32_t, MarvelSceneIdentity *);
    bool (*init_attack)(void *, MarvelSceneIdentity attack);
    bool (*is_player_attack_stats)(void *, MarvelSceneIdentity attack, bool *);
} MarvelAttackIdRuntimeOps;

/* A true zero result is actual null. A false return does not roll back any
 * committed cache write or Init effect. It must not append a null or seek
 * another candidate. Only the typed PlayerAttackStats variant is modeled. */
static inline bool marvel_lookup_player_attack_id(const MarvelAttackIdRuntimeOps *o,
    MarvelSceneIdentity id, MarvelSceneIdentity *out)
{
    int32_t index;
    MarvelSceneIdentity manager, items, row;
    MarvelCookedGuid guid;
    bool empty;
    if (!o || !id || !out || !o->read_index || !o->read_index(o->ctx, id, &index))
        return false;

    if (index == -1) {
        MarvelSceneIdentity name;
        if (!o->read_name_cache || !o->read_name_cache(o->ctx, id, &name))
            return false;
        empty = !name;
        if (name && (!o->name_is_empty || !o->name_is_empty(o->ctx, name, &empty)))
            return false;
        if (!empty) {
            if (!o->read_manager_singleton || !o->read_manager_singleton(o->ctx, &manager))
                return false;
            if (manager) {
                if (!o->read_manager_singleton(o->ctx, &manager) ||
                    !o->read_name_cache(o->ctx, id, &name) || !manager ||
                    !o->lookup_cached_name || !o->lookup_cached_name(o->ctx, manager, name, &row))
                    return false;
                if (row && (!o->read_attack_guid || !o->read_attack_guid(o->ctx, row, &guid) ||
                            !o->write_virtual_id || !o->write_virtual_id(o->ctx, id, guid) ||
                            !o->clear_name_cache || !o->clear_name_cache(o->ctx, id)))
                    return false;
            }
        }
    }

    if (!o->read_is_empty || !o->read_is_empty(o->ctx, id, &empty))
        return false;
    if (empty) {
        *out = 0;
        return true;
    }
    if (!o->read_index(o->ctx, id, &index) || !o->read_manager_singleton)
        return false;
    if (index == -1) {
        if (!o->read_manager_singleton(o->ctx, &manager) ||
            !o->read_virtual_id || !o->read_virtual_id(o->ctx, id, &guid) || !manager ||
            !o->find_guid_index || !o->find_guid_index(o->ctx, manager, guid, &index) ||
            !o->write_index || !o->write_index(o->ctx, id, index))
            return false;
    }

    if (!o->read_manager_singleton(o->ctx, &manager) ||
        !o->read_index(o->ctx, id, &index) || !manager)
        return false;
    if (index < 0) {
        *out = 0;
        return true;
    }

    int32_t count;
    if (!o->read_items || !o->read_items(o->ctx, manager, &items) || !items ||
        !o->read_count || !o->read_count(o->ctx, items, &count) || count < 0)
        return false;
    if (index >= count) {
        *out = 0;
        return true;
    }
    if (!o->read_items(o->ctx, manager, &items) || !items ||
        !o->read_item || !o->read_item(o->ctx, items, index, &row) || !row ||
        !o->init_attack || !o->init_attack(o->ctx, row))
        return false;

    bool player_type;
    if (!o->is_player_attack_stats ||
        !o->is_player_attack_stats(o->ctx, row, &player_type) || !player_type)
        return false;
    *out = row;
    return true;
}

#endif
