#ifndef MARVEL_CHARACTER_ATTACK_PREPLAY_ORDER_H
#define MARVEL_CHARACTER_ATTACK_PREPLAY_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ATTACK_PREPLAY_UNAVAILABLE,
    MARVEL_ATTACK_PREPLAY_INCOMPLETE,
    MARVEL_ATTACK_PREPLAY_COMPLETE
} MarvelAttackPreplayResult;

typedef struct {
    void *ctx;
    bool (*generate_original_damage)(void *, uint64_t actor, uint64_t incoming_attack);
    /* The actual source homing operation still sees the pre-play
     * animation. Do not start or change the clip before this visit. */
    bool (*setup_original_preplay_homing)(void *, uint64_t actor, uint64_t incoming_attack);
    /* Run the real remaining pre-play phase/attack/armor commits in
     * their source order. This helper does not derive those values. */
    bool (*commit_original_preplay_state)(void *, uint64_t actor, uint64_t incoming_attack);
    /* Actual original playback for this admitted branch; it may
     * dispatch immediate frame messages and change live attack state. */
    bool (*play_original_attack_clip)(void *, uint64_t actor, uint64_t incoming_attack);
} MarvelAttackPreplayOps;

/* Only the already admitted ordinary Character startup interval, from
 * its damage generation through play. Constructor, earlier animation
 * info/timer work, and Player's separate outgoing notification are
 * external. Retain same actor/actual incoming attack through all
 * phases. Do not reapply pre-play writes after the playback callback.
 * Partial attempted effects are non-retryable. */
static inline MarvelAttackPreplayResult marvel_character_attack_preplay(
    const MarvelAttackPreplayOps *ops, uint64_t actor, uint64_t incoming_attack)
{
    if (!ops || !actor || !incoming_attack || !ops->generate_original_damage ||
        !ops->setup_original_preplay_homing || !ops->commit_original_preplay_state ||
        !ops->play_original_attack_clip)
        return MARVEL_ATTACK_PREPLAY_UNAVAILABLE;
    if (!ops->generate_original_damage(ops->ctx,actor,incoming_attack) ||
        !ops->setup_original_preplay_homing(ops->ctx,actor,incoming_attack) ||
        !ops->commit_original_preplay_state(ops->ctx,actor,incoming_attack) ||
        !ops->play_original_attack_clip(ops->ctx,actor,incoming_attack))
        return MARVEL_ATTACK_PREPLAY_INCOMPLETE;
    return MARVEL_ATTACK_PREPLAY_COMPLETE;
}

#endif
