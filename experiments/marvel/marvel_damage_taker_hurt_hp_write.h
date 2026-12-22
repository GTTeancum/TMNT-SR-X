#ifndef MARVEL_DAMAGE_TAKER_HURT_HP_WRITE_H
#define MARVEL_DAMAGE_TAKER_HURT_HP_WRITE_H

#include "marvel_player_health_reset.h"

typedef enum {
    MARVEL_DAMAGE_TAKER_HP_WRITE_UNAVAILABLE,
    MARVEL_DAMAGE_TAKER_HP_WRITE_INCOMPLETE,
    MARVEL_DAMAGE_TAKER_HP_WRITE_FORWARDED
} MarvelDamageTakerHpWriteResult;

typedef struct {
    void *ctx;
    /* Original DamageTaker.get_HP and actual IHealthStat setter receiver.
       Keep both their genuine evaluation order and the returned stat live.
       This is not Character.HP, a raw roster field or a cached actor slot. */
    bool (*observe_original_hurt_operands)(void *, MarvelHeroIdentity damage_taker,
                                            MarvelHealthStatIdentity *, int32_t *current_hp);
    bool (*write_original_stat_hp)(void *, MarvelHealthStatIdentity, int32_t);
} MarvelDamageTakerHpWriteOps;

/* Already-admitted ordinary DamageTaker.Hurt HP write only. The applied
   signed amount is what the source reaches here, not raw damage metadata.
   Support representable signed subtraction only. Forward directly to
   the real IHealthStat setter without a Character-level clamp or a
   raw HeroInfo write. No permission, reinforcement, KO or recovery
   effects. FORWARDED is not proof of HP loss or overall Hurt success.
   Incomplete after an original observation or write is not replayable. */
static inline MarvelDamageTakerHpWriteResult marvel_damage_taker_hurt_hp_write(
    const MarvelDamageTakerHpWriteOps *ops, MarvelHeroIdentity damage_taker, int32_t damage)
{
    if (!ops || !damage_taker || !ops->observe_original_hurt_operands ||
        !ops->write_original_stat_hp)
        return MARVEL_DAMAGE_TAKER_HP_WRITE_UNAVAILABLE;

    MarvelHealthStatIdentity stat = 0;
    int32_t hp = 0;
    if (!ops->observe_original_hurt_operands(ops->ctx, damage_taker, &stat, &hp) || !stat)
        return MARVEL_DAMAGE_TAKER_HP_WRITE_INCOMPLETE;

    const int64_t requested = (int64_t)hp - (int64_t)damage;
    if (requested < INT32_MIN || requested > INT32_MAX)
        return MARVEL_DAMAGE_TAKER_HP_WRITE_INCOMPLETE;
    return ops->write_original_stat_hp(ops->ctx, stat, (int32_t)requested)
        ? MARVEL_DAMAGE_TAKER_HP_WRITE_FORWARDED : MARVEL_DAMAGE_TAKER_HP_WRITE_INCOMPLETE;
}

#endif
