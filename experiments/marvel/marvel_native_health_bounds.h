#ifndef MARVEL_NATIVE_HEALTH_BOUNDS_H
#define MARVEL_NATIVE_HEALTH_BOUNDS_H

#include "marvel_native_health_provider.h"

/* Complete only the raw default HealthStat constructor seed, on the real
   fresh Player DamageTaker's actual unpublished default cells. The
   constructor owner must prove both freshness and exclusive ownership;
   OBJ_PLAYER alone is not that proof. Never invoke at Actor.Reset, pooled
   scene adoption, fixed-stat replacement, or after publication. No
   allocation, attachment, virtual setters, or resource notifications. */
bool marvel_native_health_seed_fresh_default(Character *);

/* Virtual MinHP getter on the actual installed stat: default Character
   cells or the fixed adapter's own local value, never effective stage
   floor, raw HeroInfo maximum, or current actor selection. On failure
   the output remains unchanged. */
bool marvel_native_health_read_raw_minimum(
    const MarvelNativeHealthProvider *, MarvelHealthStatIdentity receiver, int32_t *);

/* Actual default HealthStat.MaxHP setter only. The positively qualified
   default receiver owns these cells. Nonnegative maximum then signed HP
   clamp with the same actual minimum; no notification, reset, refill or
   actor fallback. Fixed stat setters keep their separate existing path. */
bool marvel_native_health_set_default_maximum(
    const MarvelNativeHealthProvider *, MarvelHealthStatIdentity receiver, int32_t requested);

#endif
