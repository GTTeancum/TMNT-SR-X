#ifndef MARVEL_CHARACTER_ATTACK_REACTION_PREFIX_H
#define MARVEL_CHARACTER_ATTACK_REACTION_PREFIX_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_REACTION_PREFIX_UNAVAILABLE,
    MARVEL_REACTION_PREFIX_INCOMPLETE,
    MARVEL_REACTION_PREFIX_OTHER_TYPE,
    MARVEL_REACTION_PREFIX_OTHER_STATE,
    MARVEL_REACTION_PREFIX_RETURN
} MarvelReactionPrefixResult;

typedef struct {
    int32_t type, state;
    uint64_t data;
} MarvelReactionPrefixContinuation;

typedef struct {
    void *ctx;
    bool (*inherited_receiver)(void *, uint64_t animator, uint64_t message);
    bool (*read_message_type)(void *, uint64_t message, int32_t *);
    /* The original GetData<CombatReactionAnimationMessageData> at type 1.
     * True with zero is observed typed null, not unbound data or parse-false. */
    bool (*read_combat_reaction_data)(void *, uint64_t message, uint64_t *);
    bool (*read_reaction_state)(void *, uint64_t data, int32_t *);
    bool (*on_attack_antic_end)(void *);
    bool (*on_attack_recovery_start)(void *);
} MarvelCharacterAttackReactionPrefixOps;

/* Scoped Character #5405 inherited receiver then verified attack phase
 * arms. Actor lives in ctx and remains retained with actual message,
 * animator and typed payload through their respective calls. Animator
 * identity is passed unchanged (including observed null). Only a genuine
 * nonnull message is supported; a null message refuses before inheritance.
 *
 * RETURN exits this Character implementation, not an enclosing Player or
 * other subclass receiver. OTHER_* are handled by the remaining original
 * Character branches with the emitted observation; never repeat inherited.
 * The provider retains emitted typed data through that synchronous remainder.
 * Output remains unchanged otherwise. INCOMPLETE can follow original
 * side effects and is never a request to replay a substitute dispatcher. */
static inline MarvelReactionPrefixResult marvel_character_attack_reaction_prefix(
    const MarvelCharacterAttackReactionPrefixOps *o, uint64_t animator, uint64_t message,
    MarvelReactionPrefixContinuation *remainder)
{
    if (!o || !message || !o->inherited_receiver)
        return MARVEL_REACTION_PREFIX_UNAVAILABLE;
    if (!o->inherited_receiver(o->ctx, animator, message))
        return MARVEL_REACTION_PREFIX_INCOMPLETE;

    int32_t type;
    if (!o->read_message_type || !o->read_message_type(o->ctx, message, &type))
        return MARVEL_REACTION_PREFIX_INCOMPLETE;
    if (type != 1) {
        if (!remainder)
            return MARVEL_REACTION_PREFIX_INCOMPLETE;
        *remainder = (MarvelReactionPrefixContinuation){.type=type};
        return MARVEL_REACTION_PREFIX_OTHER_TYPE;
    }

    uint64_t data = 0;
    if (!o->read_combat_reaction_data || !o->read_combat_reaction_data(o->ctx, message, &data))
        return MARVEL_REACTION_PREFIX_INCOMPLETE;
    if (!data)
        return MARVEL_REACTION_PREFIX_RETURN;
    int32_t state;
    if (!o->read_reaction_state || !o->read_reaction_state(o->ctx, data, &state))
        return MARVEL_REACTION_PREFIX_INCOMPLETE;
    if (state == 0)
        return o->on_attack_antic_end && o->on_attack_antic_end(o->ctx)
            ? MARVEL_REACTION_PREFIX_RETURN : MARVEL_REACTION_PREFIX_INCOMPLETE;
    if (state == 1)
        return o->on_attack_recovery_start && o->on_attack_recovery_start(o->ctx)
            ? MARVEL_REACTION_PREFIX_RETURN : MARVEL_REACTION_PREFIX_INCOMPLETE;
    if (!remainder)
        return MARVEL_REACTION_PREFIX_INCOMPLETE;
    *remainder = (MarvelReactionPrefixContinuation){.type=type,.state=state,.data=data};
    return MARVEL_REACTION_PREFIX_OTHER_STATE;
}

#endif
