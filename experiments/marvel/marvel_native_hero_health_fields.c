#include "marvel_native_hero_health_fields.h"
#include "marvel_player_health_reset.h"

static bool lookup(void *provider, MarvelHeroIdentity record, MarvelNativeHeroHealthFields *fields)
{
    const MarvelNativeHeroHealthFieldProvider *ops = provider;
    return ops && record && ops->lookup_fields && ops->lookup_fields(ops->ctx, record, fields);
}

bool marvel_native_hero_health_read_hp(void *provider, MarvelHeroIdentity record, int32_t *out)
{
    MarvelNativeHeroHealthFields fields = {0};
    if (!out || !lookup(provider, record, &fields) || !fields.hp)
        return false;
    *out = *fields.hp;
    return true;
}

bool marvel_native_hero_health_write_hp(void *provider, MarvelHeroIdentity record, int32_t amount)
{
    MarvelNativeHeroHealthFields fields = {0};
    if (!lookup(provider, record, &fields) || !fields.hp || !fields.maximum)
        return false;
    /* HeroInfo owns the [0, MaxHP] clamp even when a PlayerHealthStat
       caller applied the separate local/prologue floor already. */
    *fields.hp = marvel_health_slot_clamp(amount, 0, *fields.maximum);
    return true;
}

bool marvel_native_hero_health_read_maximum(void *provider, MarvelHeroIdentity record, int32_t *out)
{
    MarvelNativeHeroHealthFields fields = {0};
    if (!out || !lookup(provider, record, &fields) || !fields.maximum)
        return false;
    *out = *fields.maximum;
    return true;
}

bool marvel_native_hero_health_write_maximum(void *provider, MarvelHeroIdentity record,
                                             int32_t amount)
{
    MarvelNativeHeroHealthFields fields = {0};
    if (!lookup(provider, record, &fields) || !fields.maximum)
        return false;
    *fields.maximum = amount; /* No resync/clamp/event in the raw property. */
    return true;
}

bool marvel_native_hero_health_read_recover_raw(void *provider, MarvelHeroIdentity record,
                                                 int32_t *out)
{
    MarvelNativeHeroHealthFields fields = {0};
    if (!out || !lookup(provider, record, &fields) || !fields.recover)
        return false;
    *out = *fields.recover;
    return true;
}

bool marvel_native_hero_health_read_recover(void *provider, MarvelHeroIdentity record,
                                            int32_t *out)
{
    MarvelNativeHeroHealthFields fields = {0};
    if (!out || !lookup(provider, record, &fields) || !fields.hp)
        return false;
    if (*fields.hp == 0) {
        *out = 0;
        return true;
    }
    if (!fields.recover)
        return false;
    *out = *fields.recover;
    return true;
}

bool marvel_native_hero_health_write_recover(void *provider, MarvelHeroIdentity record,
                                             int32_t amount)
{
    MarvelNativeHeroHealthFields fields = {0};
    if (!lookup(provider, record, &fields) || !fields.recover || !fields.maximum)
        return false;
    *fields.recover = marvel_health_slot_clamp(amount, 0, *fields.maximum);
    return true;
}
