#ifndef MARVEL_NATIVE_FIXED_HEALTH_RECOVERY_H
#define MARVEL_NATIVE_FIXED_HEALTH_RECOVERY_H

#include "marvel_native_health_provider.h"

typedef struct {
    const MarvelNativeHealthProvider *health;
    void *ctx;
    /* Unmasked storage read. This module preserves GamePlayerHeroInfo's
       own exact-HP-zero masking before selecting whether to read it. */
    bool (*read_raw_recover)(void *, MarvelHeroIdentity record, int32_t *);
    /* Actual fixed record's recover setter, which obtains that record's
       MaxHP and clamps [0, MaxHP]. Never route through actor HP or minHP. */
    bool (*set_record_recover)(void *, MarvelHeroIdentity record, int32_t requested);
    /* Real _delayRefill field on the same HealthStat receiver, not an
       actor, current hero, or generic regen timer. The owner keeps this
       instance alive across the typed record write. */
    bool (*write_receiver_delay)(void *, MarvelHealthStatIdentity receiver, float value);
} MarvelNativeFixedHealthRecovery;

/* Only the actual installed Marvel PlayerHealthStat receiver is admitted.
   Default Character, raw participant visits (e.g. StartLevel), and periodic
   refill ticking remain under their existing owners. If setting the record
   succeeded before a failed delay write, do not retry or fake rollback. */
bool marvel_native_fixed_health_get_recover(const MarvelNativeFixedHealthRecovery *,
                                            MarvelHealthStatIdentity receiver, int32_t *);
bool marvel_native_fixed_health_set_recover(const MarvelNativeFixedHealthRecovery *,
                                            MarvelHealthStatIdentity receiver, int32_t requested);

#endif
