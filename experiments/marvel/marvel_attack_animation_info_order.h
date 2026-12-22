#ifndef MARVEL_ATTACK_ANIMATION_INFO_ORDER_H
#define MARVEL_ATTACK_ANIMATION_INFO_ORDER_H

#include "marvel_attack_animation_choice.h"
#include <stdint.h>

typedef struct {
    bool present;
    float seconds; /* ignored for actual nullable absence */
} MarvelAttackInfoDuration;

typedef struct {
    uint64_t start, loop, recovery; /* exact retained phase values */
    MarvelAttackInfoDuration loop_duration;
} MarvelAttackAnimationInfo;

typedef struct {
    MarvelAttackAnimationChoiceOps choice;
    void *ctx;
    /* Fetch the original selected phase value in this visit. A completed
     * zero token can be genuine; it is not necessarily provider failure. */
    bool (*read_selected_phase)(void *, MarvelAttackAnimationChoice,
                                MarvelAttackAnimationPhase, uint64_t *);
    /* Actual selected group GetLoopDuration with the original supplied
     * Animator; no animation lookup/search, default, or rounding here. */
    bool (*read_loop_duration)(void *, MarvelAttackAnimationChoice,
                               uint64_t animator, MarvelAttackInfoDuration *);
} MarvelAttackAnimationInfoOps;

/* Ordered #5458 read of the actual supported attack animation groups.
 * Each selection is independent, including the fresh Loop phase
 * predicate visit for duration. Both provider contexts must refer to
 * the same retained attack and live source data. The original Animator
 * (including genuine absence) must stay retained through this operation.
 * Output is a scoped projection only; unavailable can follow a real
 * duration callback, so do not replay it or fall back to flat clips. */
static inline bool marvel_attack_animation_read_info(
    const MarvelAttackAnimationInfoOps *ops, unsigned actual_flags,
    uint64_t original_animator, MarvelAttackAnimationInfo *out)
{
    if (!ops || !out || !ops->read_selected_phase || !ops->read_loop_duration)
        return false;
    MarvelAttackAnimationInfo value = {0};
    MarvelAttackAnimationChoice choice = marvel_attack_choose_animation_group(
        &ops->choice,actual_flags,MARVEL_ATTACK_ANIMATION_START);
    if (choice == MARVEL_ATTACK_ANIMATION_UNAVAILABLE ||
        !ops->read_selected_phase(ops->ctx,choice,MARVEL_ATTACK_ANIMATION_START,&value.start))
        return false;

    choice = marvel_attack_choose_animation_group(&ops->choice,actual_flags,MARVEL_ATTACK_ANIMATION_LOOP);
    if (choice == MARVEL_ATTACK_ANIMATION_UNAVAILABLE ||
        !ops->read_selected_phase(ops->ctx,choice,MARVEL_ATTACK_ANIMATION_LOOP,&value.loop))
        return false;

    choice = marvel_attack_choose_animation_group(&ops->choice,actual_flags,MARVEL_ATTACK_ANIMATION_LOOP);
    if (choice == MARVEL_ATTACK_ANIMATION_UNAVAILABLE ||
        !ops->read_loop_duration(ops->ctx,choice,original_animator,&value.loop_duration))
        return false;

    choice = marvel_attack_choose_animation_group(&ops->choice,actual_flags,MARVEL_ATTACK_ANIMATION_RECOVERY);
    if (choice == MARVEL_ATTACK_ANIMATION_UNAVAILABLE ||
        !ops->read_selected_phase(ops->ctx,choice,MARVEL_ATTACK_ANIMATION_RECOVERY,&value.recovery))
        return false;
    *out = value;
    return true;
}

#endif
