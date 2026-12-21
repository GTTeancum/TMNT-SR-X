#ifndef MARVEL_NATIVE_FIXED_HEALTH_TICK_H
#define MARVEL_NATIVE_FIXED_HEALTH_TICK_H

#include "marvel_native_fixed_refill.h"

typedef enum {
    MARVEL_FIXED_TICK_UNAVAILABLE,
    MARVEL_FIXED_TICK_INCOMPLETE,
    MARVEL_FIXED_TICK_QUIET,
    MARVEL_FIXED_TICK_VAMPIRE_PULSE,
    MARVEL_FIXED_TICK_RECOVERED
} MarvelNativeFixedTickResult;

typedef struct {
    const MarvelNativeHealthProvider *health;
    /* Only needed when actual Vampire and NoRefill are both false. */
    const MarvelNativeFixedRefill *refill;
    void *ctx;
    /* Both read the actual active CustomGameConfig independently. Do not
       reuse the enclosing Player.Tick's earlier Vampire sample or an
       uncommitted arcade rule selection. */
    bool (*read_active_vampire)(void *, bool *);
    bool (*read_active_no_refill)(void *, bool *);
    bool (*read_vampire_elapsed)(void *, MarvelHealthStatIdentity, float *);
    bool (*write_vampire_elapsed)(void *, MarvelHealthStatIdentity, float);
    /* Each callback obtains the actual live GameSettings singleton at
       its argument site. Amount is not read before the pulse/reset. */
    bool (*read_vampire_period)(void *, float *);
    bool (*read_vampire_loss)(void *, int32_t *);
} MarvelNativeFixedTickOps;

/* Exact PlayerHealthStat.Tick on an already captured live fixed receiver.
   Refill delay/amount and its optional delegate are the caller's original
   arguments. The owned refill binding keeps its actual stat and listener
   alive. No new actor scheduler, HP notification, or timer sharing.
   QUIET denotes no drain/recovery pulse; a timer may still have advanced.
   INCOMPLETE after any attempted write has no fallback, rollback or retry. */
MarvelNativeFixedTickResult marvel_native_fixed_health_tick(
    const MarvelNativeFixedTickOps *, MarvelHealthStatIdentity receiver,
    float dt, float refill_delay, int32_t refill_amount);

#endif
