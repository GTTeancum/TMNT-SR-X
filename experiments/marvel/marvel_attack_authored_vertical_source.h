#ifndef MARVEL_ATTACK_AUTHORED_VERTICAL_SOURCE_H
#define MARVEL_ATTACK_AUTHORED_VERTICAL_SOURCE_H

#include "marvel_attack_lineage_verify.h"
#include <string.h>

typedef struct {
    bool antic, delivery;
    float speed_z, gravity_factor;
} MarvelAttackAuthoredVerticalSource;

/* Read-only qualification of one already selected native attack occurrence.
 * Mount and typed catalog are the same retained generation and must remain
 * immutable through all proof callbacks; neither is issued by this helper.
 * A successful result is the raw authored values, not a decision to apply
 * them, a live CurrentAttack binding, or the later actual gravity setting.
 * Output is separate caller storage and remains unchanged on failure. */
static inline MarvelAttackLineageResult marvel_attack_authored_vertical_source(
    const MarvelAttackLineageMount *m, const MarvelCookedAttackCatalog *catalog,
    size_t emitted_ordinal, const void *actual_native_row,
    MarvelAttackAuthoredVerticalSource *out)
{
    if (!m || !catalog || !catalog->source.data || !catalog->occurrences || !out)
        return MARVEL_ATTACK_LINEAGE_UNAVAILABLE;
    if (m->catalog != catalog || m->source_rows != catalog->count)
        return MARVEL_ATTACK_LINEAGE_REJECTED;

    MarvelAttackEmissionObservation edge;
    const MarvelAttackLineageResult found = marvel_attack_lineage_verify_occurrence(
        m, emitted_ordinal, actual_native_row, &edge);
    if (found != MARVEL_ATTACK_LINEAGE_OK)
        return found;

    const MarvelCookedAttackOccurrence *occ = &catalog->occurrences[edge.source_ordinal];
    const MarvelCookedAttackRow *row = &occ->row;
    if (occ->source_ordinal != edge.source_ordinal || row->kind != edge.source.authored_class ||
        memcmp(row->id.identity, edge.source.final_id.identity, sizeof row->id.identity))
        return MARVEL_ATTACK_LINEAGE_REJECTED;
    switch (row->kind) {
    case MARVEL_ATTACK_MELEE:
    case MARVEL_ATTACK_ENEMY:
    case MARVEL_ATTACK_PLAYER:
        break;
    default: /* This melee prefix is not authored by plain or projectile rows. */
        return MARVEL_ATTACK_LINEAGE_UNSUPPORTED;
    }
    *out = (MarvelAttackAuthoredVerticalSource){
        .antic = row->enable_vertical_antic,
        .delivery = row->enable_vertical_delivery,
        .speed_z = row->vertical_antic_speed,
        .gravity_factor = row->vertical_gravity_factor
    };
    return MARVEL_ATTACK_LINEAGE_OK;
}

#endif
