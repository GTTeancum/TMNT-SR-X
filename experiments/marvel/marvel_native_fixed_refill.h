#ifndef MARVEL_NATIVE_FIXED_REFILL_H
#define MARVEL_NATIVE_FIXED_REFILL_H

#include "marvel_arcade_vampire_health.h"
#include "marvel_native_fixed_health_recovery.h"

typedef struct {
    const MarvelNativeFixedHealthRecovery *recovery;
    void *ctx;
    bool (*read_receiver_delay)(void *, MarvelHealthStatIdentity, float *);
    /* Actual caller's optional delegate; NULL only when the real invocation
       supplied no delegate. Ordinary Player's base callback may do nothing. */
    bool (*notify_hp_recovered)(void *, MarvelHealthStatIdentity);
} MarvelNativeFixedRefill;

/* Baseline part of one already-routed PlayerHealthStat.Tick. The caller owns
   Arcade/Vampire/NoRefill and active/reserve scheduling plus the actual input
   delay and refill amount. Keep the invoked receiver stable for the call, never
   substitute the currently selected actor. No attach, damage, or timer pump.
   False means incomplete; earlier timer/HP writes are not rolled back and the
   caller must not retry. Output is assigned only on a completed visit. */
bool marvel_native_fixed_refill(const MarvelNativeFixedRefill *, MarvelArcadeHealthAction,
                                MarvelHealthStatIdentity receiver, float dt,
                                float refill_delay, int32_t refill_amount, bool *gained_hp);

#endif
