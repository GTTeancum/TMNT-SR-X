#ifndef MARVEL_PLAYER_ATTACK_START_NOTICE_H
#define MARVEL_PLAYER_ATTACK_START_NOTICE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_PLAYER_ATTACK_NOTICE_UNAVAILABLE,
    MARVEL_PLAYER_ATTACK_NOTICE_INCOMPLETE,
    MARVEL_PLAYER_ATTACK_NOTICE_COMPLETE
} MarvelPlayerAttackNoticeResult;

typedef struct {
    void *ctx;
    /* The actual inherited start call from the plain Player override.
     * It can run synchronous frame messages and change CurrentAttack. */
    bool (*start_original_base_attack)(void *, uint64_t player, uint64_t incoming_attack);
    /* Original typed listener notification from the same Player using
     * the original incoming argument, not a fresh CurrentAttack. */
    bool (*notify_actual_attack_listeners)(void *, uint64_t player, uint64_t incoming_attack);
} MarvelPlayerAttackNoticeOps;

/* Admitted ordinary local Player wrapper only. Retain the same actual
 * Player and incoming attack across both calls, regardless of live
 * attack changes. No generic cue, independent listener walk or RNG,
 * added gating, or replay after a partial inherited call/notification. */
static inline MarvelPlayerAttackNoticeResult marvel_player_attack_start_and_notify(
    const MarvelPlayerAttackNoticeOps *ops,uint64_t player,uint64_t incoming_attack)
{
    if (!ops || !player || !incoming_attack || !ops->start_original_base_attack ||
        !ops->notify_actual_attack_listeners)
        return MARVEL_PLAYER_ATTACK_NOTICE_UNAVAILABLE;
    if (!ops->start_original_base_attack(ops->ctx,player,incoming_attack) ||
        !ops->notify_actual_attack_listeners(ops->ctx,player,incoming_attack))
        return MARVEL_PLAYER_ATTACK_NOTICE_INCOMPLETE;
    return MARVEL_PLAYER_ATTACK_NOTICE_COMPLETE;
}

#endif
