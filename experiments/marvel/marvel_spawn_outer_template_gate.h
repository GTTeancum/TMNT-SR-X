#ifndef MARVEL_SPAWN_OUTER_TEMPLATE_GATE_H
#define MARVEL_SPAWN_OUTER_TEMPLATE_GATE_H

#include "marvel_spawn_owner.h"

typedef enum {
    MARVEL_SPAWN_TEMPLATE_UNAVAILABLE,
    MARVEL_SPAWN_TEMPLATE_ACTUAL_EMPTY,
    MARVEL_SPAWN_TEMPLATE_ACTUAL_NONEMPTY
} MarvelSpawnOuterTemplateObservation;

typedef struct {
    void *ctx;
    /* Actual original GetActorTemplate and empty check for this outer
       visit only. Do not qualify an unobserved or unsupported value. */
    MarvelSpawnOuterTemplateObservation (*observe_original_template)(
        void *, MarvelSceneIdentity participant, uint8_t fixed_index);
    const MarvelSpawnOuterOps *receiver_gate;
} MarvelSpawnOuterTemplateOps;

/* Original Scene2d.SpawnPlayer after its earlier real eligibility gates.
   Take the fresh original fixed slot-0 template observation first, even
   for a forced visit. Confirmed empty rejects before the receiver gate,
   while unavailable does not impersonate empty. Actual nonempty alone
   reaches the existing membership/readiness decision with these same
   retained receiver and participant identities. No template is stored
   or handed to the later AddPlayer, whose original path reads again. This is
   neither a chosen position nor participant/body admission and no
   result authorizes replay of the enclosing method. */
static inline MarvelSpawnOuterResult marvel_spawn_outer_template_gate(
    const MarvelSpawnOuterTemplateOps *ops, MarvelSceneIdentity receiver,
    MarvelSceneIdentity participant)
{
    if (!ops || !receiver || !participant || !ops->observe_original_template)
        return MARVEL_SPAWN_OUTER_UNAVAILABLE;

    const MarvelSpawnOuterTemplateObservation observed_template =
        ops->observe_original_template(ops->ctx, participant, 0);
    if (observed_template == MARVEL_SPAWN_TEMPLATE_ACTUAL_EMPTY)
        return MARVEL_SPAWN_OUTER_REJECTED;
    if (observed_template != MARVEL_SPAWN_TEMPLATE_ACTUAL_NONEMPTY)
        return MARVEL_SPAWN_OUTER_UNAVAILABLE;
    return marvel_spawn_outer_player_gate(receiver, participant, ops->receiver_gate);
}

#endif
