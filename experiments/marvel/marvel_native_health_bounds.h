#ifndef MARVEL_NATIVE_HEALTH_BOUNDS_H
#define MARVEL_NATIVE_HEALTH_BOUNDS_H

#include "marvel_native_health_provider.h"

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
